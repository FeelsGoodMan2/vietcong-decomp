// pdcs.dll - 4x4 matrix and the camera helpers inlined into PDCS_driver::Vf027.
#ifndef PDCS_MATRIX_H
#define PDCS_MATRIX_H

#include <string.h>
#include <math.h>
#include "vector.h"

// Row-major, row vectors (D3D convention).
// SIZE 0x40
struct S_matrix {
    float m[4][4];
};

inline S_matrix IdentityMatrix()
{
    S_matrix m;
    memset(&m, 0, sizeof(m));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    return m;
}

// Left-handed look-at view matrix. The explicit copies of at and up are
// needed to reproduce the original stack layout.
inline S_matrix LookAt(const S_vector &eye, const S_vector &at, const S_vector &up)
{
    S_matrix m = IdentityMatrix();
    S_vector x, y, z;
    z = S_vector(at) - eye;
    z.Normalize();
    x = S_vector(up).Cross(z);
    y = z.Cross(x);
    x.Normalize();
    y.Normalize();
    m.m[0][0] = x.x;
    m.m[1][0] = x.y;
    m.m[2][0] = x.z;
    m.m[0][1] = y.x;
    m.m[1][1] = y.y;
    m.m[2][1] = y.z;
    m.m[0][2] = z.x;
    m.m[1][2] = z.y;
    m.m[2][2] = z.z;
    m.m[3][0] = -(x.z * eye.z + x.y * eye.y + x.x * eye.x);
    float dy = y.Dot(eye);
    m.m[3][1] = -dy;
    m.m[3][2] = -z.Dot(eye);
    return m;
}

// Left-handed perspective projection; fov is the vertical field of view.
inline S_matrix Perspective(float fov, float aspect, float zn, float zf)
{
    S_matrix m;
    memset(&m, 0, sizeof(m));
    float h = 1.0f / (float)tan(fov * 0.5f);
    float q = zf / (zf - zn);
    m.m[0][0] = h / aspect;
    m.m[1][1] = h;
    m.m[2][2] = q;
    m.m[2][3] = 1.0f;
    m.m[3][2] = -q * zn;
    return m;
}

inline S_matrix operator*(const S_matrix &a, const S_matrix &b)
{
    S_matrix r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b.m[k][j] * a.m[i][k];
    return r;
}

#endif
