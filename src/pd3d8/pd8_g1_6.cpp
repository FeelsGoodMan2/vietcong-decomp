// pd3d8.dll - device reset, Present, backbuffer BGRA import/export, movie capture, cursor cache.

#include <stdio.h>
#include <string.h>
#include "driver.h"

#define D3DERR_DEVICENOTRESET ((HRESULT)0x88760869)

// FUNCTION: PD3D8 0x10005440
int I3D_Driver::Vf017(int w, int h)
{
    if (!Vf022())
        return 0;
    if (w == g_10062960 && h == g_1006295c)
        return 1;

    g_10062960 = w;
    g_1006295c = h;
    g_present.BackBufferWidth = w;
    g_present.BackBufferHeight = h;
    g_100321f0 = 0;

    if (g_1008ba60)
        g_driver->Vf121();

    COM_SH_Release();

    unsigned int i, j;
    for (i = 0; i < g_numMeshes; i++) {
        for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
            g_meshes[i]->m_blocks[j].ReleaseBuffers();
    }

    g_driver->Vf042();
    PD8_ReleaseFontVBs();

    LG(3, "Reseting device");
    g_sceneResult = g_d3dDevice->Reset(&g_present);
    LG(3, "Reset res: %s", DXGetErrorString8A(g_sceneResult));
    if (FAILED(g_sceneResult)) {
        LG(0, "d3d8Device->Reset() failed");
        return 0;
    }

    PD8_SetDefaultStates();
    if (g_1008ba60)
        g_driver->Vf120();

    COM_SH_Init(0);
    for (i = 0; i < g_numMeshes; i++) {
        for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
            g_meshes[i]->m_blocks[j].CreateBuffers();
    }

    PD8_ReleaseShaders();
    g_list.ResetLights();
    g_100321f0 = 1;
    Vf009(0, 0, w, h, 0.0f, 1.0f);
    return 1;
}

// STUB: PD3D8 0x10005a80 minor stack frame and register layout
int I3D_Driver::Vf005()
{
    if (g_movieActive) {
        char title[256];
        sprintf(title, "Movie: %d  Frame: %04d  Memory: %d", g_movieNum, g_movieFrame, g_movieBuf.m_used);
        SetTitle(title);
        Vf140(0, 0, (int)&g_movieBuf);
        g_movieFrame++;
    }

    HRESULT hr = g_d3dDevice->TestCooperativeLevel();
    if (hr == D3DERR_DEVICENOTRESET) {
        g_100321f0 = 0;
        if (g_1008ba60)
            g_driver->Vf121();

        COM_SH_Release();

        unsigned int i, j;
        for (i = 0; i < g_numMeshes; i++) {
            for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
                g_meshes[i]->m_blocks[j].ReleaseBuffers();
        }

        g_driver->Vf042();
        PD8_ReleaseFontVBs();

        LG(3, "Reseting device");
        g_sceneResult = g_d3dDevice->Reset(&g_present);
        LG(3, "Reset res: %s", DXGetErrorString8A(g_sceneResult));
        if (FAILED(g_sceneResult)) {
            LG(0, "d3d8Device->Reset() failed");
            return 0;
        }

        PD8_SetDefaultStates();
        if (g_1008ba60)
            g_driver->Vf120();

        COM_SH_Init(0);
        for (i = 0; i < g_numMeshes; i++) {
            for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
                g_meshes[i]->m_blocks[j].CreateBuffers();
        }

        PD8_ReleaseShaders();
        g_list.ResetLights();
        g_100321f0 = 1;
        return 1;
    }

    if (hr != 0)
        return 1;

    if (g_1003ab04) {
        g_sceneResult = g_d3dDevice->Present(NULL, NULL, NULL, NULL);
    } else {
        RECT rc;
        rc.left = 0;
        rc.top = g_1003ab08;
        rc.right = g_10062960;
        rc.bottom = g_1006295c + g_1003ab08;
        g_sceneResult = g_d3dDevice->Present(NULL, &rc, NULL, NULL);
    }
    return 1;
}

struct PD8_importBgra {
    BYTE *data;                     // +0x00
    UINT width;                     // +0x04
    UINT height;                    // +0x08
    UINT x;                         // +0x0c
    UINT y;                         // +0x10
};

