// logs.dll: camera direction/up from angles.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
    c_Vector3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};

class c_Matrix {
public:
    float m[16];

    // rotation (Euler angles, radians), scale and translation
    __forceinline void Euler(float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
    {
        float cx = (float)cos(rx);
        float cy = (float)cos(ry);
        float cz = (float)cos(rz);
        float nx = (float)sin(rx);
        float ny = (float)sin(ry);
        float nz = (float)sin(rz);
        m[0] = cz * cy * sx;
        m[1] = -nz * cy * sx;
        m[2] = ny * sx;
        m[3] = 0;
        m[4] = (ny * nx * cz + nz * cx) * sy;
        float t = nz * ny;
        m[5] = cz * cx * sy - nx * sy * t;
        m[6] = -nx * cy * sy;
        m[7] = 0;
        m[8] = nz * nx * sz - ny * cz * cx * sz;
        m[9] = (cx * t + nx * cz) * sz;
        m[10] = cy * cx * sz;
        m[11] = 0;
        m[12] = px;
        m[13] = py;
        m[14] = pz;
        m[15] = 1.0f;
    }
};

struct I3D_CameraProp {
    int _00[9];
    c_Vector3 m_dir;            // +0x24
    c_Vector3 m_up;             // +0x30
};

c_Vector3 LOG_10012a70(const c_Vector3 &v, const c_Matrix &m); // 0x10012a70
void LOG_100dcb50(c_Vector3 *ang, c_Matrix *m); // 0x100dcb50

inline c_Vector3 VAdd(const c_Vector3 &a, float x, float y, float z)
{
    return c_Vector3(a.x + x, a.y + y, a.z + z);
}

// STUB: LOGS 0x101398d0 extra saved register in the inlined Euler matrix
void COM_I3DCamera_DirUp_From_RXYZ(I3D_CameraProp *cam, float rx, float roll, float rz)
{
    c_Matrix m;
    m.Euler(rx, 0.0f, -rz, 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
    // the original really adds 0.0f (a -0.0f component becomes +0.0f); volatile keeps the adds
    volatile float z0 = 0.0f;
    c_Vector3 zero(z0, z0, z0);
    cam->m_dir = VAdd(zero, m.m[4], m.m[5], m.m[6]);
    cam->m_up = VAdd(zero, m.m[8], m.m[9], m.m[10]);
    if ((float)fabs(roll) > 0.001f) {
        c_Vector3 a = c_Vector3(roll * cam->m_dir.x, roll * cam->m_dir.y, roll * cam->m_dir.z);
        LOG_100dcb50(&a, &m);
        cam->m_up = LOG_10012a70(cam->m_up, m);
    }
}
