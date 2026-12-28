// pd3d8.dll - light update of the frame, and functions that the original has only once under several names.

#include "driver.h"

// Doubles the box of the tree along one axis until the light fits. Returns 1 when the box changed.
static inline int PD8_GrowAxis(st3box *tree, const st3box *box, int i)
{
    int grown = 0;
    float lo = tree->min[i];
    float hi = tree->max[i];
    if (box->min[i] < lo) {
        do
            lo += lo - hi;
        while (lo > box->min[i]);
        grown = 1;
    }
    if (!(box->max[i] < hi)) {
        do
            hi += hi - lo;
        while (!(hi > box->max[i]));
        grown = 1;
    }
    tree->min[i] = lo;
    tree->max[i] = hi;
    return grown;
}

static inline void PD8_ItemBox(const PD8_item *item, st3box *box)
{
    box->min[0] = item->m_spherePos.x - item->m_sphereRad;
    box->min[1] = item->m_spherePos.y - item->m_sphereRad;
    box->min[2] = item->m_spherePos.z - item->m_sphereRad;
    box->max[0] = item->m_sphereRad + item->m_spherePos.x;
    box->max[1] = item->m_sphereRad + item->m_spherePos.y;
    box->max[2] = item->m_sphereRad + item->m_spherePos.z;
}

// Moves the changed lights in both search trees and sets the light states of the device once after a reset.
// STUB: PD3D8 0x10002a20 complete logic; the axes are a helper here, written out in the original
int PD8_list::Vf10002a20()
{
    PD8_item *item;
    st3box box;

    Vf10002990();

    for (item = (PD8_item *)m_first; item; item = item->m_next) {
        if (!(item->m_params->m_flags & 4))
            continue;
        item->m_params->m_flags &= ~4;

        box.min[0] = item->m_spherePos.x - item->m_sphereRad;
        box.min[1] = item->m_spherePos.y - item->m_sphereRad;
        box.min[2] = item->m_spherePos.z - item->m_sphereRad;
        box.max[0] = item->m_sphereRad + item->m_spherePos.x;
        box.max[1] = item->m_sphereRad + item->m_spherePos.y;
        box.max[2] = item->m_sphereRad + item->m_spherePos.z;
        gt3remove(m_lodTable0, &box, item);
        item->Update();

        box.min[0] = item->m_spherePos.x - item->m_sphereRad;
        box.min[1] = item->m_spherePos.y - item->m_sphereRad;
        box.min[2] = item->m_spherePos.z - item->m_sphereRad;
        box.max[0] = item->m_sphereRad + item->m_spherePos.x;
        box.max[1] = item->m_sphereRad + item->m_spherePos.y;
        box.max[2] = item->m_sphereRad + item->m_spherePos.z;

        if (m_18 == 1) {
            RebuildTable0(&box);
            m_18 = 0;
            continue;
        }

        st3box tree = *(st3box *)m_lodTable0;
        if (PD8_GrowAxis(&tree, &box, 0))
            m_18 = 1;
        if (PD8_GrowAxis(&tree, &box, 1))
            m_18 = 1;
        if (PD8_GrowAxis(&tree, &box, 2))
            m_18 = 1;

        if (m_18 == 1) {
            RebuildTable0(&tree);
            m_18 = 0;
        } else {
            box.vol = (box.max[0] - box.min[0]) *
                      (box.max[1] - box.min[1]) *
                      (box.max[2] - box.min[2]);
            gt3insert(m_lodTable0, &box, item);
        }
    }

    for (item = (PD8_item *)m_second; item; item = item->m_next) {
        if (!(item->m_params->m_flags & 4))
            continue;
        item->m_params->m_flags &= ~4;

        box.min[0] = item->m_spherePos.x - item->m_sphereRad;
        box.min[1] = item->m_spherePos.y - item->m_sphereRad;
        box.min[2] = item->m_spherePos.z - item->m_sphereRad;
        box.max[0] = item->m_sphereRad + item->m_spherePos.x;
        box.max[1] = item->m_sphereRad + item->m_spherePos.y;
        box.max[2] = item->m_sphereRad + item->m_spherePos.z;
        gt3remove(m_lodTable1, &box, item);
        item->Update();

        box.min[0] = item->m_spherePos.x - item->m_sphereRad;
        box.min[1] = item->m_spherePos.y - item->m_sphereRad;
        box.min[2] = item->m_spherePos.z - item->m_sphereRad;
        box.max[0] = item->m_sphereRad + item->m_spherePos.x;
        box.max[1] = item->m_sphereRad + item->m_spherePos.y;
        box.max[2] = item->m_sphereRad + item->m_spherePos.z;

        if (m_19 == 1) {
            RebuildTable1(&box);
            m_19 = 0;
            continue;
        }

        st3box tree = *(st3box *)m_lodTable1;
        if (PD8_GrowAxis(&tree, &box, 0))
            m_19 = 1;
        if (PD8_GrowAxis(&tree, &box, 1))
            m_19 = 1;
        if (PD8_GrowAxis(&tree, &box, 2))
            m_19 = 1;

        if (m_19 == 1) {
            RebuildTable1(&tree);
            m_19 = 0;
        } else {
            box.vol = (box.max[0] - box.min[0]) *
                      (box.max[1] - box.min[1]) *
                      (box.max[2] - box.min[2]);
            gt3insert(m_lodTable1, &box, item);
        }
    }

    if (g_100321b4 == 1) {
        g_d3dDevice->SetRenderState(D3DRS_LIGHTING, 1);
        g_d3dDevice->SetRenderState((D3DRENDERSTATETYPE)143, 1);
        g_d3dDevice->SetRenderState((D3DRENDERSTATETYPE)141, 0);
        g_d3dDevice->SetRenderState((D3DRENDERSTATETYPE)9, 2);
        g_100321b4 = 0;
        g_d3dDevice->SetMaterial(&m_material);
        return g_d3dDevice->LightEnable(0, TRUE);
    }
    return 0;
}

// The original linker joined equal functions, so these have no address of their own.
void PD8_Nop()                  // 0x100039f0, same as I3D_Driver::Vf023
{
}

void I3D_Driver::Vf136()        // 0x100039f0
{
}

void I3D_Driver::Vf174()        // 0x100039f0
{
}

void PD8_ReleaseFontVBs()       // 0x10013c50, same as I3D_Driver::Vf053
{
    g_driver->I3D_Driver::Vf053();
}

// Stands in for the 10 kB error table of dxerr8.lib (0x1001c920); the text only goes to the log.
const char * __stdcall DXGetErrorString8A(HRESULT hr)
{
    static char s[16];
    wsprintfA(s, "%08X", hr);
    return s;
}
