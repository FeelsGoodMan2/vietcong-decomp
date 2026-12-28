// logs.dll: rotation (Euler angles) and translation matrix.
#include <math.h>

class c_Matrix {
public:
    float m[16];
};

// FUNCTION: LOGS 0x10010030
void LOG_10010030(c_Matrix *m, float rx, float ry, float rz, float px, float py, float pz)
{
    m->m[3] = 0;
    m->m[7] = 0;
    m->m[11] = 0;
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float nx = (float)sin(rx);
    float ny = (float)sin(ry);
    float nz = (float)sin(rz);
    m->m[0] = cz * cy;
    float w = ry;
    m->m[1] = -(nz * cy);
    m->m[2] = ny;
    m->m[4] = ny * nx * cz + nz * cx;
    float t = nz * ny;
    m->m[5] = cz * cx - t * nx;
    m->m[6] = -(nx * cy);
    m->m[8] = nz * nx - ny * cz * cx;
    float v = t * cx + nx * cz;
    m->m[9] = v;
    m->m[10] = cy * cx;
    m->m[12] = px;
    m->m[13] = py;
    m->m[14] = pz;
    m->m[15] = 1.0f;
}
