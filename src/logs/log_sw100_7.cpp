// logs.dll: splits a matrix into Euler angles, scales and translation.
#include <math.h>

struct c_Matrix {
    float m[16];
};

#define EPS 1.0e-6f
#define ABS(x) ((float)fabs(x))

// STUB: LOGS 0x1000f570 one branch target and a few x87 orderings
void LOG_1000f570(c_Matrix *mat, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px,
    float *py, float *pz)
{
    float *m = mat->m;
    float ca, sa, cb, sb;

    if (ABS(m[1]) < EPS && m[0] != 0.0f) {
        *rz = 0;
        float a = (float)atan2(m[2], m[0]);
        *ry = a;
        if (ABS(a) > EPS) {
            sa = (float)sin(a);
            ca = (float)cos(a);
            if (ABS(ca) > EPS)
                *sx = m[0] / ca;
            else
                *sx = m[2] / sa;
            float b = (float)atan2(m[4], sa * m[5]);
            *rx = b;
            cb = (float)cos(b);
            sb = (float)sin(b);
            if (ABS(cb) > EPS) {
                *sy = m[5] / cb;
                if (ABS(m[8]) > EPS && ABS(sa) > EPS)
                    *sz = -(m[8] / (cb * sa));
                else
                    *sz = m[10] / (cb * ca);
            } else {
                *sz = m[9] / sb;
                if (ABS(m[4]) > EPS && ABS(sa) > EPS)
                    *sy = m[4] / (sb * sa);
                else
                    *sy = -(m[6] / (sb * ca));
            }
        } else {
            *sx = m[0];
            float b = (float)atan2(-m[6], m[5]);
            *rx = b;
            cb = (float)cos(b);
            sb = (float)sin(b);
            if (ABS(cb) < EPS) {
                *sy = -(m[6] / sb);
                *sz = m[9] / sb;
            } else {
                *sy = m[5] / cb;
                *sz = m[10] / cb;
            }
        }
    } else if (ABS(m[0]) < EPS) {
        float a = (float)atan2(-m[2], m[1]);
        *ry = a;
        ca = (float)cos(a);
        if (ABS(ca) < EPS) {
            sa = (float)sin(a);
            *sx = m[2] / sa;
            *rx = (float)atan2(m[5], sa * m[4]);
        } else {
            *sx = -(m[1] / ca);
            *rx = (float)atan2(-m[6], ca * m[4]);
        }
        sb = (float)sin(*rx);
        cb = (float)cos(*rx);
        if (ABS(m[0]) < EPS) {
            sa = (float)sin(*ry);
            *rz = (float)asin(-(m[1] / (ca * *sx)));
        } else {
            *rz = (float)acos(m[0] / (ca * *sx));
        }
        if (ABS(cb) < EPS) {
            if (ABS(m[5]) > EPS && ABS(sa) > EPS)
                *sy = -(m[5] / (sb * sa));
            else
                *sy = -(m[6] / (sb * ca));
        } else {
            *sy = m[4] / cb;
        }
        if (ABS(sb) > EPS)
            *sz = m[8] / sb;
        else if (ABS(sa) > EPS)
            *sz = m[9] / (cb * sa);
        else
            *sz = m[10] / (cb * ca);
    } else {
        float c = (float)atan2(-m[1], m[0]);
        *rz = c;
        float cc = (float)cos(c);
        float sc = (float)sin(c);
        float t = -(sc * m[2] / m[1]);
        float a = (float)atan(t);
        *ry = a;
        ca = (float)cos(a);
        sa = (float)sin(a);
        float b = (float)atan2(t * cc * m[10] + m[8], sc * m[10] / ca);
        *rx = b;
        cb = (float)cos(b);
        sb = (float)sin(b);
        if (ABS(sa) > EPS) {
            *sx = m[2] / sa;
        } else if (ABS(cc * ca) > EPS) {
            *sx = m[0] / (cc * ca);
        } else {
            float q = -(sc * ca);
            if (ABS(q) > EPS)
                *sx = m[1] / q;
            else
                *sx = 1.0f;
        }
        *ry = (float)atan2(m[2] / *sx, ABS(cc) > EPS ? m[0] / (cc * *sx) : m[1] / -(sc * *sx));
        if (ABS(sb * ca) > EPS)
            *sy = -(m[6] / (sb * ca));
        else if (ABS(cc * sb * sa + sc * cb) > EPS)
            *sy = m[4] / (cc * sb * sa + sc * cb);
        else if (ABS(cc * cb - sc * sb * sa) > EPS)
            *sy = m[5] / (cc * cb - sc * sb * sa);
        else
            *sy = 1.0f;
        if (ABS(cb * ca) > EPS)
            *sz = m[10] / (cb * ca);
        else if (ABS(sc * sb - cc * cb * sa) > EPS)
            *sz = m[8] / (sc * sb - cc * cb * sa);
        else if (ABS(sc * cb * sa + cc * sb) > EPS)
            *sz = m[9] / (sc * cb * sa + cc * sb);
        else
            *sz = 1.0f;
    }

    *px = m[12];
    *py = m[13];
    *pz = m[14];
    if (*sx < 0.0f) {
        if (*sy < 0.0f) {
            *sx = -*sx;
            *sy = -*sy;
            *rx = -*rx;
            *ry = -*ry;
            *rz += 3.14159274f;
        } else if (*sz < 0.0f) {
            *sx = -*sx;
            *sz = -*sz;
            *ry += 3.14159274f;
            *rx = -*rx;
        }
    }
    if (*sy < 0.0f && *sz < 0.0f) {
        *sy = -*sy;
        *sz = -*sz;
        *rx += 3.14159274f;
    }
}
