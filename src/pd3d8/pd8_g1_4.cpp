// pd3d8.dll - PD8_list light search, removal, selection, and gt3 rebuild methods.

#include "driver.h"

// STUB: PD3D8 0x10002210 register allocation in sector link filter loop
void PD8_list::CountLights(const PD8_sphere *sph, const PD8_link *sectors, int *outFirst, int *outSecond)
{
    st3box box;
    box.min[0] = sph->m_pos.x - sph->m_rad;
    box.min[1] = sph->m_pos.y - sph->m_rad;
    box.min[2] = sph->m_pos.z - sph->m_rad;
    box.max[0] = sph->m_pos.x + sph->m_rad;
    box.max[1] = sph->m_pos.y + sph->m_rad;
    box.max[2] = sph->m_pos.z + sph->m_rad;

    int n = gt3search(m_lodTable0, &box, (void **)g_lightSearchBuf, 500);
    n += gt3search(m_lodTable1, &box, (void **)&g_lightSearchBuf[n], 500 - n);

    int i;
    for (i = 0; i < n; ) {
        if ((g_lightSearchBuf[i]->m_flags & 0x80000000) || !g_lightSearchBuf[i]->CalcInfluence(sph)) {
            g_lightSearchBuf[i] = g_lightSearchBuf[--n];
        } else {
            i++;
        }
    }

    for (i = 0; i < n; ) {
        PD8_item *item = g_lightSearchBuf[i];
        if (item->m_flags & 8) {
            int found = 0;
            for (const PD8_link *s = sectors; s; s = s->m_next) {
                PD8_link *k = item->m_keys;
                while (k) {
                    if (k->m_item == s->m_item)
                        break;
                    k = k->m_next;
                }
                if (k) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                g_lightSearchBuf[i] = g_lightSearchBuf[--n];
                continue;
            }
        }
        i++;
    }

    *outFirst = 0;
    *outSecond = 0;
    for (i = 0; i < n; i++) {
        if (0 != (g_lightSearchBuf[i]->m_flags & 2))
            (*outFirst)++;
        else
            (*outSecond)++;
    }
}

// STUB: PD3D8 0x10002380 register allocation in sector link filter loop
int PD8_list::GetLights(const PD8_sphere *sph, int onlyFirst, const PD8_link *sectors, PD8_itemParams **outParams, int maxOut)
{
    st3box box;
    box.min[0] = sph->m_pos.x - sph->m_rad;
    box.min[1] = sph->m_pos.y - sph->m_rad;
    box.min[2] = sph->m_pos.z - sph->m_rad;
    box.max[0] = sph->m_pos.x + sph->m_rad;
    box.max[1] = sph->m_pos.y + sph->m_rad;
    box.max[2] = sph->m_pos.z + sph->m_rad;

    int n = gt3search(m_lodTable0, &box, (void **)g_lightSearchBuf, 500);
    if (!onlyFirst)
        n += gt3search(m_lodTable1, &box, (void **)&g_lightSearchBuf[n], 500 - n);

    int i;
    for (i = 0; i < n; ) {
        if ((g_lightSearchBuf[i]->m_flags & 0x80000000) || !g_lightSearchBuf[i]->CalcInfluence(sph)) {
            g_lightSearchBuf[i] = g_lightSearchBuf[--n];
        } else {
            i++;
        }
    }

    for (i = 0; i < n; ) {
        PD8_item *item = g_lightSearchBuf[i];
        if (item->m_flags & 8) {
            int found = 0;
            for (const PD8_link *s = sectors; s; s = s->m_next) {
                PD8_link *k = item->m_keys;
                while (k) {
                    if (k->m_item == s->m_item)
                        break;
                    k = k->m_next;
                }
                if (k) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                g_lightSearchBuf[i] = g_lightSearchBuf[--n];
                continue;
            }
        }
        i++;
    }

    for (i = 0; i < n && i < maxOut; i++)
        outParams[i] = g_lightSearchBuf[i]->m_params;
    return i;
}

