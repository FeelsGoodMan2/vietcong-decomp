// pd3d8.dll - texture database (TEXdir / TEXdb), TexDB builder, and DirectDraw vidmem query.

#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x1001b8a0 register allocation in TEXdir entry append
void PD8_texdir::AddEntry(const char *path, int level, int sublevel)
{
    PD8_texentry *newArr = (PD8_texentry *)HeapAlloc(g_heap, 0, (m_numEntries + 1) * sizeof(PD8_texentry));
    if (m_numEntries) {
        memcpy(newArr, m_entries, m_numEntries * sizeof(PD8_texentry));
        if (m_entries)
            HeapFree(g_heap, 0, m_entries);
    }
    m_entries = newArr;
    PD8_texentry *e = &newArr[m_numEntries];
    m_numEntries++;

    int len = strlen(path);
    e->name = (char *)HeapAlloc(g_heap, 0, len + 1);
    memcpy(e->name, path, len + 1);
    COM_TXT_ConvertToSmallCaseString(e->name);
    e->m_04 = level;
    e->m_08 = sublevel;

    char *ext = e->name + len - 3;
    int i;
    for (i = 0; i < 3; i++) {
        if (COM_TXT_strings_same(ext, g_texExts[i])) {
            e->m_0c = i;
            break;
        }
    }
    if (i == 3) {
        m_numEntries--;
        if (e->name) {
            HeapFree(g_heap, 0, e->name);
            e->name = NULL;
        }
    }
}

// FUNCTION: PD3D8 0x1001b9c0
void PD8_texdir::Write(FILE *fp)
{
    fwrite_safe(&m_nameLen, 1, 4, fp);
    fwrite_safe(m_name, 1, m_nameLen + 1, fp);
    fwrite_safe(&m_numEntries, 1, 4, fp);
    for (unsigned int i = 0; i < m_numEntries; i++) {
        int len = strlen(m_entries[i].name);
        fwrite_safe(&len, 1, 4, fp);
        fwrite_safe(m_entries[i].name, 1, len + 1, fp);
        fwrite_safe(&m_entries[i].m_04, 1, 4, fp);
        fwrite_safe(&m_entries[i].m_08, 1, 4, fp);
        fwrite_safe(&m_entries[i].m_0c, 1, 4, fp);
    }
}

// FUNCTION: PD3D8 0x1001baa0
void PD8_texdir::Read(void *file)
{
    BF_FileRead(file, &m_nameLen, 4);
    m_name = (char *)HeapAlloc(g_heap, 0, m_nameLen + 1);
    BF_FileRead(file, m_name, m_nameLen + 1);
    BF_FileRead(file, &m_numEntries, 4);
    m_entries = (PD8_texentry *)HeapAlloc(g_heap, 0, m_numEntries * sizeof(PD8_texentry));
    for (unsigned int i = 0; i < m_numEntries; i++) {
        int len;
        BF_FileRead(file, &len, 4);
        m_entries[i].name = (char *)HeapAlloc(g_heap, 0, len + 1);
        BF_FileRead(file, m_entries[i].name, len + 1);
        BF_FileRead(file, &m_entries[i].m_04, 4);
        BF_FileRead(file, &m_entries[i].m_08, 4);
        BF_FileRead(file, &m_entries[i].m_0c, 4);
    }
}

static inline int CompareNames(const char *a, int la, const char *b, int lb)
{
    if (la < lb)
        return -1;
    if (la > lb)
        return 1;
    for (la--, lb--; la >= 0 && lb >= 0; la--, lb--) {
        if (toupper(a[la]) < toupper(b[lb]))
            return -1;
        if (toupper(a[la]) > toupper(b[lb]))
            return 1;
    }
    return 0;
}

