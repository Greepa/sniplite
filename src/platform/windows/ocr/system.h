/* Windows.Media.Ocr on the worker thread. Resolve WinRT only for system
 * recognition. No C++ runtime, language pack or Store dependency at startup. */
typedef struct { void **methods; } rt_object;
typedef struct {
    HRESULT (WINAPI *factory)(void *, const GUID *, rt_object **);
    HRESULT (WINAPI *string)(const WCHAR *, UINT32, void **);
    HRESULT (WINAPI *drop)(void *);
    const WCHAR *(WINAPI *chars)(void *, UINT32 *);
} rt_api;

static void rt_release(rt_object *obj) {
    if (obj) ((ULONG (WINAPI *)(void *))obj->methods[2])(obj);
}

static HRESULT rt_factory(const rt_api *api, const WCHAR *name, const GUID *iid, rt_object **out) {
    void *value = NULL;
    HRESULT hr = api->string(name, (UINT32)lstrlenW(name), &value);
    if (SUCCEEDED(hr)) {
        hr = api->factory(value, iid, out);
        api->drop(value);
    }
    return hr;
}

/* IInspectable has six ABI entries. Each call below names the interface,
 * method offset and explicit signature from the Windows SDK metadata. */
#define RT_CALL(obj, slot, types, ...) ((HRESULT (WINAPI *) types)(obj)->methods[slot])((obj), __VA_ARGS__)
#define RT_GET(obj, slot, dest) RT_CALL(obj, slot, (void *, rt_object **), dest)
#define RT_QI(obj, iid, dest) RT_CALL(obj, 0, (void *, const GUID *, rt_object **), iid, dest)

static HRESULT rt_engine(const rt_api *api, unsigned language, rt_object **engine) {
    static const GUID ocr = {0x5bffa85a,0x3384,0x3540,{0x99,0x40,0x69,0x91,0x20,0xd4,0x28,0xa8}};
    static const GUID lang = {0x9b0252ac,0x0c27,0x44f8,{0xb7,0x92,0x97,0x93,0xfb,0x66,0xc6,0x3e}};
    static const WCHAR *tags[] = {L"", L"en", L"zh-Hans", L"zh-Hant", L"ja", L"ko", L"fr", L"de", L"es"};
    rt_object *statics = NULL, *factory = NULL, *code = NULL;
    void *tag = NULL;
    if (language >= ARRAYSIZE(tags)) return E_INVALIDARG;
    HRESULT hr = rt_factory(api, L"Windows.Media.Ocr.OcrEngine", &ocr, &statics);
    if (SUCCEEDED(hr) && !language) hr = RT_GET(statics, 10, engine);
    else if (SUCCEEDED(hr)) {
        hr = rt_factory(api, L"Windows.Globalization.Language", &lang, &factory);
        if (SUCCEEDED(hr)) hr = api->string(tags[language], lstrlenW(tags[language]), &tag);
        if (SUCCEEDED(hr)) hr = RT_CALL(factory, 6, (void *, void *, rt_object **), tag, &code);
        if (SUCCEEDED(hr)) hr = RT_CALL(statics, 9, (void *, void *, rt_object **), code, engine);
    }
    if (tag) api->drop(tag);
    rt_release(code);
    rt_release(factory);
    rt_release(statics);
    return *engine ? hr : E_FAIL;
}