// FUNCTION: PD3D8 0x10002500
int PD8_list::Remove(int id)
{
    PD8_itemParams *params = (PD8_itemParams *)id;
    PD8_item *item = params->m_item;
    if (item->m_params != params)
        return 0;
    if (!(item->m_flags & 2))
        return 0;

    if (item->m_next)
        item->m_next->m_prev = item->m_prev;
    if (item->m_prev)
        item->m_prev->m_next = item->m_next;
    else
        m_first = ((PD8_item *)m_first)->m_next;

    if (!m_first)
        m_18 = 1;

    st3box box;
    box.min[0] = item->m_spherePos.x - item->m_sphereRad;
    box.min[1] = item->m_spherePos.y - item->m_sphereRad;
    box.min[2] = item->m_spherePos.z - item->m_sphereRad;
    box.max[0] = item->m_sphereRad + item->m_spherePos.x;
    box.max[1] = item->m_spherePos.y + item->m_sphereRad;
    box.max[2] = item->m_spherePos.z + item->m_sphereRad;
    gt3remove(m_lodTable0, &box, item);

    int i;
    for (i = 0; i < m_10; i++) {
        if (((PD8_item **)m_14)[i] == item) {
            g_d3dDevice->LightEnable(item->m_id, FALSE);
            if (i < m_0c)
                m_0c--;
            m_10--;
            break;
        }
    }
    for (; i < m_10; i++)
        m_14[i] = m_14[i + 1];

    if (item)
        delete item;
    return 1;
}

// FUNCTION: PD3D8 0x10002640
int PD8_list::Vf10002640(int a)
{
    PD8_item *item = (PD8_item *)a;
    if (item->m_flags & 2)
        return 0;

    if (item->m_next)
        item->m_next->m_prev = item->m_prev;
    if (item->m_prev)
        item->m_prev->m_next = item->m_next;
    else
        m_second = ((PD8_item *)m_second)->m_next;

    if (!m_second)
        m_19 = 1;

    st3box box;
    box.min[0] = item->m_spherePos.x - item->m_sphereRad;
    box.min[1] = item->m_spherePos.y - item->m_sphereRad;
    box.min[2] = item->m_spherePos.z - item->m_sphereRad;
    box.max[0] = item->m_sphereRad + item->m_spherePos.x;
    box.max[1] = item->m_sphereRad + item->m_spherePos.y;
    box.max[2] = item->m_sphereRad + item->m_spherePos.z;
    gt3remove(m_lodTable1, &box, item);

    int i;
    for (i = 0; i < m_10; i++) {
        if (((PD8_item **)m_14)[i] == item) {
            g_d3dDevice->LightEnable(item->m_id, FALSE);
            if (i < m_0c)
                m_0c--;
            m_10--;
            break;
        }
    }
    for (; i < m_10; i++)
        m_14[i] = m_14[i + 1];

    if (item)
        delete item;
    return 1;
}

// STUB: PD3D8 0x10002770 register/loop layout
int PD8_list::FindBestLight(PD8_item **items, int count)
{
    int i = 1;
    int best = 0;
    if (count <= i)
        return i;

    PD8_item **p = items + 1;
    PD8_item **bestp = items;
    for (; i < count; ++i, ++p) {
        PD8_item *b = *bestp;
        PD8_item *c = *p;

        if (b->m_flags & 2) {
            if (!(c->m_flags & 2))
                continue;
            if (b->m_80 < c->m_80 ||
                (b->m_80 == c->m_80 && b->m_84 < c->m_84)) {
                best = i;
                bestp = p;
            }
        } else {
            if (c->m_flags & 2)
                return i;
            if (b->m_80 < c->m_80 ||
                (b->m_80 == c->m_80 && b->m_84 < c->m_84)) {
                best = i;
                bestp = p;
            }
        }
    }
    return best;
}

// FUNCTION: PD3D8 0x10002850
void PD8_list::DisableAllLights()
{
    int i;
    for (i = 0; i < m_0c; i++) {
        PD8_item *item = ((PD8_item **)m_14)[i];
        if (item->m_flags & 1) {
            g_d3dDevice->LightEnable(item->m_id, FALSE);
            ((PD8_item **)m_14)[i]->m_flags &= ~1;
        }
    }
    g_d3dDevice->LightEnable(0, FALSE);
    g_d3dDevice->SetRenderState(D3DRS_AMBIENT, 0xff000000);
    for (i = m_0c; i < m_10; i++) {
        PD8_item *item = ((PD8_item **)m_14)[i];
        if (item->m_flags & 1) {
            g_d3dDevice->LightEnable(item->m_id, FALSE);
            ((PD8_item **)m_14)[i]->m_flags &= ~1;
        }
    }
    m_10 = m_0c;
}

