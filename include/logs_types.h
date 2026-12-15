// Layouts of engine (logs.dll) types shared by the modules. Hand-written:
// only what the decompiled code needs so far.
#ifndef VC_LOGS_TYPES_H
#define VC_LOGS_TYPES_H

#include <math.h>

// SIZE 0xc
class c_Vector3 {
public:
    float x;                        // +0x00
    float y;                        // +0x04
    float z;                        // +0x08

    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }

    c_Vector3 operator-(c_Vector3 v) const
    {
        c_Vector3 r;
        r.x = x - v.x;
        r.y = y - v.y;
        r.z = z - v.z;
        return r;
    }

    void operator+=(c_Vector3 v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
    }

    void operator-=(c_Vector3 v)
    {
        x -= v.x;
        y -= v.y;
        z -= v.z;
    }

    c_Vector3 operator+(c_Vector3 v) const
    {
        c_Vector3 r;
        r.x = x + v.x;
        r.y = y + v.y;
        r.z = z + v.z;
        return r;
    }

    c_Vector3 operator*(float f) const
    {
        c_Vector3 r;
        r.x = x * f;
        r.y = y * f;
        r.z = z * f;
        return r;
    }

    float Length() const { return (float)sqrt(x * x + y * y + z * z); }
};

// Sound area (only the fields used so far).
struct s_COM_sarea {
    unsigned long m_flags;          // +0x00
    unsigned char _04[0x2c];
    float m_30;                     // +0x30
};

struct s_sphere {
    c_Vector3 pos;                  // +0x00
    float radius;                   // +0x0c
};

class c_ske_skelet;
class c_ISKE_COL;

// Skinned model instance (only the fields used so far).
class c_ISKE {
public:
    c_ske_skelet *m_skelet;         // +0x00
    unsigned char _04[0x3c];
    c_ISKE_COL *m_col;              // +0x40
    unsigned char _44[0x74];
    unsigned int m_numAttHeads;     // +0xb8
};

#endif
