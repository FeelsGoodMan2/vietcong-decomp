// The 3D vector of the game, shared by all files that need only its data.
// The empty constructor is part of the original: leaving it out changes how locals and returned vectors are built.
// It has no copy constructor and no assignment operator: adding either breaks over 200 matching functions.
#ifndef C_VECTOR3_H
#define C_VECTOR3_H

class c_Vector3
{
public:
    float x, y, z;
    c_Vector3() {}
};

#endif
