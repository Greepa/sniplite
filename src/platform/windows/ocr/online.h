/* A provider is picked explicitly in Preferences. Never follow redirects
 * carrying a key or an image, and never use the system proxy for Umi-OCR. */
#include <winhttp.h>
#include <wincred.h>

static WCHAR *credential_name(unsigned field) {
    if (field == SNIP_FIELD_SPACE) return L"sniplite/ocr.space";
    if (field == SNIP_FIELD_VISION) return L"sniplite/vision.googleapis.com";
    return NULL;
}

static bool api_key_valid(const WCHAR *key, size_t length) {
    if (!length || length > 384) return false;
    for (size_t i = 0; i < length; ++i)
        if (key[i] < 33 || key[i] > 126) return false;
    return true;
}

bool win_ocr_key_store(unsigned field, const WCHAR *value) {
    WCHAR *name = credential_name(field);
    if (!name) return false;
    if (!value) return CredDeleteW(name, CRED_TYPE_GENERIC, 0) || GetLastError() == ERROR_NOT_FOUND;
    DWORD n = (DWORD)lstrlenW(value);
    if (!api_key_valid(value, n)) return false;
    CREDENTIALW item = {
        .Type = CRED_TYPE_GENERIC, .TargetName = name,
        .CredentialBlobSize = n * sizeof(WCHAR), .CredentialBlob = (BYTE *)value,
        .Persist = CRED_PERSIST_LOCAL_MACHINE, .UserName = L"sniplite"
    };
    return CredWriteW(&item, 0) != FALSE;
}

static bool ocr_authorize(WCHAR *out, size_t capacity, bool space) {
    CREDENTIALW *item = NULL;
    WCHAR *name = credential_name(space ? SNIP_FIELD_SPACE : SNIP_FIELD_VISION);
    if (!CredReadW(name, CRED_TYPE_GENERIC, 0, &item)) return false;
    size_t n = item->CredentialBlobSize / sizeof(WCHAR);
    bool ok = n < capacity && api_key_valid((WCHAR *)item->CredentialBlob, n);
    if (ok) {
        memcpy(out, item->CredentialBlob, n * sizeof(WCHAR));
        out[n] = 0;
    }
    SecureZeroMemory(item->CredentialBlob, item->CredentialBlobSize);
    CredFree(item);
    return ok;
}

static HRESULT online_recognize(win_ocr_job_t *job) {
    unsigned model = job->options.engine;
    bool umi = model == SNIP_OCR_UMI, space = model == SNIP_OCR_SPACE;
    WCHAR ip[54];
    const snip_umi_address_t *address = &job->options.umi_ocr_address;
    if (umi) {
        if (!address->host_len || address->host_len >= ARRAYSIZE(ip) || !address->port) return E_INVALIDARG;
        for (unsigned i = 0; i < address->host_len; ++i) ip[i] = (WCHAR)address->text[i];
        ip[address->host_len] = 0;
    }
    const WCHAR *host = umi ? ip : space ? L"api.ocr.space" : L"vision.googleapis.com";
    const WCHAR *path = umi ? L"/api/ocr" : space ? L"/parse/image" : L"/v1/images:annotate";
    WCHAR headers[512] = L"Content-Type: application/json";
    if (!umi) {
        if (model != SNIP_OCR_VISION && !space) return E_INVALIDARG;
        if (space) lstrcpyW(headers, L"Content-Type: multipart/form-data; boundary=SnipLiteForm_72D9");
        lstrcatW(headers, space ? L"\r\napikey: " : L"\r\nX-Goog-Api-Key: ");
        unsigned used = (unsigned)lstrlenW(headers);
        if (!ocr_authorize(headers + used, ARRAYSIZE(headers) - used, space)) return E_ACCESSDENIED;
    }
    DWORD bytes = min(16u << 20, 65536u + (UINT32)job->width * job->height * 5);
    BYTE *png = malloc(bytes);
    if (!png || !win_ocr_png(job->pixels, job->width, job->height, png, &bytes)) {
        free(png);
        SecureZeroMemory(headers, sizeof(headers));
        return E_FAIL;
    }
    size_t cap = (bytes + 2) / 3 * 4 + 512;
    BYTE *body = malloc(cap);
    size_t length = body ? snip_ocr_payload(model, job->options.language, job->options.accurate, png, bytes, body, cap) : 0;
    free(png);
    if (!length) {
        free(body);
        SecureZeroMemory(headers, sizeof(headers));
        return E_FAIL;
    }
    HINTERNET session = WinHttpOpen(L"sniplite", umi ? WINHTTP_ACCESS_TYPE_NO_PROXY :
                                    WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (session) WinHttpSetTimeouts(session, 5000, 5000, 15000, 30000);
    HINTERNET connection = session ? WinHttpConnect(session, host, umi ? address->port : INTERNET_DEFAULT_HTTPS_PORT, 0) : NULL;
    HINTERNET req = connection ? WinHttpOpenRequest(connection, L"POST", path, NULL, NULL, NULL,
                                                   umi ? 0 : WINHTTP_FLAG_SECURE) : NULL;
    DWORD policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER, status = 0, size = sizeof(status);
    bool ok = req && WinHttpSetOption(req, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy)) &&
              WinHttpSendRequest(req, headers, (DWORD)-1, body, (DWORD)length, (DWORD)length, 0) &&
              WinHttpReceiveResponse(req, NULL) &&
              WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                  NULL, &status, &size, NULL) && status == 200;
    SecureZeroMemory(headers, sizeof(headers));
    free(body);
    HRESULT hr = E_FAIL;
    if (ok) {
        const DWORD limit = 4u << 20;
        BYTE *json = malloc(limit);
        DWORD n = 0, got = 0;
        while (json && n < limit && WinHttpReadData(req, json + n, limit - n, &got)) {
            if (!got) {
                job->text = malloc((size_t)n + 1);
                if (!job->text) break;
                job->length = snip_ocr_reply(model, json, n, job->text, n);
                job->text[job->length] = 0;
                if (job->length) hr = S_OK;
                break;
            }
            n += got;
        }
        free(json);
    }
    if (req) WinHttpCloseHandle(req);
    if (connection) WinHttpCloseHandle(connection);
    if (session) WinHttpCloseHandle(session);
    return hr;
}
