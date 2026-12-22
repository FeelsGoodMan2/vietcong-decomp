// logs.dll: SCR_* exports (script handles, execution, save games) and SDB_LIST, the script debugger.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct s_SCRinstr {
    int m_op;
    int m_a;
    int m_b;
};

struct SCRIPT {
    int m_nParams;              // +0x00
    int _04;
    int m_08;                   // +0x08
    int *m_paramType;           // +0x0c
    int _10;
    s_SCRinstr *m_code;         // +0x14
    int *m_globals;             // +0x18
    int *m_stack;               // +0x1c
    int m_sp;                   // +0x20
    int m_bp;                   // +0x24
    int m_ip;                   // +0x28
    int m_2c;                   // +0x2c
    int _30;
    int m_nCode;                // +0x34
    int _38;
    int m_state;                // +0x3c
    char *m_file;               // +0x40
    int m_handle;               // +0x44
    SCRIPT *m_next;             // +0x48
    SCRIPT *m_prev;             // +0x4c
    char m_name[260];           // +0x50

    ~SCRIPT(); // 0x10129190
    int M_100f12c0(char *name, void *fn); // 0x100f12c0
    int M_100f1380(int *params, int n); // 0x100f1380
    char *M_100f0c30(); // 0x100f0c30
    int M_100f29a0(); // 0x100f29a0
};

// debug info in a compiled script file
struct s_SDBhdr {
    long m_lines;               // +0x00
    int m_linesSize;            // +0x04
    int _08[5];
    long m_inc;                 // +0x1c
    int _20;
    int m_nInc;                 // +0x24
    long m_files;               // +0x28
    int _2c;
    int m_nFiles;               // +0x30
};

struct s_SDBfile {
    int m_id;
    long m_pos;
    int m_len;
};

struct s_SDBline {
    int m_line;                 // +0x00
    int m_ip;                   // +0x04
    int m_file;                 // +0x08
    int m_sp;                   // +0x0c
};

struct s_SDBinc {
    int m_line;
    int m_file;
};

struct s_SDBtype {
    int m_kind;                 // +0x00
    int _04[6];
    long m_base;                // +0x1c
    int _20;
};

struct s_SDBvar {
    char *m_name;               // +0x00
    int m_scope;                // +0x04
    int m_ofs;                  // +0x08
    int *m_addr;                // +0x0c
    long m_type;                // +0x10
    int m_14;                   // +0x14
    int m_file1;                // +0x18
    int m_file2;                // +0x1c
    int m_line1;                // +0x20
    int m_line2;                // +0x24
    s_SDBvar *m_child;          // +0x28
    s_SDBvar *m_parent;         // +0x2c
    s_SDBvar *m_next;           // +0x30
    s_SDBvar *m_prev;           // +0x34

    s_SDBvar(char *name, int scope, int ofs, long type, int a5, int file1, int file2, int line1, int line2,
        s_SDBvar *child, s_SDBvar *parent);
    ~s_SDBvar()
    {
        if (m_name) {
            delete m_name;
            m_name = 0;
        }
        m_scope = 0;
        m_ofs = 0;
        m_addr = 0;
        m_type = -1;
        m_14 = 0;
        m_file1 = -1;
        m_file2 = -1;
        m_line1 = -1;
        m_line2 = -1;
        m_child = 0;
        m_parent = 0;
        m_next = 0;
        m_prev = 0;
    }
};

struct s_SDBbreak {
    int m_line;                 // +0x00
    int m_ip;                   // +0x04
    int m_file;                 // +0x08
    s_SCRinstr m_instr;         // +0x0c
    s_SDBbreak *m_next;         // +0x18
    s_SDBbreak *m_prev;         // +0x1c
};

struct s_SDB {
    SCRIPT *m_s;                // +0x00
    int m_handle;               // +0x04
    char *m_name;               // +0x08
    s_SDBbreak *m_break;        // +0x0c
    int m_nBreak;               // +0x10
    s_SDBvar *m_vars;           // +0x14
    s_SDBvar *m_sel;            // +0x18
    s_SDBvar *m_way[500];       // +0x1c
    int m_nWay;                 // +0x7ec
    int m_file;                 // +0x7f0
    s_SDB *m_next;              // +0x7f4
    s_SDB *m_prev;              // +0x7f8

    s_SDB()
    {
        m_handle = 0;
        m_name = 0;
    }
    ~s_SDB()
    {
        m_handle = 0;
        if (m_name) {
            delete m_name;
            m_name = 0;
        }
    }
};

static SCRIPT *g_110a15cc;     // one translation unit in the original, too

void COM_message(char *fmt, ...); // 0x101383a0
SCRIPT *LOG_101291f0(SCRIPT *p); // 0x101291f0
int SCR_DeleteScript(int h); // 0x10129860
extern "C" int __cdecl LOG_stricmp(const char *a, const char *b); // 0x10151360

static inline SCRIPT *SCR_Find(int h)
{
    for (SCRIPT *s = g_110a15cc; s; s = s->m_next) {
        if (s->m_handle == h)
            return s;
    }
    return 0;
}

static inline SCRIPT *SCR_Check(SCRIPT *p)
{
    for (SCRIPT *s = g_110a15cc; s; s = s->m_next) {
        if (s == p)
            return p;
    }
    return 0;
}

struct SDB_LIST {
    s_SDB *m_head;              // +0x00
    s_SDB *m_cur;               // +0x04

    int Valid() { return m_cur && SCR_Check(m_cur->m_s); }
    int ValidC() { return m_cur && LOG_101291f0(m_cur->m_s); }
    int IsStopped()
    {
        if (!Valid())
            return -1;
        return m_cur->m_s->m_state == -3;
    }
    int IsBreak() { return Valid() && m_cur->m_s->m_state == -3; }
    int IsIdle() { return Valid() && m_cur->m_s->m_state != -3; }
    int IsIdleC() { return ValidC() && m_cur->m_s->m_state != -3; }
    int CurFile()
    {
        if (Valid() && IsBreak())
            return M_1012c420(m_cur->m_s->m_ip);
        return -1;
    }
    int CurLine()
    {
        if (Valid() && IsBreak())
            return M_1012c510(m_cur->m_s->m_ip);
        return -1;
    }
    int HasBreak(int line)
    {
        if (!Valid())
            return -1;
        for (s_SDBbreak *b = m_cur->m_break; b; b = b->m_next) {
            if (m_cur->m_file == b->m_file && b->m_line == line)
                return 1;
        }
        return 0;
    }
    void GetInstr(int ip, s_SCRinstr *p)
    {
        if (Valid() && ip >= 0 && ip < m_cur->m_s->m_nCode)
            *p = m_cur->m_s->m_code[ip];
    }
    void GetInstrC(int ip, s_SCRinstr *p)
    {
        if (ValidC() && ip >= 0 && ip < m_cur->m_s->m_nCode)
            *p = m_cur->m_s->m_code[ip];
    }
    void SetInstr(int ip, const s_SCRinstr &i)
    {
        if (Valid() && ip >= 0 && ip < m_cur->m_s->m_nCode)
            m_cur->m_s->m_code[ip] = i;
    }
    void EvalAll()
    {
        if (IsBreak()) {
            for (s_SDBvar *v = m_cur->m_vars; v; v = v->m_next)
                M_1012e850(v);
        }
    }
    void RefreshAll()
    {
        m_cur->m_sel = m_cur->m_vars;
        while (m_cur->m_sel) {
            M_1012d3d0();
            m_cur->m_sel = m_cur->m_sel->m_next;
        }
        m_cur->m_sel = m_cur->m_vars;
    }
    int Push()
    {
        if (m_cur->m_sel && m_cur->m_nWay < 50) {
            m_cur->m_way[m_cur->m_nWay] = m_cur->m_sel;
            m_cur->m_nWay++;
            return 1;
        }
        return 0;
    }
    void Pop()
    {
        if (m_cur->m_nWay > 0) {
            m_cur->m_nWay--;
            m_cur->m_sel = m_cur->m_way[m_cur->m_nWay];
        }
    }