// Original used inline asm for RGB565 conversion; written in portable C++.
// STUB: PD3D8 0x10008170 original uses inline asm for RGB565 loop
void I3D_Driver::Vf055(int a)
{
    IDirect3DSurface8 *bb;
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &bb);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() 001");
        return;
    }

    D3DSURFACE_DESC desc;
    g_sceneResult = bb->GetDesc(&desc);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() 002");
        bb->Release();
        return;
    }

    if (desc.Format != D3DFMT_X8R8G8B8 && desc.Format != D3DFMT_R5G6B5) {
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() - unknown data format");
        bb->Release();
        return;
    }

    const PD8_importBgra *r = (const PD8_importBgra *)a;
    if (desc.Width < r->x || desc.Height < r->y) {
        bb->Release();
        return;
    }

    RECT rc;
    rc.left = r->x;
    rc.top = r->y;
    rc.right = (r->x + r->width > desc.Width) ? desc.Width : (r->x + r->width);
    rc.bottom = (r->y + r->height > desc.Height) ? desc.Height : (r->y + r->height);

    D3DLOCKED_RECT lr;
    g_sceneResult = bb->LockRect(&lr, &rc, 0);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() 003");
        bb->Release();
        return;
    }

    UINT copyW = rc.right - rc.left;
    UINT copyH = rc.bottom - rc.top;
    const BYTE *src = r->data + ((rc.top - r->y) * r->width + (rc.left - r->x)) * 4;
    BYTE *dst = (BYTE *)lr.pBits;

    switch (desc.Format) {
    case D3DFMT_X8R8G8B8: {
        UINT rowBytes = copyW * 4;
        for (UINT y = 0; y < copyH; y++) {
            memcpy(dst, src, rowBytes);
            src += r->width * 4;
            dst += lr.Pitch;
        }
        break;
    }
    case D3DFMT_R5G6B5: {
        UINT srcStep = (r->width - copyW) * 4;
        int dstStep = lr.Pitch - copyW * 2;
        for (UINT y = 0; y < copyH; y++) {
            for (UINT x = 0; x < copyW; x++) {
                WORD px = (WORD)(((src[2] & 0xf8) << 8) | ((src[1] & 0xfc) << 3) | (src[0] >> 3));
                *(WORD *)dst = px;
                src += 4;
                dst += 2;
            }
            src += srcStep;
            dst += dstStep;
        }
        break;
    }
    default:
        COM_message("I3D_Driver::ImportBGRAtoBackBuf: unknown format: %d", desc.Format);
        break;
    }

    g_sceneResult = bb->UnlockRect();
    if (FAILED(g_sceneResult))
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() 004");
    bb->Release();
}

struct PD8_getBgra {
    UINT x;                         // +0x00
    UINT y;                         // +0x04
    UINT width;                     // +0x08
    UINT height;                    // +0x0c
    BYTE *data;                     // +0x10
};

// Original used inline asm for RGB565 conversion; written in portable C++.
// STUB: PD3D8 0x10008470 original uses inline asm for RGB565 loop
void I3D_Driver::Vf056(int a)
{
    const PD8_getBgra *r = (const PD8_getBgra *)a;
    if (!r->data || !r->width || !r->height)
        return;

    IDirect3DSurface8 *bb;
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &bb);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBGRAfromBackBuf() 001");
        return;
    }

    D3DSURFACE_DESC desc;
    g_sceneResult = bb->GetDesc(&desc);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBGRAfromBackBuf() 002");
        return;
    }

    if (desc.Format != D3DFMT_X8R8G8B8 && desc.Format != D3DFMT_R5G6B5) {
        LG(1, "I3D_Driver::GetBGRAfromBackBuf() - unknown data format");
        bb->Release();
        return;
    }

    if (r->width > desc.Width || r->height > desc.Height || r->x > desc.Width || r->y > desc.Height) {
        LG(1, "I3D_Driver::GetBGRAfromBackBuf() - bad rect");
        bb->Release();
        return;
    }

    RECT rc;
    rc.left = r->x;
    rc.top = r->y;
    rc.right = r->x + r->width;
    rc.bottom = r->y + r->height;

    D3DLOCKED_RECT lr;
    g_sceneResult = bb->LockRect(&lr, &rc, D3DLOCK_READONLY);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBGRAfromBackBuf() 003");
        bb->Release();
        return;
    }

    const BYTE *src = (const BYTE *)lr.pBits;
    BYTE *dst = r->data;

    switch (desc.Format) {
    case D3DFMT_X8R8G8B8: {
        UINT rowBytes = r->width * 4;
        for (UINT y = 0; y < r->height; y++) {
            memcpy(dst, src, rowBytes);
            src += lr.Pitch;
            dst += rowBytes;
        }
        break;
    }
    case D3DFMT_R5G6B5: {
        int srcStep = lr.Pitch - r->width * 2;
        for (UINT y = 0; y < r->height; y++) {
            for (UINT x = 0; x < r->width; x++) {
                WORD px = *(const WORD *)src;
                dst[0] = (BYTE)(px << 3);
                dst[1] = (BYTE)((px >> 3) & 0xfc);
                dst[2] = (BYTE)((px >> 8) & 0xf8);
                dst[3] = 0xff;
                src += 2;
                dst += 4;
            }
            src += srcStep;
        }
        break;
    }
    default:
        COM_message("I3D_Driver::GetBGRAfromBackBuf: unknown format: %d", desc.Format);
        break;
    }

    g_sceneResult = bb->UnlockRect();
    if (FAILED(g_sceneResult))
        LG(1, "I3D_Driver::ImportBGRAtoBackBuf() 004");
    bb->Release();
}

