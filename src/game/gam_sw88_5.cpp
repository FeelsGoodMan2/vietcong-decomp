// Players: reading the player configuration ini file.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);
__declspec(dllimport) int BF_FileExist(char *name);
__declspec(dllimport) void *BF_FileOpen(char *name, unsigned long mode);
__declspec(dllimport) unsigned __int64 BF_FileSize(void *f);
__declspec(dllimport) unsigned long BF_FileRead(void *f, void *buf, unsigned long n);
__declspec(dllimport) void BF_FileClose(void *f);
__declspec(dllimport) void *INI_read(char *data, unsigned long size, char *key, char *fmt, unsigned long *num, int flags);
__declspec(dllimport) void INI_release(void *p);
__declspec(dllimport) void COM_TXT_ConvertToSmallCaseString(char *s);

extern HANDLE g_1077774c;

struct s_GAM_phase88 {
    char m_id;
    int m_4;
    int m_8;
    int m_c;
    int m_10;
    int m_14;
    int m_18;
};
struct s_GAM_area88 {
    char m_id;
    int m_4;
    int m_8;
    unsigned int m_num;
    int m_10;
    int m_14;
    s_GAM_phase88 *m_phase;
};
struct s_GAM_hit88 {
    int _00[4];
    int m_10;
    int m_14;
    unsigned int m_numAreas;
    s_GAM_area88 *m_areas;
    float m_20;
};
struct s_GAM_lean88 {
    int m_0;
    int m_4;
    float m_8;
};
struct s_GAM_plCfg {
    int _00[3];
    char m_model[0x20];
    char m_model2[0x20];
    char m_hands[0x34];
    int m_80;
    int m_84;
    int m_88;
    int m_8c;
    int m_90;
    int m_94;
    int m_98;
    int m_9c;
    int m_a0;
    s_GAM_lean88 m_lean[3];
    int m_c8[4];
    int m_sphere[12][4];
    int m_198[8];
    int m_speed[9][2];
    float m_200;
    float m_204;
    int m_208;
    int m_20c;
    s_GAM_hit88 *m_hit;
    int m_214;
    int m_218;
    int _21c;
};

