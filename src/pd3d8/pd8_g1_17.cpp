// pd3d8.dll - backbuffer capture, screenshot/movie capture, matrix scale extraction,
// I3D_obj message dispatcher & block renderer, and texture mip-level budget manager.

#include <math.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x100077d0 stack/register layout in backbuffer capture and stretch
int I3D_Driver::Vf141(int a, int b, int c, int d, int e)
{
    const RECT *srcRect = (const RECT *)a;
    int dstW = b;
    int dstH = c;
    char *bmpPath = (char *)d;
    BYTE *outBuf = (BYTE *)e;

    IDirect3DSurface8 *bb;
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &bb);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBackBufferData() 001");
        return 0;
    }

    D3DSURFACE_DESC desc;
    g_sceneResult = bb->GetDesc(&desc);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBackBufferData() 003");
        bb->Release();
        return 0;
    }

    D3DLOCKED_RECT lr;
    g_sceneResult = bb->LockRect(&lr, NULL, D3DLOCK_READONLY);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::GetBackBufferData() 002");
        bb->Release();
        return 0;
    }

    LG(3, "desc.Format: %d", desc.Format);
    BYTE *fullRgb = (BYTE *)HeapAlloc(g_heap, 0, g_10062960 * g_1006295c * 3);

    if (desc.Format == D3DFMT_X8R8G8B8) {
        int dstOff = 0;
        for (int y = g_1006295c - 1; y >= 0; y--) {
            const BYTE *src = (const BYTE *)lr.pBits + y * lr.Pitch;
            for (int x = 0; x < g_10062960; x++) {
                *(WORD *)(fullRgb + dstOff) = *(const WORD *)src;
                fullRgb[dstOff + 2] = src[2];
                dstOff += 3;
                src += 4;
            }
        }
    } else if (desc.Format == D3DFMT_R5G6B5) {
        int dstOff = 0;
        for (int y = g_1006295c - 1; y >= 0; y--) {
            const WORD *src = (const WORD *)lr.pBits + (y * lr.Pitch) / 2;
            for (int x = 0; x < g_10062960; x++) {
                WORD px = *src++;
                fullRgb[dstOff++] = (BYTE)((px & 0x1f) << 3);
                fullRgb[dstOff++] = (BYTE)(((px >> 5) & 0x3f) << 2);
                fullRgb[dstOff++] = (BYTE)((px >> 8) & 0xf8);
            }
        }
    } else {
        COM_message("I3D_Driver::SaveScr: failed - unsupported format");
    }

    int cropW = srcRect->right - srcRect->left;
    int cropH = srcRect->bottom - srcRect->top;
    BYTE *cropRgb = (BYTE *)HeapAlloc(g_heap, 0, cropW * cropH * 3);
    BYTE *dstRgb = (BYTE *)HeapAlloc(g_heap, 0, dstW * dstH * 3);

    BYTE *dstPtr = cropRgb;
    int y0 = g_1006295c - srcRect->bottom;
    int y1 = g_1006295c - srcRect->top;
    for (int y = y0; y < y1; y++) {
        for (int x = srcRect->left; x < srcRect->right; x++) {
            const BYTE *src = fullRgb + (y * g_10062960 + x) * 3;
            *(WORD *)dstPtr = *(const WORD *)src;
            dstPtr[2] = src[2];
            dstPtr += 3;
        }
    }

    HBITMAP hSrc = PD8_CreateDIBFromBuf(cropW, cropH, 24, cropW * 3, cropRgb);
    HBITMAP hDst = PD8_CreateDIBFromBuf(dstW, dstH, 24, dstW * 3, dstRgb);

    BITMAP bmSrc, bmDst;
    GetObjectA(hSrc, sizeof(BITMAP), &bmSrc);
    GetObjectA(hDst, sizeof(BITMAP), &bmDst);

    HDC dcSrc = CreateCompatibleDC(NULL);
    HDC dcDst = CreateCompatibleDC(NULL);
    HGDIOBJ oldSrc = SelectObject(dcSrc, hSrc);
    HGDIOBJ oldDst = SelectObject(dcDst, hDst);
    StretchBlt(dcDst, 0, 0, bmDst.bmWidth, bmDst.bmHeight, dcSrc, 0, 0, bmSrc.bmWidth, bmSrc.bmHeight, SRCCOPY);
    SelectObject(dcSrc, oldSrc);
    SelectObject(dcDst, oldDst);
    DeleteDC(dcSrc);
    DeleteDC(dcDst);

    int gw, gh, gbpp, gpitch;
    PD8_GetDIBInfo(hDst, &gw, &gh, &gbpp, &gpitch, dstRgb);

    if (bmpPath)
        COM_BMP_Save(bmpPath, dstRgb, dstW, dstH, 24);
    if (outBuf)
        memcpy(outBuf, dstRgb, dstW * dstH * 3);

    if (dstRgb) HeapFree(g_heap, 0, dstRgb);
    if (cropRgb) HeapFree(g_heap, 0, cropRgb);
    if (fullRgb) HeapFree(g_heap, 0, fullRgb);

    g_sceneResult = bb->UnlockRect();
    if (FAILED(g_sceneResult))
        LG(1, "I3D_Driver::GetBackBufferData() 003");
    bb->Release();
    return 1;
}

