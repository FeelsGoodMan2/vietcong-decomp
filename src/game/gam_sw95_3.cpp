// Per-frame update of the loose items and their network replication.
#include <math.h>

struct c_Vector3 { float x, y, z;
    c_Vector3() {} };
struct s_GAM_mat95 { float m[16]; };

class c_PHS_do;
struct s_PHS_do_static { int m_0; float m_pos[3]; float m_rot[3]; };
__declspec(dllimport) int PHS_IsObjectFrozen(c_PHS_do *p);
__declspec(dllimport) void PHS_GetObjectStatic(c_PHS_do *p, s_PHS_do_static *out);

class c_GAM_wnode {
public:
    void GetWorld(s_GAM_mat95 *m);                  // 0x10032ee0
    int _00[3];
    s_GAM_mat95 m_c;                // +0xc world matrix
};
struct s_GAM_doRef { int m_0; c_GAM_wnode *m_4; };
struct s_GAM_doPos { int m_0; float m_4; float m_8; int _0c[9]; c_Vector3 m_30; };
class c_PHS_do {
public:
    int m_0;
    s_GAM_doRef *m_4;
    int m_8;
    s_GAM_doPos *m_c;
};

struct s_GAM_itemData { int m_0; int m_4; };

class c_GAM_Item8 {
public:
    int Tick(float dt);                             // 0x100cba00

    int m_0;
    int m_4;                        // +0x4 net id
    int m_8;                        // +0x8 kind
    int _0c[3];
    c_PHS_do *m_18;                 // +0x18
    int _1c[4];
    int m_2c;                       // +0x2c data size
    s_GAM_itemData *m_30;           // +0x30 data
    int m_34;                       // +0x34
    int _38;
    unsigned char m_3c[64];         // +0x3c per player flags
    float m_7c[64];                 // +0x7c per player time since sent
    c_Vector3 m_17c;                // +0x17c
    int _188[2];
    int m_190;                      // +0x190 owner
};

class c_GAM_player {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0
};

class c_GAM_netPl {
public:
    float ItemRate(const c_Vector3 *pos);           // 0x10154c10

    int m_id;
    int _04[3];
    int m_state;                    // +0x10
    int _14[3];
    int m_20;                       // +0x20
    int _24[0x34];
    c_GAM_player *m_f4;             // +0xf4
};

struct s_GNET_client { int _00[5]; float m_14; };

s_GNET_client *GNET_FindClient(int id);                             // 0x1014b5c0
void GAM_10003180(int v, int bits, const char *s);                  // 0x10003180
unsigned int GAM_PackBits(unsigned char *dst, unsigned int *pos, unsigned int *src, unsigned int num); // 0x1014b160
int GAM_PackFloat(float f, int eb, int mb, unsigned int *out);      // 0x1014b410
int GAM_AngleToByte(float a);                                       // 0x1014b3c0
unsigned int GAM_BitsToBytes(unsigned int n);                       // 0x1014b320
int GAM_1014b800(int to, void *buf, int len, int b, int c);         // 0x1014b800
void GAM_SetStatic(c_PHS_do *p);                                    // 0x10160c00

extern unsigned int g_1020da78;
extern unsigned int g_106aff10;
extern c_GAM_Item8 **g_106ad2a8;
extern float g_106c2be0;
extern c_GAM_netPl *g_107ae9c8[64];
extern unsigned char g_107c104c[];

inline c_Vector3 ItemMatPos(c_GAM_wnode *n)
{
    s_GAM_mat95 tmp;
    n->GetWorld(&tmp);
    const s_GAM_mat95 *m = &n->m_c;
    c_Vector3 v;
    if (m) {
        float w = 1.0f / m->m[15];
        v.x = m->m[12] * w;
        v.y = m->m[13] * w;
        v.z = m->m[14] * w;
    } else {
        v.x = 0;
        v.y = 0;
        v.z = 0;
    }
    return v;
}

inline float ItemDist(const c_Vector3 &a, c_Vector3 b)
{
    float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
    return (float)sqrt(x * x + y * y + z * z);
}

inline void PackVal(unsigned int *pos, void *v, unsigned int bits)
{
    GAM_PackBits(g_107c104c, pos, (unsigned int *)v, bits);
}