// FUNCTION: PD3D8 0x1001bb90
int PD8_texdb::AddName(const char *name, int insert)
{
    int len = strlen(name);
    int lo = 0;
    if (m_numNames) {
        int hi = m_numNames - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            int c = CompareNames(name, len, m_names[mid], m_nameLens[mid]);
            if (c < 0)
                hi = mid - 1;
            else if (c > 0)
                lo = mid + 1;
            else
                return mid;
        }
    }
    if (insert) {
        for (unsigned int d = 0; d < m_numDirs; d++) {
            for (unsigned int e = 0; e < m_dirs[d].m_numEntries; e++) {
                if (m_dirs[d].m_entries[e].m_04 != -1 && (unsigned int)m_dirs[d].m_entries[e].m_04 >= (unsigned int)lo)
                    m_dirs[d].m_entries[e].m_04++;
                if (m_dirs[d].m_entries[e].m_08 != -1 && (unsigned int)m_dirs[d].m_entries[e].m_08 >= (unsigned int)lo)
                    m_dirs[d].m_entries[e].m_08++;
            }
        }
        for (int k = m_numNames; k > lo; k--) {
            m_names[k] = m_names[k - 1];
            m_nameLens[k] = m_nameLens[k - 1];
        }
        m_numNames++;
        m_names[lo] = (char *)HeapAlloc(g_heap, 0, len + 1);
        strcpy(m_names[lo], name);
        m_nameLens[lo] = len;
        return lo;
    }
    return -1;
}

// FUNCTION: PD3D8 0x1001bdb0
PD8_texdir *PD8_texdb::FindDir(const char *name, int *pos)
{
    if (!m_numDirs) {
        if (pos)
            *pos = 0;
        return NULL;
    }
    int len = strlen(name);
    int lo = 0;
    int hi = m_numDirs - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        int c = CompareNames(name, len, m_dirs[mid].m_name, m_dirs[mid].m_nameLen);
        if (c < 0)
            hi = mid - 1;
        else if (c > 0)
            lo = mid + 1;
        else
            return &m_dirs[mid];
    }
    if (pos)
        *pos = lo;
    return NULL;
}

// FUNCTION: PD3D8 0x1001bef0
void PD8_texdb::AddFile(const char *path, int level, int sublevel)
{
    char key[0x100];
    strcpy(key, path);
    COM_TXT_leave_filename(key);
    COM_TXT_CutFilenameExtension(key);
    COM_TXT_ConvertToSmallCaseString(key);

    int pos;
    PD8_texdir *dir = FindDir(key, &pos);
    if (!dir) {
        if (m_numDirs == m_maxDirs) {
            m_maxDirs += 500;
            PD8_texdir *newDirs = (PD8_texdir *)HeapAlloc(g_heap, 0, m_maxDirs * sizeof(PD8_texdir));
            memcpy(newDirs, m_dirs, m_numDirs * sizeof(PD8_texdir));
            if (m_dirs)
                HeapFree(g_heap, 0, m_dirs);
            m_dirs = newDirs;
        }
        for (unsigned int i = m_numDirs; i > (unsigned int)pos; i--)
            m_dirs[i] = m_dirs[i - 1];
        m_numDirs++;
        dir = &m_dirs[pos];
        dir->m_nameLen = strlen(key);
        dir->m_name = (char *)HeapAlloc(g_heap, 0, dir->m_nameLen + 1);
        memcpy(dir->m_name, key, dir->m_nameLen + 1);
        dir->m_entries = NULL;
        dir->m_numEntries = 0;
    }

    dir->AddEntry(path, level, sublevel);
}

// FUNCTION: PD3D8 0x1001c070
void PD8_texdb::AddPath(const char *path)
{
    LG(3, (char *)path);

    char parts[5][0x80];
    for (int p = 0; p < 5; p++)
        parts[p][0] = '\0';

    unsigned int col = 0;
    unsigned int seg = 0;
    const char *s = path;

    while (*s && seg < 5) {
        if (*s != '\\') {
            parts[seg][col] = *s;
            col++;
        } else {
            parts[seg][col] = '\0';
            COM_TXT_ConvertToSmallCaseString(parts[seg]);
            col = 0;
            seg++;
        }
        s++;
    }

    if (seg < 5)
        parts[seg][col] = '\0';

    if (COM_TXT_strings_same(parts[0], "levels")) {
        if (COM_TXT_strings_same(parts[2], "data") &&
            COM_TXT_strings_same(parts[4], "tex")) {
            int lvl = AddName(parts[1], 1);
            int sub = AddName(parts[3], 1);
            AddFile(path, lvl, sub);
        } else if (COM_TXT_strings_same(parts[2], "objects") ||
                   COM_TXT_strings_same(parts[2], "tex")) {
            int lvl = AddName(parts[1], 1);
            AddFile(path, lvl, -1);
        } else {
            LG(3, "Texture in wrong directory: %s", path);
        }
    } else {
        AddFile(path, -1, -1);
    }
}

