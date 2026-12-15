// pdcs.dll - 3D vector.
#ifndef PDCS_VECTOR_H
#define PDCS_VECTOR_H

// SIZE 0xc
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

// A free function, not a member: as a member VC6 orders the stack slots
// differently in PDCS_driver::Vf027.
inline S_vector &operator+=(S_vector &a, S_vector b)
{
    a.x += b.x;
    a.y += b.y;
    a.z += b.z;
    return a;
}

#endif
