// logs.dll: scalar times vector.
#include "../c_vector3.h"

// FUNCTION: LOGS 0x1002e470
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}