// STUB: PD3D8 0x10007c60 line copy is hand written asm; registers in the screenshot part
int I3D_Driver::Vf140(int a, int b, int c)
{
    char *bmpPath = (char *)a;
    int markOrigin = b;
    PD8_movieBuf *buf = (PD8_movieBuf *)c;

    if (!buf)
        COM_CreateDirForFile(bmpPath);

    IDirect3DSurface8 *bb;
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &bb);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::SaveScr() 001");
        return 0;
    }

    D3DSURFACE_DESC desc;
    g_sceneResult = bb->GetDesc(&desc);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::SaveScr() 003");
        bb->Release();
        return 0;
    }

    D3DLOCKED_RECT lr;
    g_sceneResult = bb->LockRect(&lr, NULL, D3DLOCK_READONLY);
    if (FAILED(g_sceneResult)) {
        LG(1, "I3D_Driver::SaveScr() 002");
        bb->Release();
        return 0;
    }

    LG(3, "desc.Format: %d", desc.Format);

    if (buf) {
        int bpp;
        switch (desc.Format) {
        case D3DFMT_X8R8G8B8:
            bpp = 3;
            break;
        case D3DFMT_R5G6B5:
            bpp = 2;
            break;
        }

        unsigned long need = buf->m_used + g_10062960 * g_1006295c * bpp;
        if (need > buf->m_committed) {
            void *p = VirtualAlloc((BYTE *)buf->m_base + buf->m_committed, 0x400000, MEM_COMMIT, PAGE_READWRITE);
            buf->m_committed += 0x400000;
            if (!p) {
                COM_message("I3D_Driver::SaveScr - out of memory");
                Vf145();
                goto unlock;
            }
        }

        int rowBytes = g_10062960 * bpp;
        const BYTE *src = (const BYTE *)lr.pBits;
        BYTE *dst = (BYTE *)buf->m_base + buf->m_used;
        int skip = lr.Pitch - rowBytes;
        int row = rowBytes;
        __asm {
            mov esi, src
            mov edi, dst
            mov ebx, g_1006295c
        line:
            mov ecx, row
            shr ecx, 2
            rep movsd
            add esi, skip
            dec ebx
            jnz line
        }
        buf->m_used += g_1006295c * rowBytes;
    } else {
        BYTE *rgb = (BYTE *)HeapAlloc(g_heap, 0, g_10062960 * g_1006295c * 3);

        if (desc.Format == D3DFMT_X8R8G8B8) {
            int dstOff = 0;
            for (int y = g_1006295c - 1; y >= 0; y--) {
                const BYTE *src = (const BYTE *)lr.pBits + y * lr.Pitch;
                for (int x = 0; x < g_10062960; x++) {
                    *(WORD *)(rgb + dstOff) = *(const WORD *)src;
                    rgb[dstOff + 2] = src[2];
                    dstOff += 3;
                    src += 4;
                }
            }
        } else if (desc.Format == D3DFMT_R5G6B5) {
            int dstOff = 0;
            for (int y = g_1006295c - 1; y >= 0; y--) {
                const WORD *src = (const WORD *)lr.pBits + (y * lr.Pitch) / 2;
                for (int x = 0; x < g_10062960; x++) {
                    WORD px = *src++;
                    rgb[dstOff++] = (BYTE)((px & 0x1f) << 3);
                    rgb[dstOff++] = (BYTE)(((px >> 5) & 0x3f) << 2);
                    rgb[dstOff++] = (BYTE)((px >> 8) & 0xf8);
                }
            }
        } else {
            COM_message("I3D_Driver::SaveScr: failed - unsupported format");
        }

        if (markOrigin) {
            for (int i = 0; i < g_10062960 * g_1006295c * 3; i++)
                rgb[i] >>= 1;

            S_vector zero;
            zero.x = 0.0f;
            zero.y = 0.0f;
            zero.z = 0.0f;
            float pt[3];
            Vf138(1, (int)&zero, (int)pt, 0, 0);
            pt[0] += 0.5f;
            pt[1] += 0.5f;

            if (pt[0] < 0.0f || pt[0] > (float)(g_10062960 - 1) || pt[1] < 0.0f || pt[1] > (float)(g_1006295c - 1)) {
                COM_message("Zero out of image");
                bb->UnlockRect();
                bb->Release();
                if (rgb)
                    HeapFree(g_heap, 0, rgb);
                return 0;
            }

            int px = (int)pt[0];
            int py = g_1006295c - (int)pt[1] - 1;
            BYTE *p = rgb + (py * g_10062960 + px) * 3;
            p[0] = 0xff;
            p[1] = 0xff;
            p[2] = 0xff;
        }

        COM_BMP_Save(bmpPath, rgb, g_10062960, g_1006295c, 24);
        if (rgb)
            HeapFree(g_heap, 0, rgb);
    }

