// Developer test: place the player on every spawn point and report where it drops.
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_sphere;
struct s_COL_obj;
struct s_NOD;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COM_BarAnim_GetNr();
__declspec(dllimport) s_NOD *BES_GetNodEntity(s_NOD *root, char *name);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);

struct s_GAM_matrix { float m[4][4]; };
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    int m_0[3];
    s_GAM_matrix m_c;               // +0xc
};
struct s_NOD {
    int _00;
    c_GAM_wnode *m_4;
    int _08[0x1d];
    int m_7c;
};
inline c_Vector3 GAM_MatPos836(const s_GAM_matrix *m)
{
    c_Vector3 r;
    if (!m) {
        r.x = r.y = r.z = 0;
        return r;
    }
    float w = 1.0f / m->m[3][3];
    r.x = m->m[3][0] * w;
    r.y = m->m[3][1] * w;
    r.z = m->m[3][2] * w;
    return r;
}

struct s_GAM_recover {
    c_Vector3 m_0;
    float m_c;
    int m_10, m_14;
};
struct s_GAM_seenReset {
    int _00[3];
    int m_c, m_10, m_14;
    int _18[0x200];
    float m_818;
    int m_81c;
};
struct c_GAM_aiS {
    int _00[0xac];
    int m_2b0;
    int _2b4[0x18];
    int m_314;
    s_GAM_seenReset m_318;
};
class c_GAM_ply8 {
public:
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    void Recover(s_GAM_recover *r);                 // 0x10190a70
    int m_0;
    int m_4;
    int _08[0x30];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;                 // +0xd0
    int _dc[6];
    float m_f4;
    int _f8;
    int m_fc, m_100, m_104;
    int _108[0x86];
    float m_320;
    int _324;
    float m_328;
    int _32c[0x5b];
    s_COL_obj *m_498;
    int _49c[0x77];
    c_GAM_aiS *m_678;
};
struct s_SC_sph {
    c_Vector3 m_pos;
    float m_r;
};
struct s_GAM_objC {
    int m_0;
    int m_4;
    char m_8[4];
};
struct s_GAM_testWnd {
    int m_0;
    HWND m_4, m_8;
};

extern unsigned int g_1080c770;
extern c_GAM_ply8 *g_1080c774[];
extern s_NOD *g_1022fc90;
extern char g_1021e8fc[];
void GAM_CollectObjs(s_NOD *o, int id, s_SC_sph *out, unsigned int *n, unsigned int max, s_GAM_objC **list); // 0x101c0070

inline c_GAM_ply8 *GAM_FindTestPlayer()
{
    for (unsigned int i = 0; i < g_1080c770; i++) {
        c_GAM_ply8 *p = g_1080c774[i];
        if (p && p->m_0 == 1 && p->m_4 == 3 && p->m_498 && !(p->m_c8 & 0x2000))
            return g_1080c774[i];
    }
    return 0;
}

