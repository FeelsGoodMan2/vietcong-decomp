// Dedicated server: reads the game definition file (server settings and the list of missions).
#include <windows.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *p, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);

int GAM_StripComments(char *dst, const char *src, char *inComment); // 0x10021fb0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
void GAM_CopyMem(void *dst, const void *src, unsigned int n); // 0x100231b0
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_Split(char *dst, char *src, char *sep);     // 0x10023540
int GAM_StrLwr(char *s);                            // 0x10023610
int GAM_10023b80(void *h, int i, int *key, void *data); // 0x10023b80
int GAM_10023ba0(void *h, int key);                 // 0x10023ba0
int GAM_HashNum(void *h, unsigned int *out);        // 0x10023be0
int GAM_SplitTokens(char *dst, char *src, char *seps); // 0x100f8c90

extern HANDLE g_1077774c;
extern void *g_1071cba4;
extern char g_1071bed0[];

struct s_GAM_dedOpt {
    char *m_name;
    int m_zeroOk;
    int m_min, m_max, m_def, m_off;
};
extern s_GAM_dedOpt g_102065d0[];

struct s_GAM_srvCfg {
    int m_i[0x72];
};
extern s_GAM_srvCfg g_1071bd08;

struct s_GAM_mapRec { char *m_name; int m_4; void *m_hash; };
struct s_GAM_misRec {
    char *m_name;
    int _04[15];
    int m_fragMin, m_fragMax;       // +0x40
    int _48;
    int m_ptsMin, m_ptsMax;         // +0x4c
    int _54;
    int m_flags;                    // +0x58
};
struct s_GAM_rot { int m_map, m_mission, m_type, m_value; };
struct s_GAM_dedInfo {
    int m_0;
    char *m_name;
    char *m_pass;
    int m_c;
    void *m_maps;
    s_GAM_rot *m_list;
    int m_num;
    int m_1c;
};

static __forceinline char *GAM_Trim(char *s)
{
    char *first = 0;
    char *last = 0;
    int space = 1;
    for (char *p = s; *p; p++) {
        if (*p != ' ' && *p != '\t') {
            if (space && !first)
                first = p;
            space = 0;
        } else {
            if (!space)
                last = p;
            space = 1;
        }
    }
    if (!first)
        first = last;
    if (space && last)
        *last = 0;
    return first;
}

static __forceinline char *GAM_TrimL(char *s, int *len)
{
    char *first = 0;
    char *last = 0;
    int space = 1;
    int n = 0;
    for (char *p = s; *p; p++) {
        n++;
        if (*p != ' ' && *p != '\t') {
            if (space && !first)
                first = p;
            space = 0;
        } else {
            if (!space)
                last = p;
            space = 1;
        }
    }
    *len = n;
    if (!first)
        first = last;
    if (space && last)
        *last = 0;
    return first;
}