unlock:
    g_sceneResult = bb->UnlockRect();
    if (FAILED(g_sceneResult))
        LG(1, "I3D_Driver::SaveScr() 003");
    bb->Release();
    return 1;
}

// STUB: PD3D8 0x1000c2c0 FPU scheduling in Euler scale extraction
void PD8_ExtractMatrixScale(const D3DMATRIX *m, float *outSx, float *outSy, float *outSz)
{
    const float eps = 1e-6f;
    float s1, c1, s2, c2, s3, c3;

    if (fabs(m->m[0][1]) < eps && m->m[0][0] != 0.0f) {
        float ang2 = (float)atan(m->m[0][2] / m->m[0][0]);
        if (fabs(ang2) > eps) {
            s2 = (float)sin(ang2);
            c2 = (float)cos(ang2);
            if (fabs(c2) > eps)
                *outSx = m->m[0][0] / c2;
            else
                *outSx = m->m[0][2] / s2;

            float ang3 = (float)atan(-m->m[1][0] / (s2 * m->m[1][1]));
            c3 = (float)cos(ang3);
            s3 = (float)sin(ang3);
            if (fabs(c3) > eps) {
                *outSy = m->m[1][1] / c3;
                if (fabs(m->m[2][0]) > eps && fabs(s2) > eps)
                    *outSz = -m->m[2][0] / (c3 * s2);
                else
                    *outSz = m->m[2][2] / (c3 * c2);
            } else {
                *outSz = m->m[2][1] / s3;
                if (fabs(m->m[1][0]) > eps && fabs(s2) > eps)
                    *outSy = m->m[1][0] / (s3 * s2);
                else
                    *outSy = -m->m[1][2] / (s3 * c2);
            }
        } else {
            *outSx = m->m[0][0];
            float ang3 = (float)atan(m->m[1][2] / m->m[1][1]);
            c3 = (float)cos(ang3);
            s3 = (float)sin(ang3);
            if (fabs(c3) < eps) {
                *outSy = -m->m[1][2] / s3;
                *outSz = m->m[2][1] / s3;
            } else {
                *outSy = m->m[1][1] / c3;
                *outSz = m->m[2][2] / c3;
            }
        }
    } else if (fabs(m->m[0][0]) < eps) {
        float ang2 = (float)atan(-m->m[0][2] / m->m[0][1]);
        c2 = (float)cos(ang2);
        float ang3;
        if (fabs(c2) < eps) {
            s2 = (float)sin(ang2);
            *outSx = m->m[0][2] / s2;
            ang3 = (float)atan(m->m[1][1] / (s2 * m->m[1][0]));
        } else {
            *outSx = -m->m[0][1] / c2;
            ang3 = (float)atan(-m->m[1][2] / (c2 * m->m[1][0]));
        }
        s3 = (float)sin(ang3);
        c3 = (float)cos(ang3);
        if (fabs(m->m[0][0]) < eps)
            s2 = (float)sin(ang2);

        if (fabs(c3) < eps) {
            if (fabs(m->m[1][1]) > eps && fabs(s2) > eps)
                *outSy = -m->m[1][1] / (s3 * s2);
            else
                *outSy = -m->m[1][2] / (s3 * c2);
        } else {
            *outSy = m->m[1][0] / c3;
        }

        if (fabs(s3) > eps) {
            *outSz = m->m[2][0] / s3;
        } else if (fabs(s2) > eps) {
            *outSz = m->m[2][1] / (c3 * s2);
        } else {
            *outSz = m->m[2][2] / (c3 * c2);
        }
    } else {
        float ang1 = (float)atan(-m->m[0][1] / m->m[0][0]);
        c1 = (float)cos(ang1);
        s1 = (float)sin(ang1);

        float t2 = -(s1 * m->m[0][2]) / m->m[0][1];
        float ang2 = (float)atan(t2);
        c2 = (float)cos(ang2);
        s2 = (float)sin(ang2);

        float ang3 = (float)atan((t2 * c1 * m->m[2][2] + m->m[2][0]) / (s1 * m->m[2][2] / c2));
        c3 = (float)cos(ang3);
        s3 = (float)sin(ang3);

        if (fabs(s2) > eps)
            *outSx = m->m[0][2] / s2;
        else if (fabs(c1 * c2) > eps)
            *outSx = m->m[0][0] / (c1 * c2);
        else if (fabs(-(s1 * c2)) > eps)
            *outSx = m->m[0][1] / (-(s1 * c2));
        else
            *outSx = 1.0f;

        if (fabs(s3 * c2) > eps)
            *outSy = -m->m[1][2] / (s3 * c2);
        else if (fabs(c1 * s3 * s2 + s1 * c3) > eps)
            *outSy = m->m[1][0] / (c1 * s3 * s2 + s1 * c3);
        else if (fabs(c1 * c3 - s1 * s3 * s2) > eps)
            *outSy = m->m[1][1] / (c1 * c3 - s1 * s3 * s2);
        else
            *outSy = 1.0f;

        if (fabs(c3 * c2) > eps)
            *outSz = m->m[2][2] / (c3 * c2);
        else if (fabs(s1 * s3 - c1 * c3 * s2) > eps)
            *outSz = m->m[2][0] / (s1 * s3 - c1 * c3 * s2);
        else if (fabs(s1 * c3 * s2 + c1 * s3) > eps)
            *outSz = m->m[2][1] / (s1 * c3 * s2 + c1 * s3);
        else
            *outSz = 1.0f;
    }

    if (*outSx < 0.0f) *outSx = -*outSx;
    if (*outSy < 0.0f) *outSy = -*outSy;
    if (*outSz < 0.0f) *outSz = -*outSz;
}