    int M_1012b3a0(char *name); // 0x1012b3a0
    int M_1012b3f0(int h, char *name); // 0x1012b3f0
    int M_1012b600(SCRIPT *s); // 0x1012b600
    int M_1012b760(int h); // 0x1012b760
    int M_1012b7a0(); // 0x1012b7a0
    int M_1012b7d0(char *out); // 0x1012b7d0
    int M_1012b810(); // 0x1012b810
    int M_1012b850(); // 0x1012b850
    int M_1012b8c0(int i, char *out); // 0x1012b8c0
    int M_1012b980(char *out); // 0x1012b980
    int M_1012ba80(char *name); // 0x1012ba80
    int M_1012bbb0(); // 0x1012bbb0
    int M_1012bc00(int line); // 0x1012bc00
    int M_1012bc60(int line); // 0x1012bc60
    int M_1012bd50(); // 0x1012bd50
    int M_1012bd90(); // 0x1012bd90
    int InsertBreakPoint(int line); // 0x1012be30
    int RemoveBreakPoint(int line); // 0x1012bff0
    int RemoveAllBreakPoints(); // 0x1012c100
    int RestoreBreakPoints(s_SDB *p); // 0x1012c1e0
    int M_1012c350(int file, int line); // 0x1012c350
    int M_1012c420(int ip); // 0x1012c420
    int M_1012c510(int ip); // 0x1012c510
    int M_1012c600(int file, int line); // 0x1012c600
    int M_1012c720(); // 0x1012c720
    int M_1012c780(); // 0x1012c780
    int M_1012c900(); // 0x1012c900
    int M_1012cb50(); // 0x1012cb50
    int M_1012cdb0(int line); // 0x1012cdb0
    s_SDBvar *M_1012cf30(char *name); // 0x1012cf30
    int M_1012d310(); // 0x1012d310
    int M_1012d3d0(); // 0x1012d3d0
    int M_1012d520(); // 0x1012d520
    int M_1012d570(); // 0x1012d570
    int M_1012db50(); // 0x1012db50
    int M_1012dce0(int chk); // 0x1012dce0
    int M_1012dd30(int chk); // 0x1012dd30
    int M_1012dd80(int chk); // 0x1012dd80
    int M_1012ddd0(int chk); // 0x1012ddd0
    int M_1012de20(int chk); // 0x1012de20
    int M_1012de70(int chk); // 0x1012de70
    int M_1012dec0(int chk); // 0x1012dec0
    void M_1012df10(char *out); // 0x1012df10
    void M_1012df70(char *out); // 0x1012df70
    int M_1012e410(char *val); // 0x1012e410
    int M_1012e780(); // 0x1012e780
    int M_1012e7c0(); // 0x1012e7c0
    int M_1012e7f0(); // 0x1012e7f0
    void M_1012e850(s_SDBvar *v); // 0x1012e850
    int M_1012e970(char *name); // 0x1012e970
    int M_1012eaf0(); // 0x1012eaf0
    void M_1012ee00(); // 0x1012ee00
    void M_1012ef10(int all); // 0x1012ef10
};

#define SDB_BREAK 0x89

struct s_SAVhdr {
    long m_first;
    long m_free;
};

struct s_SAVscript {
    long m_name;
    int m_len;
    long m_break;
    long m_next;
};

struct s_SAVbreak {
    int m_file;
    int m_line;
    long m_next;
};

extern SDB_LIST g_1106f940;

struct s_SCRsaved {
    SCRIPT *m_s;
    int *m_stack;
    int m_ip;
    int m_bp;
    int m_sp;
    int m_2c;
};

struct s_CMPfile {
    long m_ofs;
    int m_len;
    FILETIME m_time;
};

struct s_CMPname {
    char *m_name;
    FILETIME m_time;
};

typedef int (*t_SCRexcp)(SCRIPT *, unsigned int, unsigned int, unsigned int);

extern int g_1106f948[];
extern char g_110a0688[];
extern s_SCRsaved g_110a0880[];
extern int g_110a15c8;
extern t_SCRexcp g_110a15d0;

void COM_EXCP_SetTxtProc(unsigned long i, char *txt); // 0x1013c2c0
void *BF_FileOpen(char *name, unsigned long mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0

static inline SCRIPT *SCR_Get(int h)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return 0;
    return s;
}

// FUNCTION: LOGS 0x101291f0
SCRIPT *LOG_101291f0(SCRIPT *p)
{
    for (SCRIPT *s = g_110a15cc; s; s = s->m_next) {
        if (s == p)
            return p;
    }
    return 0;
}

// FUNCTION: LOGS 0x10129650
int SCR_EnableFnToScript(int h, char *name, void *fn)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return -1;
    return s->M_100f12c0(name, fn) ? -2 : 0;
}

// FUNCTION: LOGS 0x10129690
void *SCR_ExecScript(int h, ...)
{
    int *base;
    int i;
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return 0;
    sprintf(g_110a0688, "EXECUTING SCRIPT: %s", SCR_Find(h)->m_name);
    COM_EXCP_SetTxtProc(5, g_110a0688);
    if (g_110a15c8 == 0)
        base = g_1106f948;
    else
        base = &g_110a0880[g_110a15c8 - 1].m_s->m_stack[g_110a0880[g_110a15c8 - 1].m_s->m_sp];
    g_110a0880[g_110a15c8].m_s = s;
    g_110a0880[g_110a15c8].m_stack = s->m_stack;
    g_110a0880[g_110a15c8].m_ip = s->m_ip;
    g_110a0880[g_110a15c8].m_bp = s->m_bp;
    g_110a0880[g_110a15c8].m_sp = s->m_sp;
    g_110a0880[g_110a15c8].m_2c = s->m_2c;
    g_110a15c8++;
    int k = 1;
    for (i = 0; i < s->m_nParams; i++, k++) {
        if (!s->m_paramType[i]) {
            base[i] = (&h)[k];
        } else {
            ((float *)base)[i] = (float)*(double *)&(&h)[k];
            k++;
        }
    }
    if (s->M_100f1380(base, 0))
        return 0;
    int *res = base + (s->m_sp - s->m_08);
    g_110a15c8--;
    g_110a0880[g_110a15c8].m_s->m_stack = g_110a0880[g_110a15c8].m_stack;
    g_110a0880[g_110a15c8].m_s->m_ip = g_110a0880[g_110a15c8].m_ip;
    g_110a0880[g_110a15c8].m_s->m_bp = g_110a0880[g_110a15c8].m_bp;
    g_110a0880[g_110a15c8].m_s->m_sp = g_110a0880[g_110a15c8].m_sp;
    g_110a0880[g_110a15c8].m_s->m_2c = g_110a0880[g_110a15c8].m_2c;
    return res;
}

// FUNCTION: LOGS 0x10129830
char *SCR_GetExecError(int h)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return "Script handle is invalid.";
    return s->M_100f0c30();
}