// FUNCTION: PD3D8 0x1001c230
void PD8_texdb::Close()
{
    unsigned int i;
    for (i = 0; i < m_numNames; i++) {
        if (m_names[i]) {
            HeapFree(g_heap, 0, m_names[i]);
            m_names[i] = NULL;
        }
    }
    m_numNames = 0;
    for (i = 0; i < m_numDirs; i++) {
        PD8_texdir *dir = &m_dirs[i];
        for (unsigned int e = 0; e < dir->m_numEntries; e++) {
            if (dir->m_entries[e].name)
                HeapFree(g_heap, 0, dir->m_entries[e].name);
        }
        if (dir->m_entries) {
            HeapFree(g_heap, 0, dir->m_entries);
            dir->m_entries = NULL;
        }
        dir->m_numEntries = 0;
        if (dir->m_name) {
            HeapFree(g_heap, 0, dir->m_name);
            dir->m_name = NULL;
        }
    }
    if (m_dirs) {
        HeapFree(g_heap, 0, m_dirs);
        m_dirs = NULL;
    }
    m_numDirs = 0;
    m_maxDirs = 0;
}

// FUNCTION: PD3D8 0x1001c330
int PD8_texdb::Open(const char *name)
{
    if (!BF_FileExist((char *)name))
        return 0;
    void *file = BF_FileOpen((char *)name, 0);
    unsigned int i;
    BF_FileRead(file, &i, 4);
    if (i != 1) {
        LG(3, "s_TEXdb::Load() - obsolete format");
        BF_FileClose(file);
        return 0;
    }
    BF_FileRead(file, &m_numNames, 4);
    for (i = 0; i < m_numNames; i++) {
        BF_FileRead(file, &m_nameLens[i], 4);
        m_names[i] = (char *)HeapAlloc(g_heap, 0, m_nameLens[i] + 1);
        BF_FileRead(file, m_names[i], m_nameLens[i] + 1);
    }
    BF_FileRead(file, &m_numDirs, 4);
    m_maxDirs = m_numDirs;
    m_dirs = (PD8_texdir *)HeapAlloc(g_heap, 0, m_numDirs * sizeof(PD8_texdir));
    for (i = 0; i < m_numDirs; i++)
        m_dirs[i].Read(file);
    BF_FileClose(file);
    return 1;
}

// FUNCTION: PD3D8 0x1001c470
void PD8_texdb::Save(const char *name)
{
    SetFileAttributesA(name, FILE_ATTRIBUTE_NORMAL);
    FILE *fp = fopen_safe(name, "wb");
    unsigned int i = 1;
    fwrite_safe(&i, 1, 4, fp);
    fwrite_safe(&m_numNames, 1, 4, fp);
    for (i = 0; i < m_numNames; i++) {
        fwrite_safe(&m_nameLens[i], 1, 4, fp);
        fwrite_safe(m_names[i], 1, m_nameLens[i] + 1, fp);
    }
    fwrite_safe(&m_numDirs, 1, 4, fp);
    for (i = 0; i < m_numDirs; i++)
        m_dirs[i].Write(fp);
    fclose_safe(fp);
}

