// Splits a world matrix into three angles, three scales and the position.
#include <math.h>

struct s_GAM_matW { float m[16]; };

#define EPS 1e-6f
#define PI 3.14159265f

__inline float GAM_Fabs(float x) { return (float)fabs(x); }

// FUNCTION: GAME 0x10041eb0
void GAM_MatDecompose(s_GAM_matW *mat, float *rx, float *ry, float *rz, float *kx, float *ky, float *kz, float *tx, float *ty, float *tz)
{
    float *m = mat->m;
    float cx, sx, cy, cz, sz;
    float sy;                                       // not set on every path below, as in the original
    float a, d;

    if ((float)fabs(m[1]) < EPS) {
        if (m[0] == 0.0f)
            goto zero;
        // no rotation about z
        *rz = 0.0f;
        a = atan2(m[2], m[0]);
        *ry = (float)a;
        if ((float)fabs(a) > EPS) {
            sy = (float)sin(a);
            cy = (float)cos(a);
            if ((float)fabs(cy) > EPS)
                *kx = m[0] / cy;
            else
                *kx = m[2] / sy;
            a = atan2(m[4], sy * m[5]);
            *rx = (float)a;
            cx = (float)cos(a);
            d = sin(a);
            if ((float)fabs(cx) > EPS) {
                *ky = m[5] / cx;
                if ((float)fabs(m[8]) > EPS && (float)fabs(sy) > EPS)
                    *kz = -(m[8] / (cx * sy));
                else
                    *kz = m[10] / (cx * cy);
            } else {
                *kz = (float)(m[9] / d);
                if ((float)fabs(m[4]) > EPS && (float)fabs(sy) > EPS)
                    *ky = (float)(m[4] / (d * sy));
                else
                    *ky = (float)-(m[6] / (d * cy));
            }
        } else {
            *kx = m[0];
            a = atan2(-m[6], m[5]);
            *rx = (float)a;
            cx = (float)cos(a);
            d = sin(a);
            if ((float)fabs(cx) < EPS) {
                *ky = (float)-(m[6] / d);
                *kz = (float)(m[9] / d);
            } else {
                *ky = m[5] / cx;
                *kz = m[10] / cx;
            }
        }
    } else if ((float)fabs(m[0]) < EPS) {
    zero:
        a = atan2(-m[2], m[1]);
        *ry = (float)a;
        cy = (float)cos(a);
        if ((float)fabs(cy) < EPS) {
            sy = (float)sin(a);
            *kx = m[2] / sy;
            *rx = (float)atan2(m[5], sy * m[4]);
        } else {
            *kx = -(m[1] / cy);
            *rx = (float)atan2(-m[6], cy * m[4]);
        }
        sx = (float)sin(*rx);
        cx = (float)cos(*rx);
        if ((float)fabs(m[0]) < EPS) {
            sy = (float)sin(*ry);
            *rz = (float)asin(-(m[1] / (cy * *kx)));
        } else {
            *rz = (float)acos(m[0] / (cy * *kx));
        }
        if ((float)fabs(cx) < EPS) {
            if ((float)fabs(m[5]) > EPS && (float)fabs(sy) > EPS)
                *ky = -(m[5] / (sx * sy));
            else
                *ky = -(m[6] / (sx * cy));
        } else {
            *ky = m[4] / cx;
        }
        if ((float)fabs(sx) > EPS)
            *kz = m[8] / sx;
        else if ((float)fabs(sy) > EPS)
            *kz = m[9] / (cx * sy);
        else
            *kz = m[10] / (cx * cy);
    } else {
        a = atan2(-m[1], m[0]);
        *rz = (float)a;
        cz = (float)cos(a);
        sz = (float)sin(a);
        d = -(sz * m[2] / m[1]);
        a = atan(d);
        *ry = (float)a;
        cy = (float)cos(a);
        sy = (float)sin(a);
        d *= cz;
        a = atan2(d * m[10] + m[8], sz * m[10] / cy);
        *rx = (float)a;
        cx = (float)cos(a);
        sx = (float)sin(a);

        if ((float)fabs(sy) > EPS) {
            *kx = m[2] / sy;
        } else {
            d = cz * cy;
            if ((float)fabs(d) > EPS) {
                *kx = (float)(m[0] / d);
            } else {
                d = -(sz * cy);
                if ((float)fabs(d) > EPS)
                    *kx = (float)(m[1] / d);
                else
                    *kx = 1.0f;
            }
        }
        if ((float)fabs(cz) > EPS)
            *ry = (float)atan2(m[2] / *kx, m[0] / (cz * *kx));
        else
            *ry = (float)atan2(m[2] / *kx, m[1] / (-(sz * *kx)));

        d = sx * cy;
        if ((float)fabs(d) > EPS) {
            *ky = (float)-(m[6] / d);
        } else {
            d = cz * sx * sy + sz * cx;
            if ((float)fabs(d) > EPS) {
                *ky = (float)(m[4] / d);
            } else {
                d = cz * cx - sz * sx * sy;
                if ((float)fabs(d) > EPS)
                    *ky = (float)(m[5] / d);
                else
                    *ky = 1.0f;
            }
        }
        d = cx * cy;
        if ((float)fabs(d) > EPS) {
            *kz = (float)(m[10] / d);
        } else {
            d = sz * sx - cz * cx * sy;
            if ((float)fabs(d) > EPS) {
                *kz = (float)(m[8] / d);
            } else {
                d = sz * cx * sy + cz * sx;
                if ((float)fabs(d) > EPS)
                    *kz = (float)(m[9] / d);
                else
                    *kz = 1.0f;
            }
        }
    }

    *tx = m[12];
    *ty = m[13];
    *tz = m[14];

    // two negative scales are a turn by half a circle
    if (*kx < 0.0f) {
        if (*ky < 0.0f) {
            *kx = -*kx;
            *ky = -*ky;
            *rx = -*rx;
            *ry = -*ry;
            *rz += PI;
        } else if (*kz < 0.0f) {
            *kx = -*kx;
            *kz = -*kz;
            *ry += PI;
            *rx = -*rx;
        }
    }
    if (*ky < 0.0f && *kz < 0.0f) {
        *ky = -*ky;
        *kz = -*kz;
        *rx += PI;
    }
}
