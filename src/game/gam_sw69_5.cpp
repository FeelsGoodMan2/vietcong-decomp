// Swarm 69, part 5: direction and speed dependent movement animation.
#include <math.h>

class c_Vector3 {
public:
    float x, y, z;
};
__declspec(dllimport) float COM_hlp_SetZero2Pi(float a);
__declspec(dllimport) float COM_hlp_GetAnglesDiff(float a, float b);

static __forceinline int GetAnimStance(unsigned int anim, int &stance, int &weap)
{
    switch (anim) {
    case 0xc8:
    case 0xc9:
    case 0xcb:
    case 0x168:
    case 0x169:
    case 0x16a:
    case 0x16b:
        stance = 1;
        break;
    case 0x190:
    case 0x1c2:
        stance = 2;
        break;
    case 0xfa:
    case 0x14a:
    case 0x14b:
    case 0x14c:
    case 0x14d:
        stance = 1;
        weap = 1;
        break;
    case 0x32:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
        weap = 1;
        break;
    case 0x0:
    case 0x1:
    case 0xa0:
    case 0xa1:
    case 0xa2:
    case 0xa3:
        break;
    default:
        return 0;
    }
    return 1;
}

// FUNCTION: GAME 0x10172d00
unsigned int GAM_MoveDirAnim(unsigned int anim, float speed, float heading, c_Vector3 *dirv)
{
    int weap = 0;
    int stance = 0;
    if (!GetAnimStance(anim, stance, weap))
        return anim;
    float moveAng = COM_hlp_SetZero2Pi((float)atan2(dirv->x, dirv->y));
    heading = COM_hlp_SetZero2Pi(heading);
    float diff = COM_hlp_GetAnglesDiff(heading, moveAng);
    float ad = (float)fabs(diff);
    unsigned int dir;
    if (ad < 0.785398185f)
        dir = 0;
    else if (ad > 2.3561945f)
        dir = 1;
    else if (diff < 0.0f)
        dir = 2;
    else
        dir = 3;
    int slow;
    unsigned int res = anim;
    switch (stance) {
    case 0:
        slow = speed < 2.2f;
        if (weap) {
            switch (dir) {
            case 0: res = slow ? 0x78 : 0x66; break;
            case 1: res = slow ? 0x79 : 0x67; break;
            case 2: res = slow ? 0x80 : 0x6c; break;
            case 3: res = slow ? 0x149 : 0x6d; break;
            }
        } else {
            switch (dir) {
            case 0: res = slow ? 0x96 : 0x66; break;
            case 1: res = slow ? 0x97 : 0x67; break;
            case 2: res = slow ? 0x98 : 0x6c; break;
            case 3: res = slow ? 0x99 : 0x6d; break;
            }
        }
        break;
    case 1:
        slow = speed < 1.5f;
        if (weap) {
            switch (dir) {
            case 0: res = slow ? 0x140 : 0x15e; break;
            case 1: res = slow ? 0x141 : 0x15f; break;
            case 2: res = slow ? 0x148 : 0x160; break;
            case 3: res = slow ? 0x149 : 0x161; break;
            }
        } else {
            switch (dir) {
            case 0: res = slow ? 0x154 : 0x15e; break;
            case 1: res = slow ? 0x155 : 0x15f; break;
            case 2: res = slow ? 0x156 : 0x160; break;
            case 3: res = slow ? 0x157 : 0x161; break;
            }
        }
        break;
    case 2:
        slow = speed < 0.5f;
        switch (dir) {
        case 0: res = slow ? 0x1f4 : 0x208; break;
        case 1: res = 0x1f5; break;
        case 2: res = slow ? 0x1f6 : 0x20a; break;
        case 3: res = slow ? 0x1f7 : 0x20b; break;
        }
        break;
    }
    return res;
}
