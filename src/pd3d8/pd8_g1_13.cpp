// pd3d8.dll - texture search, texdb lookup, IFL loader, alpha extraction, LCP & lightmap generation.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x10017a40 stack/loop register layout in texture file search
void I3D_Driver::Vf100(int a, int b, int c, int d)
{
    const char *mask = (const char *)a;
    char **outList = (char **)b;
    unsigned int maxCount = (unsigned int)c;
    int psdOnly = d;

    outList[0][0] = 0;
    unsigned int count = 0;
    s_BF_FindFile ff;
    char pat[0x12c];

    if (mask[0] == '\0') {
        BF_FindFileStop(&ff);
        outList[count][0] = 0;
        strcpy(g_texExts[0], "dds");
        return;
    }

    unsigned int numExts;
    if (psdOnly) {
        strcpy(g_texExts[0], "psd");
        numExts = 1;
    } else {
        numExts = 3;
    }

    unsigned int i;
    if (g_levelDir[0]) {
        if (g_subLevelDir[0]) {
            for (i = 0; i < numExts; i++) {
                sprintf(pat, "%s\\data\\%s\\tex\\%s.%s", g_levelDir, g_subLevelDir, mask, g_texExts[i]);
                char *found = BF_FindFirstFile(pat, 1, &ff);
                if (found) {
                    do {
                        strcpy(outList[count], found);
                        count++;
                        if (count == maxCount) {
                            BF_FindFileStop(&ff);
                            outList[count][0] = 0;
                            strcpy(g_texExts[0], "dds");
                            return;
                        }
                    } while ((found = BF_FindNextFile(&ff)) != NULL);
                }
            }
        }
        for (i = 0; i < numExts; i++) {
            sprintf(pat, "%s\\%s.%s", g_levelDir, mask, g_texExts[i]);
            char *found = BF_FindFirstFile(pat, 1, &ff);
            if (found) {
                do {
                    strcpy(outList[count], found);
                    count++;
                    if (count == maxCount) {
                        BF_FindFileStop(&ff);
                        outList[count][0] = 0;
                        strcpy(g_texExts[0], "dds");
                        return;
                    }
                } while ((found = BF_FindNextFile(&ff)) != NULL);
            }
        }
    }

    for (i = 0; i < numExts; i++) {
        sprintf(pat, "g\\%s.%s", mask, g_texExts[i]);
        char *found = BF_FindFirstFile(pat, 1, &ff);
        if (found) {
            do {
                strcpy(outList[count], found);
                count++;
                if (count == maxCount) {
                    BF_FindFileStop(&ff);
                    outList[count][0] = 0;
                    strcpy(g_texExts[0], "dds");
                    return;
                }
            } while ((found = BF_FindNextFile(&ff)) != NULL);
        }
    }

    outList[count][0] = 0;
    strcpy(g_texExts[0], "dds");
}

// FUNCTION: PD3D8 0x10017d60
int I3D_Driver::Vf129(const char *name, char *path)
{
    char buf[0x12c];
    PD8_texdir *dirs[64];
    PD8_texdb *dbs[64];

    strcpy(buf, name);
    COM_TXT_ConvertToSmallCaseString(buf);

    unsigned int foundCount = 0;
    unsigned int i;
    for (i = 0; i < g_numTexdbs; i++) {
        dirs[foundCount] = g_texdbs[i]->FindDir(buf, 0);
        if (dirs[foundCount]) {
            dbs[foundCount] = g_texdbs[i];
            foundCount++;
        }
    }

    if (!foundCount)
        return 0;

    for (unsigned int pass = 0; pass < 3; pass++) {
        for (i = 0; i < foundCount; i++) {
            switch (pass) {
            case 0:
                if (g_levelDir[0]) {
                    strcpy(buf, g_levelDir);
                    COM_TXT_leave_filename(buf);
                    COM_TXT_ConvertToSmallCaseString(buf);
                    int lvl = dbs[i]->AddName(buf, 0);
                    if (lvl != -1 && g_subLevelDir[0]) {
                        strcpy(buf, g_subLevelDir);
                        COM_TXT_ConvertToSmallCaseString(buf);
                        int sub = dbs[i]->AddName(buf, 0);
                        if (sub != -1) {
                            for (unsigned int ext = 0; ext < 3; ext++) {
                                const char *e = dirs[i]->FindEntry(lvl, sub, ext);
                                if (e) {
                                    strcpy(path, e);
                                    return 1;
                                }
                            }
                        }
                    }
                }
                break;
            case 1:
                if (g_levelDir[0]) {
                    strcpy(buf, g_levelDir);
                    COM_TXT_leave_filename(buf);
                    COM_TXT_ConvertToSmallCaseString(buf);
                    int lvl = dbs[i]->AddName(buf, 0);
                    if (lvl != -1) {
                        for (unsigned int ext = 0; ext < 3; ext++) {
                            const char *e = dirs[i]->FindEntry(lvl, -1, ext);
                            if (e) {
                                strcpy(path, e);
                                return 1;
                            }
                        }
                    }
                }
                break;
            case 2:
                for (unsigned int ext = 0; ext < 3; ext++) {
                    const char *e = dirs[i]->FindEntry(-1, -1, ext);
                    if (e) {
                        strcpy(path, e);
                        return 1;
                    }
                }
                break;
            }
        }
    }

    return 0;
}

