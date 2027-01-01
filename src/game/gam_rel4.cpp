// Hit groups, net object removal, camera noise, hash of a data block, ray against spheres, debris.
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <logs.h>
#include <logs_types.h>

void GAM_free(void *p);                             // 0x101d59e6

struct s_GAM_colRec {
    s_COL_obj *m_obj;
    unsigned char _04[0x94];
    s_GAM_colRec *m_next;           // +0x98
};

struct s_GAM_colGrp {
    unsigned char _00[0x10];
    s_GAM_colRec *m_recs;           // +0x10
    s_GAM_colGrp *m_next;           // +0x14
};

struct s_GAM_view {
    s_GAM_colGrp *m_grps;
    s_NOD *m_04;
    int m_08;
    c_ske_stream *m_anims[20];      // +0x0c
    int m_5c;
};

// FUNCTION: GAME 0x100bc6d0
int GAM_ViewRelease(s_GAM_view *v)
{
    s_GAM_colGrp *g;
    s_GAM_colRec *r;
    while ((g = v->m_grps) != 0) {
        v->m_grps = g->m_next;
        while ((r = g->m_recs) != 0) {
            g->m_recs = r->m_next;
            COL_OBJ_Release(r->m_obj);
            GAM_free(r);
        }
        GAM_free(g);
    }
    if (v->m_5c) {
        for (int i = 0; i < 20; i++)
            if (v->m_anims[i]) {
                ISKE_Release_c_AnimData(v->m_anims[i]);
                v->m_anims[i] = 0;
            }
        if (v->m_04) {
            XBES_Remove_Scene(v->m_04);
            BES_ReleaseNOD(v->m_04);
            v->m_04 = 0;
            v->m_08 = 0;
        }
        v->m_5c = 0;
    }
    return 0;
}

struct s_GAM_eff {
    unsigned char _00[0x158];
    int m_type;                     // +0x158
    int _15c;
    s_GAM_eff *m_next;              // +0x160
};

struct s_GAM_effOwner {
    unsigned char _00[0x34];
    s_GAM_eff *m_head;              // +0x34
};

// GLOBAL: GAME 0x102032e4
extern int g_102032e4[];
int GAM_EffHit(int a, int b, s_GAM_eff *e, int t, int c); // 0x100a7c20
int GAM_EffRelease(s_GAM_eff *e);                   // 0x100bd430

// FUNCTION: GAME 0x100be820
int GAM_EffRemove(s_GAM_effOwner *o, int a, int b)
{
    s_GAM_eff *e, *d;
    if (!o->m_head)
        return 0;
    while (GAM_EffHit(a, b, o->m_head, g_102032e4[o->m_head->m_type], 0)) {
        e = o->m_head;
        if (GAM_EffRelease(e))
            return -1;
        o->m_head = e->m_next;
        GAM_free(e);
        if (!o->m_head)
            return 0;
    }
    for (e = o->m_head; e->m_next; e = e->m_next) {
        if (GAM_EffHit(a, b, e->m_next, g_102032e4[e->m_type], 0)) {
            d = e->m_next;
            if (GAM_EffRelease(d))
                return -1;
            e->m_next = d->m_next;
            GAM_free(d);
            if (!e->m_next)
                return 0;
        }
    }
    return 0;
}

class c_GAM_netObj {
public:
    void Destroy();                                 // 0x100cb820

    unsigned int m_flags;
    int m_id;
};

struct s_GAM_ev5 {
    int m_msg;
    int m_id;
    int _08[3];
};

class c_GAM_evq {
public:
    void Push(s_GAM_ev5 *e);                        // 0x10112070
    unsigned char *Pick();                          // 0x10111430
};

extern c_GAM_netObj **g_106ad2a8;
extern unsigned int g_106aff10;
extern int g_1020da78[];
extern c_GAM_evq g_1071d050;

// FUNCTION: GAME 0x100cc760
int GAM_NetObjRemove(int id, unsigned char defer, c_GAM_netObj *obj)
{
    unsigned int i;
    if (obj) {
        for (i = 0; i < g_106aff10; i++)
            if (g_106ad2a8[i] == obj)
                goto found;
        return 0;
    } else {
        for (i = 0; i < g_106aff10; i++)
            if (g_106ad2a8[i]->m_id == id)
                goto found;
        return 0;
    }
found:
    if (i >= g_106aff10)
        return 0;
    if (defer || (g_106ad2a8[i]->m_flags & 1)) {
        g_106ad2a8[i]->m_flags |= 2;
        return 1;
    }
    if (g_1020da78[0]) {
        s_GAM_ev5 e;
        e.m_msg = 0x12f;
        e.m_id = g_106ad2a8[i]->m_id;
        g_1071d050.Push(&e);
    }
    g_106ad2a8[i]->Destroy();
    if (--g_106aff10)
        g_106ad2a8[i] = g_106ad2a8[g_106aff10];
    g_106ad2a8[g_106aff10] = 0;
    return 1;
}

struct s_GAM_moveSrc {
    unsigned char _00[0xc8];
    unsigned int m_c8;
};