// Original used inline asm for vertical flip & RGB565->BGR24; written in portable C++.
// STUB: PD3D8 0x100089f0 original uses inline asm for row flip and RGB565 conversion
void I3D_Driver::Vf145()
{
    g_movieActive = !g_movieActive;
    char path[320];
    if (g_movieActive) {
        WIN32_FIND_DATAA fd;
        g_movieFrame = 0;
        g_movieNum = 0;
        for (;;) {
            g_movieNum++;
            sprintf(path, "%s\\%04d\\*.*", "capture", g_movieNum);
            HANDLE h = FindFirstFileA(path, &fd);
            if (h == INVALID_HANDLE_VALUE)
                break;
            FindClose(h);
        }
        sprintf(path, "%s\\%04d", "capture", g_movieNum);
        COM_CreateDirectory(path);

        g_movieBuf.m_base = NULL;
        g_movieBuf.m_reserved = 0x18000000;
        g_movieBuf.m_committed = 0;
        g_movieBuf.m_used = 0;
        g_movieBuf.m_base = VirtualAlloc(NULL, 0x18000000, MEM_RESERVE, PAGE_READWRITE);
        if (!g_movieBuf.m_base)
            COM_message("I3D_Driver::MOVIE_StartStop - cannot reserve memory");
        return;
    }

    IDirect3DSurface8 *bb;
    if (FAILED(g_d3dDevice->GetBackBuffer(0, 0, &bb))) {
        COM_message("I3D_Driver::MOVIE_StartStop - cannot obtain BackBuffer parameters");
        return;
    }

    D3DSURFACE_DESC desc;
    g_sceneResult = bb->GetDesc(&desc);

    UINT bppBytes = 0;
    BYTE *tmp16 = NULL;
    if (desc.Format == D3DFMT_X8R8G8B8) {
        bppBytes = 3;
    } else if (desc.Format == D3DFMT_R5G6B5) {
        bppBytes = 2;
        tmp16 = (BYTE *)HeapAlloc(g_heap, 0, g_1006295c * g_10062960 * 3);
    }

    UINT frameBytes = g_1006295c * g_10062960 * bppBytes;
    BYTE *rgbBuf = (BYTE *)HeapAlloc(g_heap, 0, g_1006295c * g_10062960 * 3);
    const BYTE *src = (const BYTE *)g_movieBuf.m_base;

    for (unsigned int f = 0; f < g_movieFrame; f++) {
        sprintf(path, "%s\\%04d\\%04d.bmp", "capture", g_movieNum, f);
        if (tmp16) {
            UINT row16 = g_10062960 * 2;
            const BYTE *s = src + row16 * g_1006295c;
            BYTE *d = tmp16;
            for (int y = 0; y < g_1006295c; y++) {
                s -= row16;
                memcpy(d, s, row16);
                d += row16;
            }
            const WORD *p16 = (const WORD *)tmp16;
            BYTE *p24 = rgbBuf;
            for (int y2 = 0; y2 < g_1006295c; y2++) {
                for (int x = 0; x < g_10062960; x++) {
                    WORD px = *p16++;
                    p24[0] = (BYTE)(px << 3);
                    p24[1] = (BYTE)((px >> 3) & 0xfc);
                    p24[2] = (BYTE)((px >> 8) & 0xf8);
                    p24 += 3;
                }
            }
        } else {
            UINT row24 = g_10062960 * 3;
            const BYTE *s = src + row24 * g_1006295c;
            BYTE *d = rgbBuf;
            for (int y = 0; y < g_1006295c; y++) {
                s -= row24;
                memcpy(d, s, row24);
                d += row24;
            }
        }
        COM_BMP_Save(path, rgbBuf, g_10062960, g_1006295c, 24);
        src += frameBytes;
    }

    if (tmp16)
        HeapFree(g_heap, 0, tmp16);
    if (rgbBuf)
        HeapFree(g_heap, 0, rgbBuf);
    bb->Release();
    VirtualFree(g_movieBuf.m_base, g_movieBuf.m_committed, MEM_DECOMMIT);
    VirtualFree(g_movieBuf.m_base, 0, MEM_RELEASE);
}

