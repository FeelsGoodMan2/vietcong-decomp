// pd3d8.dll - small render-state helpers and PD8_item / PD8_list light management.

#include <math.h>
#include <string.h>
#include "driver.h"

// FUNCTION: PD3D8 0x10012310
void PD8_meshBlock::ReleaseBuffers()
{
    if (m_vb) {
        m_vb->Release();
        m_vb = NULL;
    }
    if (m_ib) {
        m_ib->Release();
        m_ib = NULL;
    }
}

// FUNCTION: PD3D8 0x10015630
void PD8_SetFogColor(DWORD color)
{
    g_d3dDevice->SetRenderState(D3DRS_FOGCOLOR, color);
}

// FUNCTION: PD3D8 0x10015650
void PD8_SetFogStart(DWORD start)
{
    g_d3dDevice->SetRenderState(D3DRS_FOGSTART, start);
}

// FUNCTION: PD3D8 0x10015670
void PD8_SetFogEnd(DWORD end)
{
    g_d3dDevice->SetRenderState(D3DRS_FOGEND, end);
}

// FUNCTION: PD3D8 0x10015690
void PD8_SetCullMode(DWORD mode)
{
    if (g_cullMode != mode) {
        g_cullMode = mode;
        g_d3dDevice->SetRenderState(D3DRS_CULLMODE, mode);
    }
}

// FUNCTION: PD3D8 0x100013c0
PD8_item::PD8_item(int id, PD8_itemParams *params, unsigned long flags)
{
    if (!params) {
        memset(this, 0, sizeof(PD8_item));
        return;
    }
    m_8c = 0;
    m_keys = NULL;
    m_id = id;
    if (flags & 2) {
        m_params = params;
    } else {
        m_params = new PD8_itemParams;
        *m_params = *params;
    }
    m_params->m_item = this;
    m_flags = flags;
    Update();
    m_next = NULL;
    m_prev = NULL;
    g_d3dDevice->LightEnable(m_id, FALSE);
    m_flags &= ~1;
}

// STUB: PD3D8 0x10001470 float operand order in partial sphere intersection
int PD8_item::CalcInfluence(const PD8_sphere *sph)
{
    S_vector p = sph->m_pos;
    float dx = m_spherePos.x - p.x;
    float dy = m_spherePos.y - p.y;
    float dz = m_spherePos.z - p.z;
    float d2 = dx * dx + dy * dy + dz * dz;
    float rsum = sph->m_rad;
    rsum += m_sphereRad;
    if (d2 >= rsum * rsum)
        return 0;

    float rdiff = m_sphereRad - sph->m_rad;
    if (d2 <= rdiff * rdiff) {
        float rmin = (m_sphereRad < sph->m_rad) ? m_sphereRad : sph->m_rad;
        m_80 = rmin * rmin * rmin * 4.0f;
        float att = 1.0f / (m_light.Attenuation0 + (float)sqrt(d2) * m_light.Attenuation1 + d2 * m_light.Attenuation2);
        float cr = (m_light.Ambient.r + m_light.Diffuse.r) * att;
        float cg = (m_light.Ambient.g + m_light.Diffuse.g) * att;
        float cb = (m_light.Ambient.b + m_light.Diffuse.b) * att;
        m_84 = cr * cr + cg * cg + cb * cb;
        return 1;
    }

    float d = (float)sqrt(d2);
    float numerator = d2 + sph->m_rad * sph->m_rad;
    numerator -= m_sphereRad * m_sphereRad;
    float x = numerator / (d + d);
    float h1 = sph->m_rad - x;
    float h2 = x + m_sphereRad - d;
    float a = h1 * h1 * (sph->m_rad * 3.0f - h1);
    float b = h2 * h2 * (m_sphereRad * 3.0f - h2);
    m_84 = 0.0f;
    m_80 = a + b;
    return 1;
}

