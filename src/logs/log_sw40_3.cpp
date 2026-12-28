// logs.dll: physics sound tables (fs_world::reload_snd_tables).
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "log_phs.h"

void *BF_FileOpen(char *name, ulong mode); // 0x1001a0f0
void BF_FileClose(void *f); // 0x1001a2c0
unsigned __int64 BF_FileSize(void *f); // 0x1001a4e0
ulong BF_FileRead(void *f, void *buf, ulong n); // 0x1001a7a0
void COM_message(char *fmt, ...); // 0x101383a0

#undef isdigit
#undef isalpha

// text being read
struct s_PHS_text {
    char *m_start;              // +0x00
    char *m_cur;                // +0x04
    char *m_end;                // +0x08
};

enum { PHS_TOK_NONE = 999, PHS_TOK_END = 1000, PHS_TOK_NUM = 1001, PHS_TOK_NAME = 1002, PHS_TOK_REM = 1003 };

struct s_PHS_token {
    int m_type;                 // +0x00
    char *m_text;               // +0x04  malloc'ed
};

// 0 = read, 1 = something else follows, 999 = end of the text
// FUNCTION: LOGS 0x100ad080
int PHS_ReadNumber(s_PHS_text *t, s_PHS_token *tok)
{
    if (t->m_cur < t->m_end) {
        if (!isdigit(*t->m_cur))
            return 1;
        char *s = t->m_cur;
        while (t->m_cur < t->m_end && isdigit(*t->m_cur))
            t->m_cur++;
        if (s < t->m_cur) {
            tok->m_type = PHS_TOK_NUM;
            tok->m_text = (char *)malloc(t->m_cur - s + 1);
            int i;
            for (i = 0; s < t->m_cur; i++, s++)
                tok->m_text[i] = *s;
            tok->m_text[i] = 0;
            return 0;
        }
    }
    tok->m_type = PHS_TOK_END;
    tok->m_text = 0;
    return PHS_TOK_NONE;
}

// FUNCTION: LOGS 0x100ad140
int PHS_ReadName(s_PHS_text *t, s_PHS_token *tok)
{
    if (t->m_cur < t->m_end) {
        if (!isalpha(*t->m_cur) && *t->m_cur != '_')
            return 1;
        char *s = t->m_cur;
        while (t->m_cur < t->m_end && (isalpha(*t->m_cur) || isdigit(*t->m_cur) || *t->m_cur == '_'))
            t->m_cur++;
        if (s < t->m_cur) {
            tok->m_type = PHS_TOK_NAME;
            tok->m_text = (char *)malloc(t->m_cur - s + 1);
            int i;
            for (i = 0; s < t->m_cur; i++, s++)
                tok->m_text[i] = *s;
            tok->m_text[i] = 0;
            return 0;
        }
    }
    tok->m_type = PHS_TOK_END;
    tok->m_text = 0;
    return PHS_TOK_NONE;
}

// FUNCTION: LOGS 0x100ad220
int PHS_ReadComment(s_PHS_text *t, s_PHS_token *tok)
{
    if (t->m_cur < t->m_end) {
        char *s = t->m_cur;
        if (*t->m_cur != '/')
            return 1;
        if (t->m_cur + 1 == t->m_end)
            return 1;
        if (t->m_cur[1] != '/')
            return 1;
        for (; t->m_cur < t->m_end; t->m_cur++)
            if (*t->m_cur == '\n')
                break;
        if (s < t->m_cur) {
            tok->m_type = PHS_TOK_REM;
            tok->m_text = (char *)malloc(t->m_cur - s + 1);
            int i;
            for (i = 0; s < t->m_cur; i++, s++)
                tok->m_text[i] = *s;
            tok->m_text[i] = 0;
            return 0;
        }
    }
    tok->m_type = PHS_TOK_END;
    tok->m_text = 0;
    return PHS_TOK_NONE;
}

// false at the end of the text
__forceinline bool PHS_SkipBlanks(s_PHS_text *t, char *blank)
{
    while (t->m_cur < t->m_end) {
        char *b;
        for (b = blank; b < blank + 6; b++)
            if (*t->m_cur == *b)
                break;
        if (b == blank + 6)
            return true;
        t->m_cur++;
    }
    return false;
}

