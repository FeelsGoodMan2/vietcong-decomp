// pd3d8.dll - texture binding, downsampling, init, reload, pixel fill, and texture creation.

#include <string.h>
#include "driver.h"

// FUNCTION: PD3D8 0x10016310
void I3D_Driver::Vf075(int stage, int tex)
{
    if (g_1008ba60) {
        COM_EXCP_SetProc(0, 0x4165b30);
        if (!g_mtex[tex])
            tex = 0;
        else if (g_mtex[tex]->m_anim)
            tex = g_mtex[tex]->m_anim->m_frames[g_mtex[tex]->m_anim->m_cur];

        COM_EXCP_SetProc(0, 0x4165b31);
        if (g_10036078 && g_mtex[tex]->m_38 == 1)
            g_driver->Vf119();

        COM_EXCP_SetProc(0, 0x4165b32);
        if (g_boundTex[stage] == tex)
            return;

        COM_EXCP_SetProc(0, 0x4165b33);
        g_boundTex[stage] = tex;
        COM_EXCP_SetProc(0, 0x4165b34);
        if (!tex)
            g_d3dDevice->SetTexture(stage, NULL);
        else
            g_d3dDevice->SetTexture(stage, g_mtex[tex]->m_08);

        COM_EXCP_SetProc(0, 0x5d09826);
        COM_EXCP_SetProc(0, 0x4165b35);
    } else {
        COM_EXCP_SetProc(0, 0x4165b94);
        COM_EXCP_SetProc(1, tex);
        COM_EXCP_SetProc(2, g_10083388);
        COM_EXCP_SetProc(0, 0x4165b95);
        COM_EXCP_SetProc(3, (unsigned long)g_mtex[tex]);
        COM_EXCP_SetProc(0, 0x4165b96);
        if (g_mtex[tex])
            COM_EXCP_SetProc(4, (unsigned long)g_mtex[tex]->m_anim);
        else
            COM_EXCP_SetProc(4, 0x1e240);
        COM_EXCP_SetProc(0, 0x4165b97);
        if (g_mtex[tex] && g_mtex[tex]->m_anim)
            COM_EXCP_SetProc(6, g_mtex[tex]->m_anim->m_cur);
        else
            COM_EXCP_SetProc(6, 0x1c211b);
        COM_EXCP_SetProc(0, 0x4165b98);

        if (!g_mtex[tex])
            tex = 0;
        else if (g_mtex[tex]->m_anim)
            tex = g_mtex[tex]->m_anim->m_frames[g_mtex[tex]->m_anim->m_cur];

        COM_EXCP_SetProc(0, 0x4165b99);
        COM_EXCP_SetProc(1, stage);
        COM_EXCP_SetProc(2, tex);
        COM_EXCP_SetProc(3, (unsigned long)g_mtex[tex]);

        if (g_boundTex[stage] == tex) {
            COM_EXCP_SetProc(0, 0x28df93d2);
            return;
        }

        COM_EXCP_SetProc(0, 0x28df93d3);
        g_boundTex[stage] = tex;
        COM_EXCP_SetProc(0, 0x4165b96);
        if (!tex)
            g_d3dDevice->SetTexture(stage, NULL);
        else
            g_d3dDevice->SetTexture(stage, g_mtex[tex]->m_04);
        COM_EXCP_SetProc(0, 0x5d09828);
    }
}

