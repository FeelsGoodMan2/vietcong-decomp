// Quick fight: starting a game (load the scene, create the player, allies and enemies).
#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) int COM_TXT_strings_same_len(char *a, char *b, unsigned long len);
__declspec(dllimport) int ED_SCN_Init(char *name, int a, int b);

class c_Vector3 {
public:
    float x, y, z;
};
struct s_GAM_matrix {
    float m[16];
};
struct s_GAM_tnodeR {
    void Remove(s_GAM_tnodeR **child);              // 0x10042730
};
struct s_GAM_xfW {
    c_Vector3 m_0;
    c_Vector3 m_c;
    c_Vector3 m_18;
};
class c_GAM_nodeW {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    s_GAM_tnodeR *m_0;
    int m_4;
    void *m_8;
    s_GAM_matrix m_c;
    int _4c[4];
    s_GAM_xfW *m_5c;
    int m_60;
    int m_64;
    void *m_68;
};
struct s_GAM_tree {
    int _00;
    c_GAM_nodeW *m_4;
    char m_8[0x50];
    int m_58;
    int _5c[3];
    unsigned int m_68;
    s_GAM_tree **m_6c;
    int _70[3];
    int m_7c;
};
extern s_GAM_tree *g_1022fc90;
void GAM_TreeCollectName(s_GAM_tree *t, s_GAM_tree **out, unsigned int *n, unsigned int max, char *name, unsigned long len); // 0x101d29b0

inline void GAM_CollectRoot(s_GAM_tree *t, s_GAM_tree **out, unsigned int *n, unsigned int max, char *name, unsigned long len)
{
    if (0x101 == t->m_7c) {
        if (*n < max) {
            if (COM_TXT_strings_same_len(name, (char *)t + 8, len)) {
                out[*n] = t;
                (*n)++;
            }
        }
    }
    for (int i = 0; i < t->m_68; i++) {
        if (t->m_6c[i]->m_58 & 8)
            GAM_TreeCollectName(t->m_6c[i], out, n, max, name, len);
    }
}

class c_GAM_qfPc {
public:
    void Spawn(c_GAM_nodeW *n, int a, int b);       // 0x101d2ba0
};
class c_GAM_qfAlly {
public:
    void Spawn(int a, int b, c_GAM_nodeW *n);       // 0x101d2a30
    int m_0;
    int m_4;
    int m_8;
    int _0c[0x1b];
};
class c_GAM_qfEnemy {
public:
    void Spawn(c_GAM_nodeW *n, int a, int b, int w, int grp, int k); // 0x101d2cd0
};
struct s_QF_side {
    int _00[0x1cc / 4];
    c_GAM_qfAlly m_ally[38];
    int _139c[0x28 / 4];
};
struct s_QF_var {
    unsigned int m_num;
    struct { int m_0; int _4[2]; } m_e[2];
    int _1c;
};
struct s_QF_mission {
    char *m_name;
    int _04[2];
    s_QF_var m_var[2][4];
    int _10c[2];
};
struct s_QF_setup {
    int m_side;
    int m_mission;
    int m_variant;
    unsigned int m_qty;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
};
class c_GAM_ruleD {
public:
    void SetTriple(int idx, void *a, void *b, void *c, int n); // 0x100c7c70
};
struct s_GAM_seats {
    c_GAM_ruleD *m_0;
    int _04[6];
};
struct s_GAM_debrief {
    int m_0;
    SYSTEMTIME m_4;
    int _14[(0x32c - 0x14) / 4];
};
struct s_GAM_statRec {
    int m_0;
    int m_4;
    int m_8;
};
struct s_QF_times {
    float m_0;
    float m_4;
    float m_8;
    float m_c;
    int m_10;
};
extern s_GAM_debrief g_1082df68;
extern s_QF_setup g_1082dff4;
extern unsigned int g_1082df9c;
extern s_GAM_statRec g_1082dfa0[];
extern int g_1082dfe8;
extern s_GAM_seats g_106ae090[];
extern int g_10225410;
extern int g_10777330;
extern int g_1080d608;
extern HANDLE g_1077774c;
void GAM_SetSkinIds(int side);                      // 0x100c89a0

inline c_Vector3 GAM_MatPos88(const s_GAM_matrix *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = r.y = r.z = 0.0f;
        return r;
    }
    float w = 1.0f / m->m[15];
    r.x = m->m[12] * w;
    r.y = m->m[13] * w;
    r.z = m->m[14] * w;
    return r;
}
inline c_Vector3 GAM_MatPoint88(const s_GAM_matrix *m, const c_Vector3 &v)
{
    if (!m)
        return v;
    float w = 1.0f / (m->m[15] + m->m[7] * v.y);
    c_Vector3 r;
    r.x = (m->m[12] + m->m[4] * v.y) * w;
    r.y = (m->m[13] + m->m[5] * v.y) * w;
    r.z = (m->m[14] + m->m[6] * v.y) * w;
    return r;
}

