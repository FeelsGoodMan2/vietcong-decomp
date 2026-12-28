// Swarm 120, part 6: session creation message and spectator camera.
#include <windows.h>
#include <string.h>

__declspec(dllimport) void COM_message(char *fmt, ...);

unsigned int GAM_PackBits(unsigned char *dst, unsigned int *pos, unsigned char *src, unsigned int num); // 0x1014b160
int GAM_StrLen(const char *s);                      // 0x10023340

struct s_GAM_cvar120 { char m_name[0x40]; char m_value[0x40]; };
struct s_GAM_msgCreate {
    unsigned char m[0x1fa];
};

// STUB: GAME 0x10158de0 register details
int GAM_PackCreate(s_GAM_msgCreate *msg, char *out)
{
    unsigned char *m = (unsigned char *)msg;
    unsigned char *o = (unsigned char *)out;
    unsigned int pos = 0;
    unsigned int i, n;
    GAM_PackBits(o, &pos, m, 8);
    GAM_PackBits(o, &pos, m + 1, 0x20);
    n = GAM_StrLen((char *)m + 5) + 1;
    for (i = 0; i < n; i++)
        GAM_PackBits(o, &pos, m + 5 + i, 7);
    n = GAM_StrLen((char *)m + 0x25) + 1;
    for (i = 0; i < n; i++)
        GAM_PackBits(o, &pos, m + 0x25 + i, 7);
    n = GAM_StrLen((char *)m + 0x65) + 1;
    for (i = 0; i < n; i++)
        GAM_PackBits(o, &pos, m + 0x65 + i, 7);
    int *v = (int *)(m + 0x85);
    for (int k = 0; k < 20; k++, v++)
        GAM_PackBits(o, &pos, (unsigned char *)v, 8);
    GAM_PackBits(o, &pos, m + 0xd5, 2);
    s_GAM_cvar120 *c = (s_GAM_cvar120 *)(m + 0xd9);
    for (unsigned int j = 0; j < *(unsigned int *)(m + 0xd5); j++) {
        unsigned int len = GAM_StrLen(c[j].m_name) + 1;
        for (i = 0; i < len; i++)
            GAM_PackBits(o, &pos, (unsigned char *)c[j].m_name + i, 7);
        len = GAM_StrLen(c[j].m_value) + 1;
        for (i = 0; i < len; i++)
            GAM_PackBits(o, &pos, (unsigned char *)c[j].m_value + i, 7);
    }
    GAM_PackBits(o, &pos, m + 0x1d9, 3);
    GAM_PackBits(o, &pos, m + 0x1dd, 4);
    GAM_PackBits(o, &pos, m + 0x1e1, 8);
    GAM_PackBits(o, &pos, m + 0x1e5, 6);
    GAM_PackBits(o, &pos, m + 0x1e9, 6);
    GAM_PackBits(o, &pos, m + 0x1ed, 0xd);
    return (pos & 7) ? (pos >> 3) + 1 : pos >> 3;
}

int SC_ggi(unsigned int id);                        // 0x101b8c00

struct s_GAM_camRec {               // 0x14 bytes
    short m_0, _2;
    int _4;
    float m_8;
    int m_c;
    float m_10;
};
struct s_GAM_camRecF {              // 0x28 bytes
    int m_0;
    float m_4;
    int _8[3];
    float m_14, m_18;
    int m_1c;
    short m_20, _22;
    float m_24;
};
struct s_GAM_camRecP {              // 0x20 bytes
    int _0[3];
    float m_c;
    int m_10;
    short m_14, _16;
    int _18;
    float m_1c;
};
struct s_GAM_item14 {
    int _0;
    short m_4, m_6, m_8, m_a;
    float m_c;
    int m_10;
};
struct c_GAM_items14 { int m_0; };
extern c_GAM_items14 g_107aecc0;