// FUNCTION: PD3D8 0x10016570
void PD8_DownsampleImage(st_img_imageinfo *img, unsigned int newW, unsigned int newH)
{
    if (newW >= img->m_width)
        newW = img->m_width;
    if (newH >= img->m_height)
        newH = img->m_height;
    if (g_squareOnlyTex) {
        if (newW > newH)
            newW = newH;
        else
            newH = newW;
    }
    if (!newW)
        newW = 1;
    if (!newH)
        newH = 1;

    unsigned int bpp = img->m_bpp;
    unsigned int dstSize = bpp * newW * newH;
    BYTE *dst = (BYTE *)HeapAlloc(g_heap, 0, dstSize);
    const BYTE *src = img->m_data;

    unsigned int stepX = img->m_width / newW;
    if (!stepX)
        stepX = 1;
    unsigned int stepY = img->m_height / newH;
    if (!stepY)
        stepY = 1;

    for (unsigned int x = 0; x < newW; x++) {
        unsigned int srcX = x * stepX;
        for (unsigned int y = 0; y < newH; y++) {
            unsigned int srcY = y * stepY;
            for (unsigned int c = 0; c < bpp; c++) {
                unsigned int sum = 0;
                for (unsigned int sx = 0; sx < stepX; sx++) {
                    for (unsigned int sy = 0; sy < stepY; sy++) {
                        sum += src[((srcY + sy) * img->m_width + srcX + sx) * bpp + c];
                    }
                }
                dst[(y * newW + x) * bpp + c] = (BYTE)(sum / (stepX * stepY));
            }
        }
    }

    memcpy(img->m_data, dst, dstSize);
    if (dst)
        HeapFree(g_heap, 0, dst);
    img->m_dataSize = dstSize;
    img->m_width = newW;
    img->m_height = newH;
}

static inline D3DFORMAT ChooseBestFormat(int fmtGroup, int is32bit, unsigned int *outBpp)
{
    IDirect3DTexture8 *tmp;
    for (unsigned int i = 0; i < 8; i++) {
        g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, g_texFmtTable[is32bit][fmtGroup][i], D3DPOOL_MANAGED, &tmp);
        if (SUCCEEDED(g_texResult)) {
            if (tmp)
                tmp->Release();
            if (outBpp)
                *outBpp = g_texBppTable[is32bit][fmtGroup][i];
            return g_texFmtTable[is32bit][fmtGroup][i];
        }
    }
    LG(1, "PD8_TEX_ChooseBestFormat: failed");
    return 0;
}

// STUB: PD3D8 0x100167a0 inlined ChooseBestFormat layout differs
bool PD8_InitNullTexture()
{
    PD8_texture *tex = (PD8_texture *)HeapAlloc(g_heap, 0, sizeof(PD8_texture));
    IDirect3DTexture8 *tmp;
    int is32;
    D3DLOCKED_RECT lr;

    memset(tex, 0, sizeof(PD8_texture));
    tex->m_refs = 1;
    tex->m_width = 1;
    tex->m_height = 1;

    is32 = ((unsigned char)~g_texInitFlags >> 1) & 1;
    unsigned int i = 0;
    while (1) {
        g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0,
            g_texFmtTable[is32][0][i], D3DPOOL_MANAGED, &tmp);
        if (SUCCEEDED(g_texResult)) {
            if (tmp)
                tmp->Release();
            if (&tex->m_bpp)
                tex->m_bpp = g_texBppTable[is32][0][i];
            break;
        }
        if (++i >= 8) {
            LG(1, "PD8_TEX_ChooseBestFormat: failed");
            break;
        }
    }

    g_texResult = g_d3dDevice->CreateTexture(1, 1, 1, 0, D3DFMT_R5G6B5, D3DPOOL_MANAGED, (IDirect3DTexture8 **)&tex->m_04);
    if (FAILED(g_texResult)) {
        if (tex)
            HeapFree(g_heap, 0, tex);
        return false;
    }

    g_texResult = ((IDirect3DTexture8 *)tex->m_04)->LockRect(0, &lr, NULL, 0);
    if (FAILED(g_texResult)) {
        tex->m_04->Release();
        if (tex)
            HeapFree(g_heap, 0, tex);
        return false;
    }

    *(WORD *)lr.pBits = 0xffff;
    g_texResult = ((IDirect3DTexture8 *)tex->m_04)->UnlockRect(0);
    if (FAILED(g_texResult)) {
        tex->m_04->Release();
        if (tex)
            HeapFree(g_heap, 0, tex);
        return false;
    }

    g_mtex[0] = tex;
    return true;
}

