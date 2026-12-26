// pd3d8.dll - small I3D_obj virtual methods and Vf011 sub-handlers.

#include "driver.h"

// FUNCTION: PD3D8 0x1000b880
unsigned int I3D_obj::Vf007(int *out, int useAlt)
{
    int idx = (useAlt && g_10035d2c && m_meshes[1]) ? 1 : 0;
    if (!m_meshes[idx])
        return 0;
    if (out)
        *out = m_meshes[idx]->m_08;
    return m_meshes[idx]->m_numBlocks;
}

// FUNCTION: PD3D8 0x1000bed0
unsigned int I3D_obj::Vf005(int useAlt)
{
    int idx = (useAlt && g_10035d2c && m_meshes[1]) ? 1 : 0;
    if (!m_meshes[idx])
        return 0;
    return m_meshes[idx]->m_numBlocks;
}

// FUNCTION: PD3D8 0x1000bf10
unsigned int I3D_obj::Vf006(int blockIdx)
{
    return m_meshes[0]->m_blocks[blockIdx].m_08;
}

// STUB: PD3D8 0x1000d7c0 eax/ecx register choice on LOD 2 access
void I3D_obj::Sub_1000d7c0(int *out)
{
    if (m_28)
        out[0] = m_28->m_0c;
    else
        out[0] = 0;
    out[1] = out[2] = 0;
    if (m_lodType == 1) {
        PD8_lodGroup *lg = m_18;
        if (lg->m_count > 1) {
            if (lg->m_objs[1]->m_28)
                out[1] = lg->m_objs[1]->m_28->m_0c;
            if (lg->m_count > 2) {
                if (lg->m_objs[2]->m_28)
                    out[2] = lg->m_objs[2]->m_28->m_0c;
            }
        }
    }
}

// STUB: PD3D8 0x1000d830 eax/ecx/edx register choice in switch cases
void I3D_obj::Sub_1000d830(int level, const int *val)
{
    switch (level) {
    case 0:
        if (m_28)
            m_28->m_0c = *val;
        break;
    case 1:
        if (m_lodType == 1 && m_18->m_count >= 2 && m_18->m_objs[1]->m_28)
            m_18->m_objs[1]->m_28->m_0c = *val;
        break;
    case 2:
        if (m_lodType == 1 && m_18->m_count >= 3 && m_18->m_objs[2]->m_28)
            m_18->m_objs[2]->m_28->m_0c = *val;
        break;
    }
}

// FUNCTION: PD3D8 0x1000e2d0
void I3D_obj::Sub_1000e2d0(int on)
{
    if (on)
        m_objFlags |= 0x100;
    else
        m_objFlags &= ~0x100;
}

// FUNCTION: PD3D8 0x1000e300
void I3D_obj::Sub_1000e300(const float *val)
{
    m_28->m_14 = *val * 0.01f;
    m_28->m_flags |= 5;
}

// FUNCTION: PD3D8 0x1000e320
void I3D_obj::Sub_1000e320(const float *val)
{
    m_28->m_18 = *val * 0.01f;
    m_28->m_14 = (m_28->m_14 > 0.0f) ? m_28->m_14 : 0.0f;
    m_28->m_flags |= 5;
}

// FUNCTION: PD3D8 0x1000e370
void I3D_obj::Sub_1000e370(const unsigned long *val)
{
    if ((m_objFlags & 0x0f000000) == 0x02000000)
        m_28->m_08 = 0xff;
    m_objFlags &= 0xf0ffffff;
    m_objFlags |= (*val & 0xf) << 24;
}

// FUNCTION: PD3D8 0x1000e3b0
void I3D_obj::Sub_1000e3b0(const unsigned long *val)
{
    m_objFlags &= 0xff3fffff;
    m_objFlags |= (*val & 3) << 22;
    COM_SPO_UpdateOccludingDesign(this);
}

// FUNCTION: PD3D8 0x1000e750
void I3D_obj::Sub_1000e750(const PD8_setTexMsg *msg)
{
    PD8_mesh *mesh = (msg->m_useAlt && m_meshes[1]) ? m_meshes[1] : m_meshes[0];
    if (msg->m_block < mesh->m_numBlocks) {
        I3D_material *mat = mesh->m_blocks[msg->m_block].m_mat;
        if (mat->m_tex != 0 && mat->m_tex != -1)
            g_driver->TEX_Release(mat->m_tex);
        mat->m_tex = msg->m_tex;
    }
}

// FUNCTION: PD3D8 0x1000f730
void I3D_obj::Vf000()
{
    PD8_frame *frame = m_08->m_frame;
    frame->UpdateMatrix();
    g_driver->Vf076(&frame->m_worldMat);
    PD8_mesh *mesh = m_meshes[0];
    for (unsigned int i = 0; i < mesh->m_numBlocks; i++)
        Vf001(i, 0);
}

// FUNCTION: PD3D8 0x1000f780
void I3D_obj::Vf002(int blockIdx, const int *uv)
{
    if (!m_meshes[0])
        return;
    PD8_meshBlock *blk = &m_meshes[0]->m_blocks[blockIdx];
    if (uv) {
        if (!blk->m_10)
            blk->m_10 = (int *)HeapAlloc(g_heap, 0, 8);
        struct S_pair { int a, b; };
        *(S_pair *)blk->m_10 = *(const S_pair *)uv;
    } else {
        if (blk->m_10) {
            HeapFree(g_heap, 0, blk->m_10);
            blk->m_10 = NULL;
        }
    }
}

// FUNCTION: PD3D8 0x100124f0
unsigned short I3D_obj::Vf012(unsigned short blockIdx, void **out)
{
    *out = m_meshes[0]->m_blocks[blockIdx].m_58;
    return (unsigned short)m_meshes[0]->m_blocks[blockIdx].m_08;
}

// FUNCTION: PD3D8 0x10012530
unsigned short I3D_obj::Vf013(unsigned short blockIdx, void **out)
{
    *out = m_meshes[0]->m_blocks[blockIdx].m_44;
    return (unsigned short)m_meshes[0]->m_blocks[blockIdx].m_0c;
}

// FUNCTION: PD3D8 0x10012570
unsigned short I3D_obj::Vf014(unsigned short blockIdx, void **out, unsigned short *out2)
{
    *out = m_meshes[0]->m_blocks[blockIdx].m_50;
    *out2 = m_meshes[0]->m_blocks[blockIdx].m_28;
    return (unsigned short)m_meshes[0]->m_blocks[blockIdx].m_0c;
}
