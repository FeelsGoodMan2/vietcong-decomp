// pdcs.dll - I3D_obj, the scene object of the faked driver.

#include <string.h>
#include "driver.h"

// Bodies folded with PDCS_driver methods (no annotation, see driver.cpp).
void I3D_obj::Vf000() {}
void I3D_obj::Vf001(int a, int b) {}
void I3D_obj::Vf002(int a, int b) {}
int I3D_obj::Vf004(int a, int b, int c) { return 0; }
int I3D_obj::Vf005(int a) { return 0; }
int I3D_obj::Vf006(int a) { return 0; }
int I3D_obj::Vf007(int a, int b) { return 0; }
int I3D_obj::Vf009(int a) { return 1; }
void I3D_obj::Vf010(int a, int b, int c, int d, int e, int f, int g) {}

// FUNCTION: PDCS 0x10002470
void I3D_obj::Vf003(int *a, int *b)
{
    *a = 0;
    *b = 0;
}

// FUNCTION: PDCS 0x10002490
void I3D_obj::Vf008(void *desc)
{
    memset(desc, 0, 0x1c);
}

// FUNCTION: PDCS 0x100024b0
void I3D_obj::_GetBlockData(I3D_blockData *data)
{
    PDCS_mesh *mesh = m_1c;
    if (data->m_force < 0xffffffff) {
        COM_message("I3D_obj::_GetBlockData() unsopported force block");
        return;
    }
    unsigned int numFaces = mesh->m_numVerts / 3;
    if (data->m_numFaces < numFaces) {
        data->m_numFaces = numFaces;
        data->m_valid = 0;
        return;
    }
    data->m_valid = 1;
    data->m_numFaces = numFaces;
    memcpy(data->m_verts, mesh->m_verts, mesh->m_numVerts * sizeof(S_vector));
    if (data->m_faceMats)
        memcpy(data->m_faceMats, mesh->m_faceMats, mesh->m_numVerts * sizeof(void *) / 3);
}

// FUNCTION: PDCS 0x10002550
void I3D_obj::Vf011(int msg, void *data)
{
    switch (msg) {
    case 1:
        Destroy();
        break;
    case 25:
        _GetBlockData((I3D_blockData *)data);
        break;
    }
}

// FUNCTION: PDCS 0x10002580
short I3D_obj::Vf012(int a, int b)
{
    return 0;
}

short I3D_obj::Vf013(int a, int b)
{
    return 0;
}

// FUNCTION: PDCS 0x10002590
short I3D_obj::Vf014(int a, int b, int c)
{
    return 0;
}

// FUNCTION: PDCS 0x100025a0
void I3D_obj::Destroy()
{
    if (m_1c)
        g_driver->Vf093(m_1c, this);
    if (m_20)
        g_driver->Vf093(m_20, this);
    while (m_38) {
        PDCS_node *node = m_38;
        m_38 = node->m_next;
        if (node)
            HeapFree(g_hHeap, 0, node);
    }
    while (m_3c) {
        PDCS_link *link = m_3c;
        m_3c = link->m_next;
        if (m_40)
            COM_SPO_RemoveItem(link->m_item, this);
        if (link)
            HeapFree(g_hHeap, 0, link);
    }
    if (m_40) {
        if (m_40->m_tmpl)
            COM_SPO_FreeCollisionDesignTemplate(m_40->m_tmpl);
        if (m_40->m_volume)
            m_40->m_volume->Release(&m_40->m_childKey);
        if (m_40) {
            HeapFree(g_hHeap, 0, m_40);
            m_40 = NULL;
        }
    }
    if (this)
        delete this;
}