static __forceinline bool Vf095_TestTexFormat(D3DFORMAT fmt)
{
    IDirect3DTexture8 *tmp;
    g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, fmt, D3DPOOL_MANAGED, &tmp);
    if (SUCCEEDED(g_texResult)) {
        if (tmp) {
            tmp->Release();
            tmp = NULL;
        }
        return true;
    }
    return false;
}

static __forceinline D3DFORMAT Vf095_ChooseBestFormat(int fmtGroup, int is32bit, unsigned int *outBpp)
{
    unsigned int i = 0;
    while (1) {
        if (Vf095_TestTexFormat(g_texFmtTable[is32bit][fmtGroup][i])) {
            if (outBpp)
                *outBpp = g_texBppTable[is32bit][fmtGroup][i];
            return g_texFmtTable[is32bit][fmtGroup][i];
        }
        if (++i >= 8) {
            LG(1, "PD8_TEX_ChooseBestFormat: failed");
            return 0;
        }
    }
}

// STUB: PD3D8 0x10016940 inlined ChooseBestFormat and DXT probe register layout differs
int I3D_Driver::Vf095(int flags)
{
    g_texInitFlags = flags;
    if (flags & 2)
        LG(13, "Try to use 16-bit textures");
    else
        LG(13, "Try to use 32-bit textures");

    if (g_texInitFlags & 1)
        LG(3, "DXTn Textures Disabled");
    if (g_texInitFlags & 4)
        LG(3, "DXTn Lightmaps Disabled");

    g_texFmt[0] = Vf095_ChooseBestFormat(0, (((unsigned char)~g_texInitFlags) >> 1) & 1, &g_texBpp[0]);
    g_texFmt[1] = Vf095_ChooseBestFormat(1, (((unsigned char)~g_texInitFlags) >> 1) & 1, &g_texBpp[1]);

    D3DCAPS8 caps;
    memset(&caps, 0, sizeof(caps));
    g_d3dDevice->GetDeviceCaps(&caps);
    g_maxTextureWidth = caps.MaxTextureWidth;
    g_maxTextureHeight = caps.MaxTextureHeight;
    g_10083178 = caps.MaxSimultaneousTextures;

    unsigned long dxtMask = 0;
    {
        IDirect3DTexture8 *tmp1;
        g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, 0x31545844, D3DPOOL_MANAGED, &tmp1);
        if (SUCCEEDED(g_texResult)) {
            if (tmp1) { tmp1->Release(); tmp1 = NULL; }
            dxtMask = 1;
            IDirect3DTexture8 *tmp2;
            g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, 0x32545844, D3DPOOL_MANAGED, &tmp2);
            if (SUCCEEDED(g_texResult)) {
                if (tmp2) { tmp2->Release(); tmp2 = NULL; }
                dxtMask = 3;
                IDirect3DTexture8 *tmp3;
                g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, 0x33545844, D3DPOOL_MANAGED, &tmp3);
                if (SUCCEEDED(g_texResult)) {
                    if (tmp3) { tmp3->Release(); tmp3 = NULL; }
                    dxtMask = 7;
                    IDirect3DTexture8 *tmp4;
                    g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, 0x34545844, D3DPOOL_MANAGED, &tmp4);
                    if (SUCCEEDED(g_texResult)) {
                        if (tmp4) { tmp4->Release(); tmp4 = NULL; }
                        dxtMask = 15;
                        IDirect3DTexture8 *tmp5;
                        g_texResult = g_d3dDevice->CreateTexture(16, 16, 0, 0, 0x35545844, D3DPOOL_MANAGED, &tmp5);
                        if (SUCCEEDED(g_texResult)) {
                            if (tmp5) { tmp5->Release(); tmp5 = NULL; }
                            dxtMask = 31;
                        }
                    }
                }
            }
        }
    }

    g_1008317c = dxtMask;
    g_squareOnlyTex = caps.TextureCaps & 0x20;
    LG(3, " dwMaxTextureWidth: %d", caps.MaxTextureWidth);
    LG(3, " dwMaxTextureHeight: %d", caps.MaxTextureHeight);
    LG(3, " dwMaxSimultaneousTextures: %d", caps.MaxSimultaneousTextures);
    LG(3, " DXTnMask: %d", g_1008317c);

    PD8_InitNullTexture();
    return 1;
}

