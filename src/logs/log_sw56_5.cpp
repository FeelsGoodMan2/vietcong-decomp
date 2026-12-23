// logs.dll: SDB_LIST, look up a local variable of the script debugger by name.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct SCRIPT {
    int _00[10];
    int m_ip;                   // +0x28
    int _2c[4];
    int m_state;                // +0x3c
    char *m_file;               // +0x40
    int m_handle;               // +0x44
    SCRIPT *m_next;             // +0x48
};

struct s_SDBhdr {
    long m_lines;               // +0x00
    int m_linesSize;            // +0x04
    int _08[2];
    long m_vars;                // +0x10
    int _14;
    int m_nVars;                // +0x18
    long m_inc;                 // +0x1c
    int _20;
    int m_nInc;                 // +0x24
    long m_files;               // +0x28
    int _2c;
    int m_nFiles;               // +0x30
};

struct s_SDBsym {
    long m_name;                // +0x00
    int m_len;                  // +0x04
    long m_type;                // +0x08
    int m_scope;                // +0x0c
    int m_ofs;                  // +0x10
    int m_file1;                // +0x14
    int m_file2;                // +0x18
    int m_line1;                // +0x1c
    int m_line2;                // +0x20
};

struct s_SDBvar {
    int _00[10];
    s_SDBvar *m_child;          // +0x28
    s_SDBvar *m_parent;         // +0x2c
    int _30[2];

    s_SDBvar(char *name, int scope, int ofs, long type, int a5, int file1, int file2, int line1, int line2,
        s_SDBvar *child, s_SDBvar *parent); // 0x1012b300
};

struct s_SDB {
    SCRIPT *m_s;                // +0x00
    int _04[5];
    s_SDBvar *m_sel;            // +0x18
};

static SCRIPT *g_110a15cc;
extern char g_110a11e0[];
extern char g_110a13d4[];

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
    int IsBreak() { return Valid() && m_cur->m_s->m_state == -3; }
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

    int M_1012c420(int ip); // 0x1012c420
    int M_1012c510(int ip); // 0x1012c510
    int M_1012c600(int file, int line); // 0x1012c600
    s_SDBvar *M_1012cf30(char *name); // 0x1012cf30
    void M_1012e850(s_SDBvar *v); // 0x1012e850
};

// STUB: LOGS 0x1012cf30 complete logic; prologue register saves and block layout differ
s_SDBvar *SDB_LIST::M_1012cf30(char *name)
{
    s_SDBhdr hdr;
    s_SDBsym sym;
    s_SDBsym best;
    if (!Valid())
        return 0;
    if (m_cur->m_sel && m_cur->m_sel->m_parent)
        return 0;
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (!f)
        return 0;
    fread(&hdr, sizeof(hdr), 1, f);
    int cur = M_1012c600(CurFile(), CurLine());
    int bestStart = -1;
    for (int i = 0; i < hdr.m_nVars; i++) {
        fseek(f, hdr.m_vars + i * sizeof(sym), SEEK_SET);
        fread(&sym, sizeof(sym), 1, f);
        fseek(f, sym.m_name, SEEK_SET);
        fread(g_110a13d4, sym.m_len, 1, f);
        g_110a13d4[sym.m_len] = 0;
        int start = M_1012c600(sym.m_file1, sym.m_line1);
        int end = M_1012c600(sym.m_file2, sym.m_line2);
        if (!strcmp(name, g_110a13d4) && start <= cur && cur <= end && bestStart < start) {
            best = sym;
            strcpy(g_110a11e0, g_110a13d4);
            bestStart = start;
        }
    }
    s_SDBvar *v = 0;
    if (bestStart != -1) {
        v = new s_SDBvar(g_110a11e0, best.m_scope, best.m_ofs, best.m_type, 0, best.m_file1,
            best.m_file2, best.m_line1, best.m_line2, 0, 0);
        M_1012e850(v);
    }
    fclose(f);
    return v;
}