static HRESULT rt_bitmap(const rt_api *api, const win_ocr_job_t *job, rt_object **bitmap) {
    static const GUID buffer_iid = {0x71af914d,0xc10f,0x484b,{0xbc,0x50,0x14,0xbc,0x62,0x3b,0x3a,0x27}};
    static const GUID bytes_iid = {0x905a0fef,0xbc53,0x11df,{0x8c,0x49,0x00,0x1e,0x4f,0xc6,0x86,0xda}};
    static const GUID bitmap_iid = {0xdf0385db,0x672f,0x4a9d,{0x80,0x6e,0xc2,0x44,0x2f,0x34,0x3e,0x86}};
    rt_object *factory = NULL, *buffer = NULL, *bytes = NULL, *statics = NULL;
    HRESULT hr = rt_factory(api, L"Windows.Storage.Streams.Buffer", &buffer_iid, &factory);
    UINT32 n = (UINT32)job->width * job->height * 4;
    BYTE *data = NULL;
    if (SUCCEEDED(hr)) hr = RT_CALL(factory, 6, (void *, UINT32, rt_object **), n, &buffer);
    if (SUCCEEDED(hr)) hr = RT_QI(buffer, &bytes_iid, &bytes);
    if (SUCCEEDED(hr)) hr = RT_CALL(bytes, 3, (void *, BYTE **), &data);
    if (SUCCEEDED(hr)) {
        memcpy(data, job->pixels, n);
        hr = RT_CALL(buffer, 8, (void *, UINT32), n);
    }
    if (SUCCEEDED(hr)) hr = rt_factory(api, L"Windows.Graphics.Imaging.SoftwareBitmap", &bitmap_iid, &statics);
    /* BitmapPixelFormat.Bgra8, BitmapAlphaMode.Ignore */
    if (SUCCEEDED(hr)) hr = RT_CALL(statics, 10, (void *, void *, int, int, int, int, rt_object **),
                                    buffer, 87, job->width, job->height, 2, bitmap);
    rt_release(statics);
    rt_release(bytes);
    rt_release(buffer);
    rt_release(factory);
    return hr;
}

static HRESULT system_recognize(win_ocr_job_t *job) {
    HMODULE lib = LoadLibraryExW(L"combase.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!lib) return E_NOTIMPL;
    HRESULT (WINAPI *init)(int) = (void *)GetProcAddress(lib, "RoInitialize");
    void (WINAPI *uninit)(void) = (void *)GetProcAddress(lib, "RoUninitialize");
    rt_api api = { (void *)GetProcAddress(lib, "RoGetActivationFactory"),
                   (void *)GetProcAddress(lib, "WindowsCreateString"),
                   (void *)GetProcAddress(lib, "WindowsDeleteString"),
                   (void *)GetProcAddress(lib, "WindowsGetStringRawBuffer") };
    if (!init || !uninit || !api.factory || !api.string || !api.drop || !api.chars || FAILED(init(1))) {
        FreeLibrary(lib);
        return E_NOTIMPL;
    }
    static const GUID async_iid = {0x00000036,0x0000,0x0000,{0xc0,0x00,0x00,0x00,0x00,0x00,0x00,0x46}};
    rt_object *engine = NULL, *image = NULL, *op = NULL, *info = NULL, *result = NULL;
    void *text = NULL;
    HRESULT hr = rt_engine(&api, job->options.language, &engine);
    if (SUCCEEDED(hr)) hr = rt_bitmap(&api, job, &image);
    if (SUCCEEDED(hr)) hr = RT_CALL(engine, 6, (void *, void *, rt_object **), image, &op);
    if (SUCCEEDED(hr)) hr = RT_QI(op, &async_iid, &info);
    if (SUCCEEDED(hr)) {
        ULONGLONG deadline = GetTickCount64() + 30000;
        int status = 0;
        while (SUCCEEDED(hr = RT_CALL(info, 7, (void *, int *), &status)) && !status) {
            if (GetTickCount64() > deadline) {
                ((HRESULT (WINAPI *)(void *))info->methods[9])(info);
                hr = HRESULT_FROM_WIN32(ERROR_TIMEOUT);
                break;
            }
            Sleep(10);
        }
        if (SUCCEEDED(hr)) hr = RT_GET(op, 8, &result);
    }
    if (SUCCEEDED(hr)) hr = RT_CALL(result, 8, (void *, void **), &text);
    if (SUCCEEDED(hr)) {
        UINT32 n = 0;
        const WCHAR *chars = api.chars(text, &n);
        int size = n ? WideCharToMultiByte(CP_UTF8, 0, chars, n, NULL, 0, NULL, NULL) : 0;
        if (!size) hr = S_FALSE;
        else if (!(job->text = malloc((size_t)size + 1))) hr = E_OUTOFMEMORY;
        else {
            job->length = WideCharToMultiByte(CP_UTF8, 0, chars, n, job->text, size, NULL, NULL);
            job->text[job->length] = 0;
        }
    }
    if (text) api.drop(text);
    rt_release(result);
    rt_release(info);
    rt_release(op);
    rt_release(image);
    rt_release(engine);
    uninit();
    FreeLibrary(lib);
    return hr;
}

#undef RT_QI
#undef RT_GET
#undef RT_CALL