// FUNCTION: PD3D8 0x10016d70
void I3D_Driver::Vf098(int a)
{
    BYTE *mask = (BYTE *)a;
    COM_INFW_Create();
    COM_INFW_SetText("Reloading textures");
    for (unsigned int s = 0; s < 8; s++)
        Vf075(s, 0);
    COM_EXCP_SetProc(0, 0x5d09829);

    unsigned int i;
    for (i = 1; i < (unsigned int)g_10083388; i++) {
        if (mask && !mask[i])
            continue;
        if (g_mtex[i] && g_mtex[i]->m_anim) {
            if (mask) {
                for (unsigned int f = 0; f < (unsigned int)g_mtex[i]->m_anim->m_count; f++)
                    mask[g_mtex[i]->m_anim->m_frames[f]] = 1;
            }
            if (g_mtex[i]->m_anim) {
                g_mtex[i]->m_anim->Release();
                g_mtex[i]->m_anim = NULL;
            }
        }
    }

    for (i = 1; i < (unsigned int)g_10083388; i++) {
        if (!g_mtex[i])
            continue;
        if (mask && !mask[i])
            continue;
        if (!g_mtex[i]->m_name)
            continue;

        if (g_mtex[i]->m_04) {
            g_mtex[i]->m_04->Release();
            g_mtex[i]->m_04 = NULL;
        }

        char path[256];
        strcpy(path, g_mtex[i]->m_name);
        COM_TXT_CutFilenameExtension(path);
        if (g_mtex[i]->m_name[0] == '*')
            strcat(path, ".ifl");
        Vf101(path, 2, i);
    }

    COM_INFW_Release();
}

// STUB: PD3D8 0x10016f40 asm pixel loops written; stack slots of width and dst are swapped
void PD8_FillMemPF_fromRGB(D3DLOCKED_RECT *lr, st_img_imageinfo *img, D3DFORMAT fmt)
{
    PD8_fmtInfo fi;
    int width = img->m_width;
    int height = img->m_height;
    if (!PD8_Get_D3DFORMAT_info(fmt, &fi))
        return;
    BYTE rLoss = fi.rLoss;
    BYTE rShift = fi.rShift;
    BYTE gLoss = fi.gLoss;
    BYTE gShift = fi.gShift;
    BYTE bLoss = fi.bLoss;
    BYTE bShift = fi.bShift;
    BYTE *dst;
    const BYTE *src;
    int pitch;
    if (fi.bpp == 32) {
        dst = (BYTE *)lr->pBits;
        src = img->m_data;
        pitch = lr->Pitch;
        __asm {
            mov edi, dst
            mov esi, src
        row32:
            push edi
            mov edx, width
        pixel32:
            xor eax, eax
            mov al, [esi]
            mov cl, rLoss
            shr eax, cl
            mov cl, rShift
            shl eax, cl
            xor ebx, ebx
            mov bl, [esi + 1]
            mov cl, gLoss
            shr ebx, cl
            mov cl, gShift
            shl ebx, cl
            add eax, ebx
            xor ebx, ebx
            mov bl, [esi + 2]
            mov cl, bLoss
            shr ebx, cl
            mov cl, bShift
            shl ebx, cl
            add eax, ebx
            mov [edi], eax
            add esi, 3
            add edi, 4
            dec edx
            jne pixel32
            pop edi
            add edi, pitch
            dec height
            jne row32
        }
    } else if (fi.bpp == 16) {
        dst = (BYTE *)lr->pBits;
        src = img->m_data;
        pitch = lr->Pitch;
        __asm {
            mov edi, dst
            mov esi, src
        row16:
            push edi
            mov edx, width
        pixel16:
            xor eax, eax
            mov al, [esi]
            mov cl, rLoss
            shr eax, cl
            mov cl, rShift
            shl eax, cl
            xor ebx, ebx
            mov bl, [esi + 1]
            mov cl, gLoss
            shr ebx, cl
            mov cl, gShift
            shl ebx, cl
            add eax, ebx
            xor ebx, ebx
            mov bl, [esi + 2]
            mov cl, bLoss
            shr ebx, cl
            mov cl, bShift
            shl ebx, cl
            add eax, ebx
            mov [edi], ax
            add esi, 3
            add edi, 2
            dec edx
            jne pixel16
            pop edi
            add edi, pitch
            dec height
            jne row16
        }
    } else {
        LG(1, "PD8_FillMemPF_fromRGB failed");
    }
}