class c_GAM_progress {
public:
    void Begin(void *a);                            // 0x101d2ed0
    int m_0;
    int m_4;
    s_QF_side m_side[2];
    int _2790[4];
    s_QF_mission m_mission[1];
};

// STUB: GAME 0x101d2ed0 full logic, register allocation and frame layout differ
void c_GAM_progress::Begin(void *a)
{
    s_QF_setup *set = (s_QF_setup *)a;
    memset(&g_1082df68, 0, sizeof(g_1082df68));
    GetLocalTime(&g_1082df68.m_4);
    g_1082dff4 = *set;
    srand(timeGetTime());
    m_0 = set->m_1c;
    g_1080d608 = set->m_1c;
    m_4 = set->m_side;
    ED_SCN_Init(m_mission[set->m_mission].m_name, 1, 0);

    s_QF_times times[6];
    times[0].m_0 = 0.0f;
    times[1].m_0 = 2.0f;
    times[2].m_0 = 2.0f;
    times[3].m_0 = 2.0f;
    times[4].m_0 = 2.0f;
    times[5].m_0 = 2.0f;
    int i;
    for (i = 0; i < 5; i++) {
        times[i].m_4 = times[i].m_0 + 1.0f;
        times[i].m_8 = (rand() * 6.103701889514923e-05f - 1.0f) * 0.5f;
        times[i].m_c = (rand() * 6.103701889514923e-05f - 1.0f) * 0.5f;
        times[i].m_10 = 0;
    }
    int zeros[6];
    memset(zeros, 0, sizeof(zeros));
    for (i = 0; i < 6; i++) {
        times[i].m_4 = times[i].m_0 + 0.5f;
        times[i].m_8 = 0.0f;
        times[i].m_c = 0.0f;
        times[i].m_10 = 0;
    }

    char *allyName;
    char *enemyName;
    int len;
    if (g_10225410 && set->m_side == 1) {
        allyName = "vcally";
        len = 6;
        enemyName = "u";
    } else {
        allyName = "ally";
        len = 4;
        enemyName = "e";
    }

    s_GAM_tree *list[64];
    unsigned int num = 0;
    GAM_CollectRoot(g_1022fc90, list, &num, 0x40, allyName, len);

    unsigned int cnt[10];
    memset(cnt, 0, sizeof(cnt));
    unsigned int k;
    for (k = 0; k < num; k++) {
        unsigned int d = list[k]->m_8[len] - '0';
        if (d > 9)
            COM_message("wrong ally group: %s", list[k]->m_8);
        else
            cnt[d]++;
    }

    int ok[10];
    unsigned int numOk = 0;
    unsigned int need = m_mission[set->m_mission].m_var[set->m_side][set->m_variant].m_num + 1;
    for (k = 0; k < 10; k++) {
        if (cnt[k] >= need)
            ok[numOk++] = k;
    }
    if (!numOk)
        COM_message("no valid ally groups!");
    char grpName[16];
    sprintf(grpName, "%s%d", allyName, ok[(unsigned int)rand() % numOk]);
    num = 0;
    GAM_CollectRoot(g_1022fc90, list, &num, 0x40, grpName, len + 1);

    unsigned int r = (unsigned int)rand() % num;
    ((c_GAM_qfPc *)&m_side[set->m_side])->Spawn(list[r]->m_4, set->m_14, set->m_18);
    list[r] = list[--num];

    int ids[6];
    ids[0] = 0;
    if (m_mission[set->m_mission].m_var[set->m_side][set->m_variant].m_num == 0)
        g_10777330 = 1;
    for (k = 0; k < m_mission[set->m_mission].m_var[set->m_side][set->m_variant].m_num; k++) {
        r = (unsigned int)rand() % num;
        int v = m_mission[set->m_mission].m_var[set->m_side][set->m_variant].m_e[k].m_0;
        m_side[set->m_side].m_ally[v].Spawn(set->m_side, v, list[r]->m_4);
        g_1082dfa0[g_1082df9c].m_4 = m_side[set->m_side].m_ally[v].m_8;
        g_1082dfa0[g_1082df9c].m_8 = 0;
        g_1082dfa0[g_1082df9c].m_0 = v;
        ids[k + 1] = v;
        g_1082df9c++;
        list[r] = list[--num];
    }
    g_106ae090[set->m_side].m_0->SetTriple(1, times, ids, zeros,
        m_mission[set->m_mission].m_var[set->m_side][set->m_variant].m_num + 1);

    num = 0;
    GAM_CollectRoot(g_1022fc90, list, &num, 0x40, enemyName, 1);

    int used[10];
    memset(used, 0, sizeof(used));
    for (k = 0; k < num; k++) {
        s_GAM_tree *t = list[k];
        int grp = t->m_8[1] - '0';
        int wpn = t->m_8[2] - '0';
        unsigned int qty = t->m_8[3] - '0';
        int mode = t->m_8[4] - '0';
        if ((unsigned int)grp > 10) {
            COM_message("s_QF::Start(), enemy '%s' - wrong group", t->m_8);
            continue;
        }
        if ((unsigned int)wpn > 3) {
            COM_message("s_QF::Start(), enemy '%s' - wrong weapon", t->m_8);
            continue;
        }
        if (qty > 3) {
            COM_message("s_QF::Start(), enemy '%s' - wrong quantity", t->m_8);
            continue;
        }
        if ((unsigned int)mode > 2) {
            COM_message("s_QF::Start(), enemy '%s' - wrong mode", t->m_8);
            continue;
        }
        if (qty > set->m_qty)
            continue;
        g_1082dfe8++;
        int idx = ++used[grp];

        c_GAM_nodeW *e;
        if (!t->m_68) {
            e = t->m_4;
            e->m_60++;
        } else {
            e = (c_GAM_nodeW *)HeapAlloc(g_1077774c, 0, sizeof(c_GAM_nodeW));
            memset(e, 0, sizeof(c_GAM_nodeW));
            memset(e, 0, sizeof(c_GAM_nodeW));
            e->m_0 = 0;
            e->m_60 = 1;
            e->m_4 = 0;
            e->m_8 = 0;
            e->m_5c = 0;
            e->m_64 = 0;
            e->m_68 = 0;
            e->m_5c = (s_GAM_xfW *)HeapAlloc(g_1077774c, 0, sizeof(s_GAM_xfW));
            memset(e->m_5c, 0, sizeof(s_GAM_xfW));
            e->m_5c->m_18.z = 1.0f;
            e->m_5c->m_18.y = 1.0f;
            e->m_5c->m_18.x = 1.0f;
            memset(&e->m_c, 0, sizeof(e->m_c));
            e->m_c.m[0] = 1.0f;
            e->m_c.m[5] = 1.0f;
            e->m_c.m[10] = 1.0f;
            e->m_c.m[15] = 1.0f;
            e->m_64 |= 0xc;

            s_GAM_tree *c = list[k];
            unsigned int pick = (unsigned int)rand() % (c->m_68 + 1);
            c_GAM_nodeW *src = pick ? c->m_6c[pick - 1]->m_4 : c->m_4;
            s_GAM_matrix world;
            src->GetWorld(&world);
            const s_GAM_matrix *mat = &src->m_c;
            c_Vector3 p = GAM_MatPos88(mat);
            e->m_5c->m_0 = p;
            e->m_64 |= 4;
            s_GAM_matrix world2;
            src->GetWorld(&world2);
            c_Vector3 fwd;
            fwd.x = 0.0f;
            fwd.y = 1.0f;
            fwd.z = 0.0f;
            c_Vector3 q = GAM_MatPoint88(mat, fwd);
            c_Vector3 dir;
            dir.x = q.x - p.x;
            dir.y = q.y - p.y;
            dir.z = q.z - p.z;
            e->m_5c->m_c.z = (float)atan2(dir.x, dir.y);
            e->m_64 |= 4;
        }
        ((c_GAM_qfEnemy *)&m_side[set->m_side])->Spawn(e, grp, idx, wpn, mode, set->m_10);
        if (--e->m_60 == 0) {
            if (e->m_0)
                e->m_0->Remove((s_GAM_tnodeR **)&e->m_64);
            if (e->m_8) {
                HeapFree(g_1077774c, 0, e->m_8);
                e->m_8 = 0;
            }
            if (e->m_68) {
                HeapFree(g_1077774c, 0, e->m_68);
                e->m_68 = 0;
            }
            if (e->m_5c) {
                HeapFree(g_1077774c, 0, e->m_5c);
                e->m_5c = 0;
            }
            if (e)
                HeapFree(g_1077774c, 0, e);
        }
    }
    GAM_SetSkinIds(set->m_side);
}
