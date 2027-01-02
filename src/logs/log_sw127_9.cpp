// logs.dll: COM_IFB_*, the parser of [group] / key = param, param files.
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

int LOG_10069950(_parsed_buffer_t *b); // 0x10069950
int LOG_10069970(_parsed_buffer_t *b); // 0x10069970
int LOG_100699a0(_parsed_buffer_t *b); // 0x100699a0
int LOG_100699e0(_parsed_buffer_t *b); // 0x100699e0
int LOG_10069a40(_parsed_buffer_t *b); // 0x10069a40
int LOG_10069ae0(_parsed_buffer_t *b); // 0x10069ae0

static inline int IFB_Peek(_parsed_buffer_t *b)
{
    if (b->m_pos < 0)
        return 999;
    if (b->m_pos >= b->m_size)
        return 999;
    return b->m_text[b->m_pos];
}

static inline void IFB_Next(_parsed_buffer_t *b)
{
    if (b->m_pos < b->m_size) {
        b->m_pos++;
        b->m_col++;
    }
}

static __forceinline void IFB_SkipBlank(_parsed_buffer_t *b)
{
    while (LOG_10069970(b) == ' ' || LOG_10069970(b) == '\t')
        IFB_Next(b);
}

static __forceinline void IFB_SkipBlankCall(_parsed_buffer_t *b)
{
    while (LOG_10069970(b) == ' ' || LOG_10069970(b) == '\t')
        LOG_10069950(b);
}

static __forceinline void IFB_Back(_parsed_buffer_t *b)
{
    b->m_pos--;
    b->m_col--;
}

static __forceinline void IFB_NewLine(_parsed_buffer_t *b)
{
    IFB_Next(b);
    LOG_10069950(b);
    b->m_col = 1;
    b->m_line++;
}

static __forceinline int IFB_Error(_parsed_buffer_t *b, const char *s, int code)
{
    LOG_10069ae0(b);
    strcpy(b->m_err, s);
    return code;
}

static __forceinline void IFB_Prev(_parsed_buffer_t *b)
{
    if (b->m_pos >= 0) {
        b->m_pos--;
        b->m_col--;
    }
}

