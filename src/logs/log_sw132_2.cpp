// logs.dll: skinning of the head mesh by the skeleton bones.
#include <windows.h>

struct c_Vector3 {
    float x, y, z;
};

class c_Matrix {
public:
    float m[16];
};

struct s_MSH_submesh132 {
    int _00[2];
    unsigned short *m_ofs;      // +0x08 byte step to the next destination vertex
    c_Vector3 *m_pos;           // +0x0c
    float *m_weight;            // +0x10
    c_Vector3 *m_srcNorm;       // +0x14
    int _18;
    unsigned int m_nWeight;     // +0x1c
    int _20;
    c_Vector3 *m_outPos;        // +0x24
    c_Vector3 *m_outNorm;       // +0x28
    c_Matrix *m_outMat;         // +0x2c
    int _30;
    unsigned long *m_flags;     // +0x34
};

struct s_MSH132 {
    int _00[4];
    unsigned int m_n;           // +0x10
    s_MSH_submesh132 *m_sub;    // +0x14
};

struct s_BON;

struct s_BON_list {
    unsigned int m_n;           // +0x00
    s_BON *m_p[1];              // +0x04
};

struct s_BON {
    int m_0;
    s_MSH132 *m_info;           // +0x04
    int _08[5];
    c_Matrix m_1c;              // +0x1c
    int _5c[11];
    s_BON *m_88;                // +0x88
    s_BON_list *m_child;        // +0x8c
};

#pragma optimize("y", off)
// STUB: LOGS 0x10091ae0 frame-pointer function of the original, stack slots and spills differ
void LOG_10091ae0(s_BON *b, int both)
{
    if (b->m_88) {
        const float *s = b->m_88->m_1c.m;
        float m0 = s[0], m4 = s[4], m8 = s[8];
        float m1 = s[1], m5 = s[5], m9 = s[9];
        float m2 = s[2], m6 = s[6], m10 = s[10];
        float m12 = s[12], m13 = s[13], m14 = s[14];
        s_MSH_submesh132 *sub = b->m_info->m_sub;
        for (unsigned int i = 0; i < b->m_info->m_n; i++, sub++) {
            if (!sub->m_flags || (*sub->m_flags & 1))
                continue;
            if (sub->m_nWeight) {
                c_Vector3 *pos = sub->m_pos;
                c_Vector3 *srcNorm = sub->m_srcNorm;
                c_Vector3 *out = sub->m_outPos;
                c_Vector3 *outNorm = sub->m_outNorm;
                float *w = sub->m_weight;
                for (unsigned int j = 0; j < sub->m_nWeight; j++) {
                    unsigned int step = sub->m_ofs[j];
                    out = (c_Vector3 *)((char *)out + step);
                    outNorm = (c_Vector3 *)((char *)outNorm + step);
                    out->x += (m0 * pos->x + m4 * pos->y + m8 * pos->z + m12) * *w;
                    out->y += (m1 * pos->x + m5 * pos->y + m9 * pos->z + m13) * *w;
                    out->z += (m2 * pos->x + m6 * pos->y + m10 * pos->z + m14) * *w;
                    if (both) {
                        outNorm->x += (m0 * srcNorm->x + m8 * srcNorm->z + m4 * srcNorm->y) * *w;
                        outNorm->y += (m1 * srcNorm->x + m9 * srcNorm->z + m5 * srcNorm->y) * *w;
                        outNorm->z += (m2 * srcNorm->x + m10 * srcNorm->z + m6 * srcNorm->y) * *w;
                    }
                    pos++;
                    srcNorm++;
                    w++;
                }
            } else
                *sub->m_outMat = b->m_88->m_1c;
        }
    }
    s_BON_list *l = b->m_child;
    if (l)
        for (unsigned int i = 0; i < l->m_n; i++)
            LOG_10091ae0(l->m_p[i], both);
}
#pragma optimize("", on)
