// Swarm 7, part 3: undo records, preset libraries, save backups, script number lexer.
#include <windows.h>
#include <commctrl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

extern HANDLE g_1077774c;
#define GFREE(p) if (p) { HeapFree(g_1077774c, 0, p); p = 0; }
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned int fwrite_safe(void *p, unsigned int sz, unsigned int n, struct _iobuf *f);
__declspec(dllimport) void *SPO_GetSectorUserData(void *s);
__declspec(dllimport) int BF_FileExist(char *f);
__declspec(dllimport) void *BF_FileOpen(char *f, unsigned long m);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *h);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *f);
__declspec(dllimport) unsigned long BF_FileRead(void *h, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *h);
__declspec(dllimport) void COM_TXT_leave_filename(char *s);
__declspec(dllimport) void COM_TXT_CutFilenameExtension(char *s);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);
__declspec(dllimport) int COM_TXT_strings_same(char *a, char *b);
__declspec(dllimport) void COM_CreateDirectory(char *s);

extern unsigned int g_102536e8;
extern unsigned int g_1039398c;
extern char *g_1022fc68;
inline void WBuf_Add(const void *data, unsigned int len)
{
    while (g_102536e8 + len > g_1039398c) {
        char *p = (char *)HeapAlloc(g_1077774c, 0, g_1039398c + 50000);
        memcpy(p, g_1022fc68, g_1039398c);
        g_1039398c += 50000;
        if (g_1022fc68)
            HeapFree(g_1077774c, 0, g_1022fc68);
        g_1022fc68 = p;
    }
    memcpy(g_1022fc68 + g_102536e8, data, len);
    g_102536e8 += len;
}
void GAM_WBuf_Append(const void *data, unsigned int len); // 0x1007c510
inline void WBuf_Check()
{
    if (g_102536e8) {
        COM_message("ED_SCN2_Save_BeginB error");
        g_102536e8 = 0;
    }
}
inline void WBuf_End(FILE *f)
{
    *(unsigned int *)(g_1022fc68 + 4) = g_102536e8;
    fwrite_safe(g_1022fc68, 1, g_102536e8, f);
    g_102536e8 = 0;
}

// FUNCTION: GAME 0x1007eed0
void ED_SaveChunkB(int *rec, FILE *f)
{
    int t = 0xb;
    WBuf_Check();
    WBuf_Add(&t, 4);
    GAM_WBuf_Append(&t, 4);
    WBuf_Add(&rec[1], 4);
    WBuf_Add(&rec[2], 4);
    WBuf_End(f);
}

// FUNCTION: GAME 0x1007f130
void ED_SaveSector(void **sec, FILE *f)
{
    void *u = SPO_GetSectorUserData(*sec);
    int t = 0x11;
    WBuf_Check();
    WBuf_Add(&t, 4);
    WBuf_Add(&t, 4);
    WBuf_Add(u, 0x48);
    WBuf_End(f);
}

// FUNCTION: GAME 0x1007e750
void ED_SaveChunk8(char *rec, FILE *f)
{
    int t = 8;
    WBuf_Check();
    WBuf_Add(&t, 4);
    GAM_WBuf_Append(&t, 4);
    char *s = rec + 4;
    int n = strlen(s);
    WBuf_Add(&n, 4);
    WBuf_Add(s, n);
    WBuf_End(f);
}

class c_ED_lib {
public:
    unsigned int m_0;
    char m_4[0x40];
    char m_44[1000];
    char *m_42c[1000];
    void *m_13cc[1000];
    void Load(char *name);
    void Clear();                                   // 0x10066fb0
    void LoadItem(unsigned int i);                  // 0x10067040
};