class c_GAM_moveNoise {
public:
    void Update();                                  // 0x100cdfd0
    static int Run(unsigned int b) { return b & 1; }
    int State()
    {
        if (m_00 != 1)
            return 0;
        unsigned int f = m_04->m_c8;
        if (f & 0x80000)
            return 2;
        return Run((unsigned char)f) ? 3 : 1;
    }

    int m_00;
    s_GAM_moveSrc *m_04;
    int _08[4];
    int m_18;
    float m_1c;
    float m_20;
    float m_24;
};

static __forceinline int RunState(unsigned char flags)
{
    if (flags & 1)
        return 3;
    return 1;
}

static __forceinline int MoveState(const c_GAM_moveNoise *n)
{
    if (n->m_00 != 1)
        return 0;
    unsigned int f = n->m_04->m_c8;
    if (f & 0x80000)
        return 2;
    return RunState((unsigned char)f);
}

// FUNCTION: GAME 0x100cdfd0
void c_GAM_moveNoise::Update()
{
    int s = MoveState(this);
    if (s == m_18)
        return;
    switch (s) {
    case 0:
        m_1c = 0.0001f;
        break;
    case 1:
        switch (m_18) {
        case 3:
            m_1c = 1.03f;
            m_24 = 0.4f;
            break;
        case 2:
            m_1c = 0.42f;
            break;
        case 0:
            m_1c = 0.00001f;
            break;
        }
        break;
    case 2:
        if (m_18 == 0)
            m_1c = 0.000001f;
        else
            m_1c = 0.45f;
        break;
    case 3:
        m_1c = 0.25f;
        m_20 = 0.86f;
        break;
    }
    m_18 = s;
}

// GLOBAL: GAME 0x106ad6dc
float g_106ad6dc;
double GAM_atof(const char *s);                     // 0x101d669b

// FUNCTION: GAME 0x100d0e30
BOOL CALLBACK GAM_StepDlgProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    char buf[128];
    HWND e;
    switch (msg) {
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case IDCANCEL:
            EndDialog(h, 0);
            break;
        case IDOK:
            GetDlgItemTextA(h, 0x41c, buf, 127);
            g_106ad6dc = GAM_atof(buf);
            if (g_106ad6dc < 0.1f) {
                COM_message("error: step < 0.1");
                break;
            }
            EndDialog(h, 1);
            break;
        }
        break;
    case WM_INITDIALOG:
        sprintf(buf, "%2.2f", g_106ad6dc);
        SetDlgItemTextA(h, 0x41c, buf);
        e = GetDlgItem(h, 0x41c);
        SendMessageA(e, EM_SETSEL, 0, -1);
        SetFocus(e);
        break;
    }
    return 0;
}

int GAM_FileLoad(unsigned char *name, unsigned char **data, int *size); // 0x1001f040
void GAM_FileFree(void *p);                         // 0x1001fed0

// FUNCTION: GAME 0x100d3a90
int __stdcall GAM_FileHash(int ofs, int len, unsigned char *out)
{
    unsigned char *data;
    int size;
    COM_EXCP_SetProc(0, 0x477bf39);
    unsigned char *name = g_1071d050.Pick();
    COM_EXCP_SetProc(1, (unsigned long)name);
    if (!name)
        return 0;
    int r = GAM_FileLoad(name, &data, &size);
    COM_EXCP_SetProc(0, 0x477bf3a);
    if (r)
        return 0;
    COM_EXCP_SetProc(0, 0x477bf3b);
    size -= ofs + len;
    if (size <= 0)
        size += len + ofs;
    COM_EXCP_SetProc(0, 0x477bf3c);
    int hash = CRPT_GetHash(data + ofs, size, out);
    COM_EXCP_SetProc(0, 0x477bf3d);
    GAM_FileFree(data);
    COM_EXCP_SetProc(0, 0x477bf3e);
    return hash;
}

struct s_GAM_ball {
    int _00[6];
};

// GLOBAL: GAME 0x106c4e48
unsigned int g_106c4e48;
// GLOBAL: GAME 0x106c78d8
s_GAM_ball g_106c78d8[1];

// FUNCTION: GAME 0x100d60f0
void GAM_RayBalls(c_Vector3 *pos, c_Vector3 *dir, s_GAM_ball **out, int *num)
{
    if (!g_106c4e48) {
        *num = 0;
        return;
    }
    int n = 0;
    float len = dir->Length();
    c_Vector3 v = *dir;
    v.x /= len;
    v.y /= len;
    v.z /= len;
    for (unsigned int i = 0; i < g_106c4e48; i++)
        if (CALC_InterLineGlobeOpt(*pos, v, len, (s_sphere *)&g_106c78d8[i], 0)) {
            n++;
            *out++ = &g_106c78d8[i];
        }
    *num = n;
}

struct s_GAM_debris {
    unsigned char _00[0x24];
    float m_time;                   // +0x24
    int _28;
    float m_life;                   // +0x2c
    float m_ground;                 // +0x30
    float m_vel;                    // +0x34
    float m_slack;                  // +0x38
    float m_y;                      // +0x3c
    unsigned char _40[0xc];
};

