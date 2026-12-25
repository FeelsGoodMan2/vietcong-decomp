// logs.dll: physics engine, what one wheel of a vehicle stands on.
#include <math.h>
#include "log_phs.h"

// log_phs.h declares M_100c59a0 as int; the original returns nothing
class fs_worldA : public fs_world {
public:
    void M_100c59a0(c_PHS_obj *o, int wheel); // 0x100c59a0
};

struct s_wheelGround {
    char _00[0xe8c];
    int m_e8c[6];               // +0xe8c  floats, copied into s_PHS_wheelx
};

float COL_ColMat_GetPhsFriction(unsigned long m); // 0x10040130
c_PHS_obj *__stdcall LOG_100b3070(c_Vector3 *pos, float r); // 0x100b3070
float LOG_100d8260(c_Vector3 *pos, float r, c_Vector3 *dir, s_PHS_face *f, c_Vector3 *n, c_Vector3 *hit, c_Vector3 *hitN); // 0x100d8260
int LOG_100d9290(c_Vector3 *in, int n, c_Vector3 *point, c_Vector3 *normal, c_Vector3 *out, int *nOut); // 0x100d9290

// the wheel stands on the material mat
#define TAKE(mat) \
    o->m_24c[wheel] = hit; \
    o->m_250[wheel] = hitN; \
    o->m_29c[wheel] = (int)(mat); \
    o->m_294[wheel] = COL_ColMat_GetPhsFriction((unsigned long)(mat)); \
    o->m_298[wheel]._00[0] = ((s_wheelGround *)(mat))->m_e8c[0]; \
    o->m_298[wheel]._00[1] = ((s_wheelGround *)(mat))->m_e8c[1]; \
    o->m_298[wheel]._00[2] = ((s_wheelGround *)(mat))->m_e8c[2]; \
    o->m_298[wheel]._00[3] = ((s_wheelGround *)(mat))->m_e8c[3]; \
    o->m_298[wheel]._00[4] = ((s_wheelGround *)(mat))->m_e8c[4]; \
    o->m_298[wheel]._00[5] = ((s_wheelGround *)(mat))->m_e8c[5]; \
    found = true

// Pushes a sphere of the wheel's radius along the suspension against the world faces. Hits beside the wheel (more than a quarter
// radius along the axle) count only for the part of the face inside of the wheel's width.
// Sets the suspension length m_25c, contact point m_24c and normal m_250, and what is known about the ground.
// STUB: LOGS 0x100c59a0 complete; registers, stack layout and scheduling
void fs_worldA::M_100c59a0(c_PHS_obj *o, int wheel)
{
    c_Matrix m = o->m_do->m_nod->GetMat();
    bool found = false;
    o->m_25c[wheel] = o->m_258[wheel];

    c_Vector3 d = o->m_240[wheel];
    c_Vector3 p0 = V_PointC(o->m_23c[wheel], m);
    c_Vector3 p1 = V_PointC(V_AddR(d, o->m_23c[wheel]), m);
    c_Vector3 dir = V_SubR(p1, p0);
    V_Norm(&dir);

    c_Vector3 off = V_Mul(dir, o->m_254[wheel]);
    c_Vector3 start = V_AddR(V_PointC(o->m_23c[wheel], m), off);
    c_Vector3 way = V_Mul(dir, o->m_258[wheel] - o->m_254[wheel]);
    c_Vector3 mid = V_AddR(V_Mul(way, 0.5f), start);
    c_PHS_obj *ground = LOG_100b3070(&mid, V_LenR(way) * 0.5f + o->m_270[wheel]);

    if (ground->m_nExtFace > 0) {
        c_Vector3 ax = o->m_248[wheel];
        c_Vector3 c = V_PointC(o->m_23c[wheel], m);
        c_Vector3 axle = V_SubR(V_PointC(V_AddR(ax, o->m_23c[wheel]), m), c);
        V_Norm(&axle);
        float half = o->m_270[wheel] * 0.25f;
        float best = 1.0f;
        c_Vector3 back = V_SubR(c, V_Mul(axle, half));
        c_Vector3 front = V_AddR(V_Mul(axle, half), c);
        for (int i = 0; i < ground->m_nExtFace; i++) {
            s_PHS_face **f = &ground->m_extFace[i];
            c_Vector3 a = V_SubR((*f)->m_v[1], (*f)->m_v[0]);
            c_Vector3 b = V_SubR((*f)->m_v[2], (*f)->m_v[0]);
            c_Vector3 n = V_Cross(b, a);
            V_Norm(&n);
            c_Vector3 hit, hitN;
            float t = LOG_100d8260(&start, o->m_270[wheel], &way, *f, &n, &hit, &hitN);
            if (t < best) {
                if (!(V_Dot(axle, V_SubR(hit, back)) < 0.0f) && !(axle.Dot(V_SubR(hit, front)) > 0.0f)) {
                    best = t;
                    TAKE(ground->m_extFace[i]->m_mat);
                } else {
                    c_Vector3 tri[5];
                    c_Vector3 out[5];
                    c_Vector3 pp, pn;
                    if (axle.Dot(hit.Sub(back)) < 0.0f) {
                        pp = back;
                        pn = axle.Neg();
                    } else {
                        pp = front;
                        pn = axle;
                    }
                    tri[0] = ground->m_extFace[i]->m_v[0];
                    tri[1] = ground->m_extFace[i]->m_v[1];
                    tri[2] = ground->m_extFace[i]->m_v[2];
                    int nOut;
                    if (LOG_100d9290(tri, 3, &pp, &pn, out, &nOut) > 2) {
                        tri[0] = out[0];
                        for (int k = 1; k < nOut - 1; k++) {
                            tri[1] = out[k];
                            tri[2] = out[k + 1];
                            t = LOG_100d8260(&start, o->m_270[wheel], &way, (s_PHS_face *)tri, &n, &hit, &hitN);
                            if (t < best) {
                                best = t;
                                TAKE(ground->m_extFace[i]->m_mat);
                            }
                        }
                    }
                }
            }
        }
        o->m_25c[wheel] = (o->m_258[wheel] - o->m_254[wheel]) * best + o->m_254[wheel];
    } else {
        o->m_25c[wheel] = o->m_258[wheel];
    }
    if (ground)
        delete ground;
    if (!found) {
        o->m_29c[wheel] = 0;
        o->m_294[wheel] = 0;
        o->m_298[wheel]._00[0] = 0;
        o->m_298[wheel]._00[1] = 0;
        *(float *)&o->m_298[wheel]._00[2] = 1.0f;
        *(float *)&o->m_298[wheel]._00[3] = 1.0f;
        o->m_298[wheel]._00[4] = 0;
        o->m_298[wheel]._00[5] = 0;
    }
}
