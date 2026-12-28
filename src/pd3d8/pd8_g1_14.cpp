// pd3d8.dll - material list management, texture collection, and texture streaming queue.

#include <stdio.h>
#include <string.h>
#include "driver.h"

static __forceinline int MATLIST_FindPos(char *name)
{
    if (g_numMaterials == 0)
        return 0;

    int lo = 0;
    int hi = g_numMaterials - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        switch (COM_TXT_strings_compare(name, g_matList[mid]->m_name)) {
        case -1:
            hi = mid - 1;
            break;
        case 0:
            return mid;
        case 1:
            lo = mid + 1;
            break;
        }
    }
    return lo;
}

// FUNCTION: PD3D8 0x100198e0
I3D_material *I3D_Driver::Vf043(I3D_material *src)
{
    I3D_material *found = Vf044(src);
    if (found) {
        found->m_refs++;
        return found;
    }

    I3D_material *m = (I3D_material *)HeapAlloc(g_heap, 0, sizeof(I3D_material));
    memset(m, 0, sizeof(I3D_material));
    m->m_00 = src->m_00;
    m->m_04 = src->m_04;
    strcpy(m->m_name, src->m_name);

    if (src->m_maps[0]) {
        m->m_maps[0] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[0]) + 1);
        strcpy(m->m_maps[0], src->m_maps[0]);
    }
    if (src->m_maps[3]) {
        m->m_maps[3] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[3]) + 1);
        strcpy(m->m_maps[3], src->m_maps[3]);
    }
    if (src->m_maps[1]) {
        m->m_maps[1] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[1]) + 1);
        strcpy(m->m_maps[1], src->m_maps[1]);
    }
    if (src->m_maps[2]) {
        m->m_maps[2] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[2]) + 1);
        strcpy(m->m_maps[2], src->m_maps[2]);
    }
    if (src->m_maps[4]) {
        m->m_maps[4] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[4]) + 1);
        strcpy(m->m_maps[4], src->m_maps[4]);
    }

    m->m_3c = src->m_3c;
    if (m->m_3c)
        LDT_AddRef(m->m_3c);

    m->m_tex = src->m_tex;
    if ((unsigned int)m->m_tex < 0xffffffff && (unsigned int)m->m_tex > 0)
        g_driver->Vf104(m->m_tex);

    m->m_48 = src->m_48;
    if (m->m_48 < 0xffffffff && m->m_48 > 0)
        g_driver->Vf104(m->m_48);

    m->m_44 = src->m_44;
    if (m->m_44 < 0xffffffff && m->m_44 > 0)
        g_driver->Vf104(m->m_44);

    m->m_50 = src->m_50;
    if (m->m_50 < 0xffffffff && m->m_50 > 0)
        g_driver->Vf104(m->m_50);

    m->m_54 = src->m_54;
    if (m->m_54 < 0xffffffff && m->m_54 > 0)
        g_driver->Vf104(m->m_54);

    m->m_4c = src->m_4c;
    if (m->m_4c < 0xffffffff && m->m_4c > 0)
        g_driver->Vf104(m->m_4c);

    m->m_58 = src->m_58;
    m->m_5c = src->m_5c;
    m->m_64 = src->m_64;
    m->m_60 = src->m_60;
    m->m_68 = src->m_68;
    m->m_6c = src->m_6c;
    m->m_70 = src->m_70;
    m->m_71 = src->m_71;
    m->m_refs = 1;

    if (g_numMaterials == 0x4000) {
        COM_message("I3D_Driver::MATLIST_AddMat failed");
    } else {
        int pos = MATLIST_FindPos(m->m_name);
        for (int i = g_numMaterials++; i > pos; i--)
            g_matList[i] = g_matList[i - 1];
        g_matList[pos] = m;
        _008 = 1;
    }

    return m;
}