// FUNCTION: PD3D8 0x10018110
int TEX_FindFile(const char *name, char *path)
{
    if (name[0] == '\0')
        return 0;

    s_BF_FindFile ff;
    char pat[0x12c];

    if (g_levelDir[0]) {
        if (g_subLevelDir[0]) {
            sprintf(pat, "%s\\data\\%s\\tex\\%s", g_levelDir, g_subLevelDir, name);
            char *f = BF_FindFirstFile(pat, 1, &ff);
            if (f) {
                strcpy(path, f);
                BF_FindFileStop(&ff);
                return 1;
            }
        }
        sprintf(pat, "%s\\%s", g_levelDir, name);
        char *f = BF_FindFirstFile(pat, 1, &ff);
        if (f) {
            strcpy(path, f);
            BF_FindFileStop(&ff);
            return 1;
        }
    }

    sprintf(pat, "g\\%s", name);
    char *f = BF_FindFirstFile(pat, 1, &ff);
    if (f) {
        strcpy(path, f);
        BF_FindFileStop(&ff);
        return 1;
    }

    return 0;
}

// FUNCTION: PD3D8 0x10018260
int PD8_LoadIFL(const char *name, int flags, int origSlot)
{
    char path[0x100];
    if (!TEX_FindFile(name + 1, path)) {
        LG(2, "Ifl not found: %s", name);
        return 0;
    }

    void *fp = BF_FileOpen(path, 0);
    unsigned long sz = (unsigned long)BF_FileSize(fp);
    char *buf = (char *)HeapAlloc(g_heap, 0, sz);
    BF_FileRead(fp, buf, sz);
    BF_FileClose(fp);

    LG(3, "Reading IFL: %s", path);

    int frames[128];
    float durs[128];
    char line[0x100];
    float interval = 0.05f;
    unsigned int count = 0;
    unsigned int pos = 0;

    while (pos < sz) {
        unsigned int len = 0;
        while (pos < sz && buf[pos] < '!')
            pos++;
        while (pos < sz && buf[pos] != '\r') {
            line[len] = buf[pos++];
            len++;
        }
        line[len] = '\0';

        if (line[0] == '#') {
            if (COM_TXT_strings_same_len(line, "#interval", 9)) {
                interval = (float)atof(line + 10);
                if (interval < 0.001f)
                    interval = 0.001f;
                LG(3, "Interval set: %2.3f", (double)interval);
            }
        } else if (line[0] != '\0') {
            COM_TXT_CutFilenameExtension(line);
            COM_TXT_ConvertToSmallCaseString(line);
            frames[count] = g_driver->Vf101(line, 2, 0);
            durs[count] = interval;
            count++;
        }
    }

    PD8_texture *tex;
    if (!origSlot) {
        PD8_texture **first = g_mtex;
        int free;
        __asm {
            mov edx, first
            xor eax, eax
        next:
            add edx, 4
            cmp [edx], eax
            jne next
            sub edx, first
            shr edx, 2
            mov free, edx
        }
        int slot = free;
        origSlot = slot;
        if ((unsigned int)slot >= (unsigned int)g_10083388)
            g_10083388 = slot + 1;
        tex = g_mtex[slot] = (PD8_texture *)HeapAlloc(g_heap, 0, sizeof(PD8_texture));
        memset(tex, 0, sizeof(PD8_texture));
        tex->m_refs = 1;
        tex->m_name = (char *)HeapAlloc(g_heap, 0, strlen(name) + 1);
        strcpy(tex->m_name, name);
    } else {
        if (origSlot == 11) {
            COM_EXCP_SetProc(0, 12345);
            COM_EXCP_SetTxtProc(2, "a sakra");
            *(int *)0 = 0;
        }
        tex = g_mtex[origSlot];
        if (tex->m_anim) {
            tex->m_anim->Release();
            tex->m_anim = NULL;
        }
    }

    tex->m_anim = (PD8_texAnim *)HeapAlloc(g_heap, 0, sizeof(PD8_texAnim));
    memset(tex->m_anim, 0, sizeof(PD8_texAnim));
    tex->m_anim->m_count = count;
    tex->m_anim->m_cur = 0;
    tex->m_anim->m_time = 0.0f;
    tex->m_anim->m_durations = (float *)HeapAlloc(g_heap, 0, count * 4);
    memcpy(tex->m_anim->m_durations, durs, count * 4);
    tex->m_anim->m_frames = (int *)HeapAlloc(g_heap, 0, count * 4);
    memcpy(tex->m_anim->m_frames, frames, count * 4);

    if (buf)
        HeapFree(g_heap, 0, buf);
    return origSlot;
}

