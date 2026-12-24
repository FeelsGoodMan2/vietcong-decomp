// Swarm worker 86: multiplayer player input send.
#include <windows.h>
#include <math.h>
#include <string.h>

struct c_Vector3 {
    float x, y, z;
};
class s_GAM_c7950 {
public:
    int Check();                                    // 0x101c7950
};
struct s_GAM_86seat {
    char _00[0x9c];
    float m_9c;                                     // +0x9c
    float m_a0;                                     // +0xa0
    char _a4[0xc8 - 0xa4];
    unsigned char m_c8;                             // +0xc8
};
struct s_GAM_86sneak {
    char m_0[3][3];
};
class c_GAM_player {
public:
    int GetSneakNormals(char *out);                 // 0x10187c80
    c_Vector3 Get_d0();                             // 0x1018b9a0
    c_Vector3 *GetPos();                            // 0x1018b9d0
    float Get_fc();                                 // 0x1018ba30
    float Get_f4();                                 // 0x1018ba40
    int Get_328State();                             // 0x1018c890
    int Is_2d0_Inside();                            // 0x1018cca0
    s_GAM_c7950 *EnsureWeapon();                    // 0x1018d510

    int m_00;
    int _04[4];
    int m_14;                                       // +0x14
    s_GAM_86seat *m_18;                             // +0x18
    int _1c[(0xf8 - 0x1c) / 4];
    float m_f8;                                     // +0xf8
    int _fc;
    float m_100;                                    // +0x100
    float m_104;                                    // +0x104
    int _108[(0x44c - 0x108) / 4];
    int m_44c;                                      // +0x44c
    int _450[(0x628 - 0x450) / 4];
    int m_628;                                      // +0x628
    int m_62c;                                      // +0x62c
};
struct s_GAM_86view {
    int _00[2];
    int m_8;
    float m_c;
    int m_10;
    int _14[2];
    unsigned char m_1c;
    unsigned char m_1d;
    unsigned char m_1e;
    unsigned char m_1f;
    unsigned short m_20;
    __forceinline void Take(int *p)
    {
        if (m_10 && p) {
            m_10 = 0;
            m_8 = 0x28;
            m_c = 15.0f;
        }
    }
};
struct s_GAM_msgStr {
    char m_0[0x400];
};
extern s_GAM_msgStr g_107c104c;

float GAM_Trunc(float x);                           // 0x10023d50
unsigned int GAM_PackBits(void *dst, unsigned int *pos, void *src, unsigned int bits); // 0x1014b160
int GAM_PackFloat(float f, int eb, int mb, unsigned int *out); // 0x1014b410
int GAM_CliSend(int id, void *m, int len, int a, int b); // 0x1014b640
int GAM_WeapTabSum(unsigned short off, unsigned char n, unsigned char from, unsigned char to); // 0x101d3e20
int GAM_WpnChecksum(unsigned short mode, int unused, unsigned char from, unsigned char to); // 0x101d3ec0

class c_GAM_mpPl {
public:
    void SendInput(int a, int b);

    int m_id;
    int _04[0x41];
    int m_108;                                      // +0x108
    int _10c[0x18 / 4];
    int m_124;                                      // +0x124
    unsigned char m_128;                            // +0x128
    float m_12c;                                    // +0x12c
    float m_130;                                    // +0x130
    c_Vector3 m_134;                                // +0x134
    float m_140;
    float m_144;
    float m_148;
    float m_14c;
    float m_150;
    float m_154;
    int _158;
    unsigned char m_15c;                            // +0x15c
    unsigned short m_15e;                           // +0x15e
    unsigned short m_160;                           // +0x160
    unsigned short m_162;                           // +0x162
    unsigned char m_164;                            // +0x164
    char _165[0x16e - 0x165];
    s_GAM_86sneak m_16e;                            // +0x16e
    char _177;
    float m_178;                                    // +0x178
    char _17c[0x3030 - 0x17c];
    s_GAM_86view *m_3030;                           // +0x3030
    // m_ply is at +0xf4
    c_GAM_player *&Ply() { return *(c_GAM_player **)&_04[(0xf4 - 4) / 4]; }
};

