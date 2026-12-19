#pragma once

#include "win_platform.h"
#include <winhttp.h>

#define SNIP_REPO L"/MrTangLuyao/sniplite"

bool win_http_get(HINTERNET session, const wchar_t *host, const wchar_t *path,
                  BYTE *buffer, DWORD limit, DWORD *length, char location[256]);