static __forceinline int TEX_HasAlphaFormat(int fmt)
{
    switch (fmt) {
    case 20:
    case 22:
    case 23:
    case 24:
    case 30:
        return 0;
    }
    return 1;
}

static __forceinline void TEX_ExtractAlpha_A1R5G5B5(const void *bits, int pitch, unsigned int w, unsigned int h, BYTE *dst)
{
    for (unsigned int y = 0; y < h; y++) {
        const WORD *src = (const WORD *)((const BYTE *)bits + y * pitch);
        for (unsigned int x = 0; x < w; x++) {
            unsigned int al = src[x] >> 15;
            al = (al == 1) ? 0xff : (al << 7);
            *dst++ = (BYTE)al;
        }
    }
}

static __forceinline void TEX_ExtractAlpha_A4R4G4B4(const void *bits, int pitch, unsigned int w, unsigned int h, BYTE *dst)
{
    for (unsigned int y = 0; y < h; y++) {
        const WORD *src = (const WORD *)((const BYTE *)bits + y * pitch);
        for (unsigned int x = 0; x < w; x++) {
            unsigned int al = src[x] >> 12;
            al = (al == 0xf) ? 0xff : (al << 4);
            *dst++ = (BYTE)al;
        }
    }
}

static __forceinline void TEX_ExtractAlpha_A8R3G3B2(const void *bits, int pitch, unsigned int w, unsigned int h, BYTE *dst)
{
    for (unsigned int y = 0; y < h; y++) {
        const WORD *src = (const WORD *)((const BYTE *)bits + y * pitch);
        for (unsigned int x = 0; x < w; x++) {
            unsigned int al = src[x] >> 8;
            al = (al == 0xff) ? 0xff : (al << 7);
            *dst++ = (BYTE)al;
        }
    }
}

static __forceinline void TEX_ExtractAlpha_A8R8G8B8(const void *bits, int pitch, unsigned int w, unsigned int h, BYTE *dst)
{
    for (unsigned int y = 0; y < h; y++) {
        const DWORD *src = (const DWORD *)((const BYTE *)bits + y * pitch);
        for (unsigned int x = 0; x < w; x++) {
            *dst++ = (BYTE)(src[x] >> 24);
        }
    }
}