// STUB: GAME 0x100f8d30 complete, registers, stack slots and block layout differ
int GAM_100f8d30(char *file, char *out, unsigned short **err)
{
    char path[260];
    s_GAM_srvCfg cfg;
    int factor[4];
    int v;
    int lineNo = 0;
    unsigned int pos = 0;
    int num = 0;
    int inComment = 0;
    factor[0] = 60;
    factor[1] = 60;
    factor[2] = 24;
    factor[3] = 1000;
    char *name = 0;
    char *pass = 0;
    char *admin = 0;
    char *joinMsg = 0;
    s_GAM_rot *list = 0;

    if (!BF_FileExist(file)) {
        GAM_sprintf(path, "%s\\%s", "Dedicated", file);
        if (!BF_FileExist(path)) {
            LG(3, "!MM_DED_LoadDefinition: Can't find definition file");
            GAM_sprintf(g_1071bed0, "Cannot open file: \"%s\"", file);
            *err = (unsigned short *)g_1071bed0;
            return 0;
        }
        file = path;
    }
    void *f = BF_FileOpen(file, 0x80000000);
    if (!f) {
        LG(3, "!MM_DED_LoadDefinition: Can't open definition file");
        GAM_sprintf(g_1071bed0, "Cannot open file: \"%s\"", file);
        *err = (unsigned short *)g_1071bed0;
        return 0;
    }
    GAM_ZeroMem(&cfg, sizeof(cfg));
    for (int d = 0; d < 38; d++)
        *(int *)((char *)&cfg + g_102065d0[d].m_off) = g_102065d0[d].m_def;
    cfg.m_i[0x57] = -1;
    unsigned int size = (unsigned int)BF_FileSize(f);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size + 2);
    if (!buf) {
        BF_FileClose(f);
        return 0;
    }
    if (BF_FileRead(f, buf, size) != size) {
        HeapFree(g_1077774c, 0, buf);
        BF_FileClose(f);
        return 0;
    }
    buf[size] = 0;
    BF_FileClose(f);

    if (size > 0) {
        unsigned int k = 0;
        do {
            if (buf[k] == '\n')
                buf[k] = 0;
            k++;
        } while (k < size);
        do {
            lineNo++;
            char *line = buf + pos;
            int len = GAM_StrLen(line);
            GAM_StripComments(line, line, (char *)&inComment);
            if (*line) {
                unsigned int cnt = GAM_SplitTokens(line, line, "\r,=");
                if (cnt) {
                    if (cnt < 2) {
                        char *key = GAM_Trim(line);
                        if (cnt != 1 || (GAM_StrCmpI(key, "Password") && GAM_StrCmpI(key, "Admin password"))) {
                            GAM_StrCpy(g_1071bed0, "Value missing");
                            goto lineErr;
                        }
                    } else {
                        int keyLen;
                        char *key = GAM_TrimL(line, &keyLen);
                        char *val = line + keyLen + 1;
                        if (!GAM_StrCmpI(key, "Server name")) {
                            char *s = GAM_Trim(val);
                            if (name)
                                HeapFree(g_1077774c, 0, name);
                            unsigned int l = GAM_StrLen(s);
                            if (l > 0x20) {
                                l = 0x20;
                                s[0x20] = 0;
                            }
                            name = (char *)HeapAlloc(g_1077774c, 0, l + 1);
                            GAM_StrCpy(name, s);
                        } else if (!GAM_StrCmpI(key, "Password")) {
                            char *s = GAM_Trim(val);
                            if (pass) {
                                HeapFree(g_1077774c, 0, pass);
                                pass = 0;
                            }
                            unsigned int l = GAM_StrLen(s);
                            if (l > 0x14) {
                                GAM_sprintf(g_1071bed0, "Password too long (maximum is %d characters)", 0x14);
                                goto lineErr;
                            }
                            pass = (char *)HeapAlloc(g_1077774c, 0, l + 1);
                            GAM_StrCpy(pass, s);
                        } else if (!GAM_StrCmpI(key, "Admin password")) {
                            char *s = GAM_Trim(val);
                            if (admin) {
                                HeapFree(g_1077774c, 0, admin);
                                admin = 0;
                            }
                            unsigned int l = GAM_StrLen(s);
                            if (l > 0x14) {
                                GAM_sprintf(g_1071bed0, "Admin password too long (maximum is %d characters)", 0x14);
                                goto lineErr;
                            }
                            admin = (char *)HeapAlloc(g_1077774c, 0, l + 1);
                            GAM_StrCpy(admin, s);
                        } else if (!GAM_StrCmpI(key, "Server join message")) {
                            char *s = GAM_Trim(val);
                            if (joinMsg)
                                HeapFree(g_1077774c, 0, joinMsg);
                            unsigned int l = GAM_StrLen(s);
                            if (l > 0xff)
                                s[0xff] = 0;
                            joinMsg = (char *)HeapAlloc(g_1077774c, 0, l + 1);
                            GAM_StrCpy(joinMsg, s);
                        } else if (!GAM_StrCmpI(key, "Mission")) {
                            if (cnt < 5) {
                                GAM_StrCpy(g_1071bed0, "Not enough parameters");
                                goto lineErr;
                            }
                            unsigned int numMaps;
                            if (GAM_HashNum(g_1071cba4, &numMaps) || !numMaps) {
                                GAM_StrCpy(g_1071bed0, "Internal error - list of maps is empty");
                                goto report;
                            }
                            int l1;
                            char *mapName = GAM_TrimL(val, &l1);
                            char *next = val + l1 + 1;
                            int newNum = num + 1;
                            void *misHash = 0;
                            s_GAM_rot *nl;
                            if (list) {
                                nl = (s_GAM_rot *)HeapAlloc(g_1077774c, 0, newNum * sizeof(s_GAM_rot));
                                GAM_CopyMem(nl, list, num * sizeof(s_GAM_rot));
                                if (list)
                                    HeapFree(g_1077774c, 0, list);
                            } else
                                nl = (s_GAM_rot *)HeapAlloc(g_1077774c, 0, newNum * sizeof(s_GAM_rot));
                            list = nl;
                            unsigned int i;
                            for (i = 0; i < numMaps; i++) {
                                int key1;
                                s_GAM_mapRec *map;
                                if (!GAM_10023b80(g_1071cba4, i, &key1, &map)) {
                                    if (!GAM_StrCmpI(mapName, map->m_name)) {
                                        list[num].m_map = key1;
                                        misHash = map->m_hash;
                                        i = numMaps;
                                    }
                                    GAM_10023ba0(g_1071cba4, key1);
                                }
                            }
                            if (!misHash) {
                                GAM_sprintf(g_1071bed0, "Can't find map \"%s\"", mapName);
                                goto lineErr;
                            }
                            unsigned int numMis;
                            if (GAM_HashNum(misHash, &numMis) || !numMis) {
                                GAM_StrCpy(g_1071bed0, "Internal error - list of missions is empty");
                                goto report;
                            }
                            int l2;
                            char *misName = GAM_TrimL(next, &l2);
                            char *next2 = next + l2 + 1;
                            int found = 0;
                            s_GAM_misRec *mis;
                            for (i = 0; i < numMis; i++) {
                                int key2;
                                if (!GAM_10023b80(misHash, i, &key2, &mis)) {
                                    if (!GAM_StrCmpI(misName, mis->m_name)) {
                                        list[num].m_mission = key2;
                                        i = numMis;
                                        found = 1;
                                    }
                                    GAM_10023ba0(misHash, key2);
                                }
                            }
                            if (!found) {
                                GAM_sprintf(g_1071bed0, "Can't find mission \"%s\"", misName);
                                goto done;
                            }
                            int l3;
                            char *rule = GAM_TrimL(next2, &l3);
                            GAM_StrLwr(rule);
                            char *arg = next2 + l3 + 1;
                            if (!GAM_StrCmpI(rule, "time")) {
                                if (!(mis->m_flags & 1)) {
                                    GAM_StrCpy(g_1071bed0, "Rule not defined for the mission");
                                    goto lineErr;
                                }
                                s_GAM_rot *e = &list[num];
                                e->m_type = 1;
                                unsigned int n = GAM_Split(arg, arg, ":");
                                if (n > 4 || n < 1) {
                                    GAM_StrCpy(g_1071bed0, "Wrong time format");
                                    goto lineErr;
                                }
                                e->m_value = 0;
                                for (unsigned int j = 0; j < n; j++) {
                                    int l4;
                                    char *t = GAM_TrimL(arg, &l4);
                                    e->m_value *= factor[n - 1 - j];
                                    arg += l4 + 1;
                                    if (GAM_AToI(&v, t) || v < 0) {
                                        GAM_StrCpy(g_1071bed0, "Wrong time format");
                                        goto lineErr;
                                    }
                                    e->m_value += v;
                                }
                            } else if (!GAM_StrCmpI(rule, "frags")) {
                                if (!(mis->m_flags & 2)) {
                                    GAM_StrCpy(g_1071bed0, "Rule not defined for the mission");
                                    goto lineErr;
                                }
                                s_GAM_rot *e = &list[num];
                                e->m_type = 2;
                                char *t = GAM_Trim(arg);
                                if (GAM_AToI(&v, t)) {
                                    GAM_StrCpy(g_1071bed0, "Fourth parameter is not an integer number");
                                    goto lineErr;
                                }
                                if (v < mis->m_fragMin)
                                    v = mis->m_fragMin;
                                if (v > mis->m_fragMax)
                                    v = mis->m_fragMax;
                                e->m_value = v;
                            } else if (!GAM_StrCmpI(rule, "points")) {
                                if (!(mis->m_flags & 4)) {
                                    GAM_StrCpy(g_1071bed0, "Rule not defined for the mission");
                                    goto lineErr;
                                }
                                s_GAM_rot *e = &list[num];
                                e->m_type = 4;
                                char *t = GAM_Trim(arg);
                                if (GAM_AToI(&v, t)) {
                                    GAM_StrCpy(g_1071bed0, "Fourth parameter is not an integer number");
                                    goto lineErr;
                                }
                                if (v < mis->m_ptsMin)
                                    v = mis->m_ptsMin;
                                if (v > mis->m_ptsMax)
                                    v = mis->m_ptsMax;
                                e->m_value = v;
                            } else {
                                GAM_StrCpy(g_1071bed0, "Unknown rule parameter");
                                goto lineErr;
                            }
                            num = newNum;
                        } else {
                            int found = 0;
                            for (unsigned int i = 0; i < 38; i++) {
                                if (!GAM_StrCmpI(key, g_102065d0[i].m_name)) {
                                    key = GAM_Trim(val);
                                    if (GAM_AToI(&v, key)) {
                                        GAM_StrCpy(g_1071bed0, "Parameter not a integer number");
                                        goto lineErr;
                                    }
                                    if (v < g_102065d0[i].m_min && (v || !g_102065d0[i].m_zeroOk))
                                        v = g_102065d0[i].m_min;
                                    if (v > g_102065d0[i].m_max)
                                        v = g_102065d0[i].m_max;
                                    *(int *)((char *)&cfg + g_102065d0[i].m_off) = v;
                                    found = 1;
                                    i = 38;
                                }
                            }
                            if (!found) {
                                GAM_StrCpy(g_1071bed0, "Unknown keyword");
                                goto lineErr;
                            }
                        }
                    }
                }
            }
            pos += len + 1;
        } while (pos < size);
        if (num) {
            HeapFree(g_1077774c, 0, buf);
            if (pass) {
                GAM_StrCpy((char *)&cfg + 0x30, pass);
                HeapFree(g_1077774c, 0, pass);
                pass = 0;
            }
            if (admin) {
                GAM_StrCpy((char *)&cfg + 0x45, admin);
                HeapFree(g_1077774c, 0, admin);
            }
            if (joinMsg) {
                GAM_StrCpy((char *)&cfg + 0x5a, joinMsg);
                HeapFree(g_1077774c, 0, joinMsg);
            }
            g_1071bd08 = cfg;
            s_GAM_dedInfo *info = (s_GAM_dedInfo *)out;
            GAM_ZeroMem(info, sizeof(s_GAM_dedInfo));
            info->m_list = list;
            info->m_num = num;
            info->m_maps = g_1071cba4;
            info->m_1c = 1;
            info->m_pass = pass;
            info->m_name = name;
            if (cfg.m_i[4])
                info->m_c = 4;
            else
                info->m_c = 3;
            return 1;
        }
    }
    GAM_StrCpy(g_1071bed0, "No mission defined.");
report:
    goto done;
lineErr:
    {
        int l = GAM_StrLen(g_1071bed0);
        GAM_sprintf(g_1071bed0 + l, " at line %d", lineNo);
    }
done:
    if (err)
        *err = (unsigned short *)g_1071bed0;
    if (list)
        HeapFree(g_1077774c, 0, list);
    if (name)
        HeapFree(g_1077774c, 0, name);
    if (pass)
        HeapFree(g_1077774c, 0, pass);
    if (admin)
        HeapFree(g_1077774c, 0, admin);
    if (joinMsg)
        HeapFree(g_1077774c, 0, joinMsg);
    HeapFree(g_1077774c, 0, buf);
    return 0;
}