// STUB: GAME 0x10159c10 frame 4 bytes larger, register assignment differs (emutest OK)
void c_GAM_mpPl::SendInput(int a, int b)
{
    c_GAM_player *ply = Ply();
    unsigned int flags = 0;
    int extra = 0;
    if (a) {
        m_15e = 0xffff;
        m_160 = 0xffff;
        m_124 = -1;
        m_15c = 0xff;
        m_134.x = 3.4028235e38f;
        m_134.y = 3.4028235e38f;
        m_134.z = 3.4028235e38f;
        m_140 = 3.4028235e38f;
        m_144 = 3.4028235e38f;
        m_148 = 3.4028235e38f;
        m_14c = 3.4028235e38f;
        m_154 = 3.4028235e38f;
        m_178 = 3.4028235e38f;
        m_162 = 0xffff;
        m_128 = 0xff;
        memset(&m_16e, 0, sizeof(m_16e));
    } else if (b) {
        m_15e = 0xffff;
        m_134.x = 3.4028235e38f;
        m_134.y = 3.4028235e38f;
        m_134.z = 3.4028235e38f;
    }
    if (m_124 != ply->m_00)
        flags = 1;
    c_Vector3 *p = ply->GetPos();
    if ((float)fabs(m_134.x - p->x) > 0.05f || (float)fabs(m_134.y - p->y) > 0.05f
        || (float)fabs(m_134.z - p->z) > 0.05f)
        flags |= 0x100;
    if ((float)fabs(m_140 - ply->Get_f4()) > 0.08f)
        flags |= 8;
    if ((float)fabs(m_144 - ply->m_f8) > 0.08f)
        flags |= 0x10;
    if ((float)fabs(m_148 - ply->Get_fc()) > 0.08f)
        flags |= 0x20;
    if ((float)fabs(m_14c - ply->m_100) > 0.08f)
        flags |= 0x40;
    if ((float)fabs(m_154 - ply->m_104) > 0.08f)
        flags |= 0x80;
    if (m_15c != ply->m_628)
        flags |= 2;
    if (m_15e != ply->m_62c)
        flags |= 4;
    unsigned char zoom;
    if (ply->EnsureWeapon())
        zoom = ply->EnsureWeapon()->Check() != 0;
    else
        zoom = 0;
    if (m_160 != ply->m_44c || m_164 != zoom)
        flags |= 0x800;
    if (m_3030 && m_3030->m_10) {
        flags |= 0x40000;
        extra = 0x101;
    }
    if (m_162 != ply->Get_328State())
        flags |= 0x1000;
    s_GAM_86sneak sneak;
    if (ply->GetSneakNormals((char *)&sneak)) {
        for (unsigned int i = 0; i < 3; i++) {
            if (sneak.m_0[0][i] != m_16e.m_0[0][i] || sneak.m_0[1][i] != m_16e.m_0[1][i]
                || sneak.m_0[2][i] != m_16e.m_0[2][i]) {
                flags |= 0x20000;
                break;
            }
        }
    }
    unsigned char seat;
    int moved;
    if (ply->m_14 == 4) {
        seat = ply->m_18->m_c8;
        if ((float)fabs(m_12c - ply->m_18->m_9c) > 0.05f || (float)fabs(m_130 - ply->m_18->m_a0) > 0.05f)
            moved = 1;
        else
            moved = 0;
    } else {
        seat = 0;
        moved = 0;
    }
    if (m_128 != seat || moved)
        flags |= 0x80000;
    if (flags) {
        unsigned char *buf = (unsigned char *)&g_107c104c;
        buf[0] = 0x17;
        *(unsigned int *)(buf + 1) = flags;
        *(int *)(buf + 5) = m_108;
        unsigned int pos = 0x48;
        for (int n = 0; n < 20; n++) {
            unsigned int bit = 1 << n;
            if (flags & bit) {
                switch (bit) {
                case 1:
                    m_124 = ply->m_00;
                    GAM_PackBits(&g_107c104c, &pos, &m_124, 2);
                    break;
                case 8: {
                    float x = (m_140 = ply->Get_f4(), (m_140 + 3.14159274f) * 0.159154937f);
                    unsigned char v = (unsigned char)((x - GAM_Trunc(x)) * 256.0f);
                    GAM_PackBits(&g_107c104c, &pos, &v, 8);
                    break;
                }
                case 0x10: {
                    float x = (m_144 = ply->m_f8, (m_144 + 3.14159274f) * 0.159154937f);
                    unsigned char v = (unsigned char)((x - GAM_Trunc(x)) * 256.0f);
                    GAM_PackBits(&g_107c104c, &pos, &v, 8);
                    break;
                }
                case 0x20: {
                    unsigned int u;
                    m_148 = ply->Get_fc();
                    GAM_PackFloat(m_148, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    break;
                }
                case 0x40: {
                    unsigned int u;
                    m_14c = ply->m_100;
                    GAM_PackFloat(m_14c, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    break;
                }
                case 2:
                    m_15c = (unsigned char)ply->m_628;
                    GAM_PackBits(&g_107c104c, &pos, &m_15c, 3);
                    break;
                case 4:
                    m_15e = (unsigned short)ply->m_62c;
                    GAM_PackBits(&g_107c104c, &pos, &m_15e, 0xa);
                    break;
                case 0x80: {
                    unsigned int u;
                    m_154 = ply->m_104;
                    GAM_PackFloat(m_154, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    break;
                }
                case 0x1000:
                    m_162 = (unsigned short)ply->Get_328State();
                    GAM_PackBits(&g_107c104c, &pos, &m_162, 2);
                    break;
                case 0x800:
                    m_160 = (unsigned short)ply->m_44c;
                    GAM_PackBits(&g_107c104c, &pos, &m_160, 6);
                    if (ply->EnsureWeapon()) {
                        m_164 = ply->EnsureWeapon()->Check() != 0;
                        GAM_PackBits(&g_107c104c, &pos, &m_164, 1);
                    } else {
                        m_164 = 0;
                        GAM_PackBits(&g_107c104c, &pos, &m_164, 1);
                    }
                    break;
                case 0x100: {
                    m_134 = ply->Get_d0();
                    unsigned int u;
                    GAM_PackFloat(m_134.x, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    GAM_PackFloat(m_134.y, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    GAM_PackFloat(m_134.z, 5, 0x10, &u);
                    GAM_PackBits(&g_107c104c, &pos, &u, 0x16);
                    break;
                }
                case 0x20000:
                    m_16e = sneak;
                    GAM_PackBits(&g_107c104c, &pos, &m_16e, 0x48);
                    break;
                case 0x80000:
                    if (ply->m_14 == 4 && !ply->Is_2d0_Inside()) {
                        seat = 1;
                        GAM_PackBits(&g_107c104c, &pos, &seat, 1);
                        seat = ply->m_18->m_c8;
                        GAM_PackBits(&g_107c104c, &pos, &seat, 8);
                        float f = ply->m_18->m_9c;
                        GAM_PackBits(&g_107c104c, &pos, &f, 0x20);
                        f = ply->m_18->m_a0;
                        GAM_PackBits(&g_107c104c, &pos, &f, 0x20);
                    } else {
                        seat = 0;
                        GAM_PackBits(&g_107c104c, &pos, &seat, 1);
                    }
                    break;
                case 0x40000: {
                    int sum;
                    switch (m_3030->m_1c) {
                    case 1:
                        sum = GAM_WeapTabSum(m_3030->m_20, m_3030->m_1d, m_3030->m_1e, m_3030->m_1f);
                        break;
                    case 2:
                        sum = GAM_WpnChecksum(m_3030->m_20, m_3030->m_1d, m_3030->m_1e, m_3030->m_1f);
                        break;
                    default:
                        sum = 0;
                        break;
                    }
                    m_3030->Take(&sum);
                    GAM_PackBits(&g_107c104c, &pos, &sum, 0x20);
                    break;
                }
                }
            }
        }
        GAM_CliSend(m_id, &g_107c104c, (pos & 7) ? (pos >> 3) + 1 : pos >> 3, a | extra, 0);
    }
}
