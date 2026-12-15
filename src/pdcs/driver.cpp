// pdcs.dll - PDCS_driver virtual methods (the "Faked driver").

#include <string.h>
#include <math.h>
#include "driver.h"
#include "texdb.h"

// GLOBAL: PDCS 0x1000dec8
PDCS_state g_state;

// GLOBAL: PDCS 0x1001e308
I3D_camera g_camera;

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
S_matrix g_viewProj;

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

// Material list, sorted by name (inlined into Vf043 and Vf048).
static inline int MATLIST_FindPos(const char *name)
{
    if (!g_numMaterials)
        return 0;
    int lo = 0;
    int hi = g_numMaterials - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        switch (COM_TXT_strings_compare((char *)name, g_materials[mid]->m_name)) {
        case -1:
            hi = mid - 1;
            break;
        case 0:
            return mid;
        case 1:
            lo = mid + 1;
            break;
        }
    }
    return lo;
}

static inline void MATLIST_AddMat(PDCS_material *mat)
{
    if (g_numMaterials == 0x4000) {
        COM_message("I3D_Driver::MATLIST_AddMat failed");
        return;
    }
    int pos = MATLIST_FindPos(mat->m_name);
    for (int i = g_numMaterials++; i > pos; i--)
        g_materials[i] = g_materials[i - 1];
    g_materials[pos] = mat;
}

static inline bool MATLIST_RemoveMat(PDCS_material *mat)
{
    int i = MATLIST_FindPos(mat->m_name);
    while (i > 0 && COM_TXT_strings_same(mat->m_name, g_materials[i - 1]->m_name))
        i--;
    for (; i < g_numMaterials; i++) {
        if (g_materials[i] == mat) {
            g_numMaterials--;
            for (; i < g_numMaterials; i++)
                g_materials[i] = g_materials[i + 1];
            return true;
        }
    }
    return false;
}

