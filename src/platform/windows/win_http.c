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