// STUB: PD3D8 0x10017090 register allocation in RGBA pixel packing loops
void PD8_FillMemPF_fromRGBA(D3DLOCKED_RECT *lr, st_img_imageinfo *img, D3DFORMAT fmt)
{
    PD8_fmtInfo fi;
    if (!PD8_Get_D3DFORMAT_info(fmt, &fi))
        return;

    unsigned int rLoss = fi.rLoss, rShift = fi.rShift;
    unsigned int gLoss = fi.gLoss, gShift = fi.gShift;
    unsigned int bLoss = fi.bLoss, bShift = fi.bShift;
    unsigned int aLoss = fi.aLoss, aShift = fi.aShift;

    if (fi.bpp == 32) {
        DWORD *dstRow = (DWORD *)lr->pBits;
        int pitchDwords = lr->Pitch >> 2;
        const BYTE *src = img->m_data;
        for (unsigned int y = 0; y < img->m_height; y++) {
            DWORD *dst = dstRow;
            for (unsigned int x = 0; x < img->m_width; x++) {
                DWORD px = (((DWORD)src[0] >> rLoss) << rShift)
                         + (((DWORD)src[1] >> gLoss) << gShift)
                         + (((DWORD)src[2] >> bLoss) << bShift)
                         + (((DWORD)src[3] >> aLoss) << aShift);
                *dst++ = px;
                src += 4;
            }
            dstRow += pitchDwords;
        }
    } else if (fi.bpp == 16) {
        WORD *dstRow = (WORD *)lr->pBits;
        int pitchWords = lr->Pitch >> 1;
        const BYTE *src = img->m_data;
        for (unsigned int y = 0; y < img->m_height; y++) {
            WORD *dst = dstRow;
            for (unsigned int x = 0; x < img->m_width; x++) {
                DWORD px = (((DWORD)src[0] >> rLoss) << rShift)
                         + (((DWORD)src[1] >> gLoss) << gShift)
                         + (((DWORD)src[2] >> bLoss) << bShift)
                         + (((DWORD)src[3] >> aLoss) << aShift);
                *dst++ = (WORD)px;
                src += 4;
            }
            dstRow += pitchWords;
        }
    } else {
        LG(1, "PD8_FillMemPF_fromRGBA failed");
    }
}