// STUB: PD3D8 0x10018fd0 switch jump table / pixel loop register layout
int I3D_Driver::Vf106(int a, int b)
{
    I3D_material *mat = (I3D_material *)a;

    if (!mat || !mat->m_04)
        return 0;

    PD8_texture *tex = g_mtex[mat->m_tex];
    if (!tex)
        return 0;
    if (tex->m_anim)
        tex = g_mtex[tex->m_anim->m_frames[0]];

    IDirect3DTexture8 *d3dTex;
    if (tex && ((d3dTex = (IDirect3DTexture8 *)tex->m_04) != NULL || (d3dTex = tex->m_08) != NULL)) {
        D3DSURFACE_DESC desc;
        D3DSURFACE_DESC *pdesc = &desc;
        memset(pdesc, 0, sizeof(desc));
        g_texResult = d3dTex->GetLevelDesc(0, pdesc);
        if (FAILED(g_texResult))
            return 0;

        if (!TEX_HasAlphaFormat((int)desc.Format))
            return 0;

        BYTE *outAlpha = (BYTE *)b;
        if (!outAlpha)
            return 1;

        D3DLOCKED_RECT lr;
        g_texResult = d3dTex->LockRect(0, &lr, NULL, D3DLOCK_READONLY);
        if (FAILED(g_texResult))
            return 0;

        int ok;
        switch ((int)desc.Format) {
        case 25:
            TEX_ExtractAlpha_A1R5G5B5(lr.pBits, lr.Pitch, tex->m_width, tex->m_height, outAlpha);
            ok = 1;
            break;
        case 26:
            TEX_ExtractAlpha_A4R4G4B4(lr.pBits, lr.Pitch, tex->m_width, tex->m_height, outAlpha);
            ok = 1;
            break;
        case 29:
            TEX_ExtractAlpha_A8R3G3B2(lr.pBits, lr.Pitch, tex->m_width, tex->m_height, outAlpha);
            ok = 1;
            break;
        case 21:
            TEX_ExtractAlpha_A8R8G8B8(lr.pBits, lr.Pitch, tex->m_width, tex->m_height, outAlpha);
            ok = 1;
            break;
        case 0x31545844:
        case 0x32545844:
        case 0x33545844:
        case 0x34545844:
        case 0x35545844: {
            DWORD *tmp = (DWORD *)HeapAlloc(g_heap, 0, tex->m_width * tex->m_height * 4);
            if (COM_DXTN_DeCompressData(lr.pBits, tex->m_width, tex->m_height, tmp, desc.Format)) {
                TEX_ExtractAlpha_A8R8G8B8(tmp, tex->m_width * 4, tex->m_width, tex->m_height, outAlpha);
                ok = 1;
            } else {
                ok = 0;
            }
            if (tmp)
                HeapFree(g_heap, 0, tmp);
            break;
        }
        default:
            ok = 0;
            break;
        }

        g_texResult = d3dTex->UnlockRect(0);
        return ok;
    }

    LG(1, "I3D_Driver::TEX_GetAlpha 001");
    return 0;
}

// STUB: PD3D8 0x10019490 local slot reuse / register scheduling in LCP loader
int PD8_LCP_Load(const char *path, st_img_imageinfo *img)
{
    void *fp = BF_FileOpen((char *)path, 0, 0);
    if (!fp)
        return 0;

    unsigned long v;
    BF_FileRead(fp, &v, 4);
    switch (v) {
    case 1:
        break;
    default:
        COM_message("PD8_LCP_Load() : wrong version");
        BF_FileClose(fp);
        return 0;
    }

    BF_FileRead(fp, &v, 4);
    if (img->m_width != v)
        goto fail;

    BF_FileRead(fp, &v, 4);
    if (img->m_height != v) {
    fail:
        BF_FileClose(fp);
        return 0;
    }

    BF_FileRead(fp, &img->m_dataSize, 4);
    BF_FileRead(fp, &img->m_bpp, 4);
    img->m_format = 0x31545844;
    img->m_data = (BYTE *)HeapAlloc(g_heap, 0, img->m_dataSize);
    BF_FileRead(fp, img->m_data, img->m_dataSize);
    BF_FileClose(fp);
    return 1;
}