// STUB: PD3D8 0x1000f160 switch jump table / register layout in I3D_obj dispatcher
void I3D_obj::Vf011(int msg, int b)
{
    void *param = (void *)b;
    switch (msg) {
    case 1:
        Destroy();
        break;
    case 3:
        m_28->m_04 = (int)param;
        break;
    case 4:
        GetDebugMatString((char *)param);
        break;
    case 5:
        if (m_2c) {
            if (m_objFlags & 0x10)
                UpdateWindAnim(1);
            if (m_objFlags & 0x40)
                UpdateUVAnim();
        }
        break;
    case 6:
        Sub_1000d7c0((int *)param);
        break;
    case 7:
        Sub_1000d830(0, (const int *)param);
        break;
    case 8:
        Sub_1000d830(1, (const int *)param);
        break;
    case 9:
        Sub_1000d830(2, (const int *)param);
        break;
    case 10:
        Sub_1000d8b0(param);
        break;
    case 11:
        *(int *)param = m_28->m_10;
        break;
    case 12:
        m_28->m_10 = *(int *)param;
        break;
    case 14:
        if (m_meshes[1]) {
            g_driver->Vf093((PD8_refObj *)m_meshes[1], (int)this);
            m_meshes[1] = NULL;
        }
        break;
    case 15:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++) {
                if (param)
                    lg->m_objs[i]->m_objFlags |= 0x100;
                else
                    lg->m_objs[i]->m_objFlags &= ~0x100;
            }
        }
        Sub_1000e2d0((int)param);
        break;
    case 16:
        *(float *)param = m_28->m_14 * 100.0f;
        break;
    case 17:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++) {
                lg->m_objs[i]->m_28->m_14 = *(const float *)param * 0.01f;
                lg->m_objs[i]->m_28->m_flags |= 5;
            }
        }
        Sub_1000e300((const float *)param);
        break;
    case 18:
        *(unsigned long *)param = (m_objFlags >> 24) & 0xf;
        break;
    case 19:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++) {
                I3D_obj *o = lg->m_objs[i];
                if ((o->m_objFlags & 0x0f000000) == 0x02000000)
                    o->m_28->m_08 = 0xff;
                o->m_objFlags &= 0xf0ffffff;
                o->m_objFlags |= (*(const unsigned long *)param & 0xf) << 24;
            }
        }
        Sub_1000e370((const unsigned long *)param);
        break;
    case 20:
        *(unsigned long *)param = m_objFlags >> 28;
        break;
    case 21:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++) {
                I3D_obj *o = lg->m_objs[i];
                o->m_objFlags &= 0x0fffffff;
                o->m_objFlags |= (*(const unsigned long *)param) << 28;
            }
        }
        m_objFlags &= 0x0fffffff;
        m_objFlags |= (*(const unsigned long *)param) << 28;
        break;
    case 22:
        *(unsigned long *)param = (m_objFlags >> 22) & 3;
        break;
    case 23:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++) {
                I3D_obj *o = lg->m_objs[i];
                o->m_objFlags &= 0xff3fffff;
                o->m_objFlags |= (*(const unsigned long *)param & 3) << 22;
                COM_SPO_UpdateOccludingDesign(o);
            }
        }
        Sub_1000e3b0((const unsigned long *)param);
        break;
    case 24: {
        PD8_mesh *mesh = m_meshes[0];
        int **out = (int **)param;
        for (unsigned int i = 0; i < mesh->m_numBlocks; i++) {
            *out[0] += mesh->m_blocks[i].m_08;
            (*out[1])++;
        }
        break;
    }
    case 25:
        GetBlockData((PD8_blockData *)param);
        break;
    case 26:
        CopyPropsFrom((const I3D_obj *)param);
        break;
    case 27:
        if (m_objFlags & 0x10)
            UpdateWindAnim(0);
        if (m_objFlags & 0x40)
            UpdateUVAnim();
        break;
    case 30:
        *(float *)param = m_28->m_18 * 100.0f;
        break;
    case 31:
        if (m_lodType == 1) {
            PD8_lodGroup *lg = (PD8_lodGroup *)m_18;
            for (unsigned int i = 0; i < lg->m_count; i++)
                lg->m_objs[i]->Sub_1000e320((const float *)param);
        }
        Sub_1000e320((const float *)param);
        break;
    case 32:
        Sub_1000e8c0();
        COM_SPO_UpdateOccludingDesign(this);
        break;
    case 33:
        UpdateLightmapUVs();
        break;
    case 34:
        Sub_1000e750((const PD8_setTexMsg *)param);
        break;
    case 50: {
        PD8_mesh *mesh = m_meshes[0];
        BYTE *out = (BYTE *)param;
        *(PD8_mesh **)(out + 0x100) = mesh;
        *(int *)(out + 0x104) = mesh->m_0c;
        strcpy((char *)out, m_08->m_name);
        *(unsigned int *)(out + 0x10c) = 0;
        *(unsigned int *)(out + 0x108) = 0;
        for (unsigned int i = 0; i < mesh->m_numBlocks; i++) {
            *(unsigned int *)(out + 0x10c) += mesh->m_blocks[i].m_0c;
            *(unsigned int *)(out + 0x108) += mesh->m_blocks[i].m_08;
        }
        break;
    }
    case 51:
        ExtractVertsUV((PD8_vertUvOut *)param);
        break;
    case 52:
        PruneSectors();
        COM_SPO_UpdateOccludingDesign(this);
        break;
    }
}

