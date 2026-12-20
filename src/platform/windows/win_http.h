#pragma once

#include "win_platform.h"
#include <winhttp.h>

#define SNIP_REPO L"/MrTangLuyao/sniplite"

typedef struct {
    HWND owner;
    unsigned kind;
    DWORD expected;
} win_transfer_t;

bool win_http_get(HINTERNET session, const wchar_t *host, const wchar_t *path,
                  BYTE *buffer, DWORD limit, DWORD *length, char location[256], win_transfer_t progress);