// STUB: PD3D8 0x100172a0 free slot search is hand written asm; registers and stack slots
int PD8_CreateTexFromImg(st_img_imageinfo *img, int mipmap, int origSlot)
{
    int hasAlpha = img->m_flags & 1;
    int texIdx;
    PD8_texture *tex;
    if (!origSlot) {
        PD8_texture **first = g_mtex;
        int slot;
        __asm {
            mov edx, first
            xor eax, eax
        next:
            add edx, 4
            cmp [edx], eax
            jne next
            sub edx, first
            shr edx, 2
            mov slot, edx
        }
        texIdx = slot;
        tex = g_mtex[texIdx] = (PD8_texture *)HeapAlloc(g_heap, 0, sizeof(PD8_texture));
        memset(tex, 0, sizeof(PD8_texture));
        tex->m_refs = 1;
        tex->m_width = img->m_width;
        tex->m_height = img->m_height;
        tex->m_bpp = g_texBpp[hasAlpha];
        tex->m_firstLevel = 0;
        tex->m_38 = 1;
        tex->m_3c = 0;
        if (mipmap)
            tex->m_flags |= 2;
        if (img->m_flags & 1)
            tex->m_flags |= 1;
    } else {
        tex = g_mtex[origSlot];
        texIdx = origSlot;
        if (tex->m_04) {
            tex->m_04->Release();
            tex->m_04 = NULL;
        }
    }

    int levels = mipmap ? 0 : 1;
    if (g_1008ba60) {
        if (g_squareOnlyTex) {
            if ((unsigned int)tex->m_width > (unsigned int)tex->m_height)
                tex->m_width = tex->m_height;
            else
                tex->m_height = tex->m_width;
        }
        if ((unsigned int)tex->m_width > g_maxTextureWidth)
            tex->m_width = g_maxTextureWidth;
        if ((unsigned int)tex->m_height > g_maxTextureHeight)
            tex->m_height = g_maxTextureHeight;

        if (!origSlot) {
            if (!levels) {
                int s = 1;
                levels = 1;
                int maxDim = ((unsigned int)tex->m_width > (unsigned int)tex->m_height) ? tex->m_width : tex->m_height;
                while (s < maxDim) {
                    s += s;
                    levels++;
                }
            }
            tex->m_2c = levels;
            tex->m_format = g_texFmt[hasAlpha];
            return texIdx;
        }

        if (img->m_width > g_maxTextureWidth || img->m_height > g_maxTextureHeight)
            PD8_DownsampleImage(img, g_maxTextureWidth, g_maxTextureHeight);

        g_texResult = g_d3dDevice->CreateTexture(tex->m_width, tex->m_height, levels, 0, g_texFmt[hasAlpha], 2, (IDirect3DTexture8 **)&tex->m_04);
    } else {
        tex->m_2c = levels;
        tex->m_format = g_texFmt[hasAlpha];
        g_texResult = g_d3dDevice->CreateTexture(tex->m_width, tex->m_height, levels, 0, g_texFmt[hasAlpha], D3DPOOL_MANAGED, (IDirect3DTexture8 **)&tex->m_04);
    }

    if (FAILED(g_texResult))
        return 0;

    unsigned int numLevels = tex->m_04->GetLevelCount();
    D3DLOCKED_RECT lr;
    if (g_1008ba60) {
        tex->m_2c = numLevels;
        tex->m_format = g_texFmt[hasAlpha];
        unsigned int targetW = (unsigned int)tex->m_width >> tex->m_firstLevel;
        if (targetW < 1)
            targetW = 1;
        unsigned int targetH = (unsigned int)tex->m_height >> tex->m_firstLevel;
        if (targetH < 1)
            targetH = 1;
        while (img->m_width > targetW || img->m_height > targetH)
            PD8_DownsampleImage(img, img->m_width >> 1, img->m_height >> 1);

        for (unsigned int lvl = tex->m_firstLevel; lvl < (unsigned int)tex->m_2c; lvl++) {
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->LockRect(lvl, &lr, NULL, 0);
            if (FAILED(g_texResult))
                return 0;
            if (hasAlpha)
                PD8_FillMemPF_fromRGBA(&lr, img, g_texFmt[hasAlpha]);
            else
                PD8_FillMemPF_fromRGB(&lr, img, g_texFmt[0]);
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->UnlockRect(lvl);
            if (lvl + 1 < (unsigned int)tex->m_2c)
                PD8_DownsampleImage(img, img->m_width >> 1, img->m_height >> 1);
        }
    } else {
        for (unsigned int lvl = 0; lvl < numLevels; lvl++) {
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->LockRect(lvl, &lr, NULL, 0);
            if (FAILED(g_texResult))
                return 0;
            if (hasAlpha)
                PD8_FillMemPF_fromRGBA(&lr, img, g_texFmt[hasAlpha]);
            else
                PD8_FillMemPF_fromRGB(&lr, img, g_texFmt[0]);
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->UnlockRect(lvl);
            if (lvl + 1 < numLevels)
                PD8_DownsampleImage(img, img->m_width >> 1, img->m_height >> 1);
        }
    }
    return texIdx;
}

