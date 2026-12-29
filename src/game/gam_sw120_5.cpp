// Swarm 120, part 5: network players.
#include <windows.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

extern HANDLE g_1077774c;
struct c_Vector3 { float x, y, z; };

struct s_GAM_evq120 { int m_type, m_id; };
class c_GAM_evq {
public:
    void Push(s_GAM_evq120 *e);                     // 0x10112070
    int _0;
};
extern c_GAM_evq g_1071d050;

class c_GAM_netConn {
public:
    void Func_1016e190();                           // 0x1016e190
    void Destroy();                                 // 0x1016de20
};
class s_GAM_tnodeR {
public:
    void Remove(s_GAM_tnodeR **child);              // 0x10042730
};
struct s_GAM_model120 {
    s_GAM_tnodeR *m_0;
    int _04;
    void *m_8;
    int _0c[0x14];
    void *m_5c;
    int m_60;
    s_GAM_tnodeR *m_64;
    void *m_68;
    inline void Release()
    {
        if (--m_60 == 0) {
            if (m_0)
                m_0->Remove(&m_64);
            if (m_8) {
                HeapFree(g_1077774c, 0, m_8);
                m_8 = 0;
            }
            if (m_68) {
                HeapFree(g_1077774c, 0, m_68);
                m_68 = 0;
            }
            if (m_5c) {
                HeapFree(g_1077774c, 0, m_5c);
                m_5c = 0;
            }
            Delete();
        }
    }
    __forceinline void Delete()
    {
        s_GAM_model120 *t = this;
        if (t)
            HeapFree(g_1077774c, 0, t);
    }
};
class c_GAM_PLAY_member;
class c_GAM_PLAY_group {
public:
    void RemPl(c_GAM_PLAY_member *p);               // 0x100c76c0
    int _0[0x248];
};
struct c_GAM_e920List {
    int _00[3];
    unsigned int m_num;
    c_GAM_PLAY_group *m_groups;
    int _14[2];
};
extern c_GAM_e920List g_106ae080[10];

class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
    void GetDir(c_Vector3 *d, float a, int b);      // 0x1018c930
    void Func_10188e70(float hp, int by, int a, float t, int b); // 0x10188e70
    void Release();                                 // 0x1016fc10
    int m_0;
    int _04;
    int m_8;
    unsigned int m_c;
    int _10[(0x10c - 0x10) / 4];
    void *m_10c;
};
class c_GAM_PL_LIST {
public:
    void RemovePlayer(c_GAM_player *pl);            // 0x10191780
    int _0;
};
extern c_GAM_PL_LIST g_1080c770;

class c_GAM_drv8 {
public:
#define VX4(n) virtual void V##n##a(); virtual void V##n##b(); virtual void V##n##c(); virtual void V##n##d();
    VX4(0) VX4(4) VX4(8) VX4(12) VX4(16) VX4(20) VX4(24)
    virtual float *GetCamera();                     // +0x70
    virtual void V29(); virtual void V30(); virtual void V31();
    VX4(32) VX4(36) VX4(40) VX4(44) VX4(48) VX4(52) VX4(56) VX4(60) VX4(64) VX4(68) VX4(72) VX4(76) VX4(80) VX4(84)
    VX4(88) VX4(92) VX4(96)
    virtual void V100(); virtual void V101(); virtual void V102();
    virtual void FreeTex(void *t);                  // +0x19c
};
extern c_GAM_drv8 *g_1077748c;

void GAM_PLSCR_Release(int id);                     // 0x101aa320
void GAM_RemovePlayerFromLists(int id);             // 0x101b5e30
extern int *g_107c0fa0;

class c_GAM_client9 {
public:
    void Free();                                    // 0x101519d0
    void FreePairs();                               // 0x10151930
    int m_id;
    int _04;
    int m_8;                        // reference count
    unsigned char m_c;
    unsigned char _0d[0x17];
    s_GAM_model120 *m_24;
    int _28[0x32];
    void *m_f0;                     // texture
    c_GAM_player *m_f4;
    int _f8[0x5a];
    void *m_260;
    int _264[(0x2d90 - 0x264) / 4];
    void *m_2d90;
    int _2d94[(0x2f8c - 0x2d94) / 4];
    c_GAM_netConn *m_2f8c;
    int _2f90[(0x3030 - 0x2f90) / 4];
    void *m_3030;
};

