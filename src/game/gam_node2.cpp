// game.dll - c_GAM_node users that must not see MarkDirty or the ref8 bodies inline.
#include <windows.h>
#include <logs.h>
#include "gam_obj.h"

class c_GAM_ref8 {
public:
    int Acquire();                                  // 0x100054e0
    void Release();                                 // 0x100054f0
};

class c_GAM_resNode : public c_GAM_node {
public:
    int SetRes(c_GAM_ref8 *r, unsigned int i);      // 0x1000a000

    unsigned char _e4[0x30];
    c_GAM_ref8 *m_res2[9];          // +0x114
};

// FUNCTION: GAME 0x1000a000
int c_GAM_resNode::SetRes(c_GAM_ref8 *r, unsigned int i)
{
    if (i >= 9)
        return 7;
    if (m_res2[i])
        m_res2[i]->Release();
    if (r)
        r->Acquire();
    m_res2[i] = r;
    MarkDirty();
    return 0;
}