// FUNCTION: LOGS 0x10129860
int SCR_DeleteScript(int h)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return -1;
    for (SCRIPT *t = g_110a15cc; t; t = t->m_next) {
        if (t != s && t->m_code == s->m_code) {
            s->m_code = 0;
            break;
        }
    }
    if (s == g_110a15cc)
        g_110a15cc = g_110a15cc->m_next;
    if (s->m_next)
        s->m_next->m_prev = s->m_prev;
    if (s->m_prev)
        s->m_prev->m_next = s->m_next;
    delete s;
    return 0;
}

// FUNCTION: LOGS 0x101298f0
FILE *LOG_101298f0(char *path, char *mode)
{
    char cwd[260];
    char full[260];
    char name[100];
    char *part;
    GetCurrentDirectory(260, cwd);
    GetFullPathName(path, 260, full, &part);
    strcpy(name, part);
    if (part > full)
        part[-1] = 0;
    SetCurrentDirectory(full);
    FILE *f = fopen(name, mode);
    SetCurrentDirectory(cwd);
    return f;
}

// FUNCTION: LOGS 0x101299a0
int SCR_IsScriptCompiled(const char *path)
{
    FILE *f;
    int n;
    s_CMPname *names;
    int ok;
    char magic[5];
    FILETIME ft;
    char buf[260];
    int i;

    f = fopen(path, "rb");
    if (!f)
        return 0;
    fclose(f);
    strcpy(buf, path);
    for (i = strlen(buf); i > 0; i--) {
        if (buf[i] == '.')
            break;
    }
    if (i <= 0)
        return 0;
    buf[++i] = 'c';
    buf[++i] = 'm';
    buf[++i] = 'p';
    buf[++i] = 0;
    f = fopen(buf, "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_SET);
    fread(magic, 1, 4, f);
    magic[4] = 0;
    if (strcmp(magic, "ABCD")) {
        fclose(f);
        return 0;
    }
    fread(&n, 1, 4, f);
    if (n <= 0) {
        fclose(f);
        return 0;
    }
    s_CMPfile *files = (s_CMPfile *)malloc(n * sizeof(s_CMPfile));
    if (!files) {
        fclose(f);
        return 0;
    }
    fread(files, 1, n * sizeof(s_CMPfile), f);
    names = (s_CMPname *)malloc(n * sizeof(s_CMPname));
    if (!names) {
        free(files);
        fclose(f);
        return 0;
    }
    for (i = 0; i < n; i++) {
        fseek(f, files[i].m_ofs, SEEK_SET);
        names[i].m_name = (char *)malloc(files[i].m_len);
        if (!names[i].m_name) {
            for (i--; i >= 0; i--)
                free(names[i].m_name);
            free(files);
            free(names);
            fclose(f);
            return 0;
        }
        fread(names[i].m_name, 1, files[i].m_len, f);
        names[i].m_time = files[i].m_time;
    }
    free(files);
    ok = 1;
    for (i = 0; i < n; i++) {
        HANDLE h = CreateFile(names[i].m_name, GENERIC_READ, 0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY, 0);
        if (h == INVALID_HANDLE_VALUE) {
            ok = 0;
            break;
        }
        if (!GetFileTime(h, 0, 0, &ft)) {
            CloseHandle(h);
            ok = 0;
            break;
        }
        CloseHandle(h);
        if (CompareFileTime(&names[i].m_time, &ft)) {
            ok = 0;
            break;
        }
    }
    for (i = 0; i < n; i++)
        free(names[i].m_name);
    free(names);
    fclose(f);
    return ok;
}

#define GETINT(p) ((((((((p)[3] << 8) + ((unsigned int)(p)[2] & 0xff)) << 8) + ((unsigned int)(p)[1] & 0xff)) << 8) + ((unsigned int)(p)[0] & 0xff)))

// FUNCTION: LOGS 0x1012ac30
bool SCR_SaveScriptGlobals(int h, char *out, long *size)
{
    int i, k, cnt, start, pos;
    void *f = BF_FileOpen(SCR_Find(h)->m_name, 0);
    if (f) {
    int len = (int)BF_FileSize(f);
    char *buf = new char[len];
    BF_FileRead(f, buf, len);
    BF_FileClose(f);
    i = 0;
    cnt = 0;
    for (; i < len; i++) {
        if (!strcmp(buf + i, "sav_info")) {
            i += strlen("sav_info") + 1;
            cnt = GETINT(buf + i);
            i += 4;
            break;
        }
    }
    start = i;
    pos = 0;
    for (k = 0; k < cnt; k++) {
        pos += strlen(buf + i) + 1;
        i += strlen(buf + i) + 1 + 4;
        int num = 4;
        pos += num;
        num = GETINT(buf + i);
        i += 4;
        pos += num * 4;
    }
    pos++;
    if (pos > *size) {
        *size = pos;
        delete[] buf;
        return false;
    }
    *size = pos;
    i = start;
    int *globals = SCR_Get(h)->m_globals;
    pos = 0;
    for (k = 0; k < cnt; k++) {
        int l = strlen(buf + i) + 1;
        memcpy(out + pos, buf + i, l);
        pos += l;
        i += strlen(buf + i) + 1;
        int ofs = GETINT(buf + i);
        i += 4;
        int num = GETINT(buf + i);
        i += 4;
        l = 4;
        memcpy(out + pos, &num, l);
        pos += l;
        l = num * 4;
        memcpy(out + pos, globals + ofs, l);
        pos += l;
    }
    out[pos] = 0;
    delete[] buf;
    return true;
    }
    *size = -1;
    return false;
}

// STUB: LOGS 0x1012af20 inner loop variables spilled differently
long SCR_LoadScriptGlobals(int h, char *in)
{
    int i, k, cnt, pos;
    SCRIPT *s = SCR_Find(h);
    void *f;
    if (!s || !(f = BF_FileOpen(s->m_name, 0)))
        return -1;
    int len = (int)BF_FileSize(f);
    char *buf = new char[len];
    BF_FileRead(f, buf, len);
    BF_FileClose(f);
    i = 0;
    cnt = 0;
    for (; i < len; i++) {
        if (!strcmp(buf + i, "sav_info")) {
            i += strlen("sav_info") + 1;
            cnt = GETINT(buf + i);
            i += 4;
            break;
        }
    }
    int *globals = SCR_Get(h)->m_globals;
    for (k = 0; k < cnt; k++) {
        char *name = buf + i;
        i += strlen(buf + i) + 1;
        int ofs = GETINT(buf + i);
        i += 4;
        pos = 0;
        int num = GETINT(buf + i);
        i += 4;
        while (in[pos]) {
            char *nm = in + pos;
            pos += strlen(in + pos) + 1;
            int n = GETINT(in + pos);
            pos += 4;
            if (!strcmp(name, nm) && num == n) {
                memcpy(globals + ofs, in + pos, n * 4);
                break;
            }
            pos += n * 4;
        }
    }
    delete[] buf;
    pos = 0;
    while (in[pos]) {
        pos += strlen(in + pos) + 1;
        pos += GETINT(in + pos) * 4 + 4;
    }
    return pos + 1;
}

// FUNCTION: LOGS 0x1012b240
char *SCR_GetName(int h)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return 0;
    return s->m_name;
}

// FUNCTION: LOGS 0x1012b270
void SCR_SetExceptionHandler(t_SCRexcp fn)
{
    g_110a15d0 = fn;
}

