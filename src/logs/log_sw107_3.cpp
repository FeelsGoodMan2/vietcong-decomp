// logs.dll: rotation of a c_POS around a point.
#include <string.h>
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    void Normalize(); // 0x10012990
};

class c_Vec3 {
public:
    float x, y, z;
    c_Vec3 operator-(c_Vec3 b); // 0x10010ec0
    c_Vec3 Cross(c_Vec3 b); // 0x10012930
};

class c_Matrix {
public:
    float m[4][4];
};

class c_LogMat4 : public c_Matrix {
public:
    c_LogMat4() {}
    c_LogMat4 Mult(const c_Matrix &b); // 0x100129e0
};

class c_POS {
public:
    c_Matrix GetMatrix(); // 0x100087b0
};

class c_LogNode {
public:
    void SetPos(float x, float y, float z); // 0x10012b20
    void SetRot(float x, float y, float z); // 0x10012b50
};

c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70
// rotation by the euler angles around the point
void LOG_100dccb0(c_Vector3 *center, c_Vector3 *ang, c_Matrix *m); // 0x100dccb0
// matrix from a direction and an up vector
void LOG_100dcef0(c_Vector3 *dir, c_Vector3 *up, c_Matrix *m); // 0x100dcef0
void LOG_1000f570(c_Matrix *m, float *rx, float *ry, float *rz, float *sx, float *sy, float *sz, float *px, float *py, float *pz); // 0x1000f570

inline c_Vec3 V_Xform(const c_Vec3 &v, const c_Matrix &m)
{
    float w = 1.0f / (m.m[2][3] * v.z + m.m[0][3] * v.x + m.m[1][3] * v.y + m.m[3][3]);
    c_Vec3 r;
    r.x = (m.m[2][0] * v.z + m.m[1][0] * v.y + v.x * m.m[0][0] + m.m[3][0]) * w;
    r.y = (m.m[2][1] * v.z + m.m[0][1] * v.x + m.m[1][1] * v.y + m.m[3][1]) * w;
    r.z = (m.m[2][2] * v.z + m.m[0][2] * v.x + m.m[1][2] * v.y + m.m[3][2]) * w;
    return r;
}

inline c_LogMat4 MAT_MultIn(const c_LogMat4 &a, const c_Matrix &b)
{
    c_LogMat4 r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += a.m[i][k] * b.m[k][j];
    return r;
}

// STUB: LOGS 0x100122a0 frame and stack slot order of the transforms
void COM_POS_RotateAroundPoint(c_POS *pos, c_Vector3 *center, c_Vector3 *ang)
{
    c_Vec3 p, dir, up;
    p.x = 0.0f;
    p.y = 0.0f;
    p.z = 0.0f;
    dir.x = 0.0f;
    dir.y = 1.0f;
    dir.z = 0.0f;
    up.x = 0.0f;
    up.y = 0.0f;
    up.z = 1.0f;
    c_Matrix m;
    m = pos->GetMatrix();
    p = V_Xform(p, m);
    dir = V_Xform(dir, m);
    up = V_Xform(up, m);

    c_LogMat4 rot;
    memset(&rot, 0, sizeof(rot));
    rot.m[0][0] = 1.0f;
    rot.m[1][1] = 1.0f;
    rot.m[2][2] = 1.0f;
    rot.m[3][3] = 1.0f;
    if (ang->x != 0.0f) {
        c_Vector3 a;
        a.x = ang->x;
        a.y = 0.0f;
        a.z = 0.0f;
        LOG_100dccb0(center, &a, &m);
        rot = MAT_MultIn(rot, m);
    }
    if (ang->y != 0.0f) {
        c_Vector3 a;
        a.x = 0.0f;
        a.y = ang->y;
        a.z = 0.0f;
        LOG_100dccb0(center, &a, &m);
        rot = rot.Mult(m);
    }
    if (ang->z != 0.0f) {
        c_Vector3 a;
        a.x = 0.0f;
        a.y = 0.0f;
        a.z = ang->z;
        LOG_100dccb0(center, &a, &m);
        rot = rot.Mult(m);
    }

    *(c_Vector3 *)&p = LOG_10012a70(*(c_Vector3 *)&p, rot);
    *(c_Vector3 *)&dir = LOG_10012a70(*(c_Vector3 *)&dir, rot);
    *(c_Vector3 *)&up = LOG_10012a70(*(c_Vector3 *)&up, rot);
    dir = dir - p;
    up = up - p;
    up = dir.Cross(up).Cross(dir);
    ((c_Vector3 *)&dir)->Normalize();
    ((c_Vector3 *)&up)->Normalize();
    LOG_100dcef0((c_Vector3 *)&dir, (c_Vector3 *)&up, &m);

    float rx, ry, rz, sx, sy, sz, px, py, pz;
    LOG_1000f570(&m, &rx, &ry, &rz, &sx, &sy, &sz, &px, &py, &pz);
    ((c_LogNode *)pos)->SetPos(p.x, p.y, p.z);
    ((c_LogNode *)pos)->SetRot(rx, ry, rz);
}
