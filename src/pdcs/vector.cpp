// pdcs.dll - 3D vector helpers (out-of-line copies).

#include <math.h>

class S_vector {
public:
    float x, y, z;

    S_vector() {}
    S_vector(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

    S_vector operator-(S_vector v) const;
    float Dot(S_vector v) const;
    S_vector Cross(S_vector v) const;
    void Normalize();
};

// FUNCTION: PDCS 0x100020b0
S_vector S_vector::operator-(S_vector v) const
{
    S_vector r;
    r.x = x - v.x;
    r.y = y - v.y;
    r.z = z - v.z;
    return r;
}

// FUNCTION: PDCS 0x10002100
float S_vector::Dot(S_vector v) const
{
    return x * v.x + y * v.y + z * v.z;
}

// FUNCTION: PDCS 0x10002120
S_vector S_vector::Cross(S_vector v) const
{
    S_vector r;
    r.x = y * v.z - z * v.y;
    r.y = z * v.x - x * v.z;
    r.z = x * v.y - y * v.x;
    return r;
}

// FUNCTION: PDCS 0x10002180
void S_vector::Normalize()
{
    float len = (float)sqrt(x * x + y * y + z * z);
    if (len > 0.0f) {
        float inv = 1.0f / len;
        x *= inv;
        y *= inv;
        z *= inv;
    }
}
