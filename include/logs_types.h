// Layouts of engine (logs.dll) types shared by the modules. Hand-written:
// only what the decompiled code needs so far.
#ifndef VC_LOGS_TYPES_H
#define VC_LOGS_TYPES_H

// SIZE 0xc
class c_Vector3 {
public:
    float x;                        // +0x00
    float y;                        // +0x04
    float z;                        // +0x08

    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

#endif
