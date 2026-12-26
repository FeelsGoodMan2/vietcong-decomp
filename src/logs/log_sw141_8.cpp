// logs.dll: point times matrix with perspective divide.
class c_Vector3 {
public:
    float x, y, z;
    c_Vector3() {}
};

class c_Matrix {
public:
    float m[16];
};

// FUNCTION: LOGS 0x100146b0
c_Vector3 LOG_100146b0(const c_Matrix &m, const c_Vector3 &v)
{
    c_Vector3 r;
    float w = 1.0f / (m.m[11] * v.z + m.m[3] * v.x + m.m[7] * v.y + m.m[15]);
    r.x = (m.m[8] * v.z + m.m[4] * v.y + m.m[0] * v.x + m.m[12]) * w;
    r.y = (m.m[9] * v.z + m.m[1] * v.x + m.m[5] * v.y + m.m[13]) * w;
    r.z = (m.m[10] * v.z + m.m[2] * v.x + m.m[6] * v.y + m.m[14]) * w;
    return r;
}