extern int g_10718a58;
// GLOBAL: GAME 0x106cb1e8
s_GAM_debris g_106cb1e8[0x1000];

// STUB: GAME 0x100d61e0 loop base pointer inside the element
void GAM_DebrisTick(float dt)
{
    int n = g_10718a58;
    for (int i = 0; i < n; i++) {
        g_106cb1e8[i].m_y += dt * g_106cb1e8[i].m_vel;
        if (g_106cb1e8[i].m_time == 0.0f) {
            if (g_106cb1e8[i].m_y > g_106cb1e8[i].m_ground)
                g_106cb1e8[i].m_time = 0.01f;
        } else
            g_106cb1e8[i].m_time += dt;
        if (g_106cb1e8[i].m_ground + g_106cb1e8[i].m_slack < g_106cb1e8[i].m_y && g_106cb1e8[i].m_time > g_106cb1e8[i].m_life) {
            n--;
            g_106cb1e8[i] = g_106cb1e8[n];
            i--;
        }
    }
    g_10718a58 = n;
}

struct s_GAM_grass {
    int *m_00;
    float m_04, m_08, m_0c;
    float m_10, m_14, m_18;
};

// GLOBAL: GAME 0x106c77b4
float g_106c77b4;
// GLOBAL: GAME 0x10204bf8
extern float g_10204bf8[8][2];
// GLOBAL: GAME 0x10204c38
extern float g_10204c38[8];

class c_GAM_grassV {
public:
    int Get(s_GAM_grass *g, int i, float *out);     // 0x100d6e80

    unsigned short m_00;
    unsigned char m_02;
    unsigned char m_03;
    unsigned char m_04;
    unsigned char _05[2];
    unsigned char m_07;
    unsigned short m_08;
};

// FUNCTION: GAME 0x100d6e80
int c_GAM_grassV::Get(s_GAM_grass *g, int i, float *out)
{
    out[0] = m_02 * g->m_10 + g->m_04;
    out[1] = m_03 * g->m_14 + g->m_08;
    out[2] = m_00 * g->m_18 + g->m_0c;
    if (i == -1)
        return 1;
    if (i < 8 && (m_04 & (1 << i))) {
        out[0] += g_106c77b4 * g_10204bf8[i][0];
        out[1] += g_106c77b4 * g_10204bf8[i][1];
        out[2] += g_10204c38[((m_07 >> i) & 1) + ((m_08 >> (i * 2)) & 3) * 2] * ((float *)g->m_00)[2];
    }
    return 1;
}

class c_GAM_camPos {
public:
    c_Vector3 *GetPos();                            // 0x1018b9d0
};
extern c_GAM_camPos *g_1080d458;

class c_GAM_shake {
public:
    void AddShot(c_Vector3 *a, c_Vector3 *b);       // 0x100d9d00

    unsigned char _00[0x28];
    float m_28;
};

// FUNCTION: GAME 0x100d9d00
void c_GAM_shake::AddShot(c_Vector3 *a, c_Vector3 *b)
{
    c_Vector3 p;
    CALC_NearestPointLineSegment(g_1080d458->GetPos(), a, b, &p);
    c_Vector3 d = p - *g_1080d458->GetPos();
    float f = 1.0f / (d.x * d.x + d.y * d.y + d.z * d.z);
    if (f > 50.0f)
        f = 50.0f;
    m_28 += f;
}

class c_GAM_hudW {
public:
    void Show(unsigned int f);                      // 0x100018f0
    void Hide(unsigned int f);                      // 0x10001950
    int SetRes(int r, unsigned int i);              // 0x1000a000
};

class c_GAM_hudSwitch {
public:
    void Switch(int on);                            // 0x100e0c80
    void Refresh();                                 // 0x100e0d70

    unsigned char _00[0x108];
    c_GAM_hudW *m_108;
    int _10c;
    c_GAM_hudW *m_110[5];
    c_GAM_hudW *m_124[5];
    unsigned char _138[0x134];
    int m_26c;
    unsigned char _270[0x2c];
    int m_29c;
    int m_2a0;
    int m_2a4;
    int m_2a8;
};

// FUNCTION: GAME 0x100e0c80
void c_GAM_hudSwitch::Switch(int on)
{
    m_26c = on;
    int i;
    if (!on) {
        for (i = 0; i < 5; i++) {
            m_110[i]->Show(0x20);
            m_124[i]->Hide(0x20);
            m_108->SetRes(m_29c, 0);
            m_108->SetRes(m_2a0, 4);
            m_108->SetRes(m_2a4, 7);
        }
    } else {
        for (i = 0; i < 5; i++) {
            m_110[i]->Hide(0x20);
            m_124[i]->Show(0x20);
            m_108->SetRes(m_2a4, 0);
            m_108->SetRes(m_2a8, 4);
            m_108->SetRes(m_29c, 7);
        }
    }
    Refresh();
}