// FUNCTION: LOGS 0x1012b280
int SCR_MakeException(int h, unsigned int a, unsigned int b, unsigned int c)
{
    if (g_110a15d0)
        return g_110a15d0(SCR_Get(h), a, b, c);
    return -1;
}

// FUNCTION: LOGS 0x1012b2d0
int LOG_1012b2d0(SCRIPT *s, unsigned int a, unsigned int b, unsigned int c)
{
    if (g_110a15d0)
        return g_110a15d0(s, a, b, c);
    return -1;
}
// FUNCTION: LOGS 0x1012b300
s_SDBvar::s_SDBvar(char *name, int scope, int ofs, long type, int a5, int file1, int file2, int line1, int line2,
    s_SDBvar *child, s_SDBvar *parent)
{
    m_name = new char[strlen(name) + 1];
    strcpy(m_name, name);
    m_scope = scope;
    m_ofs = ofs;
    m_addr = 0;
    m_type = type;
    m_14 = a5;
    m_file1 = file1;
    m_file2 = file2;
    m_line1 = line1;
    m_line2 = line2;
    m_child = child;
    m_parent = parent;
    m_next = 0;
    m_prev = 0;
}

// FUNCTION: LOGS 0x1012b3a0
int SDB_LIST::M_1012b3a0(char *name)
{
    for (s_SDB *n = m_head; n; n = n->m_next) {
        if (n->m_name && !LOG_stricmp(n->m_name, name))
            return M_1012b3f0(n->m_handle, name);
    }
    return -1;
}

// FUNCTION: LOGS 0x1012b3f0
int SDB_LIST::M_1012b3f0(int h, char *name)
{
    SCRIPT *s = SCR_Find(h);
    if (!s)
        return -1;
    FILE *f;
    if (s->m_file && (f = fopen(s->m_file, "r"))) {
        fclose(f);
        for (s_SDB *n = m_head; n; n = n->m_next) {
            if (n->m_name && !LOG_stricmp(n->m_name, name)) {
                m_cur = n;
                if (!n->m_s) {
                    n->m_s = s;
                    n->m_handle = h;
                    RestoreBreakPoints(n);
                    EvalAll();
                }
                return 0;
            }
        }
        s_SDB *p = new s_SDB;
        p->m_s = s;
        p->m_handle = h;
        if (name) {
            p->m_name = new char[strlen(name) + 1];
            strcpy(p->m_name, name);
        } else {
            p->m_name = 0;
        }
        p->m_break = 0;
        p->m_nBreak = 0;
        p->m_vars = 0;
        p->m_sel = 0;
        p->m_nWay = 0;
        p->m_file = 0;
        p->m_next = m_head;
        p->m_prev = 0;
        if (m_head)
            m_head->m_prev = p;
        m_head = p;
        m_cur = p;
        M_1012e970(name);
        EvalAll();
        return 0;
    }
    return -2;
}

// FUNCTION: LOGS 0x1012b600
int SDB_LIST::M_1012b600(SCRIPT *s)
{
    if (!s)
        return -1;
    FILE *f = fopen(s->m_file, "r");
    if (!f)
        return -1;
    fclose(f);
    if (!m_head) {
        m_head = new s_SDB;
        m_head->m_s = s;
        m_head->m_break = 0;
        m_head->m_nBreak = 0;
        m_head->m_vars = 0;
        m_head->m_sel = 0;
        m_head->m_nWay = 0;
        m_head->m_file = 0;
        m_head->m_next = 0;
        m_head->m_prev = 0;
        m_cur = m_head;
    } else {
        for (s_SDB *n = m_head; n; n = n->m_next) {
            if (n->m_s == s) {
                m_cur = n;
                break;
            }
        }
        if (!n) {
            n = new s_SDB;
            n->m_s = s;
            n->m_break = 0;
            n->m_nBreak = 0;
            n->m_vars = 0;
            n->m_sel = 0;
            n->m_nWay = 0;
            n->m_file = 0;
            n->m_next = m_head;
            n->m_prev = 0;
            if (m_head)
                m_head->m_prev = n;
            m_head = n;
            m_cur = n;
        }
    }
    EvalAll();
    return 0;
}

// FUNCTION: LOGS 0x1012b760
int SDB_LIST::M_1012b760(int h)
{
    for (s_SDB *n = m_head; n; n = n->m_next) {
        if (n->m_handle == h) {
            n->m_s = 0;
            n->m_handle = 0;
            return 0;
        }
    }
    return -2;
}

