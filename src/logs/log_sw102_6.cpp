// logs.dll: physics engine, way of a triangle until it hits another triangle.
#include <math.h>
#include "log_phs.h"

// cuts the polygon in at the plane (p, pn), keeps the side pn points away from; ids: edges a corner lies on, new corners get those of both
// ends in common and id. Returns the number of corners, also in nOut.
int LOG_100d9480(c_Vector3 *in, int n, char *ids, c_Vector3 *p, c_Vector3 *pn, char id, c_Vector3 *out, int *nOut, char *outIds); // 0x100d9480

// The original uses edge b without a value when a corner has ids that no case knows, and indexes ids and way with -1 when the triangles
// cut each other with no corner near the plane. Both work on neighbouring stack slots, so their order is kept here.
struct s_cut {
    int m_n;                    // its top byte (0) is m_ids[-1]
    union {
        char m_ids[12];
        float m_b[3];           // m_b[2] is m_way[-1]
    };
    float m_way[6];
};

// index of the corner next to the plane (g, gn), -1 if none is closer than 0.001; cut.m_way gets the distances
#define NEAREST(best) \
    best = -1; \
    for (i = 0; i < num; i++) { \
        float x = (float)fabs(-V_DotR(V_Sub(poly[i], g->m_v[0]), *gn)); \
        cut.m_way[i] = x; \
        if (x < 0.001f) { \
            if (best == -1) \
                best = i; \
            else if (x < cut.m_way[best]) \
                best = i; \
        } \
    }

// Part of the way dir that triangle f (normal n) can go before it touches triangle g (normal gn), 1 = all of it.
// hit: point where they touch; hitN: normal there.
// STUB: LOGS 0x100d96c0 complete; registers, stack layout and scheduling
float LOG_100d96c0(s_PHS_face *f, c_Vector3 *n, c_Vector3 *dir, s_PHS_face *g, c_Vector3 *gn, c_Vector3 *hit, c_Vector3 *hitN)
{
    c_Vector3 a = *dir;
    if (V_DotR(a, *n) <= -0.00001f)
        return 1.0f;
    float dg = V_DotR(a, *gn);
    if (!(dg < -0.00001f))
        return 1.0f;

    // f cut by the prism that g makes along dir
    c_Vector3 tmp[12];
    tmp[0] = f->m_v[0];
    tmp[1] = f->m_v[1];
    tmp[2] = f->m_v[2];
    char ids[16];
    ids[0] = 5;
    ids[1] = 3;
    ids[2] = 6;
    c_Vector3 s[3];
    s[0] = V_Cross(V_SubR(g->m_v[1], g->m_v[0]), *dir);
    s[1] = V_Cross(V_SubR(g->m_v[2], g->m_v[1]), *dir);
    s[2] = V_Cross(V_SubR(g->m_v[0], g->m_v[2]), *dir);
    c_Vector3 poly[12];
    s_cut cut;
    int num;
    cut.m_n = 3;
    LOG_100d9480(tmp, 3, ids, &g->m_v[0], &s[0], 0x10, poly, &num, cut.m_ids);
    LOG_100d9480(poly, num, cut.m_ids, &g->m_v[1], &s[1], 0x20, tmp, &cut.m_n, ids);
    LOG_100d9480(tmp, cut.m_n, ids, &g->m_v[2], &s[2], 0x40, poly, &num, cut.m_ids);
    if (!num)
        return 1.0f;

    int i;
    int best = -1;
    int neg = -1;
    for (i = 0; i < num; i++) {
        float t = -(V_DotR(V_Sub(poly[i], g->m_v[0]), *gn) / dg);
        cut.m_way[i] = t;
        if (t < 0.0f)
            neg = i;
        else
            best = i;
    }
    if (best != -1 && neg != -1) {
        // corners on both sides
        int pos = best;
        NEAREST(best);
        if (best == -1) {
            c_Vector3 *p = &poly[pos];
            c_Vector3 d = V_SubR(poly[neg], *p);
            a.y = d.y; // same stack slot in the original
            if (hit)
                *hit = V_SubR(*p, V_Mul(d, V_DotR(V_Sub(*p, g->m_v[0]), *gn) / V_DotR(*gn, d)));
        } else if (hit) {
            *hit = poly[best];
        }
        cut.m_way[best] = 0;
    } else if (best == -1 && neg != -1) {
        // all behind g
        NEAREST(best);
        if (best == -1)
            return 1.0f;
        if (hit)
            *hit = poly[best];
        cut.m_way[best] = 0;
    } else {
        best = 0;
        for (i = 1; i < num; i++) {
            if (cut.m_way[i] < cut.m_way[best])
                best = i;
        }
        if (hit)
            *hit = V_AddR(V_Mul(*dir, cut.m_way[best]), poly[best]);
    }

    if (hitN) {
        c_Vector3 b;
        switch (cut.m_ids[best]) {
        case 3:
        case 5:
        case 6:
            // corner of f
            *hitN = *gn;
            return cut.m_way[best];
        case 0x30:
        case 0x50:
        case 0x60:
            // corner of g
            *hitN = V_Make(-n->x, -n->y, -n->z);
            return cut.m_way[best];
        case 0x11:
            a = V_SubR(g->m_v[1], g->m_v[0]);
            b = V_SubR(f->m_v[1], f->m_v[0]);
            break;
        case 0x12:
            a = V_SubR(g->m_v[1], g->m_v[0]);
            b = V_SubR(f->m_v[2], f->m_v[1]);
            break;
        case 0x14:
            a = V_SubR(g->m_v[1], g->m_v[0]);
            b = V_SubR(f->m_v[0], f->m_v[2]);
            break;
        case 0x21:
            a = V_SubR(g->m_v[2], g->m_v[1]);
            b = V_SubR(f->m_v[1], f->m_v[0]);
            break;
        case 0x22:
            a = V_SubR(g->m_v[2], g->m_v[1]);
            b = V_SubR(f->m_v[2], f->m_v[1]);
            break;
        case 0x24:
            a = V_SubR(g->m_v[2], g->m_v[1]);
            b = V_SubR(f->m_v[0], f->m_v[2]);
            break;
        case 0x41:
            a = V_SubR(g->m_v[0], g->m_v[2]);
            b = V_SubR(f->m_v[1], f->m_v[0]);
            break;
        case 0x42:
            a = V_SubR(g->m_v[0], g->m_v[2]);
            b = V_SubR(f->m_v[2], f->m_v[1]);
            break;
        case 0x44:
            a = V_SubR(g->m_v[0], g->m_v[2]);
            b = f->m_v[0].Sub(f->m_v[2]);
            break;
        default:
            b = *(c_Vector3 *)cut.m_b;
            break;
        }
        *hitN = a.Cross(b);
        if (hitN->Dot(a.Cross(*gn)) > 0.0f)
            *hitN = hitN->Neg();
        if (!(dir->Dot(*hitN) < 0.0f))
            return 1.0f;
    }
    return cut.m_way[best];
}
