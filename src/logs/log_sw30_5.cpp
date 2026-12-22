// logs.dll: COM_IFB_* (parser for [group] / key = param, param files).
#include <windows.h>
#include <stdlib.h>
#include <string.h>

struct s_IFBnode {
    char *m_name;               // +0x00
    int m_line;                 // +0x04
    int m_col;                  // +0x08
    s_IFBnode *m_child;         // +0x0c, group -> keys, key -> params
    s_IFBnode *m_next;          // +0x10
    s_IFBnode *m_prev;          // +0x14
};

struct _parsed_buffer_t {
    char *m_text;               // +0x00
    int m_size;                 // +0x04
    int m_pos;                  // +0x08
    int m_line;                 // +0x0c
    int m_col;                  // +0x10
    char m_err[0x200];          // +0x14
    s_IFBnode *m_groups;        // +0x214
};

void *BF_FileOpen(char *name, unsigned long mode, int flag); // 0x1001a120
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
unsigned long BF_FileRead(void *f, void *buf, unsigned long n); // 0x1001a7a0
int LOG_10068c40(_parsed_buffer_t *b); // 0x10068c40

static inline int IFB_Check(_parsed_buffer_t *b)
{
    s_IFBnode *g, *n, *k, *q;

    g = b->m_groups;
    if (!g)
        return 0;
    while (g->m_next)
        g = g->m_next;
    while (g) {
        for (n = g->m_next; n; n = n->m_next) {
            if (_stricmp(g->m_name, n->m_name) == 0) {
                if (!g->m_child) {
                    g->m_child = n->m_child;
                } else {
                    k = g->m_child;
                    while (k->m_next)
                        k = k->m_next;
                    k->m_next = n->m_child;
                    if (n->m_child)
                        n->m_child->m_prev = k;
                }
                if (n->m_next)
                    n->m_next->m_prev = n->m_prev;
                if (n->m_prev)
                    n->m_prev->m_next = n->m_next;
                q = n;
                n = n->m_prev;
                if (q->m_name)
                    free(q->m_name);
                free(q);
            }
        }
        g = g->m_prev;
    }
    for (g = b->m_groups; g; g = g->m_next) {
        for (k = g->m_child; k; k = k->m_next) {
            for (q = k->m_next; q; q = q->m_next) {
                if (_stricmp(k->m_name, q->m_name) == 0) {
                    b->m_line = q->m_line;
                    b->m_col = q->m_col;
                    strcpy(b->m_err, "key name already used.");
                    return -1;
                }
            }
        }
    }
    return 0;
}

// STUB: LOGS 0x10068970 complete; the strcpy + return 0 error blocks get tail-merged, separate in the original
int COM_IFB_Init(_parsed_buffer_t *b, char *name)
{
    void *f;

    b->m_text = 0;
    b->m_size = 0;
    b->m_pos = 0;
    b->m_line = 1;
    b->m_col = 1;
    b->m_err[0] = 0;
    b->m_groups = 0;
    f = BF_FileOpen(name, 0x80000000, 0);
    if (!f) {
        strcpy(b->m_err, "cannot open source file.");
        return 0;
    }
    b->m_size = (int)BF_FileSize(f);
    if (b->m_size < 0) {
        strcpy(b->m_err, "incorrect source file length.");
        BF_FileClose(f);
        return 0;
    }
    if (b->m_size > 0) {
        b->m_text = (char *)malloc(b->m_size);
        if (!b->m_text) {
            strcpy(b->m_err, "out of memory.");
            BF_FileClose(f);
            return 0;
        }
        if (b->m_size > (int)BF_FileRead(f, b->m_text, b->m_size)) {
            strcpy(b->m_err, "cannot read source file.");
            free(b->m_text);
            BF_FileClose(f);
            return 0;
        }
    } else {
        b->m_text = 0;
    }
    b->m_pos = 0;
    BF_FileClose(f);
    if (LOG_10068c40(b) || IFB_Check(b))
        return 0;
    return 1;
}

