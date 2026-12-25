// logs.dll: the scale factors of a matrix.
#include <math.h>

#define EPS 0.000001f

// Takes the rotation out of the 3x3 part of the 4x4 matrix m and returns the absolute scales.
// STUB: LOGS 0x1006d0c0 shared case is tested twice and stack slots differ; emutest OK
void LOG_1006d0c0(const float *m, float *sx, float *sy, float *sz)
{
    if ((float)fabs(m[1]) < EPS && m[0] != 0.0f) {
        float t = (float)atan(m[2] / m[0]);
        if ((float)fabs(t) > EPS) {
            float st = (float)sin(t);
            float ct = (float)cos(t);
            if ((float)fabs(ct) > EPS)
                *sx = m[0] / ct;
            else
                *sx = m[2] / st;
            float u = (float)atan(-(m[4] / (st * m[5])));
            float cu = (float)cos(u);
            float su = (float)sin(u);
            if ((float)fabs(cu) > EPS) {
                *sy = m[5] / cu;
                if ((float)fabs(m[8]) > EPS && (float)fabs(st) > EPS)
                    *sz = -(m[8] / (cu * st));
                else
                    *sz = m[10] / (cu * ct);
            } else {
                *sz = m[9] / su;
                if ((float)fabs(m[4]) > EPS && (float)fabs(st) > EPS)
                    *sy = m[4] / (su * st);
                else
                    *sy = -(m[6] / (su * ct));
            }
        } else {
            *sx = m[0];
            float u = (float)atan(m[6] / m[5]);
            float cu = (float)cos(u);
            float su = (float)sin(u);
            if ((float)fabs(cu) < EPS) {
                *sy = -(m[6] / su);
                *sz = m[9] / su;
            } else {
                *sy = m[5] / cu;
                *sz = m[10] / cu;
            }
        }
    } else if ((float)fabs(m[1]) < EPS || (float)fabs(m[0]) < EPS) {
        float t = (float)atan(-(m[2] / m[1]));
        float ct = (float)cos(t);
        float st;
        float v;
        if ((float)fabs(ct) < EPS) {
            st = (float)sin(t);
            *sx = m[2] / st;
            v = m[5] / (st * m[4]);
        } else {
            *sx = -(m[1] / ct);
            v = -(m[6] / (ct * m[4]));
        }
        float u = (float)atan(v);
        float su = (float)sin(u);
        float cu = (float)cos(u);
        if ((float)fabs(m[0]) < EPS)
            st = (float)sin(t);
        if ((float)fabs(cu) < EPS) {
            if ((float)fabs(m[5]) > EPS && (float)fabs(st) > EPS)
                *sy = -(m[5] / (su * st));
            else
                *sy = -(m[6] / (su * ct));
        } else {
            *sy = m[4] / cu;
        }
        if ((float)fabs(su) > EPS)
            *sz = m[8] / su;
        else if ((float)fabs(st) > EPS)
            *sz = m[9] / (cu * st);
        else
            *sz = m[10] / (cu * ct);
    } else {
        float t = (float)atan(-(m[1] / m[0]));
        float ct = (float)cos(t);
        float st = (float)sin(t);
        float v = -(st * m[2] / m[1]);
        float w = (float)atan(v);
        float cw = (float)cos(w);
        float sw = (float)sin(w);
        float x = (float)atan((v * ct * m[10] + m[8]) / (st * m[10] / cw));
        float cx = (float)cos(x);
        float sn = (float)sin(x);
        float q;

        if ((float)fabs(sw) > EPS)
            *sx = m[2] / sw;
        else if ((float)fabs(q = ct * cw) > EPS)
            *sx = m[0] / q;
        else if ((float)fabs(q = -(st * cw)) > EPS)
            *sx = m[1] / q;
        else
            *sx = 1.0f;

        if ((float)fabs(q = sn * cw) > EPS)
            *sy = -(m[6] / q);
        else if ((float)fabs(q = ct * sn * sw + st * cx) > EPS)
            *sy = m[4] / q;
        else if ((float)fabs(q = ct * cx - st * sn * sw) > EPS)
            *sy = m[5] / q;
        else
            *sy = 1.0f;

        if ((float)fabs(q = cx * cw) > EPS)
            *sz = m[10] / q;
        else if ((float)fabs(q = st * sn - ct * cx * sw) > EPS)
            *sz = m[8] / q;
        else if ((float)fabs(q = st * cx * sw + ct * sn) > EPS)
            *sz = m[9] / q;
        else
            *sz = 1.0f;
    }

    if (*sx < 0.0f)
        *sx = -*sx;
    if (*sy < 0.0f)
        *sy = -*sy;
    if (*sz < 0.0f)
        *sz = -*sz;
}
