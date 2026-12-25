// Swarm 91, part 3: AI group, place of a follower in the formation.
#include <windows.h>
#include <math.h>
#include <string.h>

class c_Vector3 {
public:
    float x, y, z;
    __forceinline c_Vector3() {}
    __forceinline void Norm2()                      // in the plane, z becomes 0
    {
        z = 0;
        float l = (float)sqrt(x * x + y * y);
        if (l > 0.0f) {
            l = 1.0f / l;
            z = 0;
            x *= l;
            y *= l;
        }
    }
};
__forceinline c_Vector3 V_Sub(const c_Vector3 &a, c_Vector3 b)
{
    c_Vector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}
__forceinline c_Vector3 V_Add(c_Vector3 a, const c_Vector3 &b)
{
    c_Vector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}
__forceinline float V_DistSq(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x;
    float y = a.y - b.y;
    float z = a.z - b.z;
    return x * x + y * y + z * z;
}
__forceinline float V_Dot(const c_Vector3 &a, const c_Vector3 &b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

struct s_GAM_ai91 { int _00[0x5c]; int m_170; int _174[0x31]; int m_238; };
class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    int Is_2d0_08_NotPositive();                    // 0x1018cc80
    int Is_2d0_Inside();                            // 0x1018cca0
    int _00[2];
    unsigned int m_8;               // side
    unsigned int m_c;               // group
    int m_10;                       // number in the group, 0 = leader
    int _14[0x2d];
    unsigned int m_c8;
    int _cc[0x16b];
    s_GAM_ai91 *m_678;
    int _67c[0x1c];
    int m_6ec;                      // +0x6ec follows somebody
    c_Vector3 m_6f0[10];            // last positions
};
struct s_GAM_formPos {
    float m_0;                      // how many positions behind
    float m_4;                      // distance to the one in front
    c_Vector3 m_8;
};
struct s_GAM_form {
    unsigned int m_0;
    int _4;
    s_GAM_formPos *m_8;
    int *m_c;                       // numbers of the members in their order
    int _10;
};
struct s_GAM_route80 {
    int m_0;
    c_Vector3 m_4[10];
    c_Vector3 m_7c;
};
struct s_GAM_way91 { c_Vector3 m_0; int m_c; };
class c_GAM_group {
public:
    void Regroup();                                 // 0x100c7710
    c_GAM_player *Find(int v);                      // 0x100cfb00
    __forceinline s_GAM_way91 *Way() { return m_748 < m_744 ? &m_348[m_748] : 0; }
    __forceinline c_GAM_player *Member(int id)
    {
        for (unsigned int i = 0; i < m_c; i++)
            if (m_10[i]->m_10 == id)
                return m_10[i];
        return 0;
    }
    int _00;
    int m_4;
    int _08;
    unsigned int m_c;
    c_GAM_player **m_10;
    c_GAM_player *m_14;
    int _18;
    float m_1c;
    int _20[0xca];
    s_GAM_way91 m_348[63];
    int _738[3];
    unsigned int m_744, m_748;      // +0x744 number of way points, current one
    int m_74c;
    int _750[0x55];
    s_GAM_form m_8a4;               // +0x8a4 formations: moving, else
    s_GAM_form m_8b8;
    int _8cc[0x15];
};
struct s_GAM_side91 { unsigned int m_0; c_GAM_group *m_4; int _8[5]; };
class c_GAM_e920Tab {
public:
    int Func_100c6020(c_GAM_player *p, c_Vector3 *pos, int *mode, int *run, int *a, s_GAM_route80 *route);
    int _00[0x67];
    s_GAM_side91 m_19c[1];
};