static inline int IFB_Peek(_parsed_buffer_t *b)
{
    if (b->m_pos < 0)
        return 999;
    if (b->m_pos >= b->m_size)
        return 999;
    return b->m_text[b->m_pos];
}

static inline int IFB_Next(_parsed_buffer_t *b)
{
    if (b->m_pos < b->m_size) {
        b->m_pos++;
        b->m_col++;
    }
    return 0;
}

// FUNCTION: LOGS 0x10069950
int LOG_10069950(_parsed_buffer_t *b)
{
    if (b->m_pos < b->m_size) {
        b->m_pos++;
        b->m_col++;
    }
    return 0;
}

// FUNCTION: LOGS 0x10069970
int LOG_10069970(_parsed_buffer_t *b)
{
    if (b->m_pos < 0)
        return 999;
    if (b->m_pos >= b->m_size)
        return 999;
    return b->m_text[b->m_pos];
}

// FUNCTION: LOGS 0x100699a0
int LOG_100699a0(_parsed_buffer_t *b)
{
    while (IFB_Peek(b) == ' ' || IFB_Peek(b) == '\t')
        IFB_Next(b);
    return 0;
}

// FUNCTION: LOGS 0x100699e0
int LOG_100699e0(_parsed_buffer_t *b)
{
    while (IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999)
        IFB_Next(b);
    return 0;
}

// FUNCTION: LOGS 0x10069a40
int LOG_10069a40(_parsed_buffer_t *b)
{
    while (IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999)
        LOG_10069950(b);
    if (IFB_Peek(b) != 999) {
        IFB_Next(b);
        IFB_Next(b);
        b->m_col = 1;
        b->m_line++;
    }
    return 0;
}

// FUNCTION: LOGS 0x10069ae0
int LOG_10069ae0(_parsed_buffer_t *b)
{
    if (b->m_text)
        free(b->m_text);
    b->m_text = 0;
    b->m_size = 0;
    b->m_pos = 0;
    if (b->m_groups) {
        while (b->m_groups->m_prev)
            b->m_groups = b->m_groups->m_prev;
        do {
            s_IFBnode *g = b->m_groups;
            b->m_groups = g->m_next;
            if (g->m_child) {
                while (g->m_child->m_prev)
                    g->m_child = g->m_child->m_prev;
                do {
                    s_IFBnode *k = g->m_child;
                    g->m_child = k->m_next;
                    if (k->m_child) {
                        while (k->m_child->m_prev)
                            k->m_child = k->m_child->m_prev;
                        do {
                            s_IFBnode *p = k->m_child;
                            k->m_child = p->m_next;
                            if (p->m_name)
                                free(p->m_name);
                            free(p);
                        } while (k->m_child);
                    }
                    if (k->m_name)
                        free(k->m_name);
                    free(k);
                } while (g->m_child);
            }
            if (g->m_name)
                free(g->m_name);
            free(g);
        } while (b->m_groups);
    }
    return 0;
}

// FUNCTION: LOGS 0x10069c10
int COM_IFB_GetError(_parsed_buffer_t *b, int *line, int *col, char *buf, int len)
{
    int i;

    if (!b->m_err[0])
        return 0;
    if (line)
        *line = b->m_line;
    if (col)
        *col = b->m_col;
    if (buf && len > 0) {
        for (i = 0; i < len - 1 && b->m_err[i]; i++)
            buf[i] = b->m_err[i];
        buf[i] = 0;
    }
    return 1;
}

// FUNCTION: LOGS 0x10069c70
int COM_IFB_GetNumGroups(_parsed_buffer_t *b)
{
    s_IFBnode *g;
    int i;

    i = 0;
    for (g = b->m_groups; g; g = g->m_next)
        i++;
    return i;
}

// FUNCTION: LOGS 0x10069c90
int COM_IFB_GetNthGroup(_parsed_buffer_t *b, int n, char *buf, int len)
{
    s_IFBnode *g;
    int i;

    if (!buf || len <= 0)
        return 0;
    i = 0;
    for (g = b->m_groups; g; g = g->m_next) {
        if (i == n)
            break;
        i++;
    }
    if (!g)
        return 0;
    for (i = 0; i < len - 1 && g->m_name[i]; i++)
        buf[i] = g->m_name[i];
    buf[i] = 0;
    return 1;
}

