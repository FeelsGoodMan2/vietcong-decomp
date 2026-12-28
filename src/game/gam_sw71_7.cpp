// Worker 71: network missile message decoder.
#include <windows.h>

__declspec(dllimport) void COM_message(char *fmt, ...);
void GAM_BitGet(unsigned char *buf, unsigned int *pos, void *dst, unsigned int n); // 0x1014b240
void GAM_ZeroMem(void *p, unsigned int n);          // 0x10023180

class c_Vector3 {
public:
    float x, y, z;
};
#pragma pack(push, 1)
struct s_GAM_netHit {
    unsigned char m_type;
    unsigned char m_flags;          // 1 = goes on
    unsigned int m_item;
    int m_id;
    float m_t;
};
struct s_GAM_netShot {
    char m_msg;
    unsigned int m_missile;
    int _05;
    c_Vector3 m_from;
    c_Vector3 m_dir;
    int m_who;
    unsigned int m_num;
    s_GAM_netHit m_hit[1];
};
#pragma pack(pop)

__forceinline float GAM_GetFloat(unsigned char *m, unsigned int *pos, int eb0, int mb)
{
    unsigned int r = 0;
    GAM_BitGet(m, pos, &r, 1 + eb0 + mb);
    unsigned int v = r;
    int eb = eb0;
    r = (v + 0x3fffdd) << (31 - eb0 - mb);
    if (!r)
        return 0.0f;
    r = v << 31;
    v >>= 1;
    unsigned int e = v;
    __asm {
        mov eax, e
        and eax, 0xff
        mov ecx, 8
        sub ecx, eb
        shl al, cl
        sar al, cl
        add al, 0x80
        shl eax, 23
        or r, eax
    }
    r |= (v & 0x1fffe0) << 2;
    return *(float *)&r;
}

// STUB: GAME 0x101560f0 asm float unpacking written; registers differ
int GAM_DecodeMissile(unsigned char *m, s_GAM_netShot *out)
{
    unsigned int pos = 8;
    unsigned int v = 0;
    GAM_BitGet(m, &pos, &v, 13);
    out->m_who = v;
    v = 0;
    GAM_BitGet(m, &pos, &v, 5);
    out->m_missile = v;
    out->m_from.x = GAM_GetFloat(m, &pos, 5, 16);
    out->m_from.y = GAM_GetFloat(m, &pos, 5, 16);
    out->m_from.z = GAM_GetFloat(m, &pos, 5, 16);
    out->m_dir.x = GAM_GetFloat(m, &pos, 5, 16);
    out->m_dir.y = GAM_GetFloat(m, &pos, 5, 16);
    out->m_dir.z = GAM_GetFloat(m, &pos, 5, 16);
    v = 0;
    GAM_BitGet(m, &pos, &v, 4);
    out->m_num = v;
    if (v) {
        GAM_ZeroMem(out->m_hit, out->m_num * sizeof(s_GAM_netHit));
        unsigned int i;
        for (i = 0; i < out->m_num; i++) {
            v = 0;
            GAM_BitGet(m, &pos, &v, 3);
            out->m_hit[i].m_type = (unsigned char)v;
            out->m_hit[i].m_t = GAM_GetFloat(m, &pos, 5, 16);
            out->m_hit[i].m_flags |= 1;
            switch (out->m_hit[i].m_type) {
            case 1:
                v = 0;
                GAM_BitGet(m, &pos, &v, 13);
                out->m_hit[i].m_id = v;
                v = 0;
                GAM_BitGet(m, &pos, &v, 4);
                out->m_hit[i].m_item = v;
                break;
            case 3: {
                v = 0;
                GAM_BitGet(m, &pos, &v, 18);
                out->m_hit[i].m_id = v;
                v = 0;
                GAM_BitGet(m, &pos, &v, 2);
                unsigned int bits;
                switch (v) {
                case 0:
                    bits = 8;
                    break;
                case 1:
                    bits = 12;
                    break;
                case 2:
                    bits = 4;
                    break;
                case 3:
                    bits = 0;
                    break;
                }
                unsigned int part = 0;
                if (bits)
                    GAM_BitGet(m, &pos, &part, bits);
                out->m_hit[i].m_item = (v << 24) + part;
                break;
            }
            default:
                COM_message("!GNET_iDecodeMissileMsg: unknown target_id");
                break;
            }
        }
        v = 0;
        GAM_BitGet(m, &pos, &v, 1);
        if (!v)
            out->m_hit[i].m_flags &= ~1;    // the original clears the entry after the last one
    }
    return (pos & 7) ? (pos >> 3) + 1 : pos >> 3;
}