// STUB: PD3D8 0x10019580 stack/register scheduling in lightmap generation
int PD8_GenerateLightmap(void *lightmap, int tex)
{
    COM_INFW_SetText("Generating lightmap %08x", lightmap);
    char msg[0x80];
    sprintf(msg, "Generating lightmap : %08x", lightmap);
    COM_LDR_UpdTxt(msg);

    if (!tex) {
        for (unsigned int i = 1; i < (unsigned int)g_10083388; i++) {
            if (g_mtex[i] && g_mtex[i]->m_lightmap == lightmap) {
                g_driver->Vf104(i);
                return i;
            }
        }
    }

    st_img_imageinfo img;
    memset(&img, 0, sizeof(img));

    unsigned long id1, id2;
    unsigned __int64 id3;
    LDT_GetLMapIDs((unsigned long)lightmap, &id1, &id2, &id3);
    LDT_GetMetrics((unsigned long)lightmap, (unsigned long *)&img.m_width, (unsigned long *)&img.m_height);

    char lcpPath[0x100];
    sprintf(lcpPath, "%s\\data\\%s\\ldt\\%x%x%x%x.lcp", g_levelDir, g_subLevelDir, id2,
            (unsigned long)(id3 >> 32), (unsigned long)id3, id1);

    int slot;
    if (!(g_texInitFlags & 4) && (g_1008317c & 1) && PD8_LCP_Load(lcpPath, &img)) {
        slot = PD8_CreateTexFromDDS(&img, 0, tex);
    } else {
        img.m_dataSize = img.m_width * img.m_height * 4;
        img.m_bpp = 4;
        img.m_data = (BYTE *)HeapAlloc(g_heap, 0, img.m_dataSize);
        memset(img.m_data, 0, img.m_dataSize);

        void *engData = LDT_GetEngData((unsigned long)lightmap);
        unsigned long flag = (~(*(unsigned long *)((BYTE *)engData + 4)) >> 8) & 1;
        s_lig_scene_lighting lighting;
        g_driver->Vf196((int)engData, (int)&lighting);
        LDT_Render((unsigned long)lightmap, img.m_data, img.m_width * 4, flag, &lighting);

        int compressed = 0;
        if (!(g_texInitFlags & 4) && (g_1008317c & 1)) {
            unsigned long compSize = img.m_width * img.m_height;
            BYTE *comp = (BYTE *)HeapAlloc(g_heap, 0, compSize);
            if (COM_DXTN_CompressData(img.m_data, img.m_width, img.m_height, comp, &compSize, 0x31545844)) {
                if (img.m_data)
                    HeapFree(g_heap, 0, img.m_data);
                img.m_dataSize = compSize;
                img.m_data = comp;
                img.m_format = 0x31545844;
                img.m_bpp = 4;
                compressed = 1;
            } else {
                if (comp)
                    HeapFree(g_heap, 0, comp);
            }
        }

        if (compressed) {
            slot = PD8_CreateTexFromDDS(&img, 0, tex);
        } else {
            unsigned int npix = img.m_width * img.m_height;
            unsigned int rgbSize = npix * 3;
            BYTE *rgb = (BYTE *)HeapAlloc(g_heap, 0, rgbSize);
            BYTE *dst = rgb;
            const BYTE *src = img.m_data;
            for (unsigned int p = 0; p < npix; p++) {
                *(WORD *)dst = *(const WORD *)src;
                dst[2] = src[2];
                dst += 3;
                src += 4;
            }
            if (img.m_data)
                HeapFree(g_heap, 0, img.m_data);
            img.m_data = rgb;
            img.m_dataSize = rgbSize;
            img.m_bpp = 3;
            slot = PD8_CreateTexFromImg(&img, 1, tex);
        }
    }

    g_mtex[slot]->m_name = NULL;
    g_mtex[slot]->m_lightmap = lightmap;
    if ((unsigned int)slot >= (unsigned int)g_10083388)
        g_10083388 = slot + 1;

    if (img.m_data) {
        HeapFree(g_heap, 0, img.m_data);
        img.m_data = NULL;
    }

    PD8_Nop();
    return slot;
}