// STUB: PD3D8 0x1000f7f0 inlined UpdateMatrix / switch register layout
void I3D_obj::Vf001(int blockIdx, int renderFlags)
{
    int idx = (g_10035d2c && m_meshes[1]) ? 1 : 0;
    PD8_mesh *mesh = m_meshes[idx];
    if (!mesh)
        return;

    PD8_meshBlock *blk = &mesh->m_blocks[blockIdx];
    if (blk->_04 & 1)
        return;

    switch (blk->m_2c) {
    case 0:
        g_d3dDevice->SetRenderState(0x97, 0);
        g_d3dDevice->SetRenderState(0xa7, 0);
        if ((m_objFlags & 0x0f000000) == 0x03000000) {
            PD8_frame *fr = m_08->m_frame;
            fr->UpdateMatrix();
            D3DMATRIX mat = fr->m_worldMat;
            mat.m[2][0] = -mat.m[2][0];
            mat.m[2][1] = -mat.m[2][1];
            mat.m[2][2] = -mat.m[2][2];
            g_driver->Vf076(&mat);
        } else {
            PD8_frame *fr = m_08->m_frame;
            fr->UpdateMatrix();
            g_driver->Vf076(&fr->m_worldMat);
        }
        if (blk->_04 & 4)
            blk->UploadPosNormColor();
        break;
    case 1:
        g_d3dDevice->SetRenderState(0x97, 1);
        g_d3dDevice->SetRenderState(0xa7, 0);
        break;
    case 2:
        if (blk->m_5c & 0x1000) {
            g_d3dDevice->SetRenderState(0x97, 1);
            g_d3dDevice->SetRenderState(0xa7, 1);
        } else {
            g_d3dDevice->SetRenderState(0x97, 2);
            g_d3dDevice->SetRenderState(0xa7, 0);
        }
        break;
    case 3:
        if (blk->m_5c & 0x1000) {
            g_d3dDevice->SetRenderState(0x97, 2);
            g_d3dDevice->SetRenderState(0xa7, 1);
        } else {
            g_d3dDevice->SetRenderState(0x97, 3);
            g_d3dDevice->SetRenderState(0xa7, 0);
        }
        break;
    case 4:
        g_d3dDevice->SetRenderState(0x97, 3);
        g_d3dDevice->SetRenderState(0xa7, 1);
        break;
    default:
        return;
    }

    blk->Render(this, renderFlags);
}

