#include <windows.h>
#include <math.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
    c_Vector3() {}
};
struct INP_Mouse {
    int _00[3];
    float m_0c;
    float m_10;
    int _14[11];
    int m_40;
    int m_44;
    int _48[28];
    int m_b8;
};

__declspec(dllimport) INP_Mouse *INP_GetMouseState();
__declspec(dllimport) int INP_GetKeyJustPressed(unsigned long key);
__declspec(dllimport) int INP_GetKey(unsigned long key);

class c_GAM_drv7 {
public:
#define VD(n) virtual void V##n##0(); virtual void V##n##1(); virtual void V##n##2(); virtual void V##n##3(); virtual void V##n##4(); \
    virtual void V##n##5(); virtual void V##n##6(); virtual void V##n##7(); virtual void V##n##8(); virtual void V##n##9();
    VD(0) VD(1)
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual c_Vector3 *GetCamPos();                                     // +0x70
};
extern c_GAM_drv7 *g_1077748c;
extern HANDLE g_1077774c;
extern HWND g_10224320;
extern int g_10224338, g_1022433c, g_10224340, g_10224348, g_1022434c, g_10224350, g_10224354, g_10224358;
extern float g_10224360;

struct s_GAM_par20 {
    s_GAM_par20();                                  // 0x100256e0
    int _00[8];
};
struct s_GAM_par28 {
    s_GAM_par28();                                  // 0x100256e0
    int _00[10];
};
struct s_GAM_mtl30 { int m_00[4]; s_GAM_par20 m_10; };
struct s_GAM_key5 { int m_00[5]; s_GAM_par28 m_14; };
struct s_ED_mtlCopy {
    int m_00;
    c_Vector3 m_04;
    int m_10[8];
};

struct s_ED_in109 {
    int m_00;
    int m_04;
    int m_08;
    int m_0c;
    int m_10;
    int m_14;
    int m_18;
    int m_1c;
    int m_20;
    int m_24;
    int m_28;
    int m_2c;
    int m_30;
};

class c_ED_tracks {
public:
    unsigned int Count(int type);                   // 0x10025d20
    int GetId(unsigned int idx, int type);          // 0x10025d50
    int Sample(float t, s_GAM_mtl30 *out);          // 0x100265c0
    int SampleKeyF(float t, s_GAM_mtl30 *out, s_GAM_key5 *k);   // 0x10026a10
    void SetB(s_GAM_mtl30 *m, unsigned int fl);     // 0x10025ec0
    int SetK(const s_GAM_key5 *p, int mask);        // 0x10026020
    void Frame(s_ED_in109 *in, unsigned int i);     // 0x10029b90
    void Get(s_ED_mtlCopy *out)
    {
        if (out)
            *out = m_130;
    }

    unsigned char _000[0x130];
    s_ED_mtlCopy m_130;
    unsigned char _160[0x188 - 0x160];
    int m_188;
    int m_18c;
    int m_190;
    int _194;
    float m_198;
    float m_19c;
    int _1a0;
    int m_1a4;
};

int ED_PickKey(HWND hDlg);                          // 0x1002c990
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180
int GAM_ListGetSel(HWND w, unsigned int i, int *out);   // 0x10031040

