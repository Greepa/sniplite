#include "win_http.h"

/* An empty buffer requests only the first Location header. Never follow
 * redirects for metadata, and never allow an asset to downgrade to HTTP. */
bool win_http_get(HINTERNET session, const wchar_t *host, const wchar_t *path,
                BYTE *buffer, DWORD limit, DWORD *length, char location[256], win_transfer_t progress) {
    bool ok = false;
    UINT msg = WM_DOWNLOAD_PROGRESS + progress.kind;
    if (progress.owner) PostMessageW(progress.owner, msg, 0, progress.expected);
    HINTERNET c = WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
    if (!c) return false;
    HINTERNET r = WinHttpOpenRequest(c, L"GET", path, NULL, NULL, NULL, WINHTTP_FLAG_SECURE);
    if (r) {
        DWORD policy = location ? WINHTTP_OPTION_REDIRECT_POLICY_NEVER : WINHTTP_OPTION_REDIRECT_POLICY_DISALLOW_HTTPS_TO_HTTP;
        DWORD status = 0, n = sizeof(status);
        if (WinHttpSetOption(r, WINHTTP_OPTION_REDIRECT_POLICY, &policy, sizeof(policy)) &&
            WinHttpSendRequest(r, NULL, 0, NULL, 0, 0, 0) && WinHttpReceiveResponse(r, NULL) &&
            WinHttpQueryHeaders(r, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, NULL, &status, &n, NULL)) {
            if (location && status >= 300 && status < 400) {
                wchar_t url[256];
                n = sizeof(url);
                ok = WinHttpQueryHeaders(r, WINHTTP_QUERY_LOCATION, NULL, url, &n, NULL) &&
                     win_utf8(url, location, 256) > 0;
            } else if (!location && status == 200) {
                /* The archive buffer is a ceiling. Only the asset metadata
                 * or the response can supply a progress denominator. */
                DWORD total = 0, got = 0, last = 0;
                if (progress.owner && !progress.expected) {
                    DWORD length_bytes = sizeof(DWORD), size = 0;
                    if (WinHttpQueryHeaders(r, WINHTTP_QUERY_CONTENT_LENGTH | WINHTTP_QUERY_FLAG_NUMBER,
                                            NULL, &size, &length_bytes, NULL)) progress.expected = size;
                }
                BYTE extra;
                while (WinHttpReadData(r, total == limit ? &extra : buffer + total,
                                       total == limit ? 1 : min(limit - total, 65536), &got)) {
                    if (!got) {
                        *length = total;
                        ok = total != 0;
                        if (progress.owner && ok)
                            PostMessageW(progress.owner, msg, total, progress.expected ? progress.expected : total);
                        break;
                    }
                    if (got > limit - total) break;
                    total += got;
                    if (progress.owner) {
                        DWORD now = GetTickCount();
                        if (now - last >= 150) {
                            last = now;
                            PostMessageW(progress.owner, msg, total, progress.expected);
                        }
                    }
                }
            }
        }
        WinHttpCloseHandle(r);
    }
    WinHttpCloseHandle(c);
    return ok;
}

bool win_ocr_model_download(HWND owner, unsigned model, BYTE *data, DWORD max, DWORD *size) {
    if (model != SNIP_OCR_SMALL && model != SNIP_OCR_KOREAN) return false;
    win_transfer_t progress = {owner, SNIP_DOWNLOAD_OCR, max};
    bool small = model == SNIP_OCR_SMALL;
    HINTERNET session = WinHttpOpen(L"sniplite", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (!session) return false;
    WinHttpSetTimeouts(session, 10000, 10000, 10000, 60000);
    const wchar_t *asset = small ?
        SNIP_REPO L"-ocr/releases/download/ocr-2/PP-OCRv6_rec_small.onnx" :
        SNIP_REPO L"-ocr/releases/download/ocr-2/korean_PP-OCRv5_rec_mobile.onnx";
    bool ok = win_http_get(session, L"github.com", asset, data, max, size, NULL, progress) ||
              win_http_get(session, L"www.modelscope.cn", small ?
                  L"/models/RapidAI/RapidOCR/resolve/v3.10.0/onnx/PP-OCRv6/rec/PP-OCRv6_rec_small.onnx" :
                  L"/models/RapidAI/RapidOCR/resolve/v3.10.0/onnx/PP-OCRv5/rec/korean_PP-OCRv5_rec_mobile.onnx", data, max, size, NULL, progress);
    WinHttpCloseHandle(session);
    return ok;
}

bool win_ocr_download(HWND owner, bool base, BYTE *data, DWORD max, DWORD *size) {
    win_transfer_t progress = {owner, base ? SNIP_DOWNLOAD_BASE : SNIP_DOWNLOAD_OCR, 0};
    HINTERNET session = WinHttpOpen(L"sniplite", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (!session) return false;
    WinHttpSetTimeouts(session, 10000, 10000, 10000, 30000);
    bool ok = win_http_get(session, L"github.com", SNIP_REPO L"-ocr/releases/download/ocr-2/sniplite_ocr.zip", data, max, size, NULL, progress) ||
              win_http_get(session, L"github.com", SNIP_REPO L"/releases/download/ocr-2/sniplite_ocr.zip", data, max, size, NULL, progress);
    WinHttpCloseHandle(session);
    return ok;
}
