// Worker 71: parser of the player accessories file.
#include <windows.h>

__declspec(dllimport) int CRP_GetFilename(char *name, char *out, int f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned long CRP_ReadFile(char *name, char *buf, unsigned long n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void LG(unsigned long lvl, char *fmt, ...);

struct s_GAM_free3;
int GAM_FreeFree3(int unused, s_GAM_free3 *p);      // 0x100ebb40
int GAM_StripComments(char *dst, const char *src, char *inComment); // 0x10021fb0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_100233d0(int a, int b);                     // 0x100233d0
int GAM_10023540(int a, int b, int c);              // 0x10023540
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_10023af0(int a, int b, int c, int d);       // 0x10023af0
int GAM_10023c90(int a, int b);                     // 0x10023c90
extern HANDLE g_1077774c;

struct s_GAM_accItem {
    char *m_bes;
    char *m_eqp;
    unsigned short *m_name;
    int m_c;
    int m_type;                     // 1 body, 2 cap
    int m_sides;                    // 1 US, 2 VC
};

// STUB: GAME 0x100ed200 stack slot order of the locals and order of the error blocks
int GAM_LoadAccess(char *name)
{
    char fn[260];
    char err[200];
    char msg[500];
    unsigned int pos = 0;
    int line = 0;
    int inComment = 0;
    int have = 0;
    s_GAM_accItem *item = 0;
    int list;
    unsigned int size;
    char *buf;
    unsigned int len;
    int sides;
    int type;
    int alloced;
    int value;

    CRP_GetFilename("Ini\\Multiplayer\\Player\\Accessories\\default.txt", fn, 1);
    if (!BF_FileExist(fn))
        return 0;
    size = (unsigned int)BF_FileSize(fn);
    buf = (char *)HeapAlloc(g_1077774c, 0, size + 2);
    if (!buf)
        return 0;
    if (CRP_ReadFile("Ini\\Multiplayer\\Player\\Accessories\\default.txt", buf, size) != size) {
        HeapFree(g_1077774c, 0, buf);
        return 0;
    }
    buf[size] = 0;
    list = GAM_10023c90((int)GAM_FreeFree3, 0);
    unsigned int k;
    for (k = 0; k < size; k++)
        if (buf[k] == '\r')
            buf[k] = 0;

    sides = 0;
    for (; pos < size; pos += len + 2) {
        char *s = buf + pos;
        line++;
        len = GAM_StrLen(s);
        GAM_StripComments(s, s, (char *)&inComment);
        if (!*s)
            continue;
        if (*s != '`') {
            GAM_sprintf(err, "\"%s\" not a command", s);
            goto fail;
        }
        char *cmd = s + 1;
        unsigned int n = GAM_StrLen(s);
        for (k = 0; k < n; k++)
            if (cmd[k] == ' ' || cmd[k] == '\t' || cmd[k] == '\r')
                break;
        if (k == n) {
            GAM_StrCpy(err, "Not enough parameters / wrong command");
            goto fail;
        }
        cmd[k] = 0;
        GAM_StrUpr(cmd);
        char *args = cmd + k + 1;
        if (!GAM_StrCmpI(cmd, "SIDE")) {
            unsigned int cnt = GAM_10023540((int)args, (int)args, (int)"\r \t,");
            if (cnt < 1) {
                GAM_StrCpy(err, "not enough parameters");
                goto fail;
            }
            sides = 0;
            for (; cnt; cnt--) {
                int l = GAM_StrUpr(args);
                if (!GAM_StrCmpI(args, "US"))
                    sides |= 1;
                else if (!GAM_StrCmpI(args, "VC"))
                    sides |= 2;
                else {
                    GAM_sprintf(err, "unknown parameter \"%s\"", args);
                    goto fail;
                }
                args += l + 1;
            }
        } else if (!GAM_StrCmpI(cmd, "BES")) {
            if (!have)
                continue;
            if (!item) {
                GAM_StrCpy(err, "No item created");
                goto fail;
            }
            if (item->m_bes) {
                GAM_StrCpy(err, "BES filename already defined");
                goto fail;
            }
            if ((unsigned int)GAM_10023540((int)args, (int)args, (int)"\r \t,") < 2) {
                GAM_StrCpy(err, "not enough parameters");
                goto fail;
            }
            int l = GAM_StrLen(args);
            item->m_bes = (char *)HeapAlloc(g_1077774c, 0, l + 1);
            GAM_StrCpy(item->m_bes, args);
            GAM_StrUpr(item->m_bes);
            args += l + 1;
            if (GAM_100233d0((int)&value, (int)args)) {
                GAM_sprintf(err, "\"%s\" is not an integer number", args);
                goto fail;
            }
            item->m_c = value;
        } else if (!GAM_StrCmpI(cmd, "EQP")) {
            if (!have)
                continue;
            if (!item) {
                GAM_StrCpy(err, "No item created");
                goto fail;
            }
            if (item->m_eqp) {
                GAM_StrCpy(err, "EQP filename already defined");
                goto fail;
            }
            GAM_10023540((int)args, (int)args, (int)"\r \t,");
            int l = GAM_StrLen(args);
            item->m_eqp = (char *)HeapAlloc(g_1077774c, 0, l + 1);
            GAM_StrCpy(item->m_eqp, args);
        } else {
            if (!GAM_StrCmpI(cmd, "NEW_BODY"))
                type = 1;
            else if (!GAM_StrCmpI(cmd, "NEW_CAP"))
                type = 2;
            else {
                if (!GAM_StrCmpI(cmd, "NEW_ACC"))
                    GAM_sprintf(err, "Obsolete format of player accessories file. Get new data!");
                else
                    GAM_sprintf(err, "unsupported command \"%s\"", cmd);
                goto fail;
            }
            if (have && GAM_10023af0(list, (int)item, (int)item, -2)) {
                GAM_StrCpy(err, "Internal error. Call Medved");
                goto fail;
            }
            have = 1;
            item = (s_GAM_accItem *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_accItem));
            GAM_ZeroMem(item, sizeof(s_GAM_accItem));
            unsigned short *text;
            if (*args == '#') {
                args++;
                GAM_10023540((int)args, (int)args, (int)"\r \t,");
                if (!GAM_100233d0((int)&value, (int)args) && value >= 0) {
                    alloced = 0;
                    text = WTXT_Get(value);
                } else
                    text = 0;
            } else {
                alloced = 1;
                int l = GAM_StrLen(args);
                unsigned short *w = (unsigned short *)HeapAlloc(g_1077774c, 0, l * 2 + 2);
                GAM_StrToWcs(w, args);
                text = w;
            }
            int wl = GAM_wcslen(text);
            item->m_name = (unsigned short *)HeapAlloc(g_1077774c, 0, wl * 2 + 2);
            GAM_WcsCpy(item->m_name, text);
            if (alloced && text)
                HeapFree(g_1077774c, 0, text);
            item->m_type = type;
            item->m_sides = sides;
        }
    }

    if (have && GAM_10023af0(list, (int)item, (int)item, -2)) {
        GAM_StrCpy(err, "Internal error. Call Medved");
        goto fail;
    }
    HeapFree(g_1077774c, 0, buf);
    return list;

fail:
    GAM_sprintf(msg, "MM_LoadAccessories line %d: %s", line, err);
    LG(3, name);
    LG(3, msg);
    if (have && item)
        GAM_FreeFree3(0, (s_GAM_free3 *)item);
    HeapFree(g_1077774c, 0, buf);
    return 0;
}
