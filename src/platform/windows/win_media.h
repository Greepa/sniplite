/* Adapted from sniplite, copyright (c) 2026 sniplite contributors (MIT). */
#pragma once

#ifndef COBJMACROS
#define COBJMACROS
#endif
#include "win_platform.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define COUNTOF(a) (sizeof(a)/sizeof((a)[0]))
#define MAXI(a,b) ((a) > (b) ? (a) : (b))
#define MINI(a,b) ((a) < (b) ? (a) : (b))
#define CLAMPI(v,a,b) MAXI((a),MINI((b),(v)))
#define mem_alloc(bytes) calloc(1,bytes)
#define mem_free(ptr) free(ptr)

typedef struct {
    int w, h;
    HDC dc;
    HBITMAP bmp;
    uint32_t *px;
    uint16_t **hdr_out; /* optional single-frame scRGB copy for the screenshot editor */
} Img;

#define SHOT_COLOR_SDR 0
#define SHOT_COLOR_GDI 1
#define SHOT_COLOR_HDR 2
#define SHOT_COLOR_HDR_ROTATED 3

#include <d3d11.h>
#include <dxgi1_6.h>

/* A pointer update may arrive before a new duplication has a desktop image.
 * Only return a held frame on success. Pointer updates share one deadline. */
static inline HRESULT win_first_frame(IDXGIOutputDuplication *dup, UINT wait_ms,
                                      DXGI_OUTDUPL_FRAME_INFO *frame, IDXGIResource **resource)
{
    LARGE_INTEGER frequency, start, now;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);
    UINT remaining = wait_ms;
    for (;;) {
        *resource = NULL;
        HRESULT hr = IDXGIOutputDuplication_AcquireNextFrame(dup, remaining, frame, resource);
        if (FAILED(hr) || frame->LastPresentTime.QuadPart)
            return hr;
        if (*resource) {
            IDXGIResource_Release(*resource);
            *resource = NULL;
        }
        hr = IDXGIOutputDuplication_ReleaseFrame(dup);
        if (frame->ProtectedContentMaskedOut)
            return E_ABORT;
        if (FAILED(hr))
            return hr;
        QueryPerformanceCounter(&now);
        UINT elapsed = (UINT)((now.QuadPart - start.QuadPart) * 1000 / frequency.QuadPart);
        if (elapsed >= wait_ms)
            return DXGI_ERROR_WAIT_TIMEOUT;
        remaining = wait_ms - elapsed;
    }
}

int shot_output_mode(IDXGIOutput *out, const WCHAR *device);
/* Returns the display's SDR white level in units of 80 / 1000 nits, or zero on failure. */
UINT shot_hdr_duplicate(IDXGIOutput1 *out, ID3D11Device *device, const WCHAR *name, IDXGIOutputDuplication **dup);
typedef struct HdrWgc HdrWgc;
HdrWgc *shot_wgc_open(HMONITOR mon, bool confirmed_hdr);
void shot_wgc_close(HdrWgc *capture);
bool shot_wgc_read(HdrWgc *capture, Img *img, const RECT *area, UINT first_wait, bool repeat_on_resize);
UINT shot_active_hdr_white(const WCHAR *device, bool confirmed_hdr);
UINT shot_sdr_white(const WCHAR *device);
bool shot_hdr_blank(const void *src, UINT pitch, int w, int h);
uint16_t *shot_copy_hdr(const void *src, UINT pitch, int w, int h);
bool shot_gdi_read(Img *img, int x, int y, DWORD operation);
/* A capture owns this table. Start with NULL and mem_free it when the display closes. */
typedef struct HdrTransfer HdrTransfer;
bool shot_scrgb_to_bgra(HdrTransfer **table, uint32_t *dst, int stride, const void *src,
                        UINT pitch, int w, int h, UINT white);