// FUNCTION: GAME 0x100673e0
void c_ED_lib::Load(char *name)
{
    char path[0x100];
    char tmp[0x100];
    unsigned int sz;
    sprintf(path, "%s\\%s.ptl", "dev\\libs", name);
    if (!BF_FileExist(path)) {
        COM_message("ED_LIB_Load failed : %s", path);
        return;
    }
    void *h = BF_FileOpen(path, 0);
    sz = (unsigned int)BF_FileSize(h);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, sz);
    BF_FileRead(h, buf, sz);
    BF_FileClose(h);
    if (!m_4[0]) {
        strcpy(tmp, path);
        COM_TXT_leave_filename(tmp);
        COM_TXT_CutFilenameExtension(tmp);
        COM_TXT_ConvertToSmallCaseString(tmp);
        strcpy(m_4, tmp);
    }
    unsigned int i;
    for (i = 0; i < sz; i++) {
        unsigned int k = 0;
        while (buf[i])
            tmp[k++] = buf[i++];
        tmp[k] = 0;
        if (k > 0) {
            m_42c[m_0] = (char *)HeapAlloc(g_1077774c, 0, strlen(tmp) + 1);
            strcpy(m_42c[m_0], tmp);
            m_0++;
        }
    }
    if (buf)
        HeapFree(g_1077774c, 0, buf);
    for (i = 0; i < m_0; i++) {
        if (m_42c[i] && *m_42c[i] != '*')
            LoadItem(i);
        else
            m_13cc[i] = 0;
    }
}

extern char g_10778474[];
extern char g_106aa2d0[];

// FUNCTION: GAME 0x10065b10
void ED_BackupSave(char *name, int n)
{
    char dst[0x200];
    char src[0x200];
    char ext[4];
    int cap;
    char *p;
    sprintf(src, "%s\\backup\\%s", g_10778474, g_106aa2d0);
    COM_CreateDirectory(src);
    cap = 0;
    p = 0;
    memcpy(ext, name + strlen(name) - 3, 4);
    for (int i = n - 1; i >= 0; i--) {
        if (i > 0)
            sprintf(src, "%s\\backup\\%s\\pt2_save_backup%d.%s", g_10778474, g_106aa2d0, i, ext);
        else
            strcpy(src, name);
        if (BF_FileExist(src)) {
            sprintf(dst, "%s\\backup\\%s\\pt2_save_backup%d.%s", g_10778474, g_106aa2d0, i + 1, ext);
            int sz = (int)BF_FileSize(src);
            if (cap < sz) {
                if (p)
                    HeapFree(g_1077774c, 0, p);
                p = (char *)HeapAlloc(g_1077774c, 0, sz);
                cap = sz;
            }
            void *h = BF_FileOpen(src, 0);
            BF_FileRead(h, p, sz);
            BF_FileClose(h);
            SetFileAttributesA(dst, 0x80);
            FILE *f = fopen(dst, "wb");
            if (f) {
                fwrite(p, 1, sz, f);
                fclose(f);
            } else
                COM_message("Save backuping failed");
        }
    }
    if (p)
        HeapFree(g_1077774c, 0, p);
}

class c_ED_lib2 {
public:
    unsigned int m_0;
    char m_4[0x40];
    char m_44[1000];
    char *m_42c[1000];
    char *m_13cc[1000];
    char *GetName(unsigned int i)
    {
        if (m_13cc[i])
            return m_13cc[i];
        return m_42c[i];
    }
    void Load(char *name);                          // 0x100673e0
    void Clear();                                   // 0x10066fb0
};
struct s_ED_libNames { unsigned int m_0; int _4; char m_8[256][0x40]; };
extern s_ED_libNames g_106a37c0;
extern c_ED_lib2 g_10250b48;
extern HWND g_106a1e84;

static __forceinline char *ED_LibName(unsigned int i)
{
    return g_106a37c0.m_8[i];
}

static __forceinline void ED_LibFillItems(HWND dlg)
{
    HWND lb = GetDlgItem(dlg, 0x42a);
    SendMessageA(lb, LB_RESETCONTENT, 0, 0);
    for (unsigned int i = 0; i < g_10250b48.m_0; i++) {
        if (g_10250b48.m_13cc[i])
            SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)g_10250b48.m_13cc[i]);
        else
            SendMessageA(lb, LB_ADDSTRING, 0, (LPARAM)g_10250b48.m_42c[i]);
        if (g_10250b48.m_44[i])
            SendMessageA(lb, LB_SETSEL, 1, i);
    }
}

