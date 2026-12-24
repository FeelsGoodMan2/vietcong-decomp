// Worker 71: test of the bar animations (every phase must be walkable).
#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <float.h>

class c_Vector3 {
public:
    float x, y, z;
};
struct s_NOD {
    int m_00;
    void *m_04;
    char m_name[0x60];
};
struct s_COL_obj;
struct s_sphere;
class c_BES_BarAnim;
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) unsigned long COM_BarAnim_GetNr();
__declspec(dllimport) c_BES_BarAnim *COM_BarAnim_Get(unsigned long i);
__declspec(dllimport) void COM_EXCP_SetProc(unsigned long a, unsigned long b);
__declspec(dllimport) s_NOD *BES_GetParentEntity(s_NOD *n);
__declspec(dllimport) void COL_OBJ_SetPos(s_COL_obj *o, c_Vector3 *p);
__declspec(dllimport) void COL_OBJ_SetSphPtr(s_COL_obj *o, s_sphere *s);
__declspec(dllimport) int COL_OBJ_NoCollideStatic(s_COL_obj *o, unsigned long f);

struct s_GAM_barPt {
    c_Vector3 m_pos;
    int _0c[3];
};
struct s_GAM_barAnim {
    s_NOD *m_0;
    int m_on[14];                   // +0x04
    s_GAM_barPt m_pt[2];            // +0x3c
    c_Vector3 m_dir[2];             // +0x6c
};

struct s_GAM_ai12 {
    int _00[0xac];
    int m_2b0;
    int _2b4[0x18];
    int m_314;
    unsigned char m_318[0x820];
};
struct s_GAM_reset {
    int m_00[3];
    int m_c, m_10, m_14;
    int _18[0x200];
    float m_818;
    int m_81c;
};

class c_GAM_player {
public:
    s_sphere *GetBaseSpheres(unsigned int set);     // 0x10187a30
    int m_0;
    int m_4;
    int _08[0x30];
    unsigned int m_c8;
    int _cc;
    c_Vector3 m_d0;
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
    s_GAM_ai12 *m_678;
};
extern unsigned int g_1080c770;
extern c_GAM_player *g_1080c774[];
extern char g_1021e8fc[];

struct s_GAM_testDlg {
    HWND m_0;                       // progress
    HWND m_4;                       // error count
    HWND m_8;
};

inline c_Vector3 GAM_Add72(const c_Vector3 &a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
inline c_Vector3 GAM_Mul72(const c_Vector3 &a, float s)
{
    c_Vector3 r;
    r.x = a.x * s;
    r.y = a.y * s;
    r.z = a.z * s;
    return r;
}
__forceinline int GAM_TestPos72(c_GAM_player *pl, c_Vector3 *pos)
{
    COL_OBJ_SetPos(pl->m_498, pos);
    COL_OBJ_SetSphPtr(pl->m_498, pl->GetBaseSpheres(1));
    int r = COL_OBJ_NoCollideStatic(pl->m_498, 0);
    COL_OBJ_SetPos(pl->m_498, &pl->m_d0);
    return r;
}

// STUB: GAME 0x101b16b0 zero offset vector folded, stack slots and merged message blocks
void GAM_101b16b0(char *file, s_GAM_testDlg *dlg)
{
    unsigned int i;
    for (i = 0; i < g_1080c770; i++) {
        c_GAM_player *p = g_1080c774[i];
        if (p && p->m_0 == 1 && p->m_4 == 3 && p->m_498 && (~p->m_c8 & 0x2000))
            goto found;
    }
    COM_message("not valid player found");
    return;
found:
    c_GAM_player *pl = g_1080c774[i];
    if (!pl) {
        COM_message("not valid player found");
        return;
    }
    int others = 0;
    for (i = 0; i < g_1080c770; i++)
        if (pl != g_1080c774[i] && (~g_1080c774[i]->m_c8 & 0x2000))
            others++;
    if (others) {
        COM_message("only one player allowed in the scene for this test");
        return;
    }

    pl->m_678->m_314 = 0;
    s_GAM_reset *rs = (s_GAM_reset *)pl->m_678->m_318;
    rs->m_10 = 0;
    rs->m_c = 0;
    rs->m_14 = 0;
    rs->m_818 = FLT_MAX;
    rs->m_81c = 0;
    pl->m_678->m_2b0 = 0;

    float ang = 0.0f;
    if (pl->m_328 > 1.0f) {
        float a = 2.0f - pl->m_328;
        float m = pl->m_320;
        float b = 1.0f - a;
        float c = 1.0f - pl->m_320;
        float lo = (c * -0.25f + m * -0.45f) * b - a * 1.55f;
        float hi = (c * 0.15f + m * 0.6f) * b + a * 1.55f;
        if (0.0f > hi)
            ang = hi;
        else if (0.0f < lo)
            ang = lo;
    }
    pl->m_f4 = ang;
    pl->m_fc = 0;
    pl->m_100 = 0;
    pl->m_104 = 0;

    SetFileAttributesA(file, FILE_ATTRIBUTE_NORMAL);
    FILE *f = fopen(file, "wt");
    SetWindowTextA(dlg->m_8, g_1021e8fc);
    int errors = 0;
    char buf[256];
    sprintf(buf, "errors found: %d", 0);
    SetWindowTextA(dlg->m_4, buf);

    unsigned int num = COM_BarAnim_GetNr();
    for (unsigned int n = 0; n < num; n++) {
        s_GAM_barAnim *anim = (s_GAM_barAnim *)COM_BarAnim_Get(n);
        sprintf(buf, "%d / %d", n + 1, num);
        SetWindowTextA(dlg->m_0, buf);
        COM_EXCP_SetProc(0, 0x2c040902);
        s_NOD *ent = BES_GetParentEntity(anim->m_0);
        COM_EXCP_SetProc(0, 0x2c040903);
        for (unsigned int k = 0; k < 2; k++) {
            if (!anim->m_on[1 - k])
                continue;
            c_Vector3 *v = &anim->m_dir[k];
            float len = (float)sqrt(v->x * v->x + v->y * v->y + v->z * v->z);
            if (len < 0.01) {
                errors++;
                sprintf(buf, "errors found: %d", errors);
                SetWindowTextA(dlg->m_4, buf);
                fprintf(f, "%s : too short phase %d", ent->m_name, k);
                continue;
            }
            c_Vector3 dir;
            dir.x = v->x / len;
            dir.y = v->y / len;
            dir.z = v->z / len;
            c_Vector3 off;
            off.x = 0.0f;
            off.y = 0.0f;
            off.z = 0.0f;
            float t = 0.0f;
            c_Vector3 pos = GAM_Add72(anim->m_pt[k].m_pos, off);
            int free_ = GAM_TestPos72(pl, &pos);
            while (free_) {
                if (!(t < len))
                    goto next;
                t += 0.1f;
                if (t > len)
                    t = len;
                pos = GAM_Add72(anim->m_pt[k].m_pos, GAM_Mul72(dir, t));
                free_ = GAM_TestPos72(pl, &pos);
            }
            errors++;
            sprintf(buf, "errors found: %d", errors);
            SetWindowTextA(dlg->m_4, buf);
            fprintf(f, "%s : wrong phase %d at [%2.2f,%2.2f,%2.2f]\n", ent->m_name, k, pos.x, pos.y, pos.z);
        next:;
        }
    }
    fclose(f);
}
