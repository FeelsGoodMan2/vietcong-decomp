// Swarm 77, part 2: test of the waypoints of a map (placing, walking every way, recovering near every point).
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_COL_obj;
struct s_sphere;
class c_COM_WP;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COM_WP_GetNr();
__declspec(dllimport) c_COM_WP *COM_WP_Get(short id);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);
extern HANDLE g_1077774c;

struct s_GAM_matrix { float m[4][4]; };
c_Vector3 GAM_Dehomogenize(const s_GAM_matrix *m);  // 0x100499d0
inline c_Vector3 GAM_MatPos(const s_GAM_matrix *m)
{
    c_Vector3 v;
    if (!m) {
        v.x = v.y = v.z = 0.0f;
        return v;
    }
    float w = 1.0f / m->m[3][3];
    v.x = w * m->m[3][0];
    v.y = w * m->m[3][1];
    v.z = w * m->m[3][2];
    return v;
}
class c_GAM_wnode {
public:
    void GetWorld(s_GAM_matrix *m);                 // 0x10032ee0
    c_Vector3 GetWorldPos()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_Dehomogenize(&m_c);
    }
    c_Vector3 GetWorldPosI()
    {
        s_GAM_matrix m;
        GetWorld(&m);
        return GAM_MatPos(&m_c);
    }
    int _00[3];
    s_GAM_matrix m_c;
};
struct s_NOD {
    int m_0;
    c_GAM_wnode *m_4;
    char m_name[0x60];
};
class c_COM_WP {
public:
    const c_Vector3 &GetPos()
    {
        if (m_c & 4) {
            m_0 = m_14->m_4->GetWorldPos();
            m_c &= ~4;
        }
        return m_0;
    }
    const c_Vector3 &GetPosI()
    {
        if (m_c & 4) {
            m_0 = m_14->m_4->GetWorldPosI();
            m_c &= ~4;
        }
        return m_0;
    }
    c_Vector3 m_0;
    unsigned int m_c;
    int _10;
    s_NOD *m_14;
    short m_18;                     // number of ways
    short _1a;
    int _1c;
    short m_20[1];                  // where they lead
};

struct s_GAM_recover {
    c_Vector3 m_0;
    int m_c, m_10, m_14;
};
struct s_GAM_reset {
    int m_00[3];
    int m_c, m_10, m_14;
    int _18[0x200];
    float m_818;
    int m_81c;
};
class c_GAM_player;
struct s_GAM_aiS { //@
    void UpdateOcc();                               // 0x101a4040
    void Stop();
    c_GAM_player *m_0;
    int _4[0x7];
    int m_20;
    c_Vector3 m_24;
    float m_30;
    float m_34;
    float m_38;
    int _3c[0x5];
    int m_50;
    int _54[0x3];
    int m_60;
    int _64[0x43];
    int m_170;
    int _174[0x4f];
    int m_2b0;
    int _2b4[0x18];
    int m_314;
    int m_318;
    int _31c[0x255];
    int m_c70;
};
class c_GAM_player { //@
public:
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    void Tick(float dt, int a, int b, int c);       // 0x10181510
    void Recover(s_GAM_recover *r);                 // 0x10190a70
    int TestPos(c_Vector3 *pos)
    {
        COL_OBJ_SetPos(m_498, pos);
        COL_OBJ_SetSphPtr(m_498, GetBaseSpheres(1));
        int r = COL_OBJ_NoCollideStatic(m_498, 1);
        COL_OBJ_SetPos(m_498, &m_d0);
        return r;
    }
    float Dist2(const c_Vector3 &p)
    {
        float dx = m_d0.x - p.x;
        float dy = m_d0.y - p.y;
        return (float)sqrt(dx * dx + dy * dy);
    }
    float ClampPitch(float x)
    {
        float lo, hi;
        if (m_328 <= 1.0f) {
            lo = -1.55f;
            hi = 1.55f;
        } else {
            float u = 2.0f - m_328;
            float t = m_320;
            float v = 1.0f - u;
            float w = 1.0f - m_320;
            lo = (w * -0.25f + t * -0.45f) * v - u * 1.55f;
            hi = (t * 0.6f + w * 0.15f) * v + u * 1.55f;
        }
        if (x > hi)
            x = hi;
        else if (x < lo)
            x = lo;
        return x;
    }
    int m_0;
    int m_4;
    int _8[0x30];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
    float m_dc;
    float m_e0;
    float m_e4;
    int _e8[0x3];
    float m_f4;
    int _f8;
    float m_fc;
    float m_100;
    float m_104;
    int _108[0x86];
    float m_320;
    int _324;
    float m_328;
    int _32c[0x5b];
    s_COL_obj *m_498;
    int _49c[0x77];
    s_GAM_aiS *m_678;
};
inline void s_GAM_aiS::Stop()
{
    m_20 = 0;
    m_50 = 0;
    m_60 = 0;
    m_170 = 0;
    UpdateOcc();
}
__forceinline void GAM_L0Go(s_GAM_aiS *ai, const c_Vector3 &to)
{
    if (ai->m_c70) {
        COM_message("L0_Go() static");
        return;
    }
    if (to.x == 0.0f && to.y == 0.0f) {
        COM_message("L0 go at 0");
        return;
    }
    ai->m_24 = to;
    c_Vector3 *p = &ai->m_0->m_d0;
    ai->m_20 = 1;
    ai->m_30 = 0.0f;
    float dx = p->x - to.x;
    float dy = p->y - to.y;
    float dz = p->z - to.z;
    ai->m_38 = 0.05f;
    ai->m_34 = (float)sqrt(dx * dx + dy * dy + dz * dz) * 1.5f + 3.0f;
}

extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern c_Vector3 g_10803b28[4];                     // directions

struct s_GAM_testDlg {
    HWND m_0;                       // progress
    HWND m_4;                       // error count
    HWND m_8;                       // time
};

#define SHOW_ERRORS() \
    sprintf(buf, "errors found: %d", errors); \
    SetWindowTextA(dlg->m_4, buf)

// STUB: GAME 0x101b2550 vector temporaries, spilled counters; emutest OK 124/134 branches with input rules
int GAM_101b2550(char *file, s_GAM_testDlg *dlg, int flags)
{
    c_GAM_player *pl = 0;
    unsigned int i;
    for (i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p && p->m_0 == 1 && p->m_4 == 3 && p->m_498 && (~p->m_c8 & 0x2000)) {
            pl = g_1080c774[i];
            break;
        }
    }
    if (!pl) {
        COM_message("not valid player found");
        return 0;
    }
    int others = 0;
    for (i = 0; i < g_1080c770; i++)
        if (pl != g_1080c774[i] && (~g_1080c774[i]->m_c8 & 0x2000))
            others++;
    if (others) {
        COM_message("only one player allowed in the scene for this test");
        return 0;
    }

    pl->m_678->m_314 = 0;
    s_GAM_reset *rs = (s_GAM_reset *)&pl->m_678->m_318;
    rs->m_10 = 0;
    rs->m_c = 0;
    rs->m_14 = 0;
    rs->m_818 = FLT_MAX;
    rs->m_81c = 0;
    pl->m_678->m_314 = 0;
    pl->m_678->m_2b0 = 0;
    pl->m_f4 = pl->ClampPitch(0.0f);
    pl->m_fc = 0.0f;
    pl->m_100 = 0.0f;
    pl->m_104 = 0.0f;

    SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(file, "wt");
    char buf[256];
    sprintf(buf, "elapsed / remaining time : -- / --");
    SetWindowTextA(dlg->m_8, buf);
    int errors = 0;
    sprintf(buf, "errors found: %d", 0);
    SetWindowTextA(dlg->m_4, buf);

    unsigned int num = COM_WP_GetNr();
    char *ok = (char *)HeapAlloc(g_1077774c, 0, num);
    c_Vector3 pos, dst;
    unsigned int j, n;

    // phase 1: the player must fit at every point
    for (i = 0; i < num; i++) {
        c_COM_WP *wp = COM_WP_Get((short)i);
        if (!wp->m_14)
            continue;
        if (wp->m_18 == 0) {
            errors++;
            fprintf(f, "1c) %s : no way defined\n", wp->m_14->m_name);
            SHOW_ERRORS();
        }
        pos = wp->GetPos();
        sprintf(buf, "phase 1 : wp %d/%d", i, num);
        SetWindowTextA(dlg->m_0, buf);
        ok[i] = pl->TestPos(&pos) != 0;
        if (!ok[i]) {
            errors++;
            fprintf(f, "1a) %s : failed to place player\n", wp->m_14->m_name);
            SHOW_ERRORS();
        }
    }

    float start = (float)timeGetTime();
    unsigned int min = 0;
    unsigned int sec = 0;
    float el;
    // phase 2: walk every way
    if (flags & 1) {
        for (i = 0; i < num; i++) {
            if (!ok[i])
                continue;
            c_COM_WP *wp = COM_WP_Get((short)i);
            pos = wp->GetPos();
            sprintf(buf, "phase 2 : wp %d/%d", i, num);
            SetWindowTextA(dlg->m_0, buf);
            el = (float)timeGetTime() - start;
            if (i % 5 == 4 && el > 1.0f) {
                float est = el / (float)i * (float)num;
                if (flags & 2)
                    est *= 5.0f;
                unsigned int t = (unsigned int)(el * 0.001f);
                min = t / 60;
                sec = t % 60;
                unsigned int e = (unsigned int)(est * 0.001f);
                sprintf(buf, "elapsed / estimated time : %02d:%02d / %02d:%02d", min, sec, e / 60, e % 60);
                SetWindowTextA(dlg->m_8, buf);
            }
            for (j = 0; j < (unsigned int)wp->m_18; j++) {
                if (!ok[wp->m_20[j]])
                    continue;
                c_COM_WP *to = COM_WP_Get(wp->m_20[j]);
                s_GAM_recover r;
                r.m_0 = pos;
                r.m_c = 0;
                r.m_10 = 1;
                r.m_14 = 0;
                pl->Recover(&r);
                dst = to->GetPos();
                pl->m_678->Stop();
                GAM_L0Go(pl->m_678, dst);
                n = 0;
                do {
                    pl->Tick(0.05f, 0, 0, 0);
                    if (pl->Dist2(dst) < 0.1f)
                        break;
                    if (!pl->m_678->m_20) {
                        errors++;
                        fprintf(f, "2) forgot task : %s -> %s [final pos: %2.2f %2.2f %2.2f]\n", wp->m_14->m_name,
                                to->m_14->m_name, pl->m_d0.x, pl->m_d0.y, pl->m_d0.z);
                        SHOW_ERRORS();
                        break;
                    }
                    n++;
                } while (n < 2000);
                if (n == 2000) {
                    errors++;
                    fprintf(f, "2) failed way : %s -> %s [%2.2f]\n", wp->m_14->m_name, to->m_14->m_name, pl->Dist2(dst));
                    SHOW_ERRORS();
                }
            }
        }
    }

    float el2 = el;
    start = (float)timeGetTime();
    // phase 3: start next to every point
    if (flags & 2) {
        for (i = 0; i < num; i++) {
            if (!ok[i])
                continue;
            c_COM_WP *wp = COM_WP_Get((short)i);
            sprintf(buf, "phase 3 : wp %d/%d", i, num);
            SetWindowTextA(dlg->m_0, buf);
            el = (float)timeGetTime() - start;
            if (i % 5 == 4 && el > 1.0f) {
                unsigned int t = (unsigned int)((el2 + el) * 0.001f);
                min = t / 60;
                sec = t % 60;
                unsigned int e = (unsigned int)((el / (float)i * (float)num + el2) * 0.001f);
                sprintf(buf, "elapsed / estimated time : %02d:%02d / %02d:%02d", min, sec, e / 60, e % 60);
                SetWindowTextA(dlg->m_8, buf);
            }
            for (j = 0; j < (unsigned int)wp->m_18; j++) {
                if (!ok[wp->m_20[j]])
                    continue;
                c_COM_WP *to = COM_WP_Get(wp->m_20[j]);
                int bad = 0;
                int total = 0;
                for (unsigned int k = 0; k < 4; k++) {
                    pos = wp->GetPosI();
                    c_Vector3 off;
                    off.x = g_10803b28[k].x * 0.4f;
                    off.y = g_10803b28[k].y * 0.4f;
                    off.z = g_10803b28[k].z * 0.4f;
                    pos.x += off.x;
                    pos.y += off.y;
                    pos.z += off.z;
                    if (!pl->TestPos(&pos)) {
                        c_Vector3 base = pos;
                        float h = 0.4f;
                        do {
                            pos = base;
                            pos.z += h;
                            if (pl->TestPos(&pos))
                                goto placed;
                            h -= 0.08f;
                        } while (h > -0.45f);
                        continue;
                    }
                placed:
                    pl->m_d0 = pos;
                    pl->m_dc = 0.0f;
                    pl->m_e0 = 0.0f;
                    pl->m_e4 = -1.0f;
                    for (n = 0; n < 20; n++)
                        pl->Tick(0.05f, 0, 1, 0);
                    dst = to->GetPosI();
                    pl->m_678->Stop();
                    GAM_L0Go(pl->m_678, dst);
                    n = 0;
                    do {
                        pl->Tick(0.05f, 0, 0, 0);
                        if (pl->Dist2(dst) < 0.1f)
                            break;
                        if (!pl->m_678->m_20) {
                            bad++;
                            break;
                        }
                        n++;
                    } while (n < 2000);
                    if (n == 2000)
                        bad++;
                    total++;
                }
                if (bad) {
                    errors++;
                    fprintf(f, "3) %s -> %s : %d/%d errors\n", wp->m_14->m_name, to->m_14->m_name, bad, total);
                    SHOW_ERRORS();
                }
            }
        }
    }

    if (ok)
        HeapFree(g_1077774c, 0, ok);
    fclose(f);
    SetWindowTextA(dlg->m_0, "Done");
    sprintf(buf, "test time : %02d:%02d", min, sec);
    SetWindowTextA(dlg->m_8, buf);
    return errors;
}