// STUB: PD3D8 0x10001610 float scheduling and stack slot layout
void PD8_item::Update()
{
    if (m_8c) {
        m_keys = (PD8_link *)COM_SPO_CompileSecListInitialization((s_I3D_obj_seclink_init *)m_8c);
        m_8c = 0;
    }

    S_vector pos;
    if (m_flags & 2) {
        PD8_frame *frame = m_params->m_24;
        frame->UpdateMatrix();
        pos = PD8_GetMatPos(&frame->m_worldMat);
    } else {
        pos = m_params->m_28;
    }

    m_light.Type = (m_params->m_flags & 1) ? 2 : 1;
    m_light.Diffuse.r = m_params->m_00;
    m_light.Diffuse.g = m_params->m_04;
    m_light.Diffuse.b = m_params->m_08;
    m_light.Diffuse.a = 1.0f;
    m_light.Specular.r = 1.0f;
    m_light.Specular.g = 1.0f;
    m_light.Specular.b = 1.0f;
    m_light.Specular.a = 1.0f;
    m_light.Ambient.r = 0.0f;
    m_light.Ambient.g = 0.0f;
    m_light.Ambient.b = 0.0f;
    m_light.Ambient.a = 0.0f;
    m_light.Position.x = pos.x;
    m_light.Position.y = pos.y;
    m_light.Position.z = pos.z;
    m_light.Direction.x = m_params->m_34.x;
    m_light.Direction.y = m_params->m_34.y;
    m_light.Direction.z = m_params->m_34.z;

    if (m_params->m_0c <= 0.0f) {
        m_params->m_0c = 0.001f;
        m_params->m_flags |= 4;
    }

    m_light.Range = m_params->m_0c;
    m_light.Falloff = 1.0f;

    float sum = m_params->m_1c + m_params->m_18;
    if (sum == 0.0f)
        m_light.Attenuation0 = 255.0f;
    else
        m_light.Attenuation0 = 1.0f / sum;

    if (m_params->m_18 != 0.0f && m_params->m_0c != 0.0f)
        m_light.Attenuation1 = -((m_light.Attenuation0 - 1.0f / m_params->m_18) * (1.0f / m_params->m_0c));
    else
        m_light.Attenuation1 = 0.0f;

    m_light.Attenuation2 = 0.0f;

    if (m_light.Type == 2) {
        m_light.Theta = (float)acos(m_params->m_10);
        m_light.Phi = (float)acos(m_params->m_14);
        m_sphereRad = (m_params->m_0c * 0.5f) / (float)cos(m_light.Phi * 0.5f);
        m_spherePos.x = m_light.Direction.x * m_sphereRad + pos.x;
        m_spherePos.y = m_light.Direction.y * m_sphereRad + pos.y;
        m_spherePos.z = m_light.Direction.z * m_sphereRad + pos.z;
    } else {
        m_light.Theta = 0.0f;
        m_light.Phi = 0.0f;
        m_spherePos = pos;
        m_sphereRad = m_params->m_0c;
    }
    m_flags |= 4;
}

// FUNCTION: PD3D8 0x100018c0
PD8_item::~PD8_item()
{
    if (m_flags & 1)
        g_d3dDevice->LightEnable(0, FALSE);

    while (m_8c) {
        PD8_secLinkInit *p = (PD8_secLinkInit *)m_8c;
        m_8c = (int)p->m_next;
        if (p)
            HeapFree(g_heap, 0, p);
    }

    while (m_keys) {
        PD8_link *p = m_keys;
        m_keys = p->m_next;
        if (p)
            HeapFree(g_heap, 0, p);
    }

    m_id = 0;
    if (!(m_flags & 2) && m_params)
        delete m_params;
    m_params = NULL;
    m_flags = 0;
    m_next = NULL;
    m_prev = NULL;
}

// STUB: PD3D8 0x10001b80 original built with /GX unwind frame for new PD8_item
int PD8_list::Add(int id, I3D_obj *obj)
{
    PD8_itemParams *params = (PD8_itemParams *)obj;
    if (params->m_flags & 0x80)
        return 0;

    unsigned int newId = (unsigned int)id;
    if (!newId) {
        newId = 1;
        for (PD8_item *p = (PD8_item *)m_first; p; p = p->m_next) {
            if ((unsigned int)(p->m_id + 1) > newId)
                newId = p->m_id + 1;
        }
    }

    PD8_item *item = new PD8_item(newId, params, (params->m_flags & 0x80000002) | 2);
    item->m_next = (PD8_item *)m_first;
    item->m_prev = NULL;
    if (m_first)
        ((PD8_item *)m_first)->m_prev = item;
    m_first = item;
    return 1;
}

// STUB: PD3D8 0x10001c50 original built with /GX unwind frame for new PD8_item
void *PD8_list::Insert(I3D_obj *obj)
{
    PD8_itemParams *params = (PD8_itemParams *)obj;
    if (!(params->m_flags & 0x80))
        return NULL;

    unsigned int newId = 1;
    PD8_item *p;
    for (p = (PD8_item *)m_first; p; p = p->m_next) {
        if ((unsigned int)(p->m_id + 1) > newId)
            newId = p->m_id + 1;
    }
    for (p = (PD8_item *)m_second; p; p = p->m_next) {
        if ((unsigned int)(p->m_id + 1) > newId)
            newId = p->m_id + 1;
    }

    PD8_item *item = new PD8_item(newId, params, params->m_flags & 0x80000000);
    item->m_next = (PD8_item *)m_second;
    item->m_prev = NULL;
    if (m_second)
        ((PD8_item *)m_second)->m_prev = item;
    m_second = item;
    return item;
}