// STUB: PD3D8 0x10019c70 branch/register layout in binary search + field comparison
I3D_material *I3D_Driver::Vf044(I3D_material *mat)
{
    if (g_numMaterials == 0)
        return NULL;

    int lo = 0;
    int hi = g_numMaterials - 1;
    int idx = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int cmp = COM_TXT_strings_compare(mat->m_name, g_matList[mid]->m_name);
        if (cmp == -1) {
            hi = mid - 1;
        } else if (cmp == 0) {
            idx = mid;
            break;
        } else if (cmp == 1) {
            lo = mid + 1;
        }
    }
    if (idx == -1)
        return NULL;

    while (idx > 0 && COM_TXT_strings_same(mat->m_name, g_matList[idx - 1]->m_name))
        idx--;

    while (idx < g_numMaterials) {
        I3D_material *c = g_matList[idx];
        if (!COM_TXT_strings_same(mat->m_name, c->m_name))
            return NULL;

        if (c->m_00 == mat->m_00
            && c->m_5c == mat->m_5c
            && c->m_04 == mat->m_04
            && COM_TXT_strings_same(c->m_name, mat->m_name))
        {
            if ((c->m_maps[0] != NULL) == (mat->m_maps[0] != NULL)
                && (c->m_maps[3] != NULL) == (mat->m_maps[3] != NULL))
            {
                if (!c->m_maps[0] || (COM_TXT_strings_same(c->m_maps[0], mat->m_maps[0]) && c->m_64 == mat->m_64)) {
                    if (!c->m_maps[3] || (COM_TXT_strings_same(c->m_maps[3], mat->m_maps[3]) && c->m_60 == mat->m_60)) {
                        if ((c->m_maps[1] != NULL) == (mat->m_maps[1] != NULL)
                            && (!c->m_maps[1] || COM_TXT_strings_same(c->m_maps[1], mat->m_maps[1])))
                        {
                            if ((c->m_maps[2] != NULL) == (mat->m_maps[2] != NULL)
                                && (!c->m_maps[2] || COM_TXT_strings_same(c->m_maps[2], mat->m_maps[2])))
                            {
                                if (c->m_3c == mat->m_3c
                                    && *(float *)&c->m_58 == *(float *)&mat->m_58
                                    && c->m_68 == mat->m_68
                                    && c->m_70 == mat->m_70
                                    && c->m_71 == mat->m_71
                                    && c->m_6c == mat->m_6c)
                                {
                                    return c;
                                }
                            }
                        }
                    }
                }
            }
        }
        idx++;
    }

    return NULL;
}

// STUB: PD3D8 0x10019ec0 register/float scheduling in material texture preloader
void I3D_Driver::Vf045()
{
    float pctScale = g_driver->Vf122() ? 30.0f : 90.0f;
    if (!_008)
        return;

    COM_INFW_Create();
    _008 = 0;

    int total = 0;
    int i;
    for (i = 0; i < g_numMaterials; i++) {
        I3D_material *m = g_matList[i];
        if (m->m_name[0] && (m->m_tex == 0 || m->m_tex == -1))
            total++;
        if (m->m_maps[0] && (m->m_48 == 0 || m->m_48 == 0xffffffff))
            total++;
        if (m->m_maps[1] && (m->m_50 == 0 || m->m_50 == 0xffffffff))
            total++;
        if (m->m_maps[2] && (m->m_54 == 0 || m->m_54 == 0xffffffff))
            total++;
        if (m->m_maps[3] && (m->m_44 == 0 || m->m_44 == 0xffffffff))
            total++;
        if (m->m_maps[4] && (m->m_4c == 0 || m->m_4c == 0xffffffff))
            total++;
        if (m->m_3c && m->m_4c == 0)
            total++;
    }

    if (total != 0) {
        int done = 0;
        int step = 0;
        for (i = 0; i < g_numMaterials; i++) {
            I3D_material *m = g_matList[i];
            if (m->m_name[0]) {
                if (m->m_tex == 0 || m->m_tex == -1) {
                    m->m_tex = Vf101(m->m_name, ((m->m_5c & 0x10) | 0x20) >> 4, 0);
                    done++;
                }
            } else {
                m->m_tex = 0;
            }
            if (m->m_maps[0] && (m->m_48 == 0 || m->m_48 == 0xffffffff)) {
                m->m_48 = Vf101(m->m_maps[0], 2, 0);
                done++;
            }
            if (m->m_maps[3] && (m->m_44 == 0 || m->m_44 == 0xffffffff)) {
                m->m_44 = Vf101(m->m_maps[3], 2, 0);
                done++;
            }
            if (m->m_maps[1] && (m->m_50 == 0 || m->m_50 == 0xffffffff)) {
                m->m_50 = Vf101(m->m_maps[1], 2, 0);
                done++;
            }
            if (m->m_maps[2] && (m->m_54 == 0 || m->m_54 == 0xffffffff)) {
                m->m_54 = Vf101(m->m_maps[2], 2, 0);
                done++;
            }
            if (m->m_maps[4] && (m->m_4c == 0 || m->m_4c == 0xffffffff)) {
                m->m_4c = Vf101(m->m_maps[4], 2, 0);
                done++;
            }
            if (++step == 2) {
                step = 0;
                COM_LDR_UpdPerc((float)done * pctScale / total + 10.0f);
                COM_LDR_DoRender(1);
            }
        }

        for (i = 0; i < g_numMaterials; i++) {
            I3D_material *m = g_matList[i];
            if (m->m_3c && m->m_4c == 0) {
                m->m_4c = PD8_GenerateLightmap((void *)m->m_3c, 0);
                done++;
            }
            if (++step == 2) {
                step = 0;
                COM_LDR_UpdPerc((float)done * pctScale / total + 10.0f);
                COM_LDR_DoRender(1);
            }
        }
    }

    COM_INFW_Release();
}

