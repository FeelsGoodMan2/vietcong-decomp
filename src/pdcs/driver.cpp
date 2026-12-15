// pdcs.dll - PDCS_driver virtual methods (the "Faked driver").

#include <string.h>
#include "driver.h"
#include "texdb.h"

// SIZE 0x3c+
struct PDCS_material {
    unsigned long _00;
    unsigned long _04;
    char m_name[0x20];              // +0x08
    char *m_28;                     // +0x28 additional texture names
    char *m_2c;
    char *m_30;
    char *m_34;
    char *m_38;
};

// GLOBAL: PDCS 0x1000dec8
PDCS_state g_state;

// GLOBAL: PDCS 0x1001e308
unsigned char g_1001e308[0x40];

// GLOBAL: PDCS 0x1001df04
char g_levelDir[0x200];

// GLOBAL: PDCS 0x1001e104
char g_subLevelDir[0x200];

// GLOBAL: PDCS 0x1001e350
TEXdb *g_texdbs[0x410];

// GLOBAL: PDCS 0x1001f394
unsigned int g_numTexdbs;

// GLOBAL: PDCS 0x1000df04
PDCS_material *g_materials[0x4000];

// GLOBAL: PDCS 0x1001e34c
int g_numMaterials;

// GLOBAL: PDCS 0x1001f350
unsigned char g_1001f350[0x40];

// FUNCTION: PDCS 0x100010c0
int PDCS_driver::Vf000(int a, int b)
{
    COM_message("PDCS: DoEnumDevices");
    return 1;
}

// FUNCTION: PDCS 0x100010e0
int PDCS_driver::Vf001(const I3DINIT *init)
{
    g_initValue = init->m_088;
    return 1;
}

// FUNCTION: PDCS 0x10001100
int PDCS_driver::Vf003()
{
    Vf128();
    return 1;
}

// FUNCTION: PDCS 0x10001110
unsigned long PDCS_driver::Vf004()
{
    return m_004;
}

// FUNCTION: PDCS 0x10001120
int PDCS_driver::Vf006(int a, int b)
{
    COM_message("PDCS: Free_I3D_EnumDevices");
    return 1;
}

// FUNCTION: PDCS 0x10001140
int PDCS_driver::Vf009(int a, int b, int c, int d, int e, int f)
{
    return 1;
}

// FUNCTION: PDCS 0x10001150
int PDCS_driver::Vf010(int a, int b, int c, int d, int e, int f, int g)
{
    return 1;
}

// FUNCTION: PDCS 0x10001160
void PDCS_driver::Vf011(const PDCS_state *state)
{
    g_state = *state;
}

// FUNCTION: PDCS 0x10001180
void PDCS_driver::Vf012(PDCS_state *state)
{
    *state = g_state;
}

// FUNCTION: PDCS 0x100011a0
const char *PDCS_driver::Vf013()
{
    return "Faked driver";
}

// FUNCTION: PDCS 0x100011b0
int PDCS_driver::Vf015()
{
    return 640;
}

// FUNCTION: PDCS 0x100011c0
int PDCS_driver::Vf016()
{
    return 480;
}

// FUNCTION: PDCS 0x100011d0
void PDCS_driver::Vf019(int a)
{
}

// FUNCTION: PDCS 0x100011e0
int PDCS_driver::Vf021(int a)
{
    return 0;
}

// FUNCTION: PDCS 0x100011f0
int PDCS_driver::Vf005()
{
    return 1;
}

// FUNCTION: PDCS 0x10001200
void PDCS_driver::Vf020()
{
}

// FUNCTION: PDCS 0x10001210
int PDCS_driver::Vf002()
{
    return 0;
}

// FUNCTION: PDCS 0x10001220
unsigned long PDCS_driver::Vf025()
{
    return g_initValue;
}

// FUNCTION: PDCS 0x10001230
void PDCS_driver::Vf033(float *x, float *y, float *sx, float *sy)
{
    *x = 0.0f;
    *y = 0.0f;
    *sx = 640.0f;
    *sy = 480.0f;
}

// FUNCTION: PDCS 0x10001260
int PDCS_driver::Vf034(int a)
{
    return 1;
}

// FUNCTION: PDCS 0x10001270
void PDCS_driver::Vf041(int a, int b, int c)
{
}

// FUNCTION: PDCS 0x10001280
void PDCS_driver::Vf047(PDCS_counted *obj)
{
    obj->m_074++;
}

// FUNCTION: PDCS 0x100014e0
int PDCS_driver::Vf050(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return 1;
}

// FUNCTION: PDCS 0x100014f0
int PDCS_driver::Vf059(int a)
{
    return 10;
}

// FUNCTION: PDCS 0x10001500
float PDCS_driver::Vf060(int a, int b, int c)
{
    return 10.0f;
}