// STUB: GAME 0x1018f980 full logic, register allocation and frame 0x124 vs 0x134 differ
int GAM_LoadPlCfg(s_GAM_plCfg *c, char *name)
{
    char path[256];
    unsigned long num;
    memset(c, 0, sizeof(s_GAM_plCfg));
    if (*name && BF_FileExist(name))
        strcpy(path, name);
    else
        strcpy(path, "ini\\players\\default.ini");
    if (!BF_FileExist(path)) {
        LG(1, "GAM_PL_FillCreatePlayer_info: File '%s' not found", path);
        return 0;
    }
    void *f = BF_FileOpen(path, 0);
    unsigned long size = (unsigned long)BF_FileSize(f);
    char *data = (char *)HeapAlloc(g_1077774c, 0, size + 1);
    BF_FileRead(f, data, size);
    BF_FileClose(f);

    int *v = (int *)INI_read(data, size, "PL_VIEW_HEIGHT", "fffffff", &num, 0);
    if (num > 0) {
        c->m_80 = v[0];
        c->m_84 = v[1];
        c->m_88 = v[0];
        c->m_8c = v[2];
        c->m_90 = v[3];
        c->m_94 = v[6];
        c->m_98 = v[4];
        c->m_9c = v[5];
        c->m_a0 = v[4];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_VIEW_LEAN", "ifff", &num, 0);
    unsigned int i;
    for (i = 0; i < num; i++) {
        int *r = v + i * 4;
        int k = r[0];
        c->m_lean[k].m_0 = r[1];
        c->m_lean[k].m_4 = r[2];
        c->m_lean[k].m_8 = -(*(float *)&r[3] * 0.0174532924f);
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_LOD_DIST", "ffff", &num, 0);
    if (num > 0) {
        for (i = 0; i < 4; i++)
            c->m_c8[i] = v[i];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_COL_SPHERE", "iffff", &num, 0);
    int n1 = 0;
    int n2 = 0;
    int n0 = 0;
    int idx;
    for (i = 0; i < num; i++) {
        int *r = v + i * 5;
        int t = r[0];
        switch (t) {
        case 0:
            idx = n0++;
            break;
        case 1:
            idx = n1++;
            break;
        case 2:
            idx = n2++;
            break;
        }
        c->m_sphere[t * 3 + idx][0] = r[1];
        c->m_sphere[t * 3 + idx][1] = r[2];
        c->m_sphere[t * 3 + idx][2] = r[3];
        c->m_sphere[t * 3 + idx][3] = r[4];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_PHASE_CHANGE_TIME", "ffffffff", &num, 0);
    if (num > 0) {
        for (i = 0; i < 8; i++)
            c->m_198[i] = v[i];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_MAX_SPEED", "iff", &num, 0);
    for (i = 0; i < num; i++) {
        int *r = v + i * 3;
        c->m_speed[r[0]][0] = r[1];
        c->m_speed[r[0]][1] = r[2];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_JUMP", "f", &num, 0);
    if (num > 0)
        c->m_200 = 6.48f;
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_AIRCONTROL", "f", &num, 0);
    if (num > 0)
        c->m_204 = 0.05f;
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_DIR_SPEED_MULT", "iffff", &num, 0);
    for (i = 0; i < num; i++) {
        int *r = v + i * 5;
        int k = r[0];
        int *d = (int *)((char *)c + 0x1d0 + k * 16);
        d[0] = r[1];
        d[1] = r[2];
        d[2] = r[3];
        d[3] = r[4];
    }
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_HIT_HP", "ff", &num, 0);
    if (num > 0) {
        c->m_hit = (s_GAM_hit88 *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_hit88));
        c->m_hit->m_20 = 0.001f;
        c->m_hit->m_10 = v[0];
        c->m_hit->m_14 = v[1];
    } else
        c->m_hit = 0;
    INI_release(v);

    if (c->m_hit) {
        v = (int *)INI_read(data, size, "PL_HIT_SHOCK", "f", &num, 0);
        if (num > 0)
            c->m_hit->m_20 = *(float *)v;
        INI_release(v);

        char *rec = (char *)INI_read(data, size, "PL_HIT_AREA", "sfi", &num, 0);
        if (num > 0) {
            c->m_hit->m_numAreas = num;
            c->m_hit->m_areas = (s_GAM_area88 *)HeapAlloc(g_1077774c, 0, num * sizeof(s_GAM_area88));
            memset(c->m_hit->m_areas, 0, num * sizeof(s_GAM_area88));
            for (i = 0; i < num; i++) {
                char *r = rec + i * 0x48;
                c->m_hit->m_areas[i].m_id = r[0] - 'A';
                c->m_hit->m_areas[i].m_4 = *(int *)(r + 0x40);
                c->m_hit->m_areas[i].m_8 = *(int *)(r + 0x44);
                LG(4, "piercing: %d", c->m_hit->m_areas[i].m_8);
                c->m_hit->m_areas[i].m_phase = 0;
                c->m_hit->m_areas[i].m_num = 0;
            }
        }
        INI_release(rec);

        rec = (char *)INI_read(data, size, "PL_HIT_AREA_PHASE", "ssffffif", &num, 0);
        for (i = 0; i < num; i++) {
            char *r = rec + i * 0x98;
            s_GAM_hit88 *hit = c->m_hit;
            unsigned int j;
            for (j = 0; j < hit->m_numAreas; j++) {
                if (hit->m_areas[j].m_id == r[0] - 'A')
                    break;
            }
            if (j < hit->m_numAreas) {
                s_GAM_area88 *a = &hit->m_areas[j];
                s_GAM_phase88 *p = (s_GAM_phase88 *)HeapAlloc(g_1077774c, 0,
                                                              (a->m_num + 1) * sizeof(s_GAM_phase88));
                if (a->m_phase) {
                    memcpy(p, a->m_phase, a->m_num * sizeof(s_GAM_phase88));
                    if (a->m_phase) {
                        HeapFree(g_1077774c, 0, a->m_phase);
                        a->m_phase = 0;
                    }
                }
                p[a->m_num].m_id = r[0x40] - 'A';
                p[a->m_num].m_4 = *(int *)(r + 0x80);
                p[a->m_num].m_8 = *(int *)(r + 0x84);
                p[a->m_num].m_c = *(int *)(r + 0x88);
                p[a->m_num].m_10 = *(int *)(r + 0x8c);
                p[a->m_num].m_14 = *(int *)(r + 0x90);
                p[a->m_num].m_18 = *(int *)(r + 0x94);
                a->m_phase = p;
                a->m_num++;
            } else
                LG(1, "PL_HIT_AREA_PHASE: unknown area_id (%s)", path);
        }
        INI_release(rec);
    }

    char *s = (char *)INI_read(data, size, "PL_MODEL", "ss", &num, 0);
    if (num > 0) {
        strcpy(c->m_model, s);
        strcpy(c->m_model2, s + 0x40);
    }
    INI_release(s);

    strcpy(c->m_hands, "us\\hands_us.bes");
    s = (char *)INI_read(data, size, "PL_HANDS", "s", &num, 0);
    if (num > 0)
        strcpy(c->m_hands, s);
    INI_release(s);
    COM_TXT_ConvertToSmallCaseString(c->m_hands);

    v = (int *)INI_read(data, size, "PL_ANIMEVENT_GROUP", "i", &num, 0);
    if (num > 0)
        c->m_208 = v[0];
    else
        c->m_208 = 0;
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_SPEECH_GROUP", "i", &num, 0);
    if (num > 0)
        c->m_20c = v[0];
    else
        c->m_20c = 0;
    INI_release(v);

    v = (int *)INI_read(data, size, "PL_EQP", "ii", &num, 0);
    if (num > 0) {
        c->m_214 = v[0];
        c->m_218 = v[1];
    } else {
        c->m_214 = 0;
        c->m_218 = 0;
    }
    INI_release(v);

    if (data)
        HeapFree(g_1077774c, 0, data);
    return 1;
}
