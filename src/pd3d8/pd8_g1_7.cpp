// pd3d8.dll - backbuffer DIB capture, DIB helpers, font init and ASCII font rendering.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x100092f0 stack slot and loop register layout
HBITMAP I3D_Driver::Vf201()
{
    IDirect3DSurface8 *bb;
    if (FAILED(g_d3dDevice->GetBackBuffer(0, 0, &bb))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot get backbuffer.");
        return NULL;
    }

    D3DSURFACE_DESC desc;
    if (FAILED(bb->GetDesc(&desc))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot get backbuffer info.");
        bb->Release();
        return NULL;
    }

    D3DLOCKED_RECT lr;
    if (FAILED(bb->LockRect(&lr, NULL, D3DLOCK_READONLY))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot lock backbuffer.");
        bb->Release();
        return NULL;
    }

    const BYTE *srcRow = (const BYTE *)lr.pBits + (g_driver->Vf016() - 1) * lr.Pitch;
    HDC hdc = CreateCompatibleDC(NULL);
    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = g_driver->Vf015();
    bmi.bmiHeader.biHeight = g_driver->Vf016();
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24;
    bmi.bmiHeader.biCompression = BI_RGB;

    BYTE *dibBits;
    HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void **)&dibBits, NULL, 0);
    DIBSECTION ds;
    GetObjectA(hbmp, sizeof(ds), &ds);
    DeleteDC(hdc);

    switch (desc.Format) {
    case D3DFMT_R5G6B5: {
        for (int y = g_driver->Vf016() - 1; y >= 0; y--) {
            const WORD *src = (const WORD *)srcRow;
            BYTE *dst = dibBits;
            for (int x = 0; x < (int)g_driver->Vf015(); x++) {
                WORD px = *src++;
                dst[0] = (BYTE)((px & 0x1f) << 3);
                dst[1] = (BYTE)(((px >> 5) & 0x3f) << 2);
                dst[2] = (BYTE)((px >> 11) << 3);
                dst += 3;
            }
            dibBits += ds.dsBm.bmWidthBytes;
            srcRow -= lr.Pitch;
        }
        break;
    }
    case D3DFMT_X8R8G8B8: {
        for (int y = g_driver->Vf016() - 1; y >= 0; y--) {
            const BYTE *src = srcRow;
            BYTE *dst = dibBits;
            for (int x = 0; x < (int)g_driver->Vf015(); x++) {
                *(WORD *)dst = *(const WORD *)src;
                dst[2] = src[2];
                dst += 3;
                src += 4;
            }
            dibBits += ds.dsBm.bmWidthBytes;
            srcRow -= lr.Pitch;
        }
        break;
    }
    default:
        DeleteObject(hbmp);
        bb->UnlockRect();
        bb->Release();
        LG(1, "I3D_Driver::BB_GetContentImage() : Backbuffer has unsuported pixel format (valid are D3DFMT_R5G6B5 and D3DFMT_X8R8G8B8).");
        COM_message("I3D_Driver::BB_GetContentImage() : Backbuffer has unsuported pixel format (valid are D3DFMT_R5G6B5 and D3DFMT_X8R8G8B8).");
        return NULL;
    }

    bb->UnlockRect();
    bb->Release();
    return hbmp;
}

