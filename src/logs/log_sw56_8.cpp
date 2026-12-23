// logs.dll: SDB_LIST, expand the members of the selected variable of the script debugger.
#include <windows.h>
#include <stdio.h>
#include <string.h>

struct SCRIPT {
    int _00[15];
    int m_state;                // +0x3c
    char *m_file;               // +0x40
    int m_handle;               // +0x44
    SCRIPT *m_next;             // +0x48
};

struct s_SDBtype {
    int m_kind;                 // +0x00
    int _04;
    int m_08;                   // +0x08
    int m_size;                 // +0x0c
    int m_count;                // +0x10
    long m_name;                // +0x14
    int m_len;                  // +0x18
    long m_base;                // +0x1c
    long m_next;                // +0x20
};

struct s_SDBvar {
    char *m_name;               // +0x00
    int _04[3];
    long m_type;                // +0x10
    int _14;
    int m_file1;                // +0x18
    int m_file2;                // +0x1c
    int m_line1;                // +0x20
    int m_line2;                // +0x24
    s_SDBvar *m_child;          // +0x28
    s_SDBvar *m_parent;         // +0x2c
    s_SDBvar *m_next;           // +0x30
    s_SDBvar *m_prev;           // +0x34

    s_SDBvar(char *name, int scope, int ofs, long type, int a5, int file1, int file2, int line1, int line2,
        s_SDBvar *child, s_SDBvar *parent); // 0x1012b300
};

struct s_SDB {
    SCRIPT *m_s;                // +0x00
    int _04[5];
    s_SDBvar *m_sel;            // +0x18
};

static SCRIPT *g_110a15cc;

static inline SCRIPT *SCR_Check(SCRIPT *p)
{
    for (SCRIPT *s = g_110a15cc; s; s = s->m_next) {
        if (s == p)
            return p;
    }
    return 0;
}

static inline void AddVar(s_SDBvar *&first, s_SDBvar *v)
{
    if (!first) {
        first = v;
    } else {
        s_SDBvar *p = first;
        while (p->m_next)
            p = p->m_next;
        p->m_next = v;
        v->m_prev = p;
    }
}

struct SDB_LIST {
    s_SDB *m_head;              // +0x00
    s_SDB *m_cur;               // +0x04

    int Valid() { return m_cur && SCR_Check(m_cur->m_s); }
    int IsIdle() { return Valid() && m_cur->m_s->m_state != -3; }

    int M_1012d570(); // 0x1012d570
    int M_1012d690(); // 0x1012d690
    void M_1012e850(s_SDBvar *v); // 0x1012e850
};

// STUB: LOGS 0x1012d690 complete logic; frame 12 bytes larger and zero register
int SDB_LIST::M_1012d690()
{
    s_SDBtype t;
    s_SDBtype save;
    char buf[512];
    if (!Valid())
        return -1;
    if (!m_cur->m_sel)
        return 0;
    if (IsIdle())
        return 0;
    if (!m_cur->m_sel->m_type)
        return 0;
    if (!M_1012d570())
        return 0;
    if (m_cur->m_sel->m_child) {
        int n = 0;
        for (s_SDBvar *p = m_cur->m_sel->m_child; p; p = p->m_next)
            n++;
        return n;
    }
    FILE *f = fopen(m_cur->m_s->m_file, "rb");
    if (!f)
        return 0;
    int count = 0;
    s_SDBvar *first = 0;
    fseek(f, m_cur->m_sel->m_type, SEEK_SET);
    fread(&t, sizeof(t), 1, f);
    if (t.m_kind == 0x11) {
        fseek(f, t.m_base, SEEK_SET);
        fread(&t, sizeof(t), 1, f);
    }
    long pos = t.m_base;
    while (pos) {
        if (t.m_kind == 0xc) {
            save = t;
            fseek(f, pos, SEEK_SET);
            fread(&t, sizeof(t), 1, f);
            if (!t.m_name) {
                strcpy(buf, " ");
            } else {
                fseek(f, t.m_name, SEEK_SET);
                fread(buf, t.m_len, 1, f);
            }
            s_SDBvar *s = m_cur->m_sel;
            s_SDBvar *v = new s_SDBvar(buf, 0, 0, save.m_base, 0, s->m_file1, s->m_file2, s->m_line1,
                s->m_line2, 0, s);
            t = save;
            AddVar(first, v);
            count++;
            break;
        } else if (t.m_kind == 0xd) {
            int n = t.m_count;
            int i = 0;
            fseek(f, pos, SEEK_SET);
            fread(&t, sizeof(t), 1, f);
            do {
                sprintf(buf, "[%02d]", i);
                s_SDBvar *s = m_cur->m_sel;
                s_SDBvar *v = new s_SDBvar(buf, 0, 0, pos, t.m_size * i + t.m_08, s->m_file1, s->m_file2,
                    s->m_line1, s->m_line2, 0, s);
                if (i < n)
                    AddVar(first, v);
                count++;
                i++;
            } while (i < n);
            break;
        } else {
            fseek(f, pos, SEEK_SET);
            fread(&t, sizeof(t), 1, f);
            if (!t.m_name) {
                strcpy(buf, " ");
            } else {
                fseek(f, t.m_name, SEEK_SET);
                fread(buf, t.m_len, 1, f);
            }
            s_SDBvar *s = m_cur->m_sel;
            s_SDBvar *v = new s_SDBvar(buf, 0, 0, pos, t.m_08, s->m_file1, s->m_file2, s->m_line1,
                s->m_line2, 0, s);
            AddVar(first, v);
            count++;
            pos = t.m_next;
        }
    }
    fclose(f);
    m_cur->m_sel->m_child = first;
    M_1012e850(m_cur->m_sel);
    return count;
}
