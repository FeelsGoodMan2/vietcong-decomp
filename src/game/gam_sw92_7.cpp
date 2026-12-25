// Multiplayer map description file: loads one map with its list of missions.
#include <windows.h>

__declspec(dllimport) int CRP_GetFilename(char *name, char *out, int f);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) unsigned __int64 BF_FileSize(char *name);
__declspec(dllimport) unsigned long CRP_ReadFile(char *name, char *buf, unsigned long n);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

int GAM_10021d10(int *out, char *s);                // 0x10021d10
int GAM_StripComments(char *dst, const char *src, char *inComment); // 0x10021fb0
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_StrCpy(char *dst, const char *src);         // 0x10023210
int GAM_StrCmpI(const char *a, const char *b);      // 0x10023250
int GAM_StrLen(const char *s);                      // 0x10023340
int GAM_sprintf(char *buf, const char *fmt, ...);   // 0x10023370
int GAM_AToI(int *out, char *s);                    // 0x100233d0
int GAM_Split(char *dst, char *src, char *sep);     // 0x10023540
int GAM_10023560(char *dst, char *src, char *sep, char *quotes); // 0x10023560
int GAM_StrUpr(char *s);                            // 0x10023580
int GAM_WcsCpy(unsigned short *dst, const unsigned short *src); // 0x10023950
int GAM_wcslen(const unsigned short *s);            // 0x10023990
int GAM_StrToWcs(unsigned short *dst, const char *src); // 0x100239b0
int GAM_10023af0(int a, int b, int c, int d);       // 0x10023af0
int GAM_10023c90(int a, int b);                     // 0x10023c90
int GAM_10023cb0(int a, int b, int c);              // 0x10023cb0
struct s_GAM_eba40;
int GAM_FreeMeshA(int a, s_GAM_eba40 *p);           // 0x100eba40
extern HANDLE g_1077774c;

struct s_GAM_mission {
    char *m_name, *m_path, *m_upper;
    unsigned short *m_desc;         // +0x0c
    unsigned int m_10;
    unsigned short *m_14;
    unsigned int m_18;
    unsigned short *m_1c;
    char *m_scene, *m_cbf, *m_build, *m_script; // +0x20
    int m_players;                  // +0x30
    unsigned int m_timeMin, m_timeMax, m_timeDef; // +0x34
    int m_fragMin, m_fragMax, m_fragDef; // +0x40
    int m_ptsMin, m_ptsMax, m_ptsDef; // +0x4c
    int m_flags;                    // +0x58
};
struct s_GAM_mapFile {
    char *m_name, *m_shot;
    int m_hash;
};

static __forceinline unsigned short *GAM_GetText(char *p, unsigned int *idx, int *owned)
{
    if (*p == '#') {
        char *t = p + 1;
        GAM_Split(t, t, "\r \t,");
        int v;
        if (GAM_AToI(&v, t) || v < 0)
            return 0;
        if (idx)
            *idx = v;
        *owned = 0;
        return WTXT_Get(v);
    }
    if (idx)
        *idx = 0;
    *owned = 1;
    unsigned short *w = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_StrLen(p) * 2 + 2);
    GAM_StrToWcs(w, p);
    return w;
}

static __forceinline void GAM_Join(char *p, unsigned int cnt)
{
    if (cnt - 1 > 1) {
        char *q = p;
        for (unsigned int k = cnt - 2; k; k--) {
            int l = GAM_StrLen(q);
            q[l] = ' ';
            q += l + 1;
        }
    }
}

static __forceinline void GAM_Dup(char **d, char *s)
{
    *d = (char *)HeapAlloc(g_1077774c, 0, GAM_StrLen(s) + 1);
    GAM_StrCpy(*d, s);
}