// STUB: PD3D8 0x10017670 free slot search is hand written asm; stack slot order
int PD8_CreateTexFromDDS(st_img_imageinfo *img, int mipmap, int origSlot)
{
    int texIdx;
    PD8_texture *tex;
    if (!origSlot) {
        PD8_texture **first = g_mtex;
        int slot;
        __asm {
            mov edx, first
            xor eax, eax
        next:
            add edx, 4
            cmp [edx], eax
            jne next
            sub edx, first
            shr edx, 2
            mov slot, edx
        }
        texIdx = slot;
        tex = g_mtex[texIdx] = (PD8_texture *)HeapAlloc(g_heap, 0, sizeof(PD8_texture));
        memset(tex, 0, sizeof(PD8_texture));
        tex->m_refs = 1;
        tex->m_width = img->m_width;
        tex->m_height = img->m_height;
        tex->m_firstLevel = 0;
        tex->m_38 = 1;
        tex->m_3c = 0;
        tex->m_bpp = img->m_bpp;
        if (mipmap)
            tex->m_flags |= 2;
        if (img->m_flags & 1)
            tex->m_flags |= 1;
    } else {
        tex = g_mtex[origSlot];
        texIdx = origSlot;
        if (tex->m_04) {
            tex->m_04->Release();
            tex->m_04 = NULL;
        }
    }

    unsigned int levels = 1;
    if (mipmap) {
        unsigned int minDim = ((unsigned int)tex->m_width < (unsigned int)tex->m_height) ? tex->m_width : tex->m_height;
        while (minDim > 4) {
            minDim >>= 1;
            levels++;
        }
        if (img->m_mipCount > 0 && img->m_mipCount < levels)
            levels = img->m_mipCount;
    }

    if (g_1008ba60) {
        if (!origSlot) {
            tex->m_2c = levels;
            tex->m_format = img->m_format;
            return texIdx;
        }
        g_texResult = g_d3dDevice->CreateTexture(img->m_width, img->m_height, levels, 0, img->m_format, 2, (IDirect3DTexture8 **)&tex->m_04);
    } else {
        tex->m_2c = levels;
        tex->m_format = img->m_format;
        g_texResult = g_d3dDevice->CreateTexture(tex->m_width, tex->m_height, levels, 0, img->m_format, D3DPOOL_MANAGED, (IDirect3DTexture8 **)&tex->m_04);
    }

    if (FAILED(g_texResult))
        return 0;

    unsigned int numLevels = tex->m_04->GetLevelCount();
    if (g_1008ba60) {
        if (!origSlot) {
            tex->m_2c = numLevels;
            tex->m_format = img->m_format;
        }
        const BYTE *src = img->m_data;
        origSlot = tex->m_firstLevel;
        for (; (unsigned int)origSlot < (unsigned int)tex->m_2c; origSlot++) {
            D3DLOCKED_RECT lr;
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->LockRect(origSlot - tex->m_firstLevel, &lr, NULL, 0);
            if (FAILED(g_texResult))
                return 0;
            unsigned int lw = (unsigned int)tex->m_width >> origSlot;
            if (!lw) lw = 1;
            unsigned int lh = (unsigned int)tex->m_height >> origSlot;
            if (!lh) lh = 1;
            unsigned int sz = (tex->m_bpp * lh * lw) >> 3;
            if (sz < img->m_bpp)
                sz = img->m_bpp;
            memcpy(lr.pBits, src, sz);
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->UnlockRect(origSlot - tex->m_firstLevel);
            src += sz;
        }
    } else {
        unsigned int sz = (img->m_height * img->m_width * img->m_bpp) >> 3;
        const BYTE *src = img->m_data;
        origSlot = 0;
        for (; (unsigned int)origSlot < numLevels; origSlot++) {
            D3DLOCKED_RECT lr;
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->LockRect(origSlot, &lr, NULL, 0);
            if (FAILED(g_texResult))
                return 0;
            if (sz < img->m_bpp)
                sz = img->m_bpp;
            memcpy(lr.pBits, src, sz);
            src += sz;
            g_texResult = ((IDirect3DTexture8 *)tex->m_04)->UnlockRect(origSlot);
            sz >>= 2;
        }
    }
    return texIdx;
}
