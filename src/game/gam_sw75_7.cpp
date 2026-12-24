// multiplayer accessory list (bodies and caps per side)
#include <windows.h>
#include <string.h>

__declspec(dllimport) int CRP_GetFilename(char *name, char *out, int a);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned long CRP_ReadFile(char *name, char *buf, unsigned long len);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

extern HANDLE g_1077774c;

void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_100233d0(int a, int b);                     // 0x100233d0 (string to int)
int GAM_10023540(int a, int b, int c);              // 0x10023540 (split string)
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_StripComments(char *dst, const char *src, char *inComment); // 0x10021fb0

struct s_GAM_names {
    unsigned int m_num;             // bodies
    char **m_4;
    int *m_8;
    unsigned int m_c;               // caps
    char **m_10;
    char **m_14;
    int *m_18;
};
void GAM_FreeNames(s_GAM_names *n);                 // 0x100edae0

struct s_GAM_accRec {
    char *m_bes;
    char *m_eqp;
    int _08;
    int m_num;
    int _10[2];
};

// STUB: GAME 0x100edbd0 error message tail merging and stack order; logic complete
int GAM_GetNames(s_GAM_names *n, int kind)
{
    s_GAM_accRec rec;
    unsigned int pos = 0;
    int line = 0;
    int sideOk = 1;
    int comment = 0;
    int have = 0;
    int mode;
    char path[0x104];
    char msg[200];
    char msg2[500];
    char *buf;
    CRP_GetFilename("Ini\\Multiplayer\\Player\\Accessories\\default.txt", path, 1);
    unsigned int size;
    if (!BF_FileExist(path))
        goto fail;
    size = (unsigned int)BF_FileSize(path);
    buf = (char *)HeapAlloc(g_1077774c, 0, size + 2);
    if (!buf)
        goto fail;
    if (CRP_ReadFile("Ini\\Multiplayer\\Player\\Accessories\\default.txt", buf, size) != size) {
        HeapFree(g_1077774c, 0, buf);
    fail:
        return 0;
    }
    buf[size] = 0;
    GAM_ZeroMem(n, sizeof(*n));
    n->m_4 = (char **)HeapAlloc(g_1077774c, 0, 0x400);
    n->m_10 = (char **)HeapAlloc(g_1077774c, 0, 0x400);
    n->m_14 = (char **)HeapAlloc(g_1077774c, 0, 0x400);
    n->m_8 = (int *)HeapAlloc(g_1077774c, 0, 0x400);
    n->m_18 = (int *)HeapAlloc(g_1077774c, 0, 0x400);
    GAM_ZeroMem(&rec, sizeof(rec));
    unsigned int i;
    for (i = 0; i < size; i++)
        if (buf[i] == '\r')
            buf[i] = 0;

    while (pos < size) {
        line++;
        char *s = buf + pos;
        int len = GAM_StrLen(s);
        GAM_StripComments(s, s, (char *)&comment);
        if (*s) {
            if (*s != '`') {
                GAM_sprintf(msg, "\"%s\" not a command", s);
                goto err;
            }
            char *cmd = s + 1;
            unsigned int k = 0;
            unsigned int cl = GAM_StrLen(s);
            for (; k < cl; k++)
                if (cmd[k] == ' ' || cmd[k] == '\t' || cmd[k] == '\r')
                    break;
            if (k == cl) {
                GAM_StrCpy(msg, "Not enough parameters / wrong command");
                goto err;
            }
            cmd[k] = 0;
            GAM_StrUpr(cmd);
            char *arg = cmd + k + 1;
            if (!GAM_StrCmpI(cmd, "SIDE")) {
                unsigned int cnt = GAM_10023540((int)arg, (int)arg, (int)"\r \t,");
                if (cnt < 1) {
                    GAM_StrCpy(msg, "not enough parameters");
                    goto err;
                }
                sideOk = 0;
                for (; cnt; cnt--) {
                    int l = GAM_StrUpr(arg);
                    if (!GAM_StrCmpI(arg, "US")) {
                        if (kind == 0 || kind == 2)
                            sideOk = 1;
                    } else if (!GAM_StrCmpI(arg, "VC")) {
                        if (kind == 1 || kind == 2)
                            sideOk = 1;
                    } else {
                        GAM_sprintf(msg, "unknown parameter \"%s\"", arg);
                        goto err;
                    }
                    arg += l + 1;
                }
            } else if (!GAM_StrCmpI(cmd, "BES")) {
                if (have) {
                    if (rec.m_bes) {
                        GAM_StrCpy(msg, "BES filename already defined");
                        goto err;
                    }
                    if ((unsigned int)GAM_10023540((int)arg, (int)arg, (int)"\r \t,") < 2) {
                        GAM_StrCpy(msg, "Parameter missing");
                        goto err;
                    }
                    int l = GAM_StrLen(arg);
                    rec.m_bes = (char *)HeapAlloc(g_1077774c, 0, l + 1);
                    GAM_StrCpy(rec.m_bes, arg);
                    arg += l + 1;
                    int v;
                    if (GAM_100233d0((int)&v, (int)arg)) {
                        GAM_sprintf(msg, "\"%s\" is not an integer number", arg);
                        goto err;
                    }
                    rec.m_num = v;
                }
            } else if (!GAM_StrCmpI(cmd, "EQP")) {
                if (have) {
                    if (rec.m_eqp) {
                        GAM_StrCpy(msg, "EQP filename already defined");
                        goto err;
                    }
                    GAM_10023540((int)arg, (int)arg, (int)"\r \t,");
                    rec.m_eqp = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(arg) + 1);
                    GAM_StrCpy(rec.m_eqp, arg);
                }
            } else {
                int type;
                if (!GAM_StrCmpI(cmd, "NEW_BODY"))
                    type = 1;
                else if (!GAM_StrCmpI(cmd, "NEW_CAP"))
                    type = 2;
                else {
                    GAM_sprintf(msg, "unsupported command \"%s\"", cmd);
                    goto err;
                }
                if (have) {
                    switch (mode) {
                    case 1:
                        if (rec.m_bes) {
                            n->m_4[n->m_num] = rec.m_bes;
                            n->m_8[n->m_num] = rec.m_num;
                            n->m_num++;
                            rec.m_bes = 0;
                        }
                        break;
                    case 2:
                        if (rec.m_bes) {
                            n->m_10[n->m_c] = rec.m_bes;
                            n->m_14[n->m_c] = rec.m_eqp;
                            n->m_18[n->m_c] = rec.m_num;
                            n->m_c++;
                            rec.m_bes = 0;
                        }
                        break;
                    }
                    GAM_ZeroMem(&rec, sizeof(rec));
                }
                if (sideOk) {
                    mode = type;
                    have = 1;
                } else
                    have = 0;
            }
        }
        pos += len + 2;
    }

    if (have) {
        switch (mode) {
        case 1:
            if (rec.m_bes) {
                n->m_4[n->m_num] = rec.m_bes;
                n->m_8[n->m_num] = rec.m_num;
                n->m_num++;
                rec.m_bes = 0;
            }
            break;
        case 2:
            if (rec.m_bes) {
                n->m_10[n->m_c] = rec.m_bes;
                n->m_14[n->m_c] = rec.m_eqp;
                n->m_18[n->m_c] = rec.m_num;
                n->m_c++;
                rec.m_bes = 0;
            }
            break;
        }
    }
    HeapFree(g_1077774c, 0, buf);
    return 1;

err:
    GAM_sprintf(msg2, "MM_LoadAccessories line %d: %s", line, msg);
    LG(3, msg2);
    if (have) {
        if (rec.m_bes) {
            HeapFree(g_1077774c, 0, rec.m_bes);
            rec.m_bes = 0;
        }
        if (rec.m_eqp) {
            HeapFree(g_1077774c, 0, rec.m_eqp);
            rec.m_eqp = 0;
        }
    }
    GAM_FreeNames(n);
    HeapFree(g_1077774c, 0, buf);
    return 0;
}