static inline unsigned int CalcTexMemBytes(const PD8_texture *t)
{
    if (!t)
        return 0;
    unsigned int total = 0;
    for (unsigned int lvl = t->m_firstLevel; lvl < (unsigned int)t->m_2c; lvl++) {
        unsigned int w = (unsigned int)t->m_width >> lvl;
        if (!w) w = 1;
        unsigned int h = (unsigned int)t->m_height >> lvl;
        if (!h) h = 1;
        total += (t->m_bpp * h * w) >> 3;
    }
    return total;
}

// STUB: PD3D8 0x1001aca0 loop register scheduling in texture mip budget manager
void PD8_TexPrepare()
{
    unsigned int maxLvl = 0;
    unsigned int totalUsed = 0;
    unsigned int i;

    for (i = 1; i < (unsigned int)g_10083388; i++) {
        PD8_texture *t = g_mtex[i];
        if (!t)
            continue;
        if (t->m_firstLevel > maxLvl)
            maxLvl = t->m_firstLevel;
        totalUsed += CalcTexMemBytes(t);
    }

    unsigned int budget = (unsigned int)((double)g_vidmemTotal * g_1003618c);
    if (totalUsed < budget) {
        for (;;) {
            unsigned int best = 1;
            for (i = 2; i < (unsigned int)g_10083388; i++) {
                PD8_texture *t = g_mtex[i];
                if (!t)
                    continue;
                PD8_texture *b = g_mtex[best];
                if (t->m_3c + t->m_firstLevel < b->m_3c + b->m_firstLevel)
                    best = i;
            }

            unsigned int bestDelta = (CalcTexMemBytes(g_mtex[best]) * 3) >> 2;
            for (i = 1; i < (unsigned int)g_10083388; i++) {
                if (i == best)
                    continue;
                PD8_texture *t = g_mtex[i];
                if (!t || t->m_firstLevel == 0)
                    continue;
                PD8_texture *b = g_mtex[best];
                unsigned int priT = t->m_3c + t->m_firstLevel;
                unsigned int priB = b->m_3c + b->m_firstLevel;
                if (priT > priB) {
                    unsigned int delta = (CalcTexMemBytes(t) * 3) >> 2;
                    if (totalUsed + delta < budget) {
                        best = i;
                        bestDelta = delta;
                    }
                } else if (priT == priB) {
                    unsigned int delta = (CalcTexMemBytes(t) * 3) >> 2;
                    if (delta < bestDelta) {
                        best = i;
                        bestDelta = delta;
                    }
                }
            }

            PD8_texture *bt = g_mtex[best];
            if (bt->m_firstLevel == 0 || totalUsed + bestDelta >= budget)
                break;

            bt->m_38 = 1;
            bt->m_firstLevel--;
            totalUsed += CalcTexMemBytes(bt) - bestDelta;
        }
    } else if (totalUsed > budget) {
        do {
            unsigned int best = 1;
            for (i = 2; i < (unsigned int)g_10083388; i++) {
                PD8_texture *t = g_mtex[i];
                if (!t)
                    continue;
                PD8_texture *b = g_mtex[best];
                if (t->m_3c + t->m_firstLevel > b->m_3c + b->m_firstLevel)
                    best = i;
            }

            unsigned int bestSize = CalcTexMemBytes(g_mtex[best]);
            for (i = 1; i < (unsigned int)g_10083388; i++) {
                if (i == best)
                    continue;
                PD8_texture *t = g_mtex[i];
                if (!t || t->m_firstLevel + 1 >= (unsigned int)t->m_2c)
                    continue;
                PD8_texture *b = g_mtex[best];
                unsigned int priT = t->m_3c + t->m_firstLevel;
                unsigned int priB = b->m_3c + b->m_firstLevel;
                if (priT < priB) {
                    best = i;
                    bestSize = CalcTexMemBytes(t);
                } else if (priT == priB) {
                    unsigned int sz = CalcTexMemBytes(t);
                    if (sz > bestSize) {
                        best = i;
                        bestSize = sz;
                    }
                }
            }

            PD8_texture *bt = g_mtex[best];
            if (bt->m_firstLevel + 1 >= (unsigned int)bt->m_2c)
                break;

            bt->m_38 = 1;
            bt->m_firstLevel++;
            totalUsed += CalcTexMemBytes(bt) - bestSize;
        } while (totalUsed > budget);
    }
}