class c_GAM_ae320 {
public:
    void Start();                                   // 0x10146f90
    int FillSaveCamera(s_GAM_item14 *e);            // 0x10147e00
    void Release();                                 // 0x10147170
    void LoadCams();                                // 0x10148c60
    void LoadAnims();                               // 0x10149060
    void Update(float dt);                          // 0x101488b0
    void UpdateRenderData();                        // 0x10148100
    __forceinline int IsModeValid()
    {
        switch (m_0) {
        case 0:
            if (SC_ggi(0x1f3) == 7)
                return 0;
            return m_c != 0;
        case 1:
            if (SC_ggi(0x1f3) == 7)
                return 0;
            return m_18 != 0;
        case 2:
            return m_24 != 0;
        case 3:
            return 1;
        }
        COM_message("c_GNET_SpectatorCtrl::IsModeValid() failed");
        return 0;
    }
    __forceinline void NextMode()
    {
        unsigned int old = m_0;
        for (;;) {
            if (m_0 < (unsigned int)((g_107aecc0.m_0 == 2) + 2))
                m_0++;
            else
                m_0 = 0;
            if (old == m_0 || IsModeValid())
                break;
        }
        if (old != m_0)
            UpdateRenderData();
    }
    __forceinline void PrevMode()
    {
        unsigned int old = m_0;
        for (;;) {
            if (!m_0)
                m_0 = (g_107aecc0.m_0 == 2) + 2;
            else
                m_0--;
            if (old == m_0 || IsModeValid())
                break;
        }
        if (old != m_0)
            UpdateRenderData();
    }
    unsigned int m_0;                // mode
    float m_4;
    int _8;
    unsigned int m_c;
    int m_10;
    s_GAM_camRecP *m_14;
    unsigned int m_18;
    int m_1c;
    s_GAM_camRecF *m_20;
    unsigned int m_24;
    int m_28;
    s_GAM_camRec m_2c[78];
    int _644[4];
    float m_654, m_658, m_65c, m_660, m_664;
    int m_668;
    int m_66c;
    char m_670;
};

// STUB: GAME 0x10146f90 register details
void c_GAM_ae320::Start()
{
    Release();
    LoadCams();
    LoadAnims();
    Update(0);
    NextMode();
    PrevMode();
    UpdateRenderData();
    m_668 = 2;
    m_4 = 1.0f;
    m_654 = 0.25f;
    m_658 = 0.5f;
    m_65c = 1.0f;
    m_660 = 2.0f;
    m_664 = 4.0f;
    m_66c = 0;
    m_670 = 0;
}

inline float GAM_ClampFov(float f)
{
    if (!(f < 20.0f))
        return 20.0f;
    if (f > 1.0f)
        return f;
    return 1.0f;
}

// FUNCTION: GAME 0x10147e00
int c_GAM_ae320::FillSaveCamera(s_GAM_item14 *e)
{
    switch (m_0) {
    case 0:
        if (!m_c)
            return 0;
        e->m_4 = 1;
        e->m_10 = m_14[m_10].m_10;
        e->m_6 = (short)((m_14[m_10].m_c + 1.6f) * 20479.6875f);
        e->m_8 = m_14[m_10].m_14;
        e->m_a = (short)((float)(GAM_ClampFov(m_14[m_10].m_1c) * 0.05f) * 65535.0f);
        return 1;
    case 1:
        if (!m_18)
            return 0;
        e->m_4 = 2;
        e->m_10 = m_20[m_1c].m_1c;
        e->m_6 = (short)((m_20[m_1c].m_18 + 1.6f) * 20479.6875f);
        e->m_8 = m_20[m_1c].m_20;
        e->m_a = (short)((float)(GAM_ClampFov(m_20[m_1c].m_24) * 0.05f) * 65535.0f);
        e->m_c = m_20[m_1c].m_14 - m_20[m_1c].m_4;
        return 1;
    case 2:
        if (!m_24)
            return 0;
        if (m_4 > 0.0f)
            return 0;
        e->m_4 = 3;
        e->m_10 = m_2c[m_28].m_c;
        e->m_6 = (short)((m_2c[m_28].m_8 + 1.6f) * 20479.6875f);
        e->m_8 = m_2c[m_28].m_0;
        e->m_a = (short)((float)(GAM_ClampFov(m_2c[m_28].m_10) * 0.05f) * 65535.0f);
        return 1;
    default:
        COM_message("c_GNET_SpectatorCtrl::FillSaveCamera() failed");
        return 0;
    }
}