// FUNCTION: LOGS 0x1012b7a0
int SDB_LIST::M_1012b7a0()
{
    if (!m_head)
        return 0;
    m_cur = m_head;
    while (!m_cur->m_handle) {
        m_cur = m_cur->m_next;
        if (!m_cur)
            return 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x1012b7d0
int SDB_LIST::M_1012b7d0(char *out)
{
    if (!m_cur)
        return -1;
    strcpy(out, m_cur->m_name);
    return 0;
}

// FUNCTION: LOGS 0x1012b810
int SDB_LIST::M_1012b810()
{
    if (!m_cur)
        return 0;
    m_cur = m_cur->m_next;
    for (;;) {
        if (!m_cur)
            return 0;
        if (m_cur->m_handle)
            break;
        m_cur = m_cur->m_next;
    }
    return 1;
}

// FUNCTION: LOGS 0x1012b850
int SDB_LIST::M_1012b850()
{
    s_SDBhdr hdr;
    FILE *f;
    if (!Valid() || !(f = fopen(m_cur->m_s->m_file, "rb")))
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    fclose(f);
    return hdr.m_nFiles;
}

// FUNCTION: LOGS 0x1012b8c0
int SDB_LIST::M_1012b8c0(int i, char *out)
{
    s_SDBfile e;
    s_SDBhdr hdr;
    FILE *f;
    if (!Valid() || !(f = fopen(m_cur->m_s->m_file, "rb")))
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    if (i >= 0 && i < hdr.m_nFiles) {
        fseek(f, hdr.m_files + i * sizeof(s_SDBfile), SEEK_SET);
        fread(&e, sizeof(e), 1, f);
        fseek(f, e.m_pos, SEEK_SET);
        fread(out, e.m_len, 1, f);
        fclose(f);
    }
    return -2;
}

// FUNCTION: LOGS 0x1012b980
int SDB_LIST::M_1012b980(char *out)
{
    s_SDBfile e;
    s_SDBhdr hdr;
    FILE *f;
    if (!Valid() || !(f = fopen(m_cur->m_s->m_file, "rb")))
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    for (int i = 0; i < hdr.m_nFiles; i++) {
        fseek(f, hdr.m_files + i * sizeof(s_SDBfile), SEEK_SET);
        fread(&e, sizeof(e), 1, f);
        if (e.m_id == m_cur->m_file) {
            fseek(f, e.m_pos, SEEK_SET);
            fread(out, e.m_len, 1, f);
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return -2;
}

// FUNCTION: LOGS 0x1012ba80
int SDB_LIST::M_1012ba80(char *name)
{
    char buf[500];
    s_SDBfile e;
    s_SDBhdr hdr;
    FILE *f;
    if (!Valid() || !(f = fopen(m_cur->m_s->m_file, "rb")))
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    for (int i = 0; i < hdr.m_nFiles; i++) {
        fseek(f, hdr.m_files + i * sizeof(s_SDBfile), SEEK_SET);
        fread(&e, sizeof(e), 1, f);
        fseek(f, e.m_pos, SEEK_SET);
        fread(buf, e.m_len, 1, f);
        if (!LOG_stricmp(buf, name)) {
            m_cur->m_file = e.m_id;
            fclose(f);
            return 0;
        }
    }
    fclose(f);
    return -2;
}

// FUNCTION: LOGS 0x1012bbb0
int SDB_LIST::M_1012bbb0()
{
    if (!Valid())
        return -1;
    int n = 0;
    for (s_SDBbreak *b = m_cur->m_break; b; b = b->m_next) {
        if (m_cur->m_file == b->m_file)
            n++;
    }
    return n;
}

// FUNCTION: LOGS 0x1012bc00
int SDB_LIST::M_1012bc00(int line)
{
    return HasBreak(line);
}

// FUNCTION: LOGS 0x1012bc60
int SDB_LIST::M_1012bc60(int line)
{
    s_SDBline l;
    s_SDBhdr hdr;
    int i;
    if (!Valid())
        return -1;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (f) {
        fread(&hdr, sizeof(hdr), 1, f);
        for (i = 0; i < hdr.m_linesSize; i += sizeof(l)) {
            fseek(f, hdr.m_lines + i, SEEK_SET);
            fread(&l, sizeof(l), 1, f);
            if (m_cur->m_file == l.m_file && l.m_line == line)
                break;
        }
        fclose(f);
        if (i < hdr.m_linesSize)
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012bd50
int SDB_LIST::M_1012bd50()
{
    return IsStopped();
}

// FUNCTION: LOGS 0x1012bd90
int SDB_LIST::M_1012bd90()
{
    if (!Valid())
        return -1;
    return CurFile() == m_cur->m_file;
}

// FUNCTION: LOGS 0x1012be30
int SDB_LIST::InsertBreakPoint(int line)
{
    s_SCRinstr brk;
    if (!Valid() || M_1012bc60(line) != 1)
        return -1;
    if (HasBreak(line) == 1)
        return 0;
    s_SDBbreak *b = new s_SDBbreak;
    if (!b)
        return -2;
    b->m_line = line;
    b->m_file = m_cur->m_file;
    b->m_ip = M_1012c350(m_cur->m_file, line);
    GetInstr(b->m_ip, &b->m_instr);
    if (b->m_instr.m_op == SDB_BREAK) {
        COM_message("ERROR[%d]: SDB_LIST::InsertBreakPoint(%d) - ITRPT/ITRPT collision", 2308, line);
        delete b;
        return 0;
    }
    if (m_cur->m_break) {
        b->m_next = m_cur->m_break;
        m_cur->m_break->m_prev = b;
    } else {
        b->m_next = 0;
    }
    b->m_prev = 0;
    m_cur->m_break = b;
    m_cur->m_nBreak++;
    brk.m_op = SDB_BREAK;
    brk.m_a = 0;
    brk.m_b = 0;
    SetInstr(b->m_ip, brk);
    return 0;
}

// FUNCTION: LOGS 0x1012bff0
int SDB_LIST::RemoveBreakPoint(int line)
{
    if (!Valid())
        return -1;
    for (s_SDBbreak *b = m_cur->m_break; b; b = b->m_next) {
        if (m_cur->m_file == b->m_file && b->m_line == line) {
            if (b->m_next)
                b->m_next->m_prev = b->m_prev;
            if (b->m_prev)
                b->m_prev->m_next = b->m_next;
            else
                m_cur->m_break = b->m_next;
            m_cur->m_nBreak--;
            if (b->m_instr.m_op == SDB_BREAK)
                COM_message("ERROR[%d]: SDB_LIST::RemoveBreakPoint(%d) - ITRPT/ITRPT collision", 2354, line);
            SetInstr(b->m_ip, b->m_instr);
            delete b;
            return 0;
        }
    }
    return -1;
}

// FUNCTION: LOGS 0x1012c100
int SDB_LIST::RemoveAllBreakPoints()
{
    if (!Valid())
        return -1;
    while (m_cur->m_break) {
        s_SDBbreak *next = m_cur->m_break->m_next;
        m_cur->m_nBreak--;
        if (m_cur->m_break->m_instr.m_op == SDB_BREAK)
            COM_message("ERROR[%d]: SDB_LIST::RemoveAllBreakPoints() - ITRPT/ITRPT collision", 2377);
        SetInstr(m_cur->m_break->m_ip, m_cur->m_break->m_instr);
        delete m_cur->m_break;
        m_cur->m_break = next;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012c1e0
int SDB_LIST::RestoreBreakPoints(s_SDB *p)
{
    s_SCRinstr brk;
    m_cur = p;
    m_cur->m_nBreak = 0;
    s_SDBbreak *b = m_cur->m_break;
    while (b) {
        m_cur->m_file = b->m_file;
        if (M_1012bc60(b->m_line) == 1) {
            b->m_ip = M_1012c350(b->m_file, b->m_line);
            GetInstr(b->m_ip, &b->m_instr);
            if (b->m_instr.m_op == SDB_BREAK)
                COM_message("ERROR[%d]: SDB_LIST::RestoreBreakPoints() - ITRPT/ITRPT collision", 2400);
            brk.m_op = SDB_BREAK;
            brk.m_a = 0;
            brk.m_b = 0;
            SetInstr(b->m_ip, brk);
            m_cur->m_nBreak++;
            b = b->m_next;
        } else {
            s_SDBbreak *next = b->m_next;
            if (b->m_next)
                b->m_next->m_prev = b->m_prev;
            if (b->m_prev)
                b->m_prev->m_next = b->m_next;
            else
                m_cur->m_break = b->m_next;
            delete b;
            b = next;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1012c350
int SDB_LIST::M_1012c350(int file, int line)
{
    s_SDBline l;
    s_SDBhdr hdr;
    FILE *f;
    if (!Valid() || !(f = fopen(m_cur->m_s->m_file, "rb")))
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    int ip = -2;
    for (int i = 0; i < hdr.m_linesSize; i += sizeof(l)) {
        fseek(f, hdr.m_lines + i, SEEK_SET);
        fread(&l, sizeof(l), 1, f);
        if (l.m_file == file && l.m_line == line) {
            if (ip == -2 || l.m_ip < ip)
                ip = l.m_ip;
        }
    }
    fclose(f);
    return ip;
}

// FUNCTION: LOGS 0x1012c420
int SDB_LIST::M_1012c420(int ip)
{
    s_SDBline l;
    s_SDBhdr hdr;
    if (!Valid())
        return -1;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (f) {
        fread(&hdr, sizeof(hdr), 1, f);
        for (int i = 0; i < hdr.m_linesSize; i += sizeof(l)) {
            fseek(f, hdr.m_lines + i, SEEK_SET);
            fread(&l, sizeof(l), 1, f);
            if (l.m_ip == ip) {
                fclose(f);
                return l.m_file;
            }
        }
        fclose(f);
        return -1;
    }
    return -2;
}

// FUNCTION: LOGS 0x1012c510
int SDB_LIST::M_1012c510(int ip)
{
    s_SDBline l;
    s_SDBhdr hdr;
    if (!Valid())
        return -1;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (f) {
        fread(&hdr, sizeof(hdr), 1, f);
        for (int i = 0; i < hdr.m_linesSize; i += sizeof(l)) {
            fseek(f, hdr.m_lines + i, SEEK_SET);
            fread(&l, sizeof(l), 1, f);
            if (l.m_ip == ip) {
                fclose(f);
                return l.m_line;
            }
        }
        fclose(f);
        return -1;
    }
    return -2;
}

// STUB: LOGS 0x1012c600 register allocation
int SDB_LIST::M_1012c600(int file, int line)
{
    s_SDBhdr hdr;
    int i;
    if (Valid())
        goto ok;
fail:
    return -1;
ok:
    if (!m_cur->m_sel)
        return 0;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (!f)
        goto fail;
    fread(&hdr, sizeof(hdr), 1, f);
    s_SDBinc *inc = new s_SDBinc[hdr.m_nInc];
    fseek(f, hdr.m_inc, SEEK_SET);
    for (int j = 0; j < hdr.m_nInc; j++)
        fread(&inc[j], sizeof(s_SDBinc), 1, f);
    fclose(f);
    int base = 1;
    for (i = 0; i < hdr.m_nInc; i++) {
        if (i + 1 == hdr.m_nInc)
            break;
        if (inc[i].m_file == file) {
            int n = inc[i + 1].m_line - inc[i].m_line;
            n += base;
            if (n > line)
                break;
            base = n;
        }
    }
    int r = inc[i].m_line - base + line + 1;
    delete inc;
    return r;
}

// FUNCTION: LOGS 0x1012c720
int SDB_LIST::M_1012c720()
{
    return CurLine();
}
// FUNCTION: LOGS 0x1012c780
int SDB_LIST::M_1012c780()
{
    s_SCRinstr t;
    if (IsIdle())
        return -1;
    if (!Valid())
        return -1;
    int ip = m_cur->m_s->m_ip;
    for (s_SDBbreak *b = m_cur->m_break; b; b = b->m_next) {
        if (b->m_ip == ip) {
            GetInstr(ip, &t);
            SetInstr(b->m_ip, b->m_instr);
            if (m_cur->m_s->M_100f29a0() != -3)
                return -2;
            SetInstr(ip, t);
            return 0;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1012c900
int SDB_LIST::M_1012c900()
{
    s_SCRinstr t;
    if (IsIdleC())
        return -1;
    if (!Valid())
        return -1;
    GetInstrC(m_cur->m_s->m_ip, &t);
    if (t.m_op == SDB_BREAK)
        M_1012c780();
    do {
        GetInstrC(m_cur->m_s->m_ip, &t);
        if (t.m_op == SDB_BREAK) {
            m_cur->m_file = M_1012c420(m_cur->m_s->m_ip);
            RefreshAll();
            return 0;
        }
        if (m_cur->m_s->m_bp < 0) {
            RefreshAll();
            return -5;
        }
        if (m_cur->m_s->M_100f29a0() != -3) {
            RefreshAll();
            return -4;
        }
    } while (M_1012c510(m_cur->m_s->m_ip) < 0);
    m_cur->m_file = M_1012c420(m_cur->m_s->m_ip);
    M_1012d520();
    return 0;
}

// FUNCTION: LOGS 0x1012cb50
int SDB_LIST::M_1012cb50()
{
    s_SCRinstr t;
    if (IsIdleC())
        return -1;
    if (!Valid())
        return -1;
    GetInstrC(m_cur->m_s->m_ip, &t);
    if (t.m_op == SDB_BREAK)
        M_1012c780();
    int bp = m_cur->m_s->m_bp;
    do {
        GetInstrC(m_cur->m_s->m_ip, &t);
        if (t.m_op == SDB_BREAK) {
            m_cur->m_file = M_1012c420(m_cur->m_s->m_ip);
            RefreshAll();
            return 0;
        }
        if (m_cur->m_s->m_bp < 0) {
            RefreshAll();
            return -5;
        }
        if (m_cur->m_s->M_100f29a0() != -3) {
            RefreshAll();
            return -4;
        }
    } while (M_1012c510(m_cur->m_s->m_ip) < 0 || bp < m_cur->m_s->m_bp);
    m_cur->m_file = M_1012c420(m_cur->m_s->m_ip);
    M_1012d520();
    return 0;
}

// FUNCTION: LOGS 0x1012cdb0
int SDB_LIST::M_1012cdb0(int line)
{
    s_SDBline l;
    s_SDBhdr hdr;
    if (!Valid())
        return -1;
    if (M_1012bc60(line) == 1) {
        FILE *f = fopen(m_cur->m_s->m_file, "rb");
        if (f) {
            fread(&hdr, sizeof(hdr), 1, f);
            for (int i = 0; i < hdr.m_linesSize; i += sizeof(l)) {
                fseek(f, hdr.m_lines + i, SEEK_SET);
                fread(&l, sizeof(l), 1, f);
                if (m_cur->m_file == l.m_file && l.m_line == line)
                    break;
            }
            fclose(f);
            if (i < hdr.m_linesSize) {
                m_cur->m_s->m_ip = M_1012c350(l.m_file, l.m_line);
                m_cur->m_s->m_sp = m_cur->m_s->m_bp + l.m_sp;
                RefreshAll();
                return 0;
            }
            return -4;
        }
        return -3;
    }
    return -2;
}

// FUNCTION: LOGS 0x1012d310
int SDB_LIST::M_1012d310()
{
    if (!m_cur->m_sel)
        return 0;
    if (m_cur->m_sel->m_parent)
        return 0;
    int n = M_1012db50();
    if (m_cur->m_sel->m_next)
        m_cur->m_sel->m_next->m_prev = m_cur->m_sel->m_prev;
    if (m_cur->m_sel->m_prev)
        m_cur->m_sel->m_prev->m_next = m_cur->m_sel->m_next;
    else
        m_cur->m_vars = m_cur->m_sel->m_next;
    s_SDBvar *v = m_cur->m_sel;
    m_cur->m_sel = v->m_next ? v->m_next : v->m_prev;
    delete v;
    return n + 1;
}

// FUNCTION: LOGS 0x1012d3d0
int SDB_LIST::M_1012d3d0()
{
    if (!m_cur->m_sel)
        return -1;
    s_SDBvar *v = M_1012cf30(m_cur->m_sel->m_name);
    if (!v) {
        M_1012db50();
        return -2;
    }
    if (!strcmp(m_cur->m_sel->m_name, v->m_name) && m_cur->m_sel->m_file1 == v->m_file1
        && m_cur->m_sel->m_file2 == v->m_file2 && m_cur->m_sel->m_line1 == v->m_line1
        && m_cur->m_sel->m_line2 == v->m_line2 && m_cur->m_sel->m_addr == v->m_addr)
        return 0;
    v->m_next = m_cur->m_sel->m_next;
    v->m_prev = m_cur->m_sel->m_prev;
    if (m_cur->m_sel->m_next)
        m_cur->m_sel->m_next->m_prev = v;
    if (m_cur->m_sel->m_prev)
        m_cur->m_sel->m_prev->m_next = v;
    else
        m_cur->m_vars = v;
    m_cur->m_sel->m_next = 0;
    m_cur->m_sel->m_prev = 0;
    delete m_cur->m_sel;
    m_cur->m_sel = v;
    return 0;
}

// FUNCTION: LOGS 0x1012d520
int SDB_LIST::M_1012d520()
{
    m_cur->m_sel = m_cur->m_vars;
    int r = 0;
    while (m_cur->m_sel) {
        if (M_1012d3d0())
            r = -1;
        m_cur->m_sel = m_cur->m_sel->m_next;
    }
    m_cur->m_sel = m_cur->m_vars;
    return r;
}

// FUNCTION: LOGS 0x1012d570
int SDB_LIST::M_1012d570()
{
    if (!Valid())
        return -1;
    if (m_cur->m_sel) {
        int line = CurLine();
        int pos = M_1012c600(CurFile(), line);
        int a = M_1012c600(m_cur->m_sel->m_file1, m_cur->m_sel->m_line1);
        int b = M_1012c600(m_cur->m_sel->m_file2, m_cur->m_sel->m_line2);
        if (a <= pos && pos <= b)
            return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012db50
int SDB_LIST::M_1012db50()
{
    if (m_cur->m_sel && !IsIdle() && m_cur->m_sel->m_type && m_cur->m_sel->m_child) {
        Push();
        m_cur->m_sel = m_cur->m_sel->m_child;
        int n = 0;
        while (m_cur->m_sel) {
            Push();
            n += M_1012db50();
            Pop();
            m_cur->m_sel = m_cur->m_sel->m_next;
        }
        Pop();
        s_SDBvar *v = m_cur->m_sel->m_child;
        m_cur->m_sel->m_child = 0;
        while (v) {
            s_SDBvar *t = v;
            v = v->m_next;
            delete t;
            n++;
        }
        return n;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012dce0
int SDB_LIST::M_1012dce0(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_parent)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        m_cur->m_sel = v;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012dd30
int SDB_LIST::M_1012dd30(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_child)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        m_cur->m_sel = v;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012dd80
int SDB_LIST::M_1012dd80(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_prev)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        m_cur->m_sel = v;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012ddd0
int SDB_LIST::M_1012ddd0(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_next)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        m_cur->m_sel = v;
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012de20
int SDB_LIST::M_1012de20(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_parent)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012de70
int SDB_LIST::M_1012de70(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_child)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012dec0
int SDB_LIST::M_1012dec0(int chk)
{
    s_SDBvar *v;
    if (m_cur->m_sel && (v = m_cur->m_sel->m_next)) {
        if (chk) {
            for (int i = 0; i < m_cur->m_nWay; i++) {
                if (m_cur->m_way[i] == v)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}

// FUNCTION: LOGS 0x1012df10
void SDB_LIST::M_1012df10(char *out)
{
    if (!Valid())
        return;
    if (!m_cur->m_sel) {
        *out = 0;
        return;
    }
    strcpy(out, m_cur->m_sel->m_name);
}

// FUNCTION: LOGS 0x1012df70
void SDB_LIST::M_1012df70(char *out)
{
    s_SDBtype t;
    if (!Valid())
        return;
    if (!m_cur->m_sel) {
        *out = 0;
        return;
    }
    if (IsIdle()) {
        strcpy(out, "ERROR: Script is not in execution => value is unknown.");
        return;
    }
    if (!m_cur->m_sel->m_type) {
        strcpy(out, "ERROR: This symbol does not match any debug symbol.");
        return;
    }
    if (!M_1012d570()) {
        strcpy(out, "ERROR: Symbol is found, but is not active in this break.");
        return;
    }
    if (!m_cur->m_sel->m_addr) {
        strcpy(out, "ERROR: adress==00000000.");
        return;
    }
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (!f)
        return;
    fseek(f, m_cur->m_sel->m_type, SEEK_SET);
    fread(&t, sizeof(t), 1, f);
    if (t.m_kind == 17) {
        fseek(f, t.m_base, SEEK_SET);
        fread(&t, sizeof(t), 1, f);
    }
    switch (t.m_kind) {
    case 2:
        sprintf(out, "%d '%c' \"%s\"(char)", *(char *)m_cur->m_sel->m_addr, *(char *)m_cur->m_sel->m_addr,
            (char *)m_cur->m_sel->m_addr);
        break;
    case 3:
        sprintf(out, "%d '%c' \"%s\"(uchar)", *(unsigned char *)m_cur->m_sel->m_addr,
            *(unsigned char *)m_cur->m_sel->m_addr, (char *)m_cur->m_sel->m_addr);
        break;
    case 4:
        sprintf(out, "%d (short)", *(short *)m_cur->m_sel->m_addr);
        break;
    case 5:
        sprintf(out, "%u (ushort)", *(unsigned short *)m_cur->m_sel->m_addr);
        break;
    case 6:
        sprintf(out, "%d (int)", *(int *)m_cur->m_sel->m_addr);
        break;
    case 7:
        sprintf(out, "%u (uint)", *(unsigned int *)m_cur->m_sel->m_addr);
        break;
    case 8:
        sprintf(out, "%d (long)", *(long *)m_cur->m_sel->m_addr);
        break;
    case 9:
        sprintf(out, "%u (ulong)", *(unsigned long *)m_cur->m_sel->m_addr);
        break;
    case 10:
        sprintf(out, "%e (float)", *(float *)m_cur->m_sel->m_addr);
        break;
    case 11:
        sprintf(out, "%e (double)", *(double *)m_cur->m_sel->m_addr);
        break;
    case 14:
        sprintf(out, "%d (enum)", *(int *)m_cur->m_sel->m_addr);
        break;
    case 12:
        sprintf(out, "* %p", m_cur->m_sel->m_addr);
        break;
    case 13:
        sprintf(out, "[] %p", m_cur->m_sel->m_addr);
        break;
    case 15:
        sprintf(out, "struct %p", m_cur->m_sel->m_addr);
        break;
    case 16:
        sprintf(out, "union %p", m_cur->m_sel->m_addr);
        break;
    default:
        sprintf(out, "\?\?\?");
        break;
    }
    fclose(f);
}

// FUNCTION: LOGS 0x1012e410
int SDB_LIST::M_1012e410(char *val)
{
    s_SDBtype t;
    if (!Valid())
        return -1;
    if (!m_cur->m_sel) {
        *val = 0;
        return -2;
    }
    if (IsIdle()) {
        strcpy(val, "ERROR: Script is not in execution => value is unknown.");
        return -3;
    }
    if (!m_cur->m_sel->m_type) {
        strcpy(val, "ERROR: This symbol does not match any debug symbol.");
        return -4;
    }
    if (!M_1012d570()) {
        strcpy(val, "ERROR: Symbol is found, but is not active in this break.");
        return -5;
    }
    if (!m_cur->m_sel->m_addr) {
        strcpy(val, "ERROR: adress==00000000.");
        return -6;
    }
    *m_cur->m_sel->m_addr = 1;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (f) {
        fseek(f, m_cur->m_sel->m_type, SEEK_SET);
        fread(&t, sizeof(t), 1, f);
        if (t.m_kind == 17) {
            fseek(f, t.m_base, SEEK_SET);
            fread(&t, sizeof(t), 1, f);
        }
        switch (t.m_kind) {
        case 2:
            if (val && strlen(val) == 3 && val[0] == '\'' && val[2] == '\'')
                *(char *)m_cur->m_sel->m_addr = val[1];
            else
                *(char *)m_cur->m_sel->m_addr = (char)atoi(val);
            break;
        case 3:
            if (val && strlen(val) == 3 && val[0] == '\'' && val[2] == '\'')
                *(unsigned char *)m_cur->m_sel->m_addr = val[1];
            else
                *(unsigned char *)m_cur->m_sel->m_addr = (unsigned char)atoi(val);
            break;
        case 4:
            *(short *)m_cur->m_sel->m_addr = (short)atoi(val);
            break;
        case 5:
            *(unsigned short *)m_cur->m_sel->m_addr = (unsigned short)atoi(val);
            break;
        case 6:
            *(int *)m_cur->m_sel->m_addr = atoi(val);
            break;
        case 7:
            *(unsigned int *)m_cur->m_sel->m_addr = atoi(val);
            break;
        case 8:
            *(long *)m_cur->m_sel->m_addr = atoi(val);
            break;
        case 9:
            *(unsigned long *)m_cur->m_sel->m_addr = atoi(val);
            break;
        case 10:
            *(float *)m_cur->m_sel->m_addr = (float)atof(val);
            break;
        case 11:
            *(double *)m_cur->m_sel->m_addr = atof(val);
            break;
        case 14:
            *m_cur->m_sel->m_addr = atoi(val);
            break;
        default:
            return -8;
        }
        fclose(f);
    }
    M_1012df70(val);
    return 0;
}

// FUNCTION: LOGS 0x1012e780
int SDB_LIST::M_1012e780()
{
    s_SDBvar *v = m_cur->m_sel;
    if (v) {
        for (int i = 0; i < m_cur->m_nWay; i++) {
            if (m_cur->m_way[i] == v)
                return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1012e7c0
int SDB_LIST::M_1012e7c0()
{
    return Push();
}

// FUNCTION: LOGS 0x1012e7f0
int SDB_LIST::M_1012e7f0()
{
    if (m_cur->m_nWay > 0) {
        m_cur->m_sel = m_cur->m_way[0];
        for (int i = 1; i < m_cur->m_nWay; i++)
            m_cur->m_way[i - 1] = m_cur->m_way[i];
        m_cur->m_nWay--;
        return 1;
    }
    return 0;
}

// STUB: LOGS 0x1012e850 register allocation (eax/edx)
void SDB_LIST::M_1012e850(s_SDBvar *v)
{
    s_SDBtype t;
    if (!Valid())
        return;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (!f)
        return;
    fseek(f, v->m_type, SEEK_SET);
    fread(&t, sizeof(t), 1, f);
    if (t.m_kind == 17) {
        fseek(f, t.m_base, SEEK_SET);
        fread(&t, sizeof(t), 1, f);
    }
    fclose(f);
    if (!v->m_parent) {
        if (v->m_scope == 2)
            v->m_addr = &m_cur->m_s->m_globals[v->m_ofs];
        else
            v->m_addr = &m_cur->m_s->m_stack[m_cur->m_s->m_bp + v->m_ofs];
    }
    for (s_SDBvar *c = v->m_child; c; c = c->m_next) {
        if (t.m_kind == 12)
            c->m_addr = *(int **)v->m_addr;
        else
            c->m_addr = (int *)(c->m_14 + (char *)v->m_addr);
        M_1012e850(c);
    }
}
// FUNCTION: LOGS 0x1012e970
int SDB_LIST::M_1012e970(char *name)
{
    char buf[500];
    s_SAVbreak b;
    s_SAVhdr hdr;
    s_SAVscript s;
    GetCurrentDirectory(260, buf);
    strcat(buf, "\\dev\\compiler\\dbg.sav");
    FILE *f = fopen(buf, "rb");
    if (!f)
        return -1;
    fread(&hdr, sizeof(hdr), 1, f);
    while (hdr.m_first) {
        fseek(f, hdr.m_first, SEEK_SET);
        fread(&s, sizeof(s), 1, f);
        fseek(f, s.m_name, SEEK_SET);
        fread(buf, s.m_len, 1, f);
        if (!strcmp(buf, name)) {
            while (s.m_break) {
                fseek(f, s.m_break, SEEK_SET);
                fread(&b, sizeof(b), 1, f);
                m_cur->m_file = b.m_file;
                InsertBreakPoint(b.m_line);
                s.m_break = b.m_next;
            }
            break;
        }
        hdr.m_first = s.m_next;
    }
    fclose(f);
    return 0;
}

// STUB: LOGS 0x1012eaf0 one load scheduled earlier; needs static g_110a15cc
int SDB_LIST::M_1012eaf0()
{
    char buf[500];
    s_SAVbreak b;
    s_SAVscript s;
    s_SAVhdr hdr;
    long pos;
    GetCurrentDirectory(260, buf);
    strcat(buf, "\\dev\\compiler\\dbg.sav");
    FILE *f = fopen(buf, "rb");
    if (!f) {
        f = fopen(buf, "wb");
        if (!f)
            return -1;
        hdr.m_first = 0;
        hdr.m_free = 0;
        fwrite(&hdr, sizeof(hdr), 1, f);
    }
    fclose(f);
    f = fopen(buf, "rb+");
    fread(&hdr, sizeof(hdr), 1, f);
    for (s_SDB *n = m_head; n; n = n->m_next) {
        pos = hdr.m_first;
        while (pos) {
            fseek(f, pos, SEEK_SET);
            fread(&s, sizeof(s), 1, f);
            fseek(f, s.m_name, SEEK_SET);
            fread(buf, s.m_len, 1, f);
            if (!strcmp(buf, n->m_name))
                break;
            pos = s.m_next;
        }
        if (!pos) {
            fseek(f, 0, SEEK_END);
            s.m_name = (pos = ftell(f)) + sizeof(s);
            s.m_len = strlen(n->m_name) + 1;
            s.m_break = 0;
            s.m_next = hdr.m_first;
            fwrite(&s, sizeof(s), 1, f);
            fwrite(n->m_name, s.m_len, 1, f);
            hdr.m_first = pos;
        }
        while (s.m_break) {
            long p = s.m_break;
            fseek(f, p, SEEK_SET);
            fread(&b, sizeof(b), 1, f);
            s.m_break = b.m_next;
            b.m_next = hdr.m_free;
            hdr.m_free = p;
            fseek(f, p, SEEK_SET);
            fread(&b, sizeof(b), 1, f);
        }
        for (s_SDBbreak *k = n->m_break; k; k = k->m_next) {
            long p;
            if (hdr.m_free) {
                p = hdr.m_free;
                fseek(f, p, SEEK_SET);
                fread(&b, sizeof(b), 1, f);
                hdr.m_free = b.m_next;
            } else {
                fseek(f, 0, SEEK_END);
                p = ftell(f);
            }
            b.m_file = k->m_file;
            b.m_line = k->m_line;
            b.m_next = s.m_break;
            fseek(f, p, SEEK_SET);
            fwrite(&b, sizeof(b), 1, f);
            s.m_break = p;
        }
        fseek(f, pos, SEEK_SET);
        fwrite(&s, sizeof(s), 1, f);
    }
    fseek(f, 0, SEEK_SET);
    fwrite(&hdr, sizeof(hdr), 1, f);
    fclose(f);
    return 0;
}

// FUNCTION: LOGS 0x1012ee00
void SDB_LIST::M_1012ee00()
{
    M_1012eaf0();
    while (m_head) {
        m_cur = m_head;
        m_head = m_head->m_next;
        while (m_cur->m_break) {
            s_SDBbreak *b = m_cur->m_break;
            m_cur->m_break = b->m_next;
            delete b;
        }
        m_cur->m_sel = m_cur->m_vars;
        while (m_cur->m_sel) {
            M_1012db50();
            s_SDBvar *v = m_cur->m_sel;
            m_cur->m_sel = m_cur->m_sel->m_next;
            m_cur->m_vars = m_cur->m_sel;
            delete v;
        }
        delete m_cur;
    }
    m_cur = 0;
}

// FUNCTION: LOGS 0x1012ef10
void SDB_LIST::M_1012ef10(int all)
{
    if (all == 1) {
        while (g_110a15cc)
            SCR_DeleteScript(g_110a15cc->m_handle);
    }
    M_1012ee00();
}