// FUNCTION: GAME 0x10067600
void ED_LibDelete()
{
    char path[0x200];
    for (unsigned int i = 0; i < g_106a37c0.m_0; i++) {
        if (COM_TXT_strings_same(g_10250b48.m_4, g_106a37c0.m_8[i]) == 1) {
            sprintf(path, "%s\\%s.ptl", "dev\\libs", g_106a37c0.m_8[i]);
            DeleteFileA(path);
            strcpy(g_106a37c0.m_8[i], g_106a37c0.m_8[g_106a37c0.m_0 - 1]);
            g_106a37c0.m_0--;
            HWND cb = GetDlgItem(g_106a1e84, 0x429);
            SendMessageA(cb, CB_RESETCONTENT, 0, 0);
            if (i >= g_106a37c0.m_0) {
                i--;
                if (i >= g_106a37c0.m_0)
                    i = g_106a37c0.m_0;
            }
            g_10250b48.Clear();
            if (i < g_106a37c0.m_0) {
                g_10250b48.Load(ED_LibName(i));
                for (unsigned int j = 0; j < g_106a37c0.m_0; j++)
                    SendMessageA(cb, CB_ADDSTRING, 0, (LPARAM)g_106a37c0.m_8[j]);
                HWND cb2 = GetDlgItem(g_106a1e84, 0x429);
                SendMessageA(cb2, CB_SELECTSTRING, (WPARAM)-1, (LPARAM)ED_LibName(i));
            }
            ED_LibFillItems(g_106a1e84);
            return;
        }
    }
}

extern int g_102249a8;
extern char g_10224ff8[];
extern char g_10224ddc[];
extern int g_10224dd8;
inline char LEX_Next()
{
    if (g_10224ff8[g_102249a8])
        g_102249a8++;
    return g_10224ff8[g_102249a8];
}

// FUNCTION: GAME 0x100348e0
int LEX_Number()
{
    char c = g_10224ff8[g_102249a8];
    int n = 0;
    g_10224dd8 = 10;
    if (c == '-') {
        g_10224ddc[0] = c;
        n = 1;
    } else if (isdigit(c)) {
        g_10224ddc[0] = c;
        n = 1;
    } else if (c != '+')
        goto fail;
    c = LEX_Next();
    while (isdigit(c)) {
        g_10224ddc[n++] = c;
        c = LEX_Next();
    }
    if (n == 0)
        goto fail;
    if (g_10224ddc[n - 1] == '-')
        goto fail;
    if (c == '.') {
        g_10224ddc[n++] = c;
        c = LEX_Next();
    } else if (c == 'e') {
        g_10224ddc[n++] = c;
        c = LEX_Next();
        if (c == '+' || c == '-') {
            g_10224ddc[n++] = c;
            c = LEX_Next();
        }
    } else
        goto done;
    g_10224dd8 &= ~2;
    if (isdigit(c)) {
        while (isdigit(c)) {
            g_10224ddc[n++] = c;
            c = LEX_Next();
        }
    done:
        g_10224ddc[n] = 0;
        return 0;
    }
fail:
    return -1;
}

// FUNCTION: GAME 0x10096840
void TREE_GetPath(HWND tree, HTREEITEM it, char *out, char *leaf)
{
    char tmp[0x200];
    TVITEMA ti;
    *out = 0;
    do {
        ti.hItem = it;
        ti.mask = 0x41;
        ti.pszText = tmp;
        ti.cchTextMax = 0xff;
        SendMessageA(tree, TVM_GETITEMA, 0, (LPARAM)&ti);
        if (*out) {
            strcat(tmp, "\\");
            strcat(tmp, out);
        }
        strcpy(out, tmp);
        it = (HTREEITEM)SendMessageA(tree, TVM_GETNEXTITEM, TVGN_PARENT, (LPARAM)it);
    } while (it);
    if (leaf) {
        strcpy(tmp, leaf);
        strcat(tmp, "\\");
        strcat(tmp, out);
        strcpy(out, tmp);
    }
}