// STUB: PD3D8 0x1001a340 register allocation in material release and sorted removal
void I3D_material::Release()
{
    if (--m_refs != 0)
        return;

    if (m_tex != 0 && m_tex != -1)
        g_driver->TEX_Release(m_tex);
    if (m_48 != 0 && m_48 != 0xffffffff)
        g_driver->TEX_Release(m_48);
    if (m_44 != 0 && m_44 != 0xffffffff)
        g_driver->TEX_Release(m_44);
    if (m_50 != 0 && m_50 != 0xffffffff)
        g_driver->TEX_Release(m_50);
    if (m_54 != 0 && m_54 != 0xffffffff)
        g_driver->TEX_Release(m_54);

    if (m_maps[0]) { HeapFree(g_heap, 0, m_maps[0]); m_maps[0] = NULL; }
    if (m_maps[1]) { HeapFree(g_heap, 0, m_maps[1]); m_maps[1] = NULL; }
    if (m_maps[2]) { HeapFree(g_heap, 0, m_maps[2]); m_maps[2] = NULL; }
    if (m_maps[3]) { HeapFree(g_heap, 0, m_maps[3]); m_maps[3] = NULL; }
    if (m_maps[4]) { HeapFree(g_heap, 0, m_maps[4]); m_maps[4] = NULL; }

    if (m_4c != 0 && m_4c != 0xffffffff)
        g_driver->TEX_Release(m_4c);
    if (m_3c) {
        LDT_Release(m_3c);
        m_3c = 0;
    }

    if (g_numMaterials == 0) {
        COM_message("I3D_Driver::MATLIST_RemoveMat failed");
    } else {
        int lo = 0;
        int hi = g_numMaterials - 1;
        int idx;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int cmp = COM_TXT_strings_compare(m_name, g_matList[mid]->m_name);
            if (cmp == -1) {
                hi = mid - 1;
            } else if (cmp == 0) {
                idx = mid;
                goto found_name;
            } else if (cmp == 1) {
                lo = mid + 1;
            }
        }
        idx = lo;

    found_name:
        while (idx > 0 && COM_TXT_strings_same(m_name, g_matList[idx - 1]->m_name))
            idx--;

        int removed = 0;
        while (idx < g_numMaterials) {
            if (g_matList[idx] == this) {
                g_numMaterials--;
                for (int i = idx; i < g_numMaterials; i++)
                    g_matList[i] = g_matList[i + 1];
                removed = 1;
                break;
            }
            idx++;
        }
        if (!removed)
            COM_message("I3D_Driver::MATLIST_RemoveMat failed");
    }

    if (this)
        HeapFree(g_heap, 0, this);
}