// FUNCTION: LOGS 0x10068c40
int LOG_10068c40(_parsed_buffer_t *b)
{
    int line, col, start;
    b->m_groups = 0;
    for (;;) {
        IFB_SkipBlank(b);
        int c = IFB_Peek(b);
        if (c != 999) {
            if (c == ';') {
                while (LOG_10069970(b) != '\n' && LOG_10069970(b) != '\r' && LOG_10069970(b) != 999)
                    LOG_10069950(b);
                if (LOG_10069970(b) != 999) {
                    LOG_10069950(b);
                    LOG_10069950(b);
                    b->m_col = 1;
                    b->m_line++;
                }
                continue;
            }
            if (c == '[') {
                IFB_Next(b);
                IFB_SkipBlank(b);
                line = b->m_line;
                col = b->m_col;
                start = b->m_pos;
                int len = 0;
                while (IFB_Peek(b) != ']' && IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999) {
                    IFB_Next(b);
                    len++;
                }
                if (IFB_Peek(b) != ']')
                    return IFB_Error(b, "symbol ']' expected.", -2);
                IFB_Prev(b);
                while (IFB_Peek(b) == ' ' || IFB_Peek(b) == '\t') {
                    IFB_Prev(b);
                    len--;
                }
                IFB_Next(b);
                IFB_SkipBlank(b);
                IFB_Next(b);
                IFB_SkipBlank(b);
                if (IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999)
                    return IFB_Error(b, "missplaced character.", -3);
                LOG_100699e0(b);
                if (LOG_10069970(b) != 999)
                    IFB_NewLine(b);
                if (b->m_groups && b->m_groups->m_child) {
                    while (b->m_groups->m_child->m_prev)
                        b->m_groups->m_child = b->m_groups->m_child->m_prev;
                }
                s_IFBnode *n = (s_IFBnode *)malloc(sizeof(s_IFBnode));
                if (!n)
                    return IFB_Error(b, "out of memory.", -4);
                n->m_name = (char *)malloc(len + 1);
                if (!n->m_name) {
                    free(n);
                    return IFB_Error(b, "out of memory.", -5);
                }
                memcpy(n->m_name, b->m_text + start, len);
                n->m_name[len] = 0;
                n->m_line = line;
                n->m_col = col;
                n->m_child = 0;
                n->m_next = 0;
                n->m_prev = b->m_groups;
                if (b->m_groups)
                    b->m_groups->m_next = n;
                b->m_groups = n;
                continue;
            }
            if (c == '\n' || c == '\r') {
                LOG_100699e0(b);
                if (LOG_10069970(b) != 999)
                    IFB_NewLine(b);
                continue;
            }
            if (!b->m_groups)
                return IFB_Error(b, "symbol '[' expected.", -1);
            {
                IFB_SkipBlank(b);
                line = b->m_line;
                col = b->m_col;
                start = b->m_pos;
                int len = 0;
                while (IFB_Peek(b) != '=' && IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999) {
                    IFB_Next(b);
                    len++;
                }
                if (IFB_Peek(b) != '=')
                    return IFB_Error(b, "symbol '=' expected.", -6);
                IFB_Prev(b);
                while (IFB_Peek(b) == ' ' || IFB_Peek(b) == '\t') {
                    IFB_Prev(b);
                    len--;
                }
                if (len <= 0) {
                    IFB_Next(b);
                    return IFB_Error(b, "key name expected.", -7);
                }
                IFB_Next(b);
                IFB_SkipBlankCall(b);
                IFB_Next(b);
                s_IFBnode *key = (s_IFBnode *)malloc(sizeof(s_IFBnode));
                if (!key)
                    return IFB_Error(b, "out of memory.", -8);
                key->m_name = (char *)malloc(len + 1);
                if (!key->m_name) {
                    free(key);
                    return IFB_Error(b, "out of memory.", -9);
                }
                memcpy(key->m_name, b->m_text + start, len);
                key->m_name[len] = 0;
                key->m_line = line;
                key->m_col = col;
                key->m_child = 0;
                key->m_next = 0;
                key->m_prev = b->m_groups->m_child;
                if (b->m_groups->m_child)
                    b->m_groups->m_child->m_next = key;
                b->m_groups->m_child = key;
            }
            for (;;) {
                IFB_SkipBlankCall(b);
                line = b->m_line;
                col = b->m_col;
                start = b->m_pos;
                int len = 0;
                int esc = 0;
                while (IFB_Peek(b) != ',' && IFB_Peek(b) != ';' && IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' &&
                       IFB_Peek(b) != 999) {
                    if (IFB_Peek(b) == '\\') {
                        b->m_pos++;
                        b->m_col++;
                        len++;
                        esc++;
                    }
                    IFB_Next(b);
                    len++;
                }
                IFB_Prev(b);
                while (IFB_Peek(b) == ' ' || IFB_Peek(b) == '\t') {
                    IFB_Prev(b);
                    len--;
                }
                if (IFB_Peek(b) == '\\') {
                    int slashes = 0;
                    while (IFB_Peek(b) == '\\') {
                        IFB_Prev(b);
                        slashes++;
                    }
                    if (0 != (slashes & 1))
                        len++;
                    IFB_Next(b);
                    while (IFB_Peek(b) == '\\')
                        IFB_Next(b);
                }
                int n = len - esc;
                if (n <= 0) {
                    IFB_Next(b);
                    IFB_SkipBlankCall(b);
                    if (IFB_Peek(b) != '\n' && IFB_Peek(b) != '\r' && IFB_Peek(b) != 999) {
                        LOG_10069950(b);
                        return IFB_Error(b, "parameter name expected.", -11);
                    }
                    LOG_10069a40(b);
                    break;
                }
                LOG_10069950(b);
                LOG_100699a0(b);
                if (len < 1 && !b->m_groups->m_child->m_child)
                    return IFB_Error(b, "key has no parameter.", -10);
                s_IFBnode *p = (s_IFBnode *)malloc(sizeof(s_IFBnode));
                if (!p)
                    return IFB_Error(b, "out of memory.", -12);
                p->m_name = (char *)malloc(n + 1);
                if (!p->m_name) {
                    free(p);
                    return IFB_Error(b, "out of memory.", -13);
                }
                if (!esc) {
                    memcpy(p->m_name, b->m_text + start, len);
                    p->m_name[len] = 0;
                } else {
                    int i;
                    for (i = 0; i < n; i++) {
                        if (b->m_text[start + i] == '\\')
                            start++;
                        p->m_name[i] = b->m_text[start + i];
                    }
                    p->m_name[i] = 0;
                }
                p->m_line = line;
                p->m_col = col;
                p->m_child = 0;
                p->m_next = 0;
                p->m_prev = b->m_groups->m_child->m_child;
                if (b->m_groups->m_child->m_child)
                    b->m_groups->m_child->m_child->m_next = p;
                b->m_groups->m_child->m_child = p;
                if (LOG_10069970(b) != ',') {
                    LOG_10069a40(b);
                    while (b->m_groups->m_child->m_child->m_prev)
                        b->m_groups->m_child->m_child = b->m_groups->m_child->m_child->m_prev;
                    break;
                }
                LOG_10069950(b);
            }
        } else {
            if (b->m_groups) {
                if (b->m_groups->m_child) {
                    while (b->m_groups->m_child->m_prev)
                        b->m_groups->m_child = b->m_groups->m_child->m_prev;
                }
                while (b->m_groups->m_prev)
                    b->m_groups = b->m_groups->m_prev;
            }
            return 0;
        }
    }
}
