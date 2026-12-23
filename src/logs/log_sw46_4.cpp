// logs.dll: scalar times vector.
class c_Vector3 {
public:
    float x, y, z;

    c_Vector3() {}
};

// FUNCTION: LOGS 0x1002e470
c_Vector3 LOG_1002e470(float k, const c_Vector3 &a)
{
    c_Vector3 r;
    r.x = k * a.x;
    r.y = k * a.y;
    r.z = k * a.z;
    return r;
}