// FUNCTION: PDCS 0x10001290
void PDCS_driver::Vf048(PDCS_material *mat)
{
    if (!mat || --mat->m_refs)
        return;
    if (mat->m_40 && mat->m_40 != 0xffffffff)
        g_driver->Vf103(mat->m_40);
    if (mat->m_48 && mat->m_48 != 0xffffffff)
        g_driver->Vf103(mat->m_48);
    if (mat->m_44 && mat->m_44 != 0xffffffff)
        g_driver->Vf103(mat->m_44);
    if (mat->m_50 && mat->m_50 != 0xffffffff)
        g_driver->Vf103(mat->m_50);
    if (mat->m_54 && mat->m_54 != 0xffffffff)
        g_driver->Vf103(mat->m_54);
    if (mat->m_28) {
        HeapFree(g_hHeap, 0, mat->m_28);
        mat->m_28 = NULL;
    }
    if (mat->m_2c) {
        HeapFree(g_hHeap, 0, mat->m_2c);
        mat->m_2c = NULL;
    }
    if (mat->m_30) {
        HeapFree(g_hHeap, 0, mat->m_30);
        mat->m_30 = NULL;
    }
    if (mat->m_34) {
        HeapFree(g_hHeap, 0, mat->m_34);
        mat->m_34 = NULL;
    }
    if (mat->m_38) {
        HeapFree(g_hHeap, 0, mat->m_38);
        mat->m_38 = NULL;
    }
    if (mat->m_4c && mat->m_4c != 0xffffffff)
        g_driver->Vf103(mat->m_4c);
    if (mat->m_3c) {
        LDT_Release(mat->m_3c);
        mat->m_3c = 0;
    }
    if (!MATLIST_RemoveMat(mat))
        COM_message("I3D_Driver::MATLIST_RemoveMat failed");
    HeapFree(g_hHeap, 0, mat);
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

// Looks the texture up in all loaded databases: first in the current level
// and sublevel, then in the level only, then in the shared textures.
// FUNCTION: PDCS 0x10001780
int PDCS_driver::Vf129(const char *name, char *path)
{
    char buf[300];
    TEXdir *dirs[64];
    TEXdb *dbs[64];
    unsigned int i;
    strcpy(buf, name);
    COM_TXT_ConvertToSmallCaseString(buf);
    unsigned int n = 0;
    for (i = 0; i < g_numTexdbs; i++) {
        dirs[n] = g_texdbs[i]->FindDir(buf, NULL);
        if (dirs[n]) {
            dbs[n] = g_texdbs[i];
            n++;
        }
    }
    if (!n)
        return 0;
    for (unsigned int pass = 0; pass < 3; pass++) {
        for (i = 0; i < n; i++) {
            switch (pass) {
            case 0: {
                if (!g_levelDir[0])
                    break;
                strcpy(buf, g_levelDir);
                COM_TXT_leave_filename(buf);
                COM_TXT_ConvertToSmallCaseString(buf);
                int level = dbs[i]->AddName(buf, 0);
                if (level == -1)
                    break;
                if (!g_subLevelDir[0])
                    break;
                strcpy(buf, g_subLevelDir);
                COM_TXT_ConvertToSmallCaseString(buf);
                int sublevel = dbs[i]->AddName(buf, 0);
                if (sublevel == -1)
                    break;
                for (unsigned int v = 0; v < 3; v++) {
                    const char *file = dirs[i]->FindEntry(level, sublevel, v);
                    if (file) {
                        strcpy(path, file);
                        return 1;
                    }
                }
                break;
            }
            case 1: {
                if (!g_levelDir[0])
                    break;
                strcpy(buf, g_levelDir);
                COM_TXT_leave_filename(buf);
                COM_TXT_ConvertToSmallCaseString(buf);
                int level = dbs[i]->AddName(buf, 0);
                if (level == -1)
                    break;
                for (unsigned int v = 0; v < 3; v++) {
                    const char *file = dirs[i]->FindEntry(level, -1, v);
                    if (file) {
                        strcpy(path, file);
                        return 1;
                    }
                }
                break;
            }
            case 2:
                for (unsigned int v = 0; v < 3; v++) {
                    const char *file = dirs[i]->FindEntry(-1, -1, v);
                    if (file) {
                        strcpy(path, file);
                        return 1;
                    }
                }
                break;
            }
        }
    }
    return 0;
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
    return &g_viewProj;
}

// Mirrors X (the engine is left-handed), builds a look-at view matrix and a
// perspective projection and stores their product in g_viewProj.
// Semantically complete; the stack layout of the original differs still.
// STUB: PDCS 0x10001bf0
void PDCS_driver::Vf027(const I3D_camera *cam)
{
    g_camera = *cam;
    S_vector at = cam->m_dir;
    S_vector up = cam->m_up;
    S_vector pos = cam->m_pos;
    up.x = -up.x;
    S_vector p = cam->m_pos;
    at.x = p.x + at.x;
    at.y = at.y + p.y;
    at.z = at.z + p.z;
    S_matrix view;
    view.Identity();
    pos.x = -pos.x;
    at.x = -at.x;

    S_vector zaxis = at - pos;
    zaxis.Normalize();
    S_vector xaxis = up.Cross(zaxis);
    S_vector yaxis = zaxis.Cross(xaxis);
    xaxis.Normalize();
    yaxis.Normalize();
    view.m[0][0] = xaxis.x;
    view.m[1][0] = xaxis.y;
    view.m[2][0] = xaxis.z;
    view.m[0][1] = yaxis.x;
    view.m[1][1] = yaxis.y;
    view.m[2][1] = yaxis.z;
    view.m[0][2] = zaxis.x;
    view.m[1][2] = zaxis.y;
    view.m[2][2] = zaxis.z;
    view.m[3][0] = -(xaxis.x * pos.x + xaxis.y * pos.y + xaxis.z * pos.z);
    view.m[3][1] = -yaxis.Dot(pos);
    view.m[3][2] = -zaxis.Dot(pos);

    S_matrix mirror = view;
    float sx = (float)GetSystemMetrics(SM_CXSCREEN);
    float sy = (float)GetSystemMetrics(SM_CYSCREEN);
    float fov = 2.0f * (float)atan(tan(cam->m_fov * 0.5f) / cam->m_aspect);
    float aspect;
    if (Vf035() == 1) {
        sy = (float)(unsigned int)Vf015() * sy;
        sx = sy / ((float)(unsigned int)Vf016() * sx);
        aspect = (float)Vf032() * sx * (4.0f / 3.0f);
    } else {
        aspect = cam->m_aspect;
    }
    float zf = cam->m_far;
    float zn = cam->m_near;
    S_matrix proj;
    memset(&proj, 0, sizeof(proj));
    proj.m[2][3] = 1.0f;
    float h = 1.0f / (float)tan(fov * 0.5f);
    proj.m[1][1] = h;
    float q = zf / (zf - zn);
    proj.m[2][2] = q;
    proj.m[0][0] = h / aspect;
    proj.m[3][2] = -q * zn;
    mirror.m[0][0] = -mirror.m[0][0];
    mirror.m[0][1] = -mirror.m[0][1];
    mirror.m[0][2] = -mirror.m[0][2];
    mirror.m[0][3] = -mirror.m[0][3];

    S_matrix result;
    memset(&result, 0, sizeof(result));
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            for (int k = 0; k < 4; k++)
                result.m[i][j] += mirror.m[i][k] * proj.m[k][j];
    g_viewProj = result;
}

// FUNCTION: PDCS 0x100021d0
void *PDCS_driver::Vf028()
{
    return &g_camera;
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
    mesh->m_faceMats = (PDCS_material **)HeapAlloc(g_hHeap, 0, numFaces * sizeof(PDCS_material *));
    mesh->m_numMats = desc->m_numParts;
    mesh->m_mats = (PDCS_material **)HeapAlloc(g_hHeap, 0, desc->m_numParts * sizeof(PDCS_material *));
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

// FUNCTION: PDCS 0x10002750
PDCS_material *PDCS_driver::Vf043(const PDCS_material *src)
{
    PDCS_material *found = Vf044(src);
    if (found) {
        found->m_refs++;
        return found;
    }
    PDCS_material *mat = (PDCS_material *)HeapAlloc(g_hHeap, 0, sizeof(PDCS_material));
    memset(mat, 0, sizeof(PDCS_material));
    mat->_00 = src->_00;
    mat->_04 = src->_04;
    strcpy(mat->m_name, src->m_name);
    if (src->m_28) {
        mat->m_28 = (char *)HeapAlloc(g_hHeap, 0, strlen(src->m_28) + 1);
        strcpy(mat->m_28, src->m_28);
    }
    if (src->m_34) {
        mat->m_34 = (char *)HeapAlloc(g_hHeap, 0, strlen(src->m_34) + 1);
        strcpy(mat->m_34, src->m_34);
    }
    if (src->m_2c) {
        mat->m_2c = (char *)HeapAlloc(g_hHeap, 0, strlen(src->m_2c) + 1);
        strcpy(mat->m_2c, src->m_2c);
    }
    if (src->m_30) {
        mat->m_30 = (char *)HeapAlloc(g_hHeap, 0, strlen(src->m_30) + 1);
        strcpy(mat->m_30, src->m_30);
    }
    mat->m_3c = src->m_3c;
    if (mat->m_3c)
        LDT_AddRef(mat->m_3c);
    mat->m_40 = src->m_40;
    if (TEX_VALID(mat->m_40))
        g_driver->Vf104(mat->m_40);
    mat->m_48 = src->m_48;
    if (TEX_VALID(mat->m_48))
        g_driver->Vf104(mat->m_48);
    mat->m_44 = src->m_44;
    if (TEX_VALID(mat->m_44))
        g_driver->Vf104(mat->m_44);
    mat->m_50 = src->m_50;
    if (TEX_VALID(mat->m_50))
        g_driver->Vf104(mat->m_50);
    mat->m_54 = src->m_54;
    if (TEX_VALID(mat->m_54))
        g_driver->Vf104(mat->m_54);
    mat->m_4c = src->m_4c;
    if (TEX_VALID(mat->m_4c))
        g_driver->Vf104(mat->m_4c);
    mat->m_58 = src->m_58;
    mat->m_5c = src->m_5c;
    mat->m_64 = src->m_64;
    mat->m_60 = src->m_60;
    mat->m_refs = 1;

    MATLIST_AddMat(mat);
    return mat;
}

// FUNCTION: PDCS 0x10002a70
PDCS_material *PDCS_driver::Vf044(const PDCS_material *src)
{
    int i;
    if (g_numMaterials) {
        int lo = 0;
        int hi = g_numMaterials - 1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            switch (COM_TXT_strings_compare((char *)src->m_name, g_materials[mid]->m_name)) {
            case -1:
                hi = mid - 1;
                break;
            case 0:
                i = mid;
                goto found;
            case 1:
                lo = mid + 1;
                break;
            }
        }
    }
    return NULL;

found:
    while (i > 0 && COM_TXT_strings_same((char *)src->m_name, g_materials[i - 1]->m_name))
        i--;
    for (; i < g_numMaterials; i++) {
        if (!COM_TXT_strings_same((char *)src->m_name, g_materials[i]->m_name))
            return NULL;
        PDCS_material *mat = g_materials[i];
        if (mat->_00 != src->_00)
            continue;
        if (mat->m_5c != src->m_5c)
            continue;
        if (mat->_04 != src->_04)
            continue;
        if (!COM_TXT_strings_same(mat->m_name, (char *)src->m_name))
            continue;
        if (mat->m_28 && !src->m_28 || !mat->m_28 && src->m_28)
            continue;
        if (mat->m_34 && !src->m_34 || !mat->m_34 && src->m_34)
            continue;
        if (mat->m_28) {
            if (!COM_TXT_strings_same(mat->m_28, src->m_28))
                continue;
            if (mat->m_64 != src->m_64)
                continue;
        }
        if (mat->m_34) {
            if (!COM_TXT_strings_same(mat->m_34, src->m_34))
                continue;
            if (mat->m_60 != src->m_60)
                continue;
        }
        if (mat->m_2c && !src->m_2c || !mat->m_2c && src->m_2c)
            continue;
        if (mat->m_2c && !COM_TXT_strings_same(mat->m_2c, src->m_2c))
            continue;
        if (mat->m_30 && !src->m_30 || !mat->m_30 && src->m_30)
            continue;
        if (mat->m_30 && !COM_TXT_strings_same(mat->m_30, src->m_30))
            continue;
        if (mat->m_3c != src->m_3c)
            continue;
        if (mat->m_58 == src->m_58)
            return mat;
    }
    return NULL;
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