// STUB: GAME 0x100cc9d0 stack slots and registers
void GAM_100cc9d0(float dt)
{
    unsigned int i;

    switch (g_1020da78) {
    case 0:
        for (i = 0; i < g_106aff10; i++) {
            if (g_106ad2a8[i]->m_34)
                continue;
            g_106ad2a8[i]->m_18->m_c->m_8 += dt;
            GAM_SetStatic(g_106ad2a8[i]->m_18);
            g_106ad2a8[i]->m_17c = g_106ad2a8[i]->m_18->m_c->m_30;
            g_106ad2a8[i]->m_17c.z += 0.25f;
        }
        break;

    case 1:
    case 2:
        for (i = 0; i < g_106aff10; i++) {
            g_106ad2a8[i]->m_17c = ItemMatPos(g_106ad2a8[i]->m_18->m_4->m_4);
            g_106ad2a8[i]->m_17c.z += 0.25f;
            if (g_106ad2a8[i]->Tick(dt)) {
                g_106ad2a8[i]->m_18->m_c->m_4 += dt;
            } else {
                if (--g_106aff10)
                    g_106ad2a8[i] = g_106ad2a8[g_106aff10];
                g_106ad2a8[g_106aff10] = 0;
                i--;
            }
        }

        g_106c2be0 += dt;
        if (g_106c2be0 < 0.1f)
            return;
        float elapsed = g_106c2be0;
        g_106c2be0 = 0;

        unsigned int idx;
        for (idx = 0; idx < 64; idx++) {
            c_GAM_netPl *pl = g_107ae9c8[idx];
            if (!pl || pl->m_state != 4)
                continue;
            s_GNET_client *client = GNET_FindClient(pl->m_id);
            unsigned int pos = 8;
            unsigned int cntPos = 8;
            unsigned int val = 0;
            PackVal(&pos, &val, 8);
            unsigned int num = 0;
            int prio = 0;
            for (i = 0; i < g_106aff10; i++) {
                c_GAM_Item8 *it = g_106ad2a8[i];
                if (it->m_190 == g_107ae9c8[idx]->m_id)
                    continue;
                int mine = 0;
                if ((it->m_8 == 0x3b || it->m_8 == 0x32) && it->m_2c == 8) {
                    c_GAM_netPl *p = g_107ae9c8[idx];
                    if (p->m_20 == 5 && p->m_f4) {
                        it = g_106ad2a8[i];
                        if (ItemDist(it->m_17c, p->m_f4->Get_d0()) < 30.0f)
                            prio = 2;
                    }
                    if (g_107ae9c8[idx]->m_id == it->m_30->m_4) {
                        mine = 1;
                        prio = 2;
                    }
                }
                it->m_7c[idx] += elapsed;

                float limit;
                if (!mine) {
                    float rate;
                    if (client)
                        rate = 1.0f / (10.0f - client->m_14 * 7.0f);
                    else
                        rate = 0.25f;
                    c_Vector3 at = ItemMatPos(g_106ad2a8[i]->m_18->m_4->m_4);
                    limit = g_107ae9c8[idx]->ItemRate(&at) * rate;
                } else {
                    if (client)
                        limit = 1.0f / (10.0f - client->m_14 * 5.0f);
                    else
                        limit = 0.25f;
                }
                if (!(limit < g_106ad2a8[i]->m_7c[idx]))
                    continue;
                g_106ad2a8[i]->m_7c[idx] = 0;

                c_PHS_do *obj = g_106ad2a8[i]->m_18;
                int moving = !PHS_IsObjectFrozen(obj);
                unsigned int sendPos;
                if (!moving) {
                    unsigned char f = g_106ad2a8[i]->m_3c[idx];
                    if (!(f & 1) && (!(f & 2) || !g_106ad2a8[i]->m_30))
                        continue;
                    sendPos = (f & 1) != 0;
                } else
                    sendPos = 1;
                unsigned int sendData = (g_106ad2a8[i]->m_3c[idx] & 2) && g_106ad2a8[i]->m_30;
                if (moving) {
                    g_106ad2a8[i]->m_3c[idx] |= 1;
                } else {
                    if (g_106ad2a8[i]->m_3c[idx] & 1)
                        prio = 2;
                    g_106ad2a8[i]->m_3c[idx] &= ~1;
                }
                g_106ad2a8[i]->m_3c[idx] &= ~2;

                val = g_106ad2a8[i]->m_4;
                GAM_10003180(val, 0x14, "GAM_ITEMS_DoTick: NetID too big");
                PackVal(&pos, &val, 0x14);
                PackVal(&pos, &sendPos, 1);
                PackVal(&pos, &sendData, 1);
                if (sendPos) {
                    s_PHS_do_static st;
                    PHS_GetObjectStatic(obj, &st);
                    st.m_0 = *(int *)&obj->m_c->m_4;
                    PackVal(&pos, &st.m_0, 0x20);
                    GAM_PackFloat(st.m_pos[0], 5, 0x10, &val);
                    PackVal(&pos, &val, 0x16);
                    GAM_PackFloat(st.m_pos[1], 5, 0x10, &val);
                    PackVal(&pos, &val, 0x16);
                    GAM_PackFloat(st.m_pos[2], 5, 0x10, &val);
                    PackVal(&pos, &val, 0x16);
                    val = GAM_AngleToByte(st.m_rot[0]) & 0xff;
                    PackVal(&pos, &val, 8);
                    val = GAM_AngleToByte(st.m_rot[1]) & 0xff;
                    PackVal(&pos, &val, 8);
                    val = GAM_AngleToByte(st.m_rot[2]) & 0xff;
                    PackVal(&pos, &val, 8);
                }
                if (sendData) {
                    GAM_10003180(g_106ad2a8[i]->m_2c, 5, "GAM_ITEMS_DoTick: DataSize too big");
                    PackVal(&pos, &g_106ad2a8[i]->m_2c, 5);
                    PackVal(&pos, g_106ad2a8[i]->m_30, g_106ad2a8[i]->m_2c << 3);
                }
                num++;
            }
            if (num) {
                g_107c104c[0] = 0x34;
                GAM_10003180(num, 8, "GAM_ITEMS_DoTick: ObjectCount too big");
                PackVal(&cntPos, &num, 8);
                GAM_1014b800(g_107ae9c8[idx]->m_id, g_107c104c, GAM_BitsToBytes(pos), prio, 0);
            }
        }
        break;
    }
}