static inline c_ED_tracks *ED_SelItem(unsigned int i)
{
    HWND w = g_10224320;
    int n = SendDlgItemMessageA(w, 0x493, LB_GETSELCOUNT, 0, 0);
    if (n == -1 || i >= (unsigned int)n)
        return 0;
    int *b = (int *)HeapAlloc(g_1077774c, 0, n * 4);
    SendDlgItemMessageA(w, 0x493, LB_GETSELITEMS, n, (LPARAM)b);
    c_ED_tracks *r = (c_ED_tracks *)SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, b[i], 0);
    if (b)
        HeapFree(g_1077774c, 0, b);
    return r;
}
static inline c_ED_tracks *ED_CurItem()
{
    HWND w = g_10224320;
    int n = SendDlgItemMessageA(w, 0x493, LB_GETCARETINDEX, 0, 0);
    if (n == -1)
        return 0;
    int r = SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, n, 0);
    return (c_ED_tracks *)(r == -1 ? 0 : r);
}
static inline unsigned int ED_ItemCount()
{
    int n = SendDlgItemMessageA(g_10224320, 0x493, LB_GETCOUNT, 0, 0);
    return n == -1 ? 0 : n;
}
static inline c_ED_tracks *ED_Item(unsigned int i)
{
    HWND w = g_10224320;
    int n = SendDlgItemMessageA(w, 0x493, LB_GETCOUNT, 0, 0);
    if (n == -1 || i >= (unsigned int)n)
        return 0;
    int r = SendDlgItemMessageA(w, 0x493, LB_GETITEMDATA, i, 0);
    return (c_ED_tracks *)(r == -1 ? 0 : r);
}
static inline float V_Len(c_Vector3 v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// STUB: GAME 0x100310e0 stack slot sharing and item lookup branches, logic complete
void GAM_CAM_DoTick(float dt)
{
    if (!IsWindow(g_10224320))
        return;
    if (g_10224354) {
        unsigned int cnt = SendDlgItemMessageA(g_10224320, 0x493, LB_GETSELCOUNT, 0, 0);
        float t0;
        for (unsigned int i = 0; i < cnt; i++) {
            c_ED_tracks *o = ED_SelItem(i);
            if (!o)
                continue;
            o->GetId(0, 1);
            o->GetId(o->Count(1) - 1, 1);
            t0 = (float)o->m_188 / o->m_19c;
            int frame = o->m_130.m_00;
            float t = g_10224360 + t0;
            s_GAM_mtl30 mtl;
            s_GAM_key5 key;
            switch (o->m_1a4) {
            case 2:
                o->SampleKeyF(t, &mtl, &key);
                o->SetB(&mtl, 0xf);
                o->SetK(&key, 0xf);
                break;
            case 1:
                o->Sample(t, &mtl);
                o->SetB(&mtl, 0xf);
                break;
            }
            s_ED_mtlCopy cur;
            o->Get(&cur);
            if (cnt == 1 && frame != cur.m_00)
                SendDlgItemMessageA(g_10224320, 0x495, 0x8004, cur.m_00, 0);
        }
        g_10224360 += dt;
        if (cnt == 1) {
            c_ED_tracks *o = ED_CurItem();
            if ((float)o->m_18c / o->m_19c - t0 < g_10224360)
                g_10224360 = 0.0f;
        } else {
            float len = 0.0f;
            unsigned int n = SendDlgItemMessageA(g_10224320, 0x493, LB_GETSELCOUNT, 0, 0);
            for (unsigned int i = 0; i < n; i++) {
                c_ED_tracks *o = (c_ED_tracks *)GAM_ListGetSel(g_10224320, i, 0);
                float l = (float)(o->m_18c - o->m_188 + 1) / o->m_19c;
                if (len < l)
                    len = l;
            }
            if (g_10224360 > len)
                g_10224360 = 0.0f;
        }
    }
    INP_Mouse *mouse = INP_GetMouseState();
    if (mouse->m_b8)
        ED_PickKey(g_10224320);
    if (INP_GetKeyJustPressed(0x39) && g_10224338)
        SendMessageA(g_10224320, WM_COMMAND, 0x40e, (LPARAM)GetDlgItem(g_10224320, 0x40e));
    unsigned int count = ED_ItemCount();
    for (unsigned int i = 0; i < count; i++) {
        c_ED_tracks *o = ED_Item(i);
        if (!o)
            continue;
        s_ED_in109 in;
        GAM_ZeroMem(&in, sizeof(in));
        if (o == ED_CurItem()) {
            in.m_0c = 1;
            in.m_18 = mouse->m_40;
            in.m_1c = mouse->m_44;
            if (INP_GetKey(0x2a) || INP_GetKey(0x36))
                in.m_2c |= 1;
            if (INP_GetKey(0x1d) || INP_GetKey(0x9d))
                in.m_2c |= 2;
            in.m_20 = (int)mouse->m_0c;
            in.m_24 = (int)mouse->m_10;
            in.m_28 = -(int)mouse->m_10;
            in.m_30 = g_10224358;
        }
        in.m_10 = g_10224348;
        in.m_04 = g_1022433c;
        in.m_14 = g_1022434c == 0;
        in.m_08 = g_10224340;
        if (g_10224350) {
            s_ED_mtlCopy cur;
            o->Get(&cur);
            c_Vector3 *cam = g_1077748c->GetCamPos();
            c_Vector3 d;
            d.x = cam->x - cur.m_04.x;
            d.y = cam->y - cur.m_04.y;
            d.z = cam->z - cur.m_04.z;
            int frame = o->m_190 + (int)floor(V_Len(d) / o->m_198);
            if (frame != SendDlgItemMessageA(g_10224320, 0x495, 0x8007, 0, 0)) {
                if (frame <= SendDlgItemMessageA(g_10224320, 0x495, 0x8006, 0, 0))
                    SendDlgItemMessageA(g_10224320, 0x495, 0x8004, frame, 1);
            }
        }
        o->Frame(&in, i);
    }
}