// STUB: GAME 0x100ec320 complete, 83 % aligned, frame 12 B larger
int GAM_100ec320(char *name, int *out, int a)
{
    char err[260];
    char line500[500];
    unsigned int pos = 0;
    int lineNo = 0;
    int num = 0;
    s_GAM_mission *cur = 0;
    int inComment = 0;
    CRP_GetFilename(name, err, 1);
    if (!BF_FileExist(err))
        return 0;
    unsigned int size = (unsigned int)BF_FileSize(err);
    char *buf = (char *)HeapAlloc(g_1077774c, 0, size + 2);
    if (!buf)
        return 0;
    if (CRP_ReadFile(name, buf, size) != size) {
        HeapFree(g_1077774c, 0, buf);
        return 0;
    }
    buf[size] = 0;
    s_GAM_mapFile *map = (s_GAM_mapFile *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_mapFile));
    GAM_ZeroMem(map, sizeof(s_GAM_mapFile));
    map->m_hash = GAM_10023c90((int)GAM_FreeMeshA, 0);
    unsigned int textIdx = 0;
    if (size > 0) {
        do {
            if (buf[textIdx] == '\n')
                buf[textIdx] = 0;
            textIdx++;
        } while (textIdx < size);
        do {
            char *line = buf + pos;
            char *p;
            lineNo++;
            int len = GAM_StrLen(line);
            GAM_StripComments(line, line, (char *)&inComment);
            unsigned int cnt = GAM_10023560(line, line, "\r \t,", "\"\"");
            if (*line) {
                if (*line != '`') {
                    GAM_sprintf(err, "\"%s\" not a command", line);
                    goto report;
                }
                if (cnt < 2) {
                    GAM_StrCpy(err, "not enough parameters");
                    goto report;
                }
                char *cmd = line + 1;
                p = line + GAM_StrUpr(line) + 1;
                if (!GAM_StrCmpI(cmd, "MAP")) {
                    if (map->m_name) {
                        GAM_StrCpy(err, "Map name already defined");
                        goto report;
                    }
                    GAM_Join(p, cnt);
                    if (!p)
                        goto badIndex;
                    GAM_Dup(&map->m_name, p);
                } else if (!GAM_StrCmpI(cmd, "SCREENSHOT")) {
                    if (map->m_shot) {
                        GAM_StrCpy(err, "Screenshot file already defined");
                        goto report;
                    }
                    if (a && !BF_FileExist(p)) {
                        GAM_sprintf(err, "Screenshot file doesn't exist (%s)", p);
                        goto report;
                    }
                    GAM_Dup(&map->m_shot, p);
                } else if (!GAM_StrCmpI(cmd, "MISSION")) {
                    if (cur) {
                        if (GAM_10023af0(map->m_hash, ++num, (int)cur, -2)) {
                            GAM_StrCpy(err, "Internal error, contact Medved");
                            goto report;
                        }
                    }
                    cur = (s_GAM_mission *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_mission));
                    GAM_ZeroMem(cur, sizeof(s_GAM_mission));
                    GAM_Join(p, cnt);
                    if (!p)
                        goto badIndex;
                    GAM_Dup(&cur->m_name, p);
                    int mapLen = GAM_StrLen(map->m_name);
                    textIdx = mapLen + GAM_StrLen(p) + 1;
                    cur->m_path = (char *)HeapAlloc(g_1077774c, 0, textIdx);
                    GAM_sprintf(cur->m_path, "%s%s", map->m_name, p);
                    cur->m_upper = (char *)HeapAlloc(g_1077774c, 0, textIdx);
                    GAM_StrCpy(cur->m_upper, cur->m_path);
                    GAM_StrUpr(cur->m_upper);
                    cur->m_players = 0x40;
                } else {
                    if (!cur) {
                        GAM_StrCpy(err, "Wrong command or command can be placed after \"MISSION\" command only");
                        goto report;
                    }
                    if (!GAM_StrCmpI(cmd, "DESC")) {
                        if (cur->m_desc) {
                            GAM_StrCpy(err, "Description text already defined");
                            goto report;
                        }
                        if (cnt < 4) {
                            GAM_StrCpy(err, "More parameters expected");
                            goto report;
                        }
                        int owned;
                        unsigned short *w = GAM_GetText(p, &textIdx, &owned);
                        if (!w)
                            goto badText;
                        cur->m_desc = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(w) * 2 + 2);
                        GAM_WcsCpy(cur->m_desc, w);
                        if (owned)
                            HeapFree(g_1077774c, 0, w);
                        p += GAM_StrLen(p) + 1;
                        w = GAM_GetText(p, &textIdx, &owned);
                        if (!w)
                            goto badText;
                        cur->m_14 = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(w) * 2 + 2);
                        GAM_WcsCpy(cur->m_14, w);
                        cur->m_10 = textIdx;
                        if (owned)
                            HeapFree(g_1077774c, 0, w);
                        p += GAM_StrLen(p) + 1;
                        w = GAM_GetText(p, &textIdx, &owned);
                        if (!w)
                            goto badText;
                        cur->m_1c = (unsigned short *)HeapAlloc(g_1077774c, 0, GAM_wcslen(w) * 2 + 2);
                        GAM_WcsCpy(cur->m_1c, w);
                        cur->m_18 = textIdx;
                        if (owned)
                            HeapFree(g_1077774c, 0, w);
                    } else if (!GAM_StrCmpI(cmd, "SCENE")) {
                        if (cur->m_scene) {
                            GAM_StrCpy(err, "Scene file already defined");
                            goto report;
                        }
                        if (a && !BF_FileExist(p)) {
                            GAM_sprintf(err, "Scene file doesn't exist (%s)", p);
                            goto report;
                        }
                        GAM_Dup(&cur->m_scene, p);
                    } else if (!GAM_StrCmpI(cmd, "SCRIPT")) {
                        if (cur->m_script) {
                            GAM_StrCpy(err, "File of initialization script already defined");
                            goto report;
                        }
                        if (a && !BF_FileExist(p)) {
                            GAM_sprintf(err, "Script file doesn't exist (%s)", p);
                            goto report;
                        }
                        GAM_Dup(&cur->m_script, p);
                    } else if (!GAM_StrCmpI(cmd, "CBFNAME")) {
                        if (cur->m_cbf) {
                            GAM_StrCpy(err, "CBFFileName already defined");
                            goto report;
                        }
                        GAM_Dup(&cur->m_cbf, p);
                    } else if (!GAM_StrCmpI(cmd, "BUILDID")) {
                        if (cur->m_build) {
                            GAM_StrCpy(err, "BuildID already defined");
                            goto report;
                        }
                        GAM_Dup(&cur->m_build, p);
                    } else if (!GAM_StrCmpI(cmd, "TIME")) {
                        if (cnt < 3 || cnt > 4) {
                            GAM_StrCpy(err, "Unexpected count of parameters");
                            goto report;
                        }
                        int v;
                        if (GAM_10021d10(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid time value", p);
                            goto report;
                        }
                        cur->m_timeMin = v;
                        p += GAM_StrLen(p) + 1;
                        if (GAM_10021d10(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid time value", p);
                            goto report;
                        }
                        cur->m_timeMax = v;
                        if (cur->m_timeMin > (unsigned int)v) {
                            unsigned int t = cur->m_timeMax;
                            cur->m_timeDef = t;
                            cur->m_timeMax = cur->m_timeMin;
                            cur->m_timeMin = t;
                        }
                        if (cnt == 4) {
                            p += GAM_StrLen(p) + 1;
                            if (GAM_10021d10(&v, p) || v < 0) {
                                GAM_sprintf(err, "\"%s\" is not valid time value", p);
                                goto report;
                            }
                            cur->m_timeDef = v;
                            if ((unsigned int)v < cur->m_timeMin || cur->m_timeDef > cur->m_timeMax) {
                                GAM_StrCpy(err, "DefaultTime is not in range of MinTime and MaxTime");
                                goto report;
                            }
                            cur->m_flags |= 1;
                        } else {
                            cur->m_timeDef = (cur->m_timeMax + cur->m_timeMin) >> 1;
                            cur->m_flags |= 1;
                        }
                    } else if (!GAM_StrCmpI(cmd, "FRAGS")) {
                        if (cnt < 3 || cnt > 4) {
                            GAM_StrCpy(err, "Unexpected count of parameters");
                            goto report;
                        }
                        int v;
                        if (GAM_AToI(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                            goto report;
                        }
                        cur->m_fragMin = v;
                        p += GAM_StrLen(p) + 1;
                        if (GAM_AToI(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                            goto report;
                        }
                        cur->m_fragMax = v;
                        p += GAM_StrLen(p) + 1;
                        if (cnt == 4) {
                            if (GAM_AToI(&v, p) || v < 0) {
                                GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                                goto report;
                            }
                            cur->m_fragDef = v;
                            GAM_StrLen(p);
                            cur->m_flags |= 2;
                        } else {
                            cur->m_fragDef = (cur->m_fragMax + cur->m_fragMin) / 2;
                            cur->m_flags |= 2;
                        }
                    } else if (!GAM_StrCmpI(cmd, "POINTS")) {
                        if (cnt < 3 || cnt > 4) {
                            GAM_StrCpy(err, "Unexpected count of parameters");
                            goto report;
                        }
                        int v;
                        if (GAM_AToI(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                            goto report;
                        }
                        cur->m_ptsMin = v;
                        p += GAM_StrLen(p) + 1;
                        if (GAM_AToI(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                            goto report;
                        }
                        cur->m_ptsMax = v;
                        p += GAM_StrLen(p) + 1;
                        if (cnt == 4) {
                            if (GAM_AToI(&v, p) || v < 0) {
                                GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                                goto report;
                            }
                            cur->m_ptsDef = v;
                            GAM_StrLen(p);
                            cur->m_flags |= 4;
                        } else {
                            cur->m_ptsDef = (cur->m_ptsMax + cur->m_ptsMin) / 2;
                            cur->m_flags |= 4;
                        }
                    } else if (!GAM_StrCmpI(cmd, "PLAYERS")) {
                        if (cnt != 2) {
                            GAM_StrCpy(err, "Unexpected count of parameters");
                            goto report;
                        }
                        int v;
                        if (GAM_AToI(&v, p) || v < 0) {
                            GAM_sprintf(err, "\"%s\" is not valid integer number", p);
                            goto report;
                        }
                        if (v < 2 || v > 0x40) {
                            GAM_sprintf(err, "\"%s\" is not meaningful number of players", p);
                            goto report;
                        }
                        cur->m_players = v;
                    } else {
                        GAM_sprintf(err, "unsupported command \"%s\"", p);
                        goto report;
                    }
                }
            }
            pos += len + 1;
            continue;
        badText:
            GAM_sprintf(err, "Cannot translate text index (not an integer number) \"%s\"", p);
        badIndex:
            GAM_sprintf(err, "\"%s\" is not correct string index", p);
            goto report;
        } while (pos < size);
        if (cur) {
            if (GAM_10023af0(map->m_hash, num + 1, (int)cur, -2)) {
                GAM_StrCpy(err, "Internal error, contact Medved");
                goto report;
            }
            HeapFree(g_1077774c, 0, buf);
            *out = (int)map;
            return 1;
        }
    }
    GAM_StrCpy(err, "No mission defined");
report:
    GAM_sprintf(line500, "MM_LoadMapFile line %d: %s", lineNo, err);
    LG(3, name);
    LG(3, line500);
    if (cur)
        GAM_FreeMeshA(0, (s_GAM_eba40 *)cur);
    GAM_10023cb0(map->m_hash, 1, 0);
    if (map->m_shot) {
        HeapFree(g_1077774c, 0, map->m_shot);
        map->m_shot = 0;
    }
    if (map->m_name) {
        HeapFree(g_1077774c, 0, map->m_name);
        map->m_name = 0;
    }
    HeapFree(g_1077774c, 0, buf);
    if (map)
        HeapFree(g_1077774c, 0, map);
    return 0;
}