// FUNCTION: PDCS 0x10001510
int PDCS_driver::Vf061(int a, int b, int c, int d)
{
    return 0;
}

// FUNCTION: PDCS 0x10001520
void PDCS_driver::Vf062(int a, int b, int c, int d, int e, int f, int g)
{
}

// FUNCTION: PDCS 0x10001530
int PDCS_driver::Vf072()
{
    return 2;
}

// FUNCTION: PDCS 0x10001540
void PDCS_driver::Vf073(int a, int b)
{
}

// FUNCTION: PDCS 0x10001550
int PDCS_driver::Vf079()
{
    return 3;
}

// FUNCTION: PDCS 0x10001560
int PDCS_driver::Vf097()
{
    return 8;
}

// FUNCTION: PDCS 0x10001570
int PDCS_driver::Vf099(const char *name, char *path)
{
    if (!*name)
        return 0;
    return Vf129(name, path) != 0;
}

// FUNCTION: PDCS 0x100015a0
void PDCS_driver::Vf100(int a, int b, int c, int d)
{
}

// FUNCTION: PDCS 0x100015b0
int PDCS_driver::Vf101(int a, int b, int c)
{
    return 0;
}

// FUNCTION: PDCS 0x100015c0
int PDCS_driver::Vf102(int a, int b)
{
    return 0;
}

// FUNCTION: PDCS 0x100015d0
void PDCS_driver::TEX_SetLevelDirectory(const char *dir)
{
    if (strlen(dir) >= sizeof(g_levelDir)) {
        COM_message("I3D_Driver::TEX_SetLevelDirectory failed");
        return;
    }
    strcpy(g_levelDir, dir);
}

// FUNCTION: PDCS 0x10001630
void PDCS_driver::TEX_SetSubLevelDirectory(const char *dir)
{
    if (strlen(dir) >= sizeof(g_subLevelDir)) {
        COM_message("I3D_Driver::TEX_SetSubLevelDirectory failed");
        return;
    }
    strcpy(g_subLevelDir, dir);
}

// FUNCTION: PDCS 0x10001690
int PDCS_driver::Vf127(const char *name)
{
    g_texdbs[g_numTexdbs] = (TEXdb *)HeapAlloc(g_hHeap, 0, sizeof(TEXdb));
    memset(g_texdbs[g_numTexdbs], 0, sizeof(TEXdb));
    if (g_texdbs[g_numTexdbs]->Load(name)) {
        g_numTexdbs++;
        return 1;
    }
    if (g_texdbs[g_numTexdbs]) {
        HeapFree(g_hHeap, 0, g_texdbs[g_numTexdbs]);
        g_texdbs[g_numTexdbs] = NULL;
    }
    return 0;
}

// FUNCTION: PDCS 0x10001720
void PDCS_driver::Vf128()
{
    for (unsigned int i = 0; i < g_numTexdbs; i++) {
        g_texdbs[i]->Close();
        if (g_texdbs[i]) {
            HeapFree(g_hHeap, 0, g_texdbs[i]);
            g_texdbs[i] = NULL;
        }
    }
    g_numTexdbs = 0;
}

// FUNCTION: PDCS 0x10001b00
void PDCS_driver::Vf138(int a, int b, int c, int d, int e)
{
}

// FUNCTION: PDCS 0x10001b10
void PDCS_driver::Vf139(int a, int b, int c, int d, int e, int f)
{
}

// FUNCTION: PDCS 0x10001b20
int PDCS_driver::Vf140(int a, int b, int c)
{
    return 1;
}

// FUNCTION: PDCS 0x10001b30
void PDCS_driver::Vf146(char *buf, int size)
{
    strcpy(buf, "PtenFakeDevice");
}

// FUNCTION: PDCS 0x10001b60
unsigned long PDCS_driver::Vf150(int a, int b)
{
    return 0x12345678;
}

// FUNCTION: PDCS 0x10001b70
unsigned long PDCS_driver::Vf152(int a, int b, int c, int d)
{
    return 0x12345678;
}

// FUNCTION: PDCS 0x10001b80
unsigned long PDCS_driver::Vf153(int a)
{
    return 0x12345678;
}

// FUNCTION: PDCS 0x10001b90
unsigned long PDCS_driver::Vf156(int a, int b, int c)
{
    return 0x12345678;
}

// FUNCTION: PDCS 0x10001ba0
int PDCS_driver::Vf166(int a, int b)
{
    return 1;
}

// FUNCTION: PDCS 0x10001bb0
int PDCS_driver::Vf176(int a, int b, int c, int d)
{
    return 1;
}

// FUNCTION: PDCS 0x10001be0
void *PDCS_driver::Vf026()
{
    return g_1001f350;
}

// FUNCTION: PDCS 0x100021d0
void *PDCS_driver::Vf028()
{
    return g_1001e308;
}

// FUNCTION: PDCS 0x100021e0
void PDCS_driver::Vf031(int a, int b, int c, int d, int e, int f, int g, int h)
{
}