// STUB: PD3D8 0x100095d0 stack slot and loop register layout
HBITMAP I3D_Driver::Vf202(int a)
{
    RECT *rc = (RECT *)a;
    if (rc->left > (LONG)g_driver->Vf015() || rc->right < 0 ||
        rc->top > (LONG)g_driver->Vf016() || rc->bottom < 0)
        return NULL;

    IDirect3DSurface8 *bb;
    if (FAILED(g_d3dDevice->GetBackBuffer(0, 0, &bb))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot get backbuffer.");
        return NULL;
    }

    D3DSURFACE_DESC desc;
    if (FAILED(bb->GetDesc(&desc))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot get backbuffer info.");
        bb->Release();
        return NULL;
    }

    D3DLOCKED_RECT lr;
    if (FAILED(bb->LockRect(&lr, NULL, D3DLOCK_READONLY))) {
        LG(1, "I3D_Driver::BB_GetContentImage() : Cannot lock backbuffer.");
        bb->Release();
        return NULL;
    }

    if (rc->left < 0)
        rc->left = 0;
    if (rc->top < 0)
        rc->top = 0;
    if (rc->right >= (LONG)g_driver->Vf015())
        rc->right = g_driver->Vf015() - 1;
    if (rc->bottom >= (LONG)g_driver->Vf016())
        rc->bottom = g_driver->Vf016() - 1;

    const BYTE *srcRow = (const BYTE *)lr.pBits + rc->bottom * lr.Pitch;
    HDC hdc = CreateCompatibleDC(NULL);
    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = rc->right - rc->left + 1;
    bmi.bmiHeader.biHeight = rc->bottom - rc->top + 1;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24;
    bmi.bmiHeader.biCompression = BI_RGB;

    BYTE *dibBits;
    HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void **)&dibBits, NULL, 0);
    DIBSECTION ds;
    GetObjectA(hbmp, sizeof(ds), &ds);
    DeleteDC(hdc);

    switch (desc.Format) {
    case D3DFMT_R5G6B5: {
        for (int y = rc->bottom; y >= rc->top; y--) {
            const WORD *src = (const WORD *)(srcRow + rc->left * 2);
            BYTE *dst = dibBits;
            for (int x = rc->left; x <= rc->right; x++) {
                WORD px = *src++;
                dst[0] = (BYTE)((px & 0x1f) << 3);
                dst[1] = (BYTE)(((px >> 5) & 0x3f) << 2);
                dst[2] = (BYTE)((px >> 11) << 3);
                dst += 3;
            }
            dibBits += ds.dsBm.bmWidthBytes;
            srcRow -= lr.Pitch;
        }
        break;
    }
    case D3DFMT_X8R8G8B8: {
        for (int y = rc->bottom; y >= rc->top; y--) {
            const BYTE *src = srcRow + rc->left * 4;
            BYTE *dst = dibBits;
            for (int x = rc->left; x <= rc->right; x++) {
                *(WORD *)dst = *(const WORD *)src;
                dst[2] = src[2];
                dst += 3;
                src += 4;
            }
            dibBits += ds.dsBm.bmWidthBytes;
            srcRow -= lr.Pitch;
        }
        break;
    }
    default:
        DeleteObject(hbmp);
        bb->UnlockRect();
        bb->Release();
        LG(1, "I3D_Driver::BB_GetContentImage() : Backbuffer has unsuported pixel format (valid are D3DFMT_R5G6B5 and D3DFMT_X8R8G8B8).");
        COM_message("I3D_Driver::BB_GetContentImage() : Backbuffer has unsuported pixel format (valid are D3DFMT_R5G6B5 and D3DFMT_X8R8G8B8).");
        return NULL;
    }

    bb->UnlockRect();
    bb->Release();
    return hbmp;
}

// STUB: PD3D8 0x10009d10 stack slot layout in DIB creation
HBITMAP PD8_CreateDIBFromBuf(int w, int h, int bpp, int srcPitch, const void *srcBits)
{
    if (bpp != 24 && bpp != 32)
        return NULL;

    HDC hdc = CreateCompatibleDC(NULL);
    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = w;
    bmi.bmiHeader.biHeight = h;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = (WORD)bpp;
    bmi.bmiHeader.biCompression = BI_RGB;

    BYTE *dibBits;
    HBITMAP hbmp = CreateDIBSection(hdc, &bmi, DIB_RGB_COLORS, (void **)&dibBits, NULL, 0);
    if (srcBits) {
        BITMAP bmp;
        GetObjectA(hbmp, sizeof(bmp), &bmp);
        int copyLen = (bmp.bmWidthBytes < srcPitch) ? bmp.bmWidthBytes : srcPitch;
        const BYTE *src = (const BYTE *)srcBits;
        if (h > 0) {
            do {
                memcpy(dibBits, src, copyLen);
                dibBits += bmp.bmWidthBytes;
                src += srcPitch;
            } while (--h);
        }
    }
    return hbmp;
}

// FUNCTION: PD3D8 0x10009e00
void PD8_GetDIBInfo(HBITMAP hbmp, int *outW, int *outH, int *outBpp, int *outPitch, BYTE *outBits)
{
    BITMAP bmp;
    GetObjectA(hbmp, sizeof(bmp), &bmp);
    if (outW)
        *outW = bmp.bmWidth;
    if (outH)
        *outH = bmp.bmHeight;
    if (outBpp)
        *outBpp = bmp.bmBitsPixel;
    if (outPitch)
        *outPitch = bmp.bmWidthBytes;
    if (outBits) {
        BYTE *dst = outBits;
        const BYTE *src = (const BYTE *)bmp.bmBits;
        int y = 0;
        for (; y < bmp.bmHeight; y++) {
            memcpy(dst, src, bmp.bmWidthBytes);
            dst += bmp.bmWidthBytes;
            src += bmp.bmWidthBytes;
        }
    }
}