// STUB: GAME 0x101b1c80 frame 4 bytes larger, registers
void GAM_101b1c80(char *file, s_GAM_testWnd *wnd)
{
    char *names[] = {
        "USSpawn_atg_pilot", "DM", "USSpawn", "VCSpawn", "USSpawn_coop_", "USSpawn_atg_", "VCSpawn_atg_",
        "USSpawn_rw_", "VCSpawn_rw_", "WASpawn", "WBSpawn", "WCSpawn", "WDSpawn", "WESpawn", "WFSpawn", "Radio",
        "FAG_A0_", "FAG_A1_", "FAG_A2_", "FAG_A3_", "FAG_A4_", "FAG_A5_", "FAG_A6_", "FAG_A7_",
        "FAG_D0_", "FAG_D1_", "FAG_D2_", "FAG_D3_", "FAG_D4_", "FAG_D5_", "FAG_D6_", "FAG_D7_",
        g_1021e8fc
    };

    c_GAM_ply8 *p = GAM_FindTestPlayer();
    if (!p) {
        COM_message("not valid player found");
        return;
    }
    int others = 0;
    for (unsigned int j = 0; j < g_1080c770; j++) {
        c_GAM_ply8 *q = g_1080c774[j];
        if (p != q && !(q->m_c8 & 0x2000))
            others++;
    }
    if (others) {
        COM_message("only one player allowed in the scene for this test");
        return;
    }

    p->m_678->m_314 = 0;
    {
        s_GAM_seenReset *s = &p->m_678->m_318;
        s->m_10 = 0;
        s->m_c = 0;
        s->m_14 = 0;
        s->m_818 = FLT_MAX;
        s->m_81c = 0;
    }
    p->m_678->m_2b0 = 0;

    float z = 0.0f;
    if (p->m_328 > 1.0f) {
        float u = 2.0f - p->m_328;
        float v = p->m_320;
        float lo = ((1.0f - v) * -0.25f + v * -0.45f) * (1.0f - u) - u * 1.55f;
        float hi = ((1.0f - v) * 0.15f + v * 0.6f) * (1.0f - u) + u * 1.55f;
        if (z > hi)
            z = hi;
        else if (z < lo)
            z = lo;
    }
    p->m_f4 = z;
    p->m_fc = 0;
    p->m_100 = 0;
    p->m_104 = 0;

    SetFileAttributesA(file, 0x80);
    FILE *f = fopen(file, "wt");
    SetWindowTextA(wnd->m_8, g_1021e8fc);
    int errors = 0;
    char text[256];
    sprintf(text, "errors found: %d", 0);
    SetWindowTextA(wnd->m_4, text);
    COM_BarAnim_GetNr();

    int tested = 0;
    for (char **pp = names; **pp; pp++) {
        for (unsigned int k = 0; k < 64; k++) {
            char name[256];
            sprintf(name, "%s%d", *pp, k);
            s_NOD *nod = BES_GetNodEntity(g_1022fc90, name);
            if (!nod || nod->m_7c == 0x104)
                continue;
            sprintf(text, "Recovers tested: %d", ++tested);
            SetWindowTextA(wnd->m_8, text);
            c_GAM_wnode *n = nod->m_4;
            s_GAM_matrix w;
            n->GetWorld(&w);
            c_Vector3 pos = GAM_MatPos836(&n->m_c);
            pos.z += 0.1f;
            COL_OBJ_SetPos(p->m_498, &pos);
            COL_OBJ_SetSphPtr(p->m_498, p->GetBaseSpheres(0));
            int ok = COL_OBJ_NoCollideStatic(p->m_498, 0);
            COL_OBJ_SetPos(p->m_498, &p->m_d0);
            if (!ok) {
                fprintf(f, "%s : failed to place player\n", name);
                sprintf(text, "errors found: %d", ++errors);
                SetWindowTextA(wnd->m_4, text);
            } else {
                s_GAM_recover rec;
                rec.m_0 = pos;
                rec.m_c = 0.0f;
                rec.m_10 = 0;
                rec.m_14 = 0;
                p->Recover(&rec);
                c_Vector3 now = p->m_d0;
                float d = (float)fabs(now.z - pos.z);
                if (d > 1.5f) {
                    errors++;
                    if (d > 10.0f)
                        fprintf(f, "%s : FATAL !!!! player dropped to far - %2.2fm\n", name, d);
                    else
                        fprintf(f, "%s : player dropped to far - %2.2fm\n", name, d);
                    sprintf(text, "errors found: %d", errors);
                    SetWindowTextA(wnd->m_4, text);
                }
            }
        }
    }

    unsigned int num = 0;
    s_GAM_objC *list[0x400];
    s_SC_sph sph[0x400];
    if (g_1022fc90)
        GAM_CollectObjs(g_1022fc90, 0, sph, &num, 0x400, list);
    for (unsigned int i = 0; i < num; i++) {
        sprintf(text, "Recovers tested: %d", ++tested);
        SetWindowTextA(wnd->m_8, text);
        c_Vector3 pos = sph[i].m_pos;
        pos.z += 0.1f;
        COL_OBJ_SetPos(p->m_498, &pos);
        COL_OBJ_SetSphPtr(p->m_498, p->GetBaseSpheres(0));
        int ok = COL_OBJ_NoCollideStatic(p->m_498, 0);
        COL_OBJ_SetPos(p->m_498, &p->m_d0);
        if (!ok) {
            fprintf(f, "%s : failed to place player\n", list[i]->m_8);
            sprintf(text, "errors found: %d", ++errors);
            SetWindowTextA(wnd->m_4, text);
        } else {
            s_GAM_recover rec;
            rec.m_0 = pos;
            rec.m_c = 0.0f;
            rec.m_10 = 0;
            rec.m_14 = 0;
            p->Recover(&rec);
            c_Vector3 now = p->m_d0;
            float d = (float)fabs(now.z - pos.z);
            if (d > 1.5f) {
                errors++;
                if (d > 10.0f)
                    fprintf(f, "%s : FATAL !!!! player dropped to far - %2.2fm\n", list[i]->m_8, d);
                else
                    fprintf(f, "%s : player dropped to far - %2.2fm\n", list[i]->m_8, d);
                sprintf(text, "errors found: %d", errors);
                SetWindowTextA(wnd->m_4, text);
            }
        }
    }
    fclose(f);
}