// FUNCTION: LOGS 0x10069cf0
int COM_IFB_GroupExists(_parsed_buffer_t *b, const char *group)
{
    s_IFBnode *g;

    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10069d30
int COM_IFB_GetGroupNumKeys(_parsed_buffer_t *b, const char *group)
{
    s_IFBnode *g, *k;
    int i;

    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            i = 0;
            for (k = g->m_child; k; k = k->m_next)
                i++;
            return i;
        }
    }
    return -1;
}

// FUNCTION: LOGS 0x10069d80
int COM_IFB_GetGroupNumKeys(_parsed_buffer_t *b, int n)
{
    s_IFBnode *g, *k;
    int i;

    i = 0;
    for (g = b->m_groups; g; g = g->m_next) {
        if (i == n)
            break;
        i++;
    }
    if (g) {
        i = 0;
        for (k = g->m_child; k; k = k->m_next)
            i++;
        return i;
    }
    return -1;
}

// FUNCTION: LOGS 0x10069dc0
int COM_IFB_GetGroupNthKey(_parsed_buffer_t *b, const char *group, int n, char *buf, int len)
{
    s_IFBnode *g, *k;
    int i;

    if (!buf || len <= 0)
        return 0;
    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            i = 0;
            for (k = g->m_child; k; k = k->m_next) {
                if (i == n)
                    break;
                i++;
            }
            if (!k)
                return 0;
            for (i = 0; i < len - 1 && k->m_name[i]; i++)
                buf[i] = k->m_name[i];
            buf[i] = 0;
            return 1;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10069e50
int COM_IFB_GroupKeyExists(_parsed_buffer_t *b, const char *group, const char *key)
{
    s_IFBnode *g, *k;

    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            for (k = g->m_child; k; k = k->m_next) {
                if (_stricmp(key, k->m_name) == 0) {
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10069eb0
int COM_IFB_GetGroupKeyNumParams(_parsed_buffer_t *b, const char *group, const char *key)
{
    s_IFBnode *g, *k, *p;
    int i;

    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            for (k = g->m_child; k; k = k->m_next) {
                if (_stricmp(key, k->m_name) == 0) {
                    i = 0;
                    for (p = k->m_child; p; p = p->m_next)
                        i++;
                    return i;
                }
            }
            return -1;
        }
    }
    return -1;
}

// FUNCTION: LOGS 0x10069f20
int COM_IFB_GetGroupKeyNthParam(_parsed_buffer_t *b, const char *group, const char *key, int n, char *buf, int len)
{
    s_IFBnode *g, *k, *p;
    int i;

    if (!buf || len <= 0)
        return 0;
    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            for (k = g->m_child; k; k = k->m_next) {
                if (_stricmp(key, k->m_name) == 0) {
                    i = 0;
                    for (p = k->m_child; p; p = p->m_next) {
                        if (i == n)
                            break;
                        i++;
                    }
                    if (!p)
                        return 0;
                    for (i = 0; i < len - 1 && p->m_name[i]; i++)
                        buf[i] = p->m_name[i];
                    buf[i] = 0;
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x10069fe0
int COM_IFB_GroupKeyParamExists(_parsed_buffer_t *b, const char *group, const char *key, const char *param)
{
    s_IFBnode *g, *k, *p;

    for (g = b->m_groups; g; g = g->m_next) {
        if (_stricmp(group, g->m_name) == 0) {
            for (k = g->m_child; k; k = k->m_next) {
                if (_stricmp(key, k->m_name) == 0) {
                    for (p = k->m_child; p; p = p->m_next) {
                        if (_stricmp(param, p->m_name) == 0) {
                            return 1;
                        }
                    }
                    return 0;
                }
            }
            return 0;
        }
    }
    return 0;
}

// FUNCTION: LOGS 0x1006a070
void COM_IFB_Release(_parsed_buffer_t *b)
{
    LOG_10069ae0(b);
}