// STUB: PD3D8 0x1001c550 loop/register scheduling in TexDB builder
void I3D_Driver::Vf126(int a, int b, int c)
{
    const char *outFile = (const char *)a;
    int checkLoose = b;
    const char *dirPrefix = (const char *)c;

    COM_INFW_Create();
    COM_INFW_SetText("Building TexDB");
    Vf128();

    PD8_texdb *db = (PD8_texdb *)HeapAlloc(g_heap, 0, sizeof(PD8_texdb));
    g_texdbs[g_numTexdbs] = db;
    memset(db, 0, sizeof(PD8_texdb));
    g_numTexdbs++;

    for (int e = 0; e < 3; e++) {
        char pat[0x100];
        s_BF_FindFile ff;

        if (dirPrefix)
            sprintf(pat, "%s\\*.%s", dirPrefix, g_texExts[e]);
        else
            sprintf(pat, "levels\\*.%s", g_texExts[e]);

        char *found = BF_FindFirstFile(pat, 1, &ff);
        if (found) {
            do {
                if (checkLoose) {
                    void *fp = BF_FileOpen(found, 0);
                    s_BF_BF info;
                    if (BF_GetFileInfo(fp, &info) && info.m_00 == fp)
                        db->AddPath(found);
                    BF_FileClose(fp);
                } else {
                    db->AddPath(found);
                }
            } while ((found = BF_FindNextFile(&ff)) != NULL);
        }

        if (!dirPrefix) {
            sprintf(pat, "g\\*.%s", g_texExts[e]);
            found = BF_FindFirstFile(pat, 1, &ff);
            if (found) {
                do {
                    if (checkLoose) {
                        void *fp = BF_FileOpen(found, 0);
                        s_BF_BF info;
                        if (BF_GetFileInfo(fp, &info) && info.m_00 == fp)
                            db->AddPath(found);
                        BF_FileClose(fp);
                    } else {
                        db->AddPath(found);
                    }
                } while ((found = BF_FindNextFile(&ff)) != NULL);
            }
        }
    }

    db->Save(outFile);
    COM_INFW_Release();
}

struct DDSCAPS2_min {
    DWORD dwCaps;
    DWORD dwCaps2;
    DWORD dwCaps3;
    DWORD dwCaps4;
};

struct IDirectDraw7_min {
    virtual HRESULT __stdcall QueryInterface(const IID &, void **) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall Stub03() = 0;
    virtual HRESULT __stdcall Stub04() = 0;
    virtual HRESULT __stdcall Stub05() = 0;
    virtual HRESULT __stdcall Stub06() = 0;
    virtual HRESULT __stdcall Stub07() = 0;
    virtual HRESULT __stdcall Stub08() = 0;
    virtual HRESULT __stdcall Stub09() = 0;
    virtual HRESULT __stdcall Stub10() = 0;
    virtual HRESULT __stdcall Stub11() = 0;
    virtual HRESULT __stdcall Stub12() = 0;
    virtual HRESULT __stdcall Stub13() = 0;
    virtual HRESULT __stdcall Stub14() = 0;
    virtual HRESULT __stdcall Stub15() = 0;
    virtual HRESULT __stdcall Stub16() = 0;
    virtual HRESULT __stdcall Stub17() = 0;
    virtual HRESULT __stdcall Stub18() = 0;
    virtual HRESULT __stdcall Stub19() = 0;
    virtual HRESULT __stdcall Stub20() = 0;
    virtual HRESULT __stdcall Stub21() = 0;
    virtual HRESULT __stdcall Stub22() = 0;
    virtual HRESULT __stdcall GetAvailableVidMem(DDSCAPS2_min *caps, DWORD *total, DWORD *avail) = 0;
};

static const GUID IID_IDirectDraw7_local = {
    0x15e65ec0, 0x3b9c, 0x11d2, { 0xb9, 0x2f, 0x00, 0x60, 0x97, 0x97, 0xea, 0x5b }
};

// STUB: PD3D8 0x1001c840 register layout in DirectDraw7 vidmem query
HRESULT PD8_GetVidMem(DWORD *total, DWORD *avail)
{
    IDirectDraw7_min *dd;
    HRESULT hr = DirectDrawCreateEx(NULL, (void **)&dd, IID_IDirectDraw7_local, NULL);

    if (SUCCEEDED(hr)) {
        DWORD capFlags[6] = { 0x10004000, 0x10005000, 0x1000, 0x5000, 0x4000, 0 };
        DWORD minAvail = 0xffffffff;
        DWORD minTotal = 0xffffffff;
        DDSCAPS2_min caps;
        caps.dwCaps2 = 0;
        caps.dwCaps3 = 0;
        caps.dwCaps4 = 0;

        for (DWORD *p = capFlags; *p; ++p) {
            caps.dwCaps = *p;
            DWORD curTotal, curAvail;
            if (SUCCEEDED(dd->GetAvailableVidMem(&caps, &curTotal, &curAvail))) {
                if (curAvail && curAvail < minAvail)
                    minAvail = curAvail;
                if (curTotal && curTotal < minTotal)
                    minTotal = curTotal;
            }
        }

        *avail = minAvail;
        *total = minTotal;
        dd->Release();
        return minAvail != 0x0fffffff;
    }
    return hr;
}
