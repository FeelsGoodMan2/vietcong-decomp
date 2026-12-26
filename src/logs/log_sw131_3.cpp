// logs.dll: script virtual machine: loading a compiled script, copying a script, text of the last error.
#include <stdio.h>
#include <string.h>

struct s_SCRinstr {             // 0x0c
    int m_op;                   // +0x00
    int m_a;                    // +0x04
    int m_b;                    // +0x08
};

struct s_VarItem {              // 0x1c, external function
    char *m_name;               // +0x00
    void *m_value;              // +0x04
    int _08[5];
};

struct SCRIPT {
    int m_nParams;              // +0x00
    int m_04;                   // +0x04 entry point
    int m_08;                   // +0x08
    int *m_paramType;           // +0x0c
    s_VarItem *m_item;          // +0x10
    s_SCRinstr *m_code;         // +0x14
    int *m_globals;             // +0x18
    int *m_stack;               // +0x1c
    int m_sp;                   // +0x20
    int m_bp;                   // +0x24
    int m_ip;                   // +0x28
    int m_2c;                   // +0x2c
    int m_nItem;                // +0x30
    int m_nCode;                // +0x34
    int m_nGlobals;             // +0x38
    int m_state;                // +0x3c
    char *m_file;               // +0x40

    char *M_100f0c30();
    int M_100f1380(int *params, int n); // 0x100f1380
};

class c_LogScript;

class c_LogVarTab : public SCRIPT {
public:
    int M_100f0e20(char *buf, int *table, unsigned int mode);
    int M_100f10c0(c_LogVarTab *src, void *data);
};

extern char g_10ff39d8[];
extern int g_10180cbc[];

// FUNCTION: LOGS 0x100f0c30
char *SCRIPT::M_100f0c30()
{
    char buf[150];
    g_10ff39d8[0] = 0;
    if (m_state == -2) {
        if (m_code[m_ip].m_op != 0x88)
            sprintf(g_10ff39d8, "XCALL: extern function is not enabled.\nregisters:\nrip: %d\nrbp: %d\nrsp: %d\n", m_ip, m_bp, m_sp);
        else
            sprintf(g_10ff39d8, "XCALL: extern function '%s' is not enabled.\nregisters:\nrip: %d\nrbp: %d\nrsp: %d\n",
                m_item[m_code[m_ip].m_a].m_name, m_ip, m_bp, m_sp);
    } else if (m_state == -999) {
        if (m_code[m_ip].m_op != 0x88)
            sprintf(g_10ff39d8, "XCALL: Inconsystency detected during XCALL.\nregisters:\nrip: %d\nrbp: %d\nrsp: %d\n", m_ip, m_bp, m_sp);
        else
            sprintf(g_10ff39d8, "ERROR: Inconsystency detected.\nregisters:\nrip: %d\nrbp: %d\nrsp: %d\n", m_ip, m_bp, m_sp);
    } else {
        if (m_ip < 0 || m_ip >= m_nCode) {
            sprintf(buf, "rip: register out of range; is %d and must be in {0,...,%d}.\n", m_ip, m_nCode - 1);
            strcat(g_10ff39d8, buf);
        }
        if (m_bp < 0) {
            sprintf(buf, "rbp: register out of range; is %d and must be greater zero.\n", m_bp);
            strcat(g_10ff39d8, buf);
        }
        if (m_sp < 0) {
            sprintf(buf, "rsp: register out of range; is %d and must be greater zero.\n", m_bp);
            strcat(g_10ff39d8, buf);
        }
    }
    return g_10ff39d8;
}

// STUB: LOGS 0x100f0e20 complete logic; original loads mode twice, ours keeps it in a register
int c_LogVarTab::M_100f0e20(char *buf, int *table, unsigned int mode)
{
    int i;
    int *p = (int *)buf;
    m_nParams = *p++;
    m_04 = *p++;
    m_08 = *p++;
    if (m_nParams > 0) {
        m_paramType = new int[m_nParams];
        memcpy(m_paramType, p, m_nParams * 4);
        p += m_nParams;
    } else
        m_paramType = 0;
    m_nGlobals = *p++;
    if (m_nGlobals > 0) {
        m_globals = new int[m_nGlobals];
        memcpy(m_globals, p, m_nGlobals * 4);
        p += m_nGlobals;
    } else
        m_globals = 0;
    int n = *p++;
    for (; n > 0; n--) {
        int k = *p++;
        m_globals[k] = (int)&m_globals[m_globals[k]];
    }
    m_nCode = *p++;
    if (m_nCode > 0) {
        s_SCRinstr *ext = (s_SCRinstr *)mode;
        if (!ext) {
            m_code = new s_SCRinstr[m_nCode];
            memcpy(m_code, p, m_nCode * sizeof(s_SCRinstr));
            p += m_nCode * 3;
        } else {
            m_code = ext;
            p += m_nCode * 3;
        }
    } else
        m_code = 0;
    if (!mode) {
        if (m_04 < 0) {
            m_04 = -1 - m_04;
            for (i = 0; i < m_nCode; i++)
                m_code[i].m_op = g_10180cbc[m_code[i].m_op];
        }
    } else {
        if (m_04 < 0)
            m_04 = -1 - m_04;
    }
    m_nItem = *p++;
    if (m_nItem > 0) {
        m_item = new s_VarItem[m_nItem];
        memcpy(m_item, p, m_nItem * sizeof(s_VarItem));
        char *q = (char *)(p + m_nItem * 7);
        for (i = 0; i < m_nItem; i++) {
            int l = strlen(q) + 1;
            m_item[i].m_name = new char[l];
            strcpy(m_item[i].m_name, q);
            q += l;
        }
    } else
        m_item = 0;
    m_file = 0;
    m_state = -1;
    M_100f1380(table, 1);
    return 0;
}

// FUNCTION: LOGS 0x100f10c0
int c_LogVarTab::M_100f10c0(c_LogVarTab *src, void *data)
{
    int i;
    m_nParams = src->m_nParams;
    m_04 = src->m_04;
    m_08 = src->m_08;
    m_paramType = new int[m_nParams];
    for (i = 0; i < m_nParams; i++)
        m_paramType[i] = src->m_paramType[i];
    m_nGlobals = src->m_nGlobals;
    m_globals = new int[m_nGlobals];
    memcpy(m_globals, src->m_globals, m_nGlobals * 4);
    m_nCode = src->m_nCode;
    if (!data) {
        m_code = new s_SCRinstr[m_nCode];
        memcpy(m_code, src->m_code, m_nCode * sizeof(s_SCRinstr));
    } else
        m_code = (s_SCRinstr *)data;
    m_stack = 0;
    m_sp = 0;
    m_bp = 0;
    m_ip = 0;
    m_2c = 0;
    m_nItem = src->m_nItem;
    if (m_nItem > 0) {
        m_item = new s_VarItem[m_nItem];
        memcpy(m_item, src->m_item, m_nItem * sizeof(s_VarItem));
        for (i = 0; i < m_nItem; i++) {
            m_item[i].m_name = new char[strlen(src->m_item[i].m_name) + 1];
            strcpy(m_item[i].m_name, src->m_item[i].m_name);
        }
    } else
        m_item = 0;
    m_state = src->m_state;
    if (src->m_file) {
        m_file = new char[strlen(src->m_file) + 1];
        strcpy(m_file, src->m_file);
    } else
        m_file = 0;
    return 0;
}