// STUB: GAME 0x100c6020 vector temporaries; emutest OK 105/120 branches
int c_GAM_e920Tab::Func_100c6020(c_GAM_player *p, c_Vector3 *pos, int *mode, int *run, int *a, s_GAM_route80 *route)
{
    unsigned int i, j;
    s_GAM_form *form;
    c_GAM_player *lead, *front;
    c_Vector3 d, e;
    int id, k;
    *a = 0;
    if (p->m_c >= m_19c[p->m_8].m_0)
        return 0;
    c_GAM_group *g = &m_19c[p->m_8].m_4[p->m_c];
    id = p->m_10;
    if (p->m_678->m_238 == 2) {
        form = &g->m_8a4;
        g->Regroup();
        lead = g->m_14;
        if (!lead)
            return 0;
        if (p == lead) {
            if (!p->m_678->m_170)
                p->m_c8 |= 0x40;
            if (!g->Way())
                return 0;
            p->m_6ec = 1;
            c_GAM_player *m = g->Member(0);
            if (!m)
                return 0;
            float r = form->m_8[1].m_4 * 2.0f;
            if (r * r < V_DistSq(*p->GetPos(), m->Get_d0()))
                return 0;
            for (i = 0; i < g->m_c; i++) {
                if (!g->m_10[i]->Is_2d0_08_NotPositive() && g->m_1c < V_DistSq(*p->GetPos(), g->m_10[i]->Get_d0()))
                    return 0;
            }
            if (g->m_748 < g->m_744)
                *pos = g->m_348[g->m_748].m_0;
            *mode = 0;
            *run = (~g->m_4 & 0xff) >> 1 & 1;
            p->m_c8 &= ~0x40;
            if (route)
                route->m_0 = 0xabcdef01;
            return 1;
        }
    } else {
        form = &g->m_8b8;
        for (i = 1; i < form->m_0; i++) {
            c_GAM_player *m = g->Find(form->m_c[i]);
            if (!m || m->Is_2d0_Inside()) {
                form->m_0--;
                for (j = i; j < form->m_0; j++)
                    form->m_c[j] = form->m_c[j + 1];
                i--;
            }
        }
        lead = g->Member(0);
    }
    k = -1;
    for (i = 0; i < form->m_0; i++) {
        if (form->m_c[i] == id) {
            k = i;
            break;
        }
    }
    id = form->m_c[k - 1];
    front = g->Member(id);
    if (!front)
        return 0;
    if (id && !front->m_6ec)
        return 0;
    p->m_6ec = 1;
    float dist = (float)sqrt(V_DistSq(front->Get_d0(), p->Get_d0()));
    if (dist < form->m_8[k].m_4)
        return 0;
    int n = (int)form->m_8[k].m_0;
    if (n < 0)
        n = 0;
    else if (n >= 10)
        n = 9;
    *pos = V_Add(form->m_8[k].m_8, front->m_6f0[n]);
    if (form->m_8[k].m_4 * 1.5f > dist) {
        d = V_Sub(*pos, p->Get_d0());
        e = V_Sub(front->m_6f0[0], front->m_6f0[1]);
        d.Norm2();
        e.Norm2();
        if (V_Dot(e, d) < 0.1f)
            return 0;
    }
    d = V_Sub(front->Get_d0(), p->Get_d0());
    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < 30.0f) {
        e = V_Sub(front->Get_d0(), front->m_6f0[0]);
        if (!(front->m_c8 & 0x40)) {
            if (e.x * e.x + e.y * e.y + e.z * e.z < 0.001f)
                return 0;
            d.Norm2();
            e.Norm2();
            if (V_Dot(e, d) < -0.1f)
                return 0;
        }
    }
    if ((float)sqrt(d.x * d.x + d.y * d.y + d.z * d.z) < 10.0f) {
        d = V_Sub(*pos, p->Get_d0());
        e = V_Sub(lead->Get_d0(), p->Get_d0());
        d.Norm2();
        e.Norm2();
        if (V_Dot(e, d) < 0.0f)
            return 0;
    }
    *run = 1;
    *mode = 0;
    if (g->m_74c) {
        if (form->m_8[k].m_4 * 3.0f < dist)
            *run = 0;
    } else if (form->m_8[k].m_4 * 2.0f < dist)
        *run = 0;
    if (route) {
        route->m_0 = 0;
        for (i = n + 1; i < 10; i++)
            route->m_4[route->m_0++] = front->m_6f0[i];
        route->m_7c = front->m_6f0[n ? n - 1 : 0];
    }
    return 1;
}