// FUNCTION: GAME 0x101519d0
void c_GAM_client9::Free()
{
    if (!m_8) {
        COM_message("c_GNET_player::Release: this->RefCount==0");
        return;
    }
    if (--m_8)
        return;
    s_GAM_evq120 e;
    e.m_type = 0xca;
    e.m_id = m_id;
    g_1071d050.Push(&e);
    if (m_2f8c) {
        m_2f8c->Func_1016e190();
        c_GAM_netConn *p = m_2f8c;
        if (p) {
            p->Destroy();
            operator delete(p);
            m_2f8c = 0;
        }
        m_2f8c = 0;
    }
    if (this == (c_GAM_client9 *)g_107c0fa0)
        g_107c0fa0 = 0;
    if (!(m_c & 2))
        GAM_PLSCR_Release((int)this);
    if (m_24)
        m_24->Release();
    if (m_f0) {
        g_1077748c->FreeTex(m_f0);
        m_f0 = 0;
    }
    if (m_260) {
        HeapFree(g_1077774c, 0, m_260);
        m_260 = 0;
    }
    if (m_f4) {
        GAM_RemovePlayerFromLists((int)m_f4);
        c_GAM_player *pl = m_f4;
        c_GAM_e920List *l = &g_106ae080[pl->m_8];
        if (l->m_num > pl->m_c)
            l->m_groups[pl->m_c].RemPl((c_GAM_PLAY_member *)pl);
        g_1080c770.RemovePlayer(m_f4);
        m_f4->m_10c = 0;
        if (m_f4) {
            m_f4->Release();
            m_f4 = 0;
        }
    }
    FreePairs();
    if (m_2d90) {
        HeapFree(g_1077774c, 0, m_2d90);
        m_2d90 = 0;
    }
    if (m_3030) {
        HeapFree(g_1077774c, 0, m_3030);
        m_3030 = 0;
    }
    if (this)
        HeapFree(g_1077774c, 0, this);
}

class c_GAM_netPl {
public:
    float ItemRate(const c_Vector3 *pos);           // 0x10154c10
    void Capture();                                 // 0x10154800
    void Reset();                                   // 0x10157690
    int m_id;
    int _04[2];
    unsigned int m_c;
    int m_10;
    int _14[3];
    int m_20;
    int _24;
    char m_28[0x60];
    char m_88[0x6c];
    c_GAM_player *m_f4;
    int _f8[8];
    float m_118, m_11c;
    int _120[5];
    c_Vector3 m_134;
    int _140[0x20];
    float m_1c0;
    int m_1c4;
    unsigned char m_1c8;
    unsigned char _1c9[3];
    int m_1cc, m_1d0;
    c_Vector3 m_1d4;
    int m_1e0, m_1e4, m_1e8, m_1ec, _1f0, m_1f4, _1f8;
    unsigned char m_1fc, _1fd;
    short m_1fe, m_200, m_202;
    unsigned char m_204;
    unsigned char _205[9];
    char m_20e[9];
    unsigned char _217[0x49];
    void *m_260;
    float m_264, m_268;
    int _26c[(0x2d28 - 0x26c) / 4];
    float m_2d28[0x14];
    int _2d78[(0x32e4 - 0x2d78) / 4];
};
extern c_GAM_netPl *g_107ae9c8[64];
extern int g_1020da78;
void GNET_PL_DoRecover(c_GAM_netPl *pl);            // 0x10151bf0

__forceinline c_GAM_netPl *GNET_SearchPl(int id)
{
    for (unsigned int i = 0; i < 64; i++)
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == id)
            return g_107ae9c8[i];
    return 0;
}

__forceinline c_GAM_netPl **GNET_GetFreePlayer()
{
    for (unsigned int i = 0; i < 64; i++)
        if (!g_107ae9c8[i])
            return &g_107ae9c8[i];
    COM_message("GNET_GetFreePlayer failed");
    return 0;
}

// FUNCTION: GAME 0x10151130
int GAM_10151130(unsigned char *m, int skip)
{
    if (skip)
        return 0x65;
    c_GAM_netPl *p;
    unsigned int i;
    for (i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_id == *(int *)(m + 1)) {
            p = g_107ae9c8[i];
            if (p->m_f4) {
                if (!p->m_260)
                    p->m_20 = 3;
                else
                    GNET_PL_DoRecover(p);
                return 0x65;
            }
            break;
        }
    }
    c_GAM_netPl **slot = GNET_GetFreePlayer();
    if (!slot) {
        COM_message("GNET_CLN_PL_Add() failed");
        return 0x65;
    }
    p = (c_GAM_netPl *)HeapAlloc(g_1077774c, 0, 0x32e4);
    *slot = p;
    memset(p, 0, 0x32e4);
    p->m_268 = (float)((float)rand() * 3.05185094e-05f) * 2.5f + 0.4f;
    float a = (float)rand() * 3.05185094e-05f;
    p->m_264 = (float)rand() + a;   // the original does not scale the second one
    for (i = 0; i < 20; i++)
        p->m_2d28[i] = p->m_264 * p->m_268;
    p->m_id = *(int *)(m + 1);
    strcpy(p->m_28, (char *)m + 5);
    strcpy(p->m_88, (char *)m + 0x25);
    p->m_c = 0;
    if (g_1020da78) {
        p->m_10 = 4;
        p->Reset();
    } else {
        p->m_10 = 3;
        p->Reset();
    }
    return 0x65;
}