// FUNCTION: PD3D8 0x1001a840
void I3D_Driver::Vf112(int a, int b, int c, int d)
{
    const BYTE *mask = (const BYTE *)a;
    int firstOnly = b;
    int keepDirs = c;
    int psdMode = d;

    CreateDirectoryA("Collect", NULL);
    unsigned long bufSize = 5000000;
    void *buf = HeapAlloc(g_heap, 0, bufSize);

    LG(3, g_1008ba6c);
    LG(3, "Copying textures");
    COM_INFW_Create();

    char *paths[64];
    int k;
    for (k = 0; k < 64; k++)
        paths[k] = (char *)HeapAlloc(g_heap, 0, 0x100);

    FILE *log;
    if (psdMode)
        log = fopen("collect\\psd_collect_info.txt", "wt");
    else
        log = fopen("collect\\tex_collect_info.txt", "wt");

    for (unsigned int i = 1; i < (unsigned int)g_10083388; i++) {
        if (mask && !mask[i])
            continue;
        if (!g_mtex[i] || !g_mtex[i]->m_name)
            continue;

        const char *name = g_mtex[i]->m_name;
        int hasDot = 0;
        for (int q = 0; name[q]; q++)
            if (name[q] == '.') {
                hasDot = 1;
                break;
            }
        if (hasDot)
            continue;

        Vf100((int)g_mtex[i]->m_name, (int)paths, 63, psdMode);
        if (paths[0][0] == '\0')
            fprintf(log, "Not found: %s\n", g_mtex[i]->m_name);

        for (unsigned int j = 0; paths[j][0] != '\0'; j++) {
            if (j == 0) {
                fprintf(log, "%s  ->  %s\n", g_mtex[i]->m_name, paths[0]);
            } else if (firstOnly) {
                fprintf(log, "       also found at %s\n", paths[j]);
                continue;
            } else {
                fprintf(log, "%d) %s  ->  %s\n", j + 1, g_mtex[i]->m_name, paths[j]);
            }

            char dst[0x100];
            char dir[0x100];
            if (keepDirs) {
                sprintf(dst, "Collect\\%s", paths[j]);
                strcpy(dir, dst);
                COM_TXT_CutFilename(dir);
                COM_CreateDirectory(dir);
            } else {
                strcpy(dir, paths[j]);
                COM_TXT_leave_filename(dir);
                sprintf(dst, "Collect\\%s", dir);
            }

            COM_INFW_SetText("Copying file %s to %s", paths[j], dst);
            unsigned long fsz = (unsigned long)BF_FileSize(paths[j]);
            if (fsz > bufSize) {
                bufSize = fsz;
                if (buf)
                    HeapFree(g_heap, 0, buf);
                buf = HeapAlloc(g_heap, 0, fsz);
            }

            void *fp = BF_FileOpen(paths[j], 0);
            BF_FileRead(fp, buf, fsz);
            BF_FileClose(fp);

            SetFileAttributesA(dst, FILE_ATTRIBUTE_NORMAL);
            FILE *out = fopen(dst, "wb");
            if (out) {
                fwrite(buf, 1, fsz, out);
                fclose(out);
            }
        }
    }

    COM_INFW_Release();
    fclose(log);
    if (buf)
        HeapFree(g_heap, 0, buf);
    for (k = 0; k < 64; k++) {
        if (paths[k]) {
            HeapFree(g_heap, 0, paths[k]);
            paths[k] = NULL;
        }
    }
    LG(3, "Copying all used textures end");
}

// STUB: PD3D8 0x1001b440 register allocation in texture streaming queue
void I3D_Driver::Vf119()
{
    unsigned int i = 1;
    unsigned int pendingCount = 0;

    for (; i < (unsigned int)g_10083388; i++) {
        if (g_mtex[i] && g_mtex[i]->m_38 == 1) {
            g_texPending[pendingCount++] = i;
            if (pendingCount >= 100) {
                Vf120();
                return;
            }
        }
    }

    int *p = g_texPending;
    int count = pendingCount;
    while (count--) {
        g_mtex[*p]->m_firstLevel = 0;

        for (i = 1; i < (unsigned int)g_10083388; i++) {
            PD8_texture *o = g_mtex[i];
            if (o && !o->m_38 && o->m_3c == g_mtex[*p]->m_3c) {
                if (o->m_firstLevel > g_mtex[*p]->m_firstLevel) {
                    if (o->m_firstLevel >= (unsigned int)g_mtex[*p]->m_2c) {
                        if ((unsigned int)g_mtex[*p]->m_2c > 1)
                            g_mtex[*p]->m_firstLevel = (unsigned int)g_mtex[*p]->m_2c - 1;
                        else
                            g_mtex[*p]->m_firstLevel = 0;
                    } else {
                        g_mtex[*p]->m_firstLevel = o->m_firstLevel;
                    }
                }
            }
        }
        p++;
    }

    unsigned int totalBytes = 0;
    for (i = 1; i < (unsigned int)g_10083388; i++) {
        PD8_texture *t = g_mtex[i];
        if (!t)
            continue;

        unsigned int sz = 0;
        for (unsigned int lvl = t->m_firstLevel; lvl < (unsigned int)t->m_2c; lvl++) {
            unsigned int w = (unsigned int)t->m_width >> lvl;
            if (!w)
                w = 1;
            unsigned int h = (unsigned int)t->m_height >> lvl;
            if (!h)
                h = 1;
            sz += (t->m_bpp * h * w) >> 3;
        }
        totalBytes += sz;
    }

    unsigned int budget = (unsigned int)((double)g_vidmemTotal * *(float *)&g_10036190);
    if (totalBytes <= budget) {
        p = g_texPending;
        count = pendingCount;
        while (count--) {
            Vf118(*p);
            if (!g_mtex[*p]->m_08)
                Vf117(*p);
            p++;
        }
    } else {
        p = g_texPending;
        count = pendingCount;
        while (count--) {
            g_mtex[*p]->m_firstLevel = 0;
            p++;
        }
        Vf120();
    }
}