// Lines of the first two files: "kind,material,:material" and a sound number; "//" starts a comment.
inline void PHS_ReadTable(char *name, int (*t1)[23], int (*t2)[23], int (*t3)[23])
{
    char buf[52];
    void *f = BF_FileOpen(name, 0);
    if (f) {
        ulong size = (ulong)BF_FileSize(f);
        char *data = new char[size];
        BF_FileRead(f, data, size);
        BF_FileClose(f);
        char c = data[0];
        char *p = data + 1;
        char *end = data + size;
        int n = 0;
        int i;
        if (isdigit(c)) {
            buf[0] = c;
            n = 1;
        }
        int kind = 0;
        int x = 0;
        int y = 0;
        while (p < end) {
            char ch = *p;
            switch (ch) {
            case ',':
                buf[n] = 0;
                n++;
                for (i = 0; i < n && buf[i] == '0'; i++)
                    buf[i] = ' ';
                if (kind == 0)
                    kind = atoi(buf);
                else
                    x = atoi(buf) - 1;
                n = 0;
                break;
            case ':':
                buf[n] = 0;
                n++;
                for (i = 0; i < n && buf[i] == '0'; i++)
                    buf[i] = ' ';
                y = atoi(buf) - 1;
                n = 0;
                break;
            case '\n':
            case '\r':
                buf[n] = 0;
                n++;
                for (i = 0; i < n && buf[i] == '0'; i++)
                    buf[i] = ' ';
                if (x >= 0 && x < 23 && y >= 0 && y < 23 && n > 1) {
                    switch (kind) {
                    case 1: {
                        int v = atoi(buf);
                        t1[x][y] = v;
                        t1[y][x] = v;
                        break;
                    }
                    case 2: {
                        int v = atoi(buf);
                        t2[x][y] = v;
                        t2[y][x] = v;
                        break;
                    }
                    case 3: {
                        int v = atoi(buf);
                        t3[x][y] = v;
                        t3[y][x] = v;
                        break;
                    }
                    }
                }
                n = 0;
                kind = 0;
                break;
            case '/':
                if (c == '/') {
                    p++;
                    while (p < end && *p != '\n')
                        p++;
                }
                break;
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                buf[n] = ch;
                n++;
            default:
                break;
            }
            c = *p;
            p++;
        }
        delete[] data;
    }
}

// STUB: LOGS 0x100ad2d0 logic complete, read pointer and material index get each other's register
void fs_world::LoadSounds()
{
    PHS_ReadTable("snd\\physics.txt", m_snd, m_snd2, m_snd3);
    PHS_ReadTable("snd\\physics2.txt", m_sndB, m_sndB2, m_sndB3);
    void *f = BF_FileOpen("snd\\povrchy.txt", 0);
    if (f) {
        ulong size = (ulong)BF_FileSize(f);
        char *data = new char[size];
        BF_FileRead(f, data, size);
        BF_FileClose(f);
        s_PHS_text t;
        s_PHS_token tok;
        char blank[6];
        int mat;
        blank[0] = ' ';
        blank[1] = '\t';
        blank[2] = '\r';
        blank[3] = '\n';
        blank[4] = '\v';
        blank[5] = '`';
        t.m_start = data;
        t.m_cur = data;
        t.m_end = data + size;
        while (PHS_SkipBlanks(&t, blank)) {
            if (PHS_ReadComment(&t, &tok) == 0) {
                free(tok.m_text);
                continue;
            }
            if (PHS_ReadName(&t, &tok)) {
                COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> 'mat_veh' or 'mat_loop' or '//' expected before '%c'", *t.m_cur);
                break;
            }
            char *name = tok.m_text;
            if (!strcmp(name, "mat_veh")) {
                free(name);
                if (!PHS_SkipBlanks(&t, blank)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (1) number expected after 'mat_veh'");
                    delete[] data;
                    return;
                }
                if (PHS_ReadNumber(&t, &tok)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (2) number expected after 'mat_veh'");
                    delete[] data;
                    return;
                }
                mat = atoi(tok.m_text) - 1;
                free(tok.m_text);
            } else if (!strcmp(name, "mat_loop")) {
                free(name);
                if (!PHS_SkipBlanks(&t, blank)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (1) number expected after 'mat_loop'");
                    delete[] data;
                    return;
                }
                if (PHS_ReadNumber(&t, &tok)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (2) number expected after 'mat_loop'");
                    delete[] data;
                    return;
                }
                m_matSnd[mat].m_loop = atoi(tok.m_text);
                free(tok.m_text);
                if (!PHS_SkipBlanks(&t, blank)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (1) number expected after 'mat_loop'");
                    delete[] data;
                    return;
                }
                if (PHS_ReadNumber(&t, &tok)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (2) number expected after 'mat_loop'");
                    delete[] data;
                    return;
                }
                m_matSnd[mat].m_loop2 = atoi(tok.m_text);
                free(tok.m_text);
            } else if (!strcmp(name, "mat_prior")) {
                free(name);
                if (!PHS_SkipBlanks(&t, blank)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (1) number expected after 'mat_prior'");
                    delete[] data;
                    return;
                }
                if (PHS_ReadNumber(&t, &tok)) {
                    COM_message("ERROR: void fs_world::reload_snd_tables( void ) -> (2) number expected after 'mat_prior'");
                    delete[] data;
                    return;
                }
                m_matSnd[mat].m_prior = atoi(tok.m_text);
                free(tok.m_text);
            }
        }
        delete[] data;
    }
}