// STUB: GAME 0x10154c10 frame and x87 order
float c_GAM_netPl::ItemRate(const c_Vector3 *pos)
{
    float r = 1.0f;
    if (m_20 == 5 && m_f4) {
        c_Vector3 p = m_f4->Get_d0();
        float dx = pos->x - p.x, dy = pos->y - p.y, dz = pos->z - p.z;
        float dist = (float)sqrt(dz * dz + dy * dy + dx * dx);
        if (dist > g_1077748c->GetCamera()[5])
            return 30.0f;
        if (dist > 10.0f) {
            c_Vector3 dir;
            m_f4->GetDir(&dir, 0, 0);
            c_Vector3 d;
            d.x = pos->x - p.x;
            d.y = pos->y - p.y;
            d.z = pos->z - p.z;
            float l = (float)sqrt(d.z * d.z + d.y * d.y + d.x * d.x);
            if (l > 0.0f) {
                float s = 1.0f / l;
                d.x *= s;
                d.y *= s;
                d.z *= s;
            }
            float k;
            if (dist > 120.0f)
                k = 30.0f;
            else if (dist < 20.0f)
                k = 1.0f;
            else
                k = (dist - 20.0f) * 0.289999992f + 1.0f;
            if (dir.y * d.y + dir.z * d.z + dir.x * d.x < 0.0f && !(k > 3.0f))
                return 3.0f;
            return k;
        }
        return r;
    }
    return (m_c & 0x20) ? 1.0f : 3.0f;
}

#pragma pack(push, 1)
struct s_GAM_b9 { char b[9]; };
struct s_GAM_msgStats {
    unsigned char m_0;
    c_Vector3 m_1;                  // position
    int m_d;                        // id
    int m_11;
    float m_15;                     // time
    int m_19, m_1d, m_21, m_25, m_29;
    unsigned char m_2d, _2e[3];
    short m_31, _33, m_35, _37;
    unsigned char m_39;
    short m_3a;
    unsigned char _3c[2];
    s_GAM_b9 m_3e;
    unsigned char m_47;
    int m_48, m_4c;
    float m_50;                     // hit points
};
#pragma pack(pop)

// STUB: GAME 0x101544b0 frame and register details
void GAM_SendStatMsg(s_GAM_msgStats *m, int a)
{
    c_GAM_netPl *p = GNET_SearchPl(m->m_d);
    if (!p || m->m_15 < p->m_1c0)
        return;
    p->Capture();
    if (p->m_1c0 > 0.0f) {
        p->m_118 = 0;
        p->m_11c = (m->m_15 - p->m_1c0) * 1.20000005f;
    } else {
        p->m_11c = 1.0f;
        p->m_118 = 1.0f;
    }
    p->m_1c0 = m->m_15;
    p->m_1c4 = m->m_11;
    p->m_1d4 = m->m_1;
    if (p->m_118 == 0.0f) {
        c_Vector3 n = m->m_1;
        float dx = p->m_134.x - n.x, dy = p->m_134.y - n.y, dz = p->m_134.z - n.z;
        float d = (float)sqrt(dz * dz + dy * dy + dx * dx);
        if (d > 15.0f) {
            p->m_11c = 1.0f;
            p->m_118 = 1.0f;
        } else {
            d *= 0.166666672f;
            if (d > 5.0f)
                d = 5.0f;
            if (d > p->m_11c)
                p->m_11c = d;
        }
    }
    p->m_1e0 = m->m_19;
    p->m_1e4 = m->m_1d;
    p->m_1e8 = m->m_21;
    p->m_1ec = m->m_25;
    p->m_1f4 = m->m_29;
    p->m_1fc = m->m_2d;
    p->m_1fe = m->m_31;
    p->m_200 = m->m_35;
    p->m_204 = m->m_39;
    p->m_202 = m->m_3a;
    *(s_GAM_b9 *)p->m_20e = m->m_3e;
    p->m_1c8 = m->m_47;
    p->m_1cc = m->m_48;
    p->m_1d0 = m->m_4c;
    if (!a) {
        p->m_f4->Func_10188e70(m->m_50, 0, 0, -1.0f, 0);
        p->m_f4->m_0 = m->m_11;
    }
}