// FUNCTION: PDCS 0x100021f0
I3D_obj *PDCS_driver::Vf090()
{
    return new I3D_obj;
}

// FUNCTION: PDCS 0x10002210
void PDCS_driver::Vf091(const I3D_meshDesc *desc, I3D_obj *obj, int c)
{
    PDCS_mesh *mesh = (PDCS_mesh *)HeapAlloc(g_hHeap, 0, sizeof(PDCS_mesh));
    unsigned int numFaces = 0;
    unsigned int i, j;
    obj->m_1c = mesh;
    obj->m_20 = NULL;
    mesh->m_refs = 1;
    for (i = 0; i < desc->m_numParts; i++)
        numFaces += desc->m_parts[i].m_numFaces;
    mesh->m_numVerts = numFaces * 3;
    mesh->m_verts = (S_vector *)HeapAlloc(g_hHeap, 0, mesh->m_numVerts * sizeof(S_vector));
    mesh->m_faceMats = (void **)HeapAlloc(g_hHeap, 0, numFaces * sizeof(void *));
    mesh->m_numMats = desc->m_numParts;
    mesh->m_mats = (void **)HeapAlloc(g_hHeap, 0, desc->m_numParts * sizeof(void *));
    for (i = 0; i < desc->m_numParts; i++) {
        if (desc->m_parts[i].m_mat)
            mesh->m_mats[i] = g_driver->Vf043(desc->m_parts[i].m_mat);
        else
            mesh->m_mats[i] = NULL;
    }
    unsigned int v = 0, f = 0;
    for (i = 0; i < desc->m_numParts; i++) {
        const I3D_meshPart *part = &desc->m_parts[i];
        unsigned char *verts = part->m_verts;
        for (j = 0; j < part->m_numFaces * 3; j++)
            mesh->m_verts[v++] = *(S_vector *)(verts + part->m_indices[j] * part->m_stride);
        for (j = 0; j < part->m_numFaces; j++)
            mesh->m_faceMats[f++] = mesh->m_mats[i];
    }
}

// FUNCTION: PDCS 0x100023c0
void PDCS_driver::Vf092(PDCS_mesh *mesh, int b, int c)
{
    mesh->m_refs++;
}

// FUNCTION: PDCS 0x100023d0
void PDCS_driver::Vf093(PDCS_mesh *mesh, I3D_obj *obj)
{
    if (--mesh->m_refs == 0) {
        for (unsigned int i = 0; i < mesh->m_numMats; i++)
            g_driver->Vf048(mesh->m_mats[i]);
        mesh->m_numMats = 0;
        if (mesh->m_mats) {
            HeapFree(g_hHeap, 0, mesh->m_mats);
            mesh->m_mats = NULL;
        }
        if (mesh->m_verts) {
            HeapFree(g_hHeap, 0, mesh->m_verts);
            mesh->m_verts = NULL;
        }
        if (mesh->m_faceMats) {
            HeapFree(g_hHeap, 0, mesh->m_faceMats);
            mesh->m_faceMats = NULL;
        }
        mesh->m_numVerts = 0;
        if (mesh)
            HeapFree(g_hHeap, 0, mesh);
    }
}

// FUNCTION: PDCS 0x10002730
float PDCS_driver::Vf030()
{
    return 1.0f;
}

// FUNCTION: PDCS 0x10002740
float PDCS_driver::Vf064(int a, int b, int c)
{
    return 0.0f;
}

// FUNCTION: PDCS 0x10002c90
int PDCS_driver::Vf141(int a, int b, int c, int d, int e)
{
    return 0;
}

// FUNCTION: PDCS 0x10002ca0
void PDCS_driver::Vf149(const char **info)
{
    info[0] = "Pdcs";
    info[1] = NULL;
}

// FUNCTION: PDCS 0x10002cc0
void PDCS_driver::Vf049(void (*callback)(const char *path))
{
    for (int i = 0; i < g_numMaterials; i++) {
        PDCS_material *mat = g_materials[i];
        char path0[MAX_PATH];
        char path1[MAX_PATH];
        char path2[MAX_PATH];
        char path3[MAX_PATH];
        char path4[MAX_PATH];
        char path5[MAX_PATH];
        if (g_driver->Vf099(mat->m_name, path0))
            callback(path0);
        if (mat->m_28 && g_driver->Vf099(mat->m_28, path1))
            callback(path1);
        if (mat->m_2c && g_driver->Vf099(mat->m_2c, path2))
            callback(path2);
        if (mat->m_30 && g_driver->Vf099(mat->m_30, path3))
            callback(path3);
        if (mat->m_34 && g_driver->Vf099(mat->m_34, path4))
            callback(path4);
        if (mat->m_38 && g_driver->Vf099(mat->m_38, path5))
            callback(path5);
    }
}
