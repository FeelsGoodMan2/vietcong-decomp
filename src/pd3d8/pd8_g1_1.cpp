// pd3d8.dll - small math, frame, and light-list helper functions.

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

// FUNCTION: PD3D8 0x100013b0
int PD8_Free(void *p)
{
    free(p);
    return 0;
}

// STUB: PD3D8 0x10001850 eax/ecx register choice in list loop
int PD8_item::Vf10001850(int a)
{
    if (m_flags & 8) {
        PD8_link *cur = m_keys;
        if (!cur)
            return 0;

        if (cur->m_item == (void *)a) {
            PD8_link *del = cur;
            m_keys = cur->m_next;
            if (del)
                HeapFree(g_heap, 0, del);
            return 0;
        }

        PD8_link *prev = cur;
        cur = prev->m_next;
        while (cur) {
            if (cur->m_item == (void *)a) {
                PD8_link *del = prev->m_next;
                prev->m_next = del->m_next;
                if (del)
                    HeapFree(g_heap, 0, del);
                return 0;
            }
            prev = cur;
            cur = prev->m_next;
        }
        return 0;
    }
    return a;
}

// FUNCTION: PD3D8 0x10002910
void PD8_list::DisableLights(int setAmbient)
{
    for (int i = 0; i < m_0c; i++) {
        PD8_item *item = ((PD8_item **)m_14)[i];
        if (item->m_flags & 1) {
            g_d3dDevice->LightEnable(item->m_id, FALSE);
            ((PD8_item **)m_14)[i]->m_flags &= ~1;
        }
    }
    g_d3dDevice->LightEnable(0, FALSE);
    if (setAmbient)
        g_d3dDevice->SetRenderState(D3DRS_AMBIENT, 0xff000000);
}

// FUNCTION: PD3D8 0x100032e0
S_vector PD8_GetMatPos(const D3DMATRIX *m)
{
    S_vector v;
    if (!m) {
        memset(&v, 0, sizeof(v));
        return v;
    }
    float inv = 1.0f / m->m[3][3];
    v.x = m->m[3][0] * inv;
    v.y = m->m[3][1] * inv;
    v.z = m->m[3][2] * inv;
    return v;
}

// FUNCTION: PD3D8 0x10003360
int PD8_list::ResetLights()
{
    PD8_item *p;
    for (p = (PD8_item *)m_first; p; p = p->m_next) {
        g_d3dDevice->LightEnable(p->m_id, FALSE);
        p->m_flags &= ~1;
        p->m_flags |= 4;
    }
    for (p = (PD8_item *)m_second; p; p = p->m_next) {
        g_d3dDevice->LightEnable(p->m_id, FALSE);
        p->m_flags &= ~1;
        p->m_flags |= 4;
    }
    return 0;
}

// STUB: PD3D8 0x10004170 fld/fmul operand order in inner loop
D3DMATRIX PD8_MatMul(D3DMATRIX a, D3DMATRIX b)
{
    D3DMATRIX r;
    memset(&r, 0, sizeof(r));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                r.m[i][j] += b.m[i][k] * a.m[k][j];
    return r;
}

// FUNCTION: PD3D8 0x100041e0
int PD8_frame::HasFlag4()
{
    if (m_flags & 4)
        return 1;
    if (m_parent)
        return m_parent->HasFlag4();
    return 0;
}

// FUNCTION: PD3D8 0x10008120
S_vector S_vector::operator-(S_vector v) const
{
    S_vector r;
    r.x = x - v.x;
    r.y = y - v.y;
    r.z = z - v.z;
    return r;
}

// FUNCTION: PD3D8 0x100083a0
float S_vector::Dot(S_vector v) const
{
    return x * v.x + y * v.y + z * v.z;
}

// FUNCTION: PD3D8 0x100083c0
S_vector S_vector::Cross(S_vector v) const
{
    S_vector r;
    r.x = y * v.z - z * v.y;
    r.y = z * v.x - x * v.z;
    r.z = x * v.y - y * v.x;
    return r;
}

// FUNCTION: PD3D8 0x10008420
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

// FUNCTION: PD3D8 0x10011ea0
int PD8_frame::HasFlag8()
{
    if (m_flags & 8)
        return 1;
    if (m_parent)
        return m_parent->HasFlag8();
    return 0;
}