// STUB: PD3D8 0x10002990 float-to-int evaluation order for ambient RGB
int PD8_list::Vf10002990()
{
    s_lig_scene_lighting *sl = COM_REN_GetSceneLighting();
    m_ambient = ((((((int)(sl->amb_r * 255.0f) | 0xffffff00) << 8) | ((int)(sl->amb_g * 255.0f) & 0xff)) << 8) | ((int)(sl->amb_b * 255.0f) & 0xff));
    m_light.Diffuse.r = sl->dif_r;
    m_light.Diffuse.g = sl->dif_g;
    m_light.Diffuse.b = sl->dif_b;
    m_light.Direction.x = sl->dir_x;
    m_light.Direction.y = sl->dir_y;
    m_light.Direction.z = sl->dir_z;
    m_8c |= 4;
    return m_8c;
}

// FUNCTION: PD3D8 0x10002f80
void PD8_list::RebuildTable0(st3box *worldBox)
{
    if (m_lodTable0)
        m_lodTable0 = gt3delete(m_lodTable0);
    m_lodTable0 = gt3create(worldBox);
    gt3newtable(m_lodTable0, 1.0f, 0.0f, 27.0f);
    gt3newtable(m_lodTable0, 5.0f, 27.0f, 3375.0f);
    gt3newtable(m_lodTable0, 10.0f, 3375.0f, 27000.0f);
    gt3newtable(m_lodTable0, 50.0f, 27000.0f, 1e20f);
    for (PD8_item *p = (PD8_item *)m_first; p; p = p->m_next) {
        st3box box;
        box.min[0] = p->m_spherePos.x - p->m_sphereRad;
        box.min[1] = p->m_spherePos.y - p->m_sphereRad;
        box.min[2] = p->m_spherePos.z - p->m_sphereRad;
        box.max[0] = p->m_spherePos.x + p->m_sphereRad;
        box.max[1] = p->m_spherePos.y + p->m_sphereRad;
        box.max[2] = p->m_spherePos.z + p->m_sphereRad;
        box.vol = (box.max[2] - box.min[2]) * (box.max[1] - box.min[1]) * (box.max[0] - box.min[0]);
        gt3insert(m_lodTable0, &box, p);
    }
}

// FUNCTION: PD3D8 0x10003090
void PD8_list::RebuildTable1(st3box *worldBox)
{
    if (m_lodTable1)
        m_lodTable1 = gt3delete(m_lodTable1);
    m_lodTable1 = gt3create(worldBox);
    gt3newtable(m_lodTable1, 1.0f, 0.0f, 27.0f);
    gt3newtable(m_lodTable1, 5.0f, 27.0f, 3375.0f);
    gt3newtable(m_lodTable1, 10.0f, 3375.0f, 27000.0f);
    gt3newtable(m_lodTable1, 50.0f, 27000.0f, 1e20f);
    for (PD8_item *p = (PD8_item *)m_second; p; p = p->m_next) {
        st3box box;
        box.min[0] = p->m_spherePos.x - p->m_sphereRad;
        box.min[1] = p->m_spherePos.y - p->m_sphereRad;
        box.min[2] = p->m_spherePos.z - p->m_sphereRad;
        box.max[0] = p->m_sphereRad + p->m_spherePos.x;
        box.max[1] = p->m_spherePos.y + p->m_sphereRad;
        box.max[2] = p->m_spherePos.z + p->m_sphereRad;
        box.vol = (box.max[2] - box.min[2]) * (box.max[1] - box.min[1]) * (box.max[0] - box.min[0]);
        gt3insert(m_lodTable1, &box, p);
    }
}

// FUNCTION: PD3D8 0x100031a0
int PD8_list::Vf100031a0(int a, int b, int c)
{
    static PD8_item sun(0, NULL, 0);
    if (c <= 0)
        return 0;
    sun.m_light = m_light;
    PD8_item **out = (PD8_item **)b;
    out[0] = &sun;
    if (c <= 1)
        return 1;

    const PD8_sphere *sph = (const PD8_sphere *)a;
    st3box box;
    box.min[0] = sph->m_pos.x - sph->m_rad;
    box.min[1] = sph->m_pos.y - sph->m_rad;
    box.min[2] = sph->m_pos.z - sph->m_rad;
    box.max[0] = sph->m_pos.x + sph->m_rad;
    box.max[1] = sph->m_pos.y + sph->m_rad;
    box.max[2] = sph->m_pos.z + sph->m_rad;

    int n = gt3search(m_lodTable0, &box, (void **)&out[1], c - 1) + 1;
    n += gt3search(m_lodTable1, &box, (void **)&out[n], c - n);

    for (int i = 1; i < n; ) {
        if (!out[i]->CalcInfluence(sph))
            out[i] = out[--n];
        else
            i++;
    }
    return n;
}
