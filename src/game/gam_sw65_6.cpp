// Client: tell the server about an instant shot and what it hit.

__declspec(dllimport) void COM_message(char *fmt, ...);
class c_PHS_do { public: int _00[3]; void *m_c; };
__declspec(dllimport) int PHS_IsObjectWithZeroWeight(c_PHS_do *o);

unsigned int GAM_PackBits(unsigned char *dst, unsigned int *pos, unsigned char *src, unsigned int num); // 0x1014b160
int GAM_PackFloat(float f, int eb, int mb, unsigned int *out);      // 0x1014b410
void GAM_1014b640(int id, char *buf, int len, int rel, float d);    // 0x1014b640

struct s_GAM_msgStr { unsigned char m_0[0x400]; };
extern s_GAM_msgStr g_107c104c;

class c_GAM_player {
public:
    int Is_2d0_Inside();                            // 0x1018cca0
    int _00[0x43];
    unsigned int *m_10c;            // +0x10c
};
struct s_WEAP_missile {
    int _00[0xb];
    float m_range;                  // +0x2c
    float m_speed;                  // +0x30
};
extern s_WEAP_missile *g_1082cec4[];
struct s_GAM_misNew {
    int m_id;
    int m_4;
    int m_8;
    c_GAM_player *m_who;            // +0x0c
    float m_from[3];                // +0x10
    float m_dir[3];                 // +0x1c
};
struct s_GAM_hit65 {
    float m_t;
    unsigned char m_type;           // +4
    void *m_obj;                    // +8
    unsigned int m_item;            // +0xc
    int _10[4];
};
struct s_GAM_ray {
    unsigned int m_scene : 1;
    int _04[7];
    s_GAM_hit65 *m_hits;            // +0x20
    unsigned int m_num;             // +0x24
};

#define PACK(src, bits) GAM_PackBits((unsigned char *)&g_107c104c, &pos, (unsigned char *)(src), bits)
#define PACKF(f) GAM_PackFloat(f, 5, 0x10, &u); PACK(&u, 0x16)

// FUNCTION: GAME 0x10155c90
void GAM_10155c90(s_GAM_misNew *n, s_GAM_ray *r)
{
    int water;
    s_WEAP_missile *mis = g_1082cec4[n->m_id];
    if (mis->m_speed != 0.0f) {
        COM_message("GNET_CLN_SendMissile() failed 001");
        return;
    }
    g_107c104c.m_0[0] = 0xf;
    unsigned int pos = 8;
    unsigned int who = *n->m_who->m_10c;
    PACK(&who, 13);
    PACK(n, 5);
    unsigned int u;
    PACKF(n->m_from[0]);
    PACKF(n->m_from[1]);
    PACKF(n->m_from[2]);
    PACKF(n->m_dir[0] * mis->m_range);
    PACKF(n->m_dir[1] * mis->m_range);
    PACKF(n->m_dir[2] * mis->m_range);

    int rel = 0;
    unsigned int cnt = 0;
    unsigned int i;
    for (i = 0; i < r->m_num; i++) {
        switch (r->m_hits[i].m_type) {
        case 1:
            if (!((c_GAM_player *)r->m_hits[i].m_obj)->Is_2d0_Inside())
                rel = 1;
            cnt++;
            break;
        case 3: {
            c_PHS_do *o = (c_PHS_do *)r->m_hits[i].m_obj;
            if (o->m_c && PHS_IsObjectWithZeroWeight(o))
                cnt++;
            break;
        }
        }
    }
    unsigned int len = PACK(&cnt, 4);
    if (cnt) {
        for (i = 0; i < r->m_num; i++) {
            s_GAM_hit65 *&hits = r->m_hits;
            switch (hits[i].m_type) {
            case 1:
                PACK(&hits[i].m_type, 3);
                PACKF(hits[i].m_t);
                u = *((c_GAM_player *)hits[i].m_obj)->m_10c;
                PACK(&u, 13);
                PACK(&hits[i].m_item, 4);
                water = r[i].m_scene;
                break;
            case 3: {
                c_PHS_do *o = (c_PHS_do *)hits[i].m_obj;
                if (o->m_c && PHS_IsObjectWithZeroWeight(o)) {
                    PACK(&hits[i].m_type, 3);
                    PACKF(hits[i].m_t);
                    PACK(o->m_c, 0x12);
                    unsigned int type = hits[i].m_item >> 24;
                    u = hits[i].m_item & 0xffffff;
                    PACK(&type, 2);
                    switch (type) {
                    case 0:
                        PACK(&u, 8);
                        break;
                    case 1:
                        PACK(&u, 12);
                        break;
                    case 2:
                        PACK(&u, 4);
                        break;
                    }
                    water = r[i].m_scene;
                }
                break;
            }
            }
        }
        if (water)
            water = 1;
        len = PACK(&water, 1);
    }
    GAM_1014b640(who, (char *)&g_107c104c, len, rel, 0.0f);
}
