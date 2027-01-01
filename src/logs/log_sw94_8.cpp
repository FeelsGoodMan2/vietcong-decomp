// logs.dll: the scale factors of a matrix.
#include <math.h>

#define EPS 0.000001f

// Takes the rotation out of the 3x3 part of the 4x4 matrix m and returns the absolute scales.
// FUNCTION: LOGS 0x1006d0c0
void LOG_1006d0c0(const float *m, float *sx, float *sy, float *sz)
{
    float cosZ, sinZ, cosX, sinX, cosY, sinY;
    float t, u, q;

    if ((float)fabs(m[1]) < EPS) {
        if (m[0] == 0.0f)
            goto flat;
        t = (float)atan(m[2] / m[0]);
        if ((float)fabs(t) > EPS) {
            sinY = (float)sin(t);
            cosY = (float)cos(t);
            if ((float)fabs(cosY) > EPS)
                *sx = m[0] / cosY;
            else
                *sx = m[2] / sinY;
            u = (float)atan(-(m[4] / (sinY * m[5])));
            cosX = (float)cos(u);
            sinX = (float)sin(u);
            if ((float)fabs(cosX) > EPS) {
                *sy = m[5] / cosX;
                if ((float)fabs(m[8]) > EPS && (float)fabs(sinY) > EPS)
                    *sz = -(m[8] / (cosX * sinY));
                else
                    *sz = m[10] / (cosX * cosY);
            } else {
                *sz = m[9] / sinX;
                if ((float)fabs(m[4]) > EPS && (float)fabs(sinY) > EPS)
                    *sy = m[4] / (sinX * sinY);
                else
                    *sy = -(m[6] / (sinX * cosY));
            }
        } else {
            *sx = m[0];
            u = (float)atan(m[6] / m[5]);
            cosX = (float)cos(u);
            sinX = (float)sin(u);
            if ((float)fabs(cosX) < EPS) {
                *sy = -(m[6] / sinX);
                *sz = m[9] / sinX;
            } else {
                *sy = m[5] / cosX;
                *sz = m[10] / cosX;
            }
        }
    } else if ((float)fabs(m[0]) < EPS) {
    flat:
        t = (float)atan(-(m[2] / m[1]));
        cosY = (float)cos(t);
        if ((float)fabs(cosY) < EPS) {
            sinY = (float)sin(t);
            *sx = m[2] / sinY;
            u = (float)atan(m[5] / (sinY * m[4]));
        } else {
            *sx = -(m[1] / cosY);
            u = (float)atan(-(m[6] / (cosY * m[4])));
        }
        sinX = (float)sin(u);
        cosX = (float)cos(u);
        if ((float)fabs(m[0]) < EPS)
            sinY = (float)sin(t);
        if ((float)fabs(cosX) < EPS) {
            if ((float)fabs(m[5]) > EPS && (float)fabs(sinY) > EPS)
                *sy = -(m[5] / (sinX * sinY));
            else
                *sy = -(m[6] / (sinX * cosY));
        } else {
            *sy = m[4] / cosX;
        }
        if ((float)fabs(sinX) > EPS)
            *sz = m[8] / sinX;
        else if ((float)fabs(sinY) > EPS)
            *sz = m[9] / (cosX * sinY);
        else
            *sz = m[10] / (cosX * cosY);
    } else {
        t = (float)atan(-(m[1] / m[0]));
        cosZ = (float)cos(t);
        sinZ = (float)sin(t);
        float tanY = -(sinZ * m[2] / m[1]);
        u = (float)atan(tanY);
        cosY = (float)cos(u);
        sinY = (float)sin(u);
        t = tanY * cosZ;
        u = (float)atan((t * m[10] + m[8]) / (sinZ * m[10] / cosY));
        cosX = (float)cos(u);
        sinX = (float)sin(u);

        if ((float)fabs(sinY) > EPS)
            *sx = m[2] / sinY;
        else if ((float)fabs(q = cosZ * cosY) > EPS)
            *sx = m[0] / q;
        else if ((float)fabs(q = -(sinZ * cosY)) > EPS)
            *sx = m[1] / q;
        else
            *sx = 1.0f;

        if ((float)fabs(q = sinX * cosY) > EPS)
            *sy = -(m[6] / q);
        else if ((float)fabs(q = cosZ * sinX * sinY + sinZ * cosX) > EPS)
            *sy = m[4] / q;
        else if ((float)fabs(q = cosZ * cosX - sinZ * sinX * sinY) > EPS)
            *sy = m[5] / q;
        else
            *sy = 1.0f;

        if ((float)fabs(q = cosX * cosY) > EPS)
            *sz = m[10] / q;
        else if ((float)fabs(q = sinZ * sinX - cosZ * cosX * sinY) > EPS)
            *sz = m[8] / q;
        else if ((float)fabs(q = sinZ * cosX * sinY + cosZ * sinX) > EPS)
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