// STUB: PD3D8 0x1000a070 stack slot and float conversion order
int PD8_InitFont(int index, PD8_fontEntry *entry, int c)
{
    g_1003ab14[index] = c;
    int charCount = 32;
    char texName[100];
    char maskName[100];
    sprintf(texName, "%s", (const char *)entry);
    sprintf(maskName, "%s_m.tga", (const char *)entry);
    if (!BF_FileExist(maskName))
        return 0;

    g_fontTex[index] = g_driver->Vf102(texName, 0x10);
    if (!g_fontTex[index])
        return 0;

    st_img_imageinfo img;
    IMG_LoadImage(maskName, &img);
    if (img.m_bpp != 3) {
        LG(11, "PD3_InitFont: %s - can't have alpha channel", maskName);
        return 0;
    }

    PD8_fontChar *tmp = (PD8_fontChar *)HeapAlloc(g_heap, 0, 256 * sizeof(PD8_fontChar));
    unsigned int width = img.m_width;
    unsigned int height = img.m_height;
    const BYTE *data = img.m_data;

    unsigned int y = 2;
    while (y < height) {
        unsigned int yEnd = y;
        while (yEnd < height) {
            const BYTE *px = &data[(yEnd * width + 1) * 3];
            if (px[0] == 0xff && px[1] == 0 && px[2] == 0xff)
                break;
            yEnd++;
        }
        if (yEnd < height) {
            unsigned int x = 1;
            while (x < width) {
                unsigned int xEnd = x;
                while (xEnd < width) {
                    const BYTE *px = &data[(y * width + xEnd) * 3];
                    if (px[0] == 0xff && px[1] == 0 && px[2] == 0xff)
                        break;
                    xEnd++;
                }
                if (xEnd < width) {
                    PD8_fontChar *ch = &tmp[charCount++];
                    double x0 = (double)x - 0.5;
                    ch->m_u0 = (float)(x0 / (double)width);
                    ch->m_v0 = (float)((double)y / (double)height);
                    ch->m_u1 = (float)((double)xEnd / (double)width);
                    ch->m_v1 = (float)((double)yEnd / (double)height);
                    ch->m_width = (float)((double)xEnd - x0);
                    ch->m_height = (float)(yEnd - y);
                }
                x = xEnd + 2;
            }
        }
        y = yEnd + 2;
    }

    unsigned int bytes = charCount * sizeof(PD8_fontChar);
    g_fonts[index] = (PD8_font *)HeapAlloc(g_heap, 0, bytes);
    memcpy(g_fonts[index], tmp, bytes);
    if (tmp)
        HeapFree(g_heap, 0, tmp);
    IMG_Free(img.m_data);
    LG(13, "Font nr.%d created, characters: %d", index, charCount - 32);
    return 1;
}

// STUB: PD3D8 0x1000a3a0 register allocation and float scheduling in quad emit
void I3D_Driver::Vf062(float x, float y, int fnt, float sx, float sy, DWORD color, const char *text)
{
    PD8_font *font = g_fonts[fnt];
    if (!font) {
        LG(11, "I3D_FntWrite: fnt_nr %d not valid", fnt);
        return;
    }

    DWORD curColor = color;
    short vcount = 0;
    short idx = 0;

    while (text[idx]) {
        short ch = (unsigned char)text[idx];
        if (ch == '~') {
            short k = 1;
            while (text[idx + k] && text[idx + k] != ' ')
                k++;
            if (text[idx + k] == ' ') {
                char num[64];
                memcpy(num, &text[idx + 1], k);
                num[k] = '0';
                curColor = atoi(num);
                if (!curColor)
                    curColor = color;
                idx += k + 1;
                continue;
            }
        }

        PD8_fontChar *g = &font->m_chars[ch];
        float gw = sx * g->m_width;
        float gh = sy * g->m_height;
        float u0 = g->m_u0;
        float v0 = g->m_v0;
        float u1 = g->m_u1;
        float v1 = g->m_v1;
        float x2 = x + gw;
        float y2 = y + gh;

        if (vcount + 6 > 1000) {
            g_driver->Vf050(g_fontVerts, vcount / 3, D3DFVF_TLVERTEX1, D3DPT_TRIANGLELIST, g_fontTex[fnt], 3, 0, 1);
            vcount = 0;
        }

        g_fontVerts[vcount].x = x;
        g_fontVerts[vcount].y = y;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = x2;
        g_fontVerts[vcount].y = y2;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v1;
        vcount++;

        g_fontVerts[vcount].x = x;
        g_fontVerts[vcount].y = y2;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v1;
        vcount++;

        g_fontVerts[vcount].x = x;
        g_fontVerts[vcount].y = y;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = x2;
        g_fontVerts[vcount].y = y;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = x2;
        g_fontVerts[vcount].y = y2;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = curColor;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v1;
        vcount++;

        x = x2;
        idx++;
    }

    if (vcount > 0)
        g_driver->Vf050(g_fontVerts, vcount / 3, D3DFVF_TLVERTEX1, D3DPT_TRIANGLELIST, g_fontTex[fnt], 3, 0, 1);
}