// STUB: PD3D8 0x10008d90 register allocation in binary search and cursor insert
void I3D_Driver::Vf041(int hotX, int hotY, int namePtr)
{
    const char *name = (const char *)namePtr;
    if (!name) {
        g_d3dDevice->ShowCursor(FALSE);
        g_10062944 = g_10062958;
        return;
    }

    if (g_10062944 < g_10062958 &&
        g_sprites[g_10062944]._0c == (unsigned long)hotX &&
        g_sprites[g_10062944]._10 == (unsigned long)hotY &&
        strcmp(name, (const char *)g_sprites[g_10062944].m_data) == 0) {
        g_d3dDevice->ShowCursor(TRUE);
        return;
    }

    int len = strlen(name);
    int lo = 0;
    int hi = g_10062958 - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int mlen = (int)g_sprites[mid]._04;
        if (len < mlen) {
            hi = mid - 1;
            continue;
        }
        if (len > mlen) {
            lo = mid + 1;
            continue;
        }
        const char *mname = (const char *)g_sprites[mid].m_data;
        int i = len - 1;
        int j = mlen - 1;
        int cmp = 0;
        while (i >= 0 && j >= 0) {
            if (name[i] < mname[j]) {
                cmp = -1;
                break;
            }
            if (name[i] > mname[j]) {
                cmp = 1;
                break;
            }
            i--;
            j--;
        }
        if (cmp < 0) {
            hi = mid - 1;
        } else if (cmp > 0) {
            lo = mid + 1;
        } else {
            g_sprites[mid]._0c = hotX;
            g_sprites[mid]._10 = hotY;
            IDirect3DSurface8 *sur = (IDirect3DSurface8 *)g_sprites[mid].m_tex;
            if (sur) {
                g_d3dDevice->SetCursorProperties(g_sprites[mid]._0c, hotY, sur);
                g_d3dDevice->ShowCursor(TRUE);
            }
            g_10062944 = mid;
            return;
        }
    }

    if (g_10062958 >= 100)
        return;

    for (int k = g_10062958; k > lo; k--)
        g_sprites[k] = g_sprites[k - 1];
    g_10062958++;

    g_sprites[lo].m_data = HeapAlloc(g_heap, 0, len + 1);
    strcpy((char *)g_sprites[lo].m_data, name);
    g_sprites[lo]._04 = len;

    IDirect3DSurface8 **psur = (IDirect3DSurface8 **)&g_sprites[lo].m_tex;
    if (FAILED(g_d3dDevice->CreateImageSurface(32, 32, 0x15, psur))) {
        LG(1, "d3d8Device->CreateImageSurface(32,32,D3DFMT_A8R8G8B8,&g_CRS_cursors[L].p_sur) <- FAILED !!!");
        *psur = NULL;
    } else {
        st_img_imageinfo img;
        memset(&img, 0, sizeof(img));
        if (!IMG_LoadImage((char *)name, &img)) {
            LG(1, "IMG_LoadImage(\"%s\") <- FAILED !!!", name);
            (*psur)->Release();
            *psur = NULL;
        } else {
            D3DLOCKED_RECT lr;
            if (FAILED((*psur)->LockRect(&lr, NULL, 0x8000))) {
                LG(1, "IMG_LoadImage(\"%s\") <- FAILED !!!", name);
                (*psur)->Release();
                *psur = NULL;
            } else {
                const BYTE *s = img.m_data;
                BYTE *d = (BYTE *)lr.pBits;
                for (int off = 0; off < 0x1000; off += 4) {
                    d[off + 0] = s[off + 2];
                    d[off + 1] = s[off + 1];
                    d[off + 2] = s[off + 0];
                    d[off + 3] = s[off + 3];
                }
                (*psur)->UnlockRect();
            }
            if (img.m_data)
                IMG_Free(img.m_data);
        }
    }

    g_sprites[lo]._0c = hotX;
    g_sprites[lo]._10 = hotY;
    if (*psur) {
        g_d3dDevice->SetCursorProperties(g_sprites[lo]._0c, hotY, *psur);
        g_d3dDevice->ShowCursor(TRUE);
    }
    g_10062944 = lo;
}
