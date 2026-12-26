// pd3d8.dll - IAT helper, object lighting, frame transform, DllMain, FVF & D3DFORMAT info.

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x10001000 register allocation and branch ordering in PE IAT walk
int get_image_import_address_table(void *base, const char *dllName, DWORD **outTable, int *outCount)
{
    BYTE *b = (BYTE *)base;
    if (((IMAGE_DOS_HEADER *)b)->e_magic != IMAGE_DOS_SIGNATURE) {
        strcpy(g_iatError, "get_image_import_address_table(): Incorrect MS-DOS signature.");
        return -2;
    }

    IMAGE_NT_HEADERS *nt = (IMAGE_NT_HEADERS *)(b + ((IMAGE_DOS_HEADER *)b)->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        strcpy(g_iatError, "get_image_import_address_table(): Not Win32 application.");
        return -3;
    }

    if (!(nt->FileHeader.Characteristics & (IMAGE_FILE_DLL | IMAGE_FILE_EXECUTABLE_IMAGE))) {
        strcpy(g_iatError, "get_image_import_address_table(): Not EXE nor DLL.");
        return -4;
    }

    if (nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC) {
        strcpy(g_iatError, "get_image_import_address_table(): Incorrect 'magic'.");
        return -5;
    }

    IMAGE_IMPORT_DESCRIPTOR *imp = (IMAGE_IMPORT_DESCRIPTOR *)(b + nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT].VirtualAddress);
    DWORD *res = NULL;
    int total = 0;

    while (imp->FirstThunk) {
        if (dllName) {
            if (_stricmp(dllName, (const char *)(b + imp->Name)) == 0) {
                DWORD *ft = (DWORD *)(b + imp->FirstThunk);
                int cnt = 0;
                while (ft[cnt])
                    cnt++;
                res = (DWORD *)malloc((cnt + 2) * sizeof(DWORD));
                if (!res) {
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, ft, cnt * sizeof(DWORD));
                res[cnt] = 0xffffffff;
                res[cnt + 1] = 0xffffffff;
                break;
            }
        } else {
            DWORD *ft = (DWORD *)(b + imp->FirstThunk);
            int cnt = 0;
            while (ft[cnt])
                cnt++;
            if (!total) {
                res = (DWORD *)malloc((cnt + 2) * sizeof(DWORD));
                if (!res) {
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(res, ft, cnt * sizeof(DWORD));
                res[cnt] = 0xffffffff;
                res[cnt + 1] = 0xffffffff;
                total = cnt + 2;
            } else {
                int newTotal = total + cnt + 1;
                DWORD *nb = (DWORD *)malloc(newTotal * sizeof(DWORD));
                if (!nb) {
                    if (res)
                        free(res);
                    strcpy(g_iatError, "get_image_import_address_table(): Out of memory.");
                    return -1;
                }
                memcpy(nb, res, (total - 1) * sizeof(DWORD));
                memcpy(&nb[total - 1], ft, cnt * sizeof(DWORD));
                free(res);
                nb[newTotal - 2] = 0xffffffff;
                nb[newTotal - 1] = 0xffffffff;
                res = nb;
                total = newTotal;
            }
        }
        imp++;
    }

    if (!res) {
        strcpy(g_iatError, "get_image_import_address_table(): Symbol not found.");
        return -11;
    }

    if (outTable)
        *outTable = res;
    else
        free(res);

    if (outCount)
        *outCount = total;
    return 0;
}

struct PD8_sectorLighting {
    unsigned long _00;
    int hasAmb;                     // +0x04
    float amb_r, amb_g, amb_b;      // +0x08
    int hasDir;                     // +0x14
    float dir_x, dir_y, dir_z;      // +0x18
    float dif_r, dif_g, dif_b;      // +0x24
};

// STUB: PD3D8 0x10003a00 register allocation and float slot ordering
void I3D_Driver::Vf196(int a, int b)
{
    PD8_node *node = (PD8_node *)a;
    s_lig_scene_lighting *out = (s_lig_scene_lighting *)b;

    while (node->m_14 == 2)
        node = node->m_visual->m_first->m_80;

    PD8_link *links = NULL;
    if (node->m_visual->m_flags & 0x80000) {
        PD8_child *ch = node->m_visual->m_first;
        while (ch) {
            if (ch->m_type == 13)
                break;
            ch = ch->m_next;
        }
        if (ch) {
            g_1003a948.m_item = ch->m_80->m_00;
            g_1003a948.m_next = (PD8_link *)node->m_3c;
            links = &g_1003a948;
        }
    } else {
        links = (PD8_link *)node->m_3c;
        if (!links && node->m_44)
            links = (PD8_link *)node->m_44->m_1c;
    }

    if (!links) {
        out->amb_r = (float)((g_list.m_ambient >> 16) & 0xff) * (1.0f / 255.0f);
        out->amb_g = (float)((g_list.m_ambient >> 8) & 0xff) * (1.0f / 255.0f);
        out->amb_b = (float)(g_list.m_ambient & 0xff) * (1.0f / 255.0f);
        out->dif_r = g_list.m_light.Diffuse.r;
        out->dif_g = g_list.m_light.Diffuse.g;
        out->dif_b = g_list.m_light.Diffuse.b;
        out->dir_x = g_list.m_light.Direction.x;
        out->dir_y = g_list.m_light.Direction.y;
        out->dir_z = g_list.m_light.Direction.z;
        return;
    }

    int ambCount = 0;
    int dirCount = 0;
    float ar = 0.0f, ag = 0.0f, ab = 0.0f;
    float dr = 0.0f, dg = 0.0f, db = 0.0f;
    float dx = 0.0f, dy = 0.0f, dz = 0.0f;

    // Original bug: passes links->m_item rather than it->m_item in each iteration.
    for (PD8_link *it = links; it; it = it->m_next) {
        PD8_sectorLighting *sl = (PD8_sectorLighting *)SPO_GetSectorUserData(links->m_item);
        if (sl) {
            if (sl->hasAmb == 1) {
                ambCount++;
                ar += sl->amb_r;
                ag += sl->amb_g;
                ab += sl->amb_b;
            }
            if (sl->hasDir == 1) {
                dirCount++;
                dr += sl->dif_r;
                dg += sl->dif_g;
                db += sl->dif_b;
                dx += sl->dir_x;
                dy += sl->dir_y;
                dz += sl->dir_z;
            }
        }
    }

    if (ambCount) {
        float f = (float)ambCount;
        out->amb_r = ar / f;
        out->amb_g = ag / f;
        out->amb_b = ab / f;
    } else {
        out->amb_r = 0.0f;
        out->amb_g = 0.0f;
        out->amb_b = 0.0f;
    }

    if (dirCount) {
        float f = (float)dirCount;
        out->dif_r = dr / f;
        out->dif_g = dg / f;
        out->dif_b = db / f;
        out->dir_x = dx / f;
        out->dir_y = dy / f;
        out->dir_z = dz / f;
    } else {
        out->dif_r = 0.0f;
        out->dif_g = 0.0f;
        out->dif_b = 0.0f;
        out->dir_x = 0.0f;
        out->dir_y = 0.0f;
        out->dir_z = -1.0f;
    }
}

// 0x10003e00 and 0x10004000 in functions.csv are a single function (872 B).
// STUB: PD3D8 0x10003e00 functions.csv splits this function at 0x10004000
D3DMATRIX PD8_frame::UpdateMatrix()
{
    if (!(m_flags & 2)) {
        if ((m_flags & 4) || (m_parent && m_parent->HasFlag4())) {
            for (unsigned int i = 0; i < m_numDeps; i++)
                *m_deps[i] |= 4;

            m_flags &= ~4;
            if (m_parent) {
                if (m_prs) {
                    PD8_prs *p = m_prs;
                    D3DMATRIX loc;
                    float cx = (float)cos(p->rx);
                    float cy = (float)cos(p->ry);
                    float cz = (float)cos(p->rz);
                    float sx = (float)sin(p->rx);
                    float sy = (float)sin(p->ry);
                    float sz = (float)sin(p->rz);
                    loc.m[0][0] = cz * cy * p->sx;
                    loc.m[0][1] = -(sz * cy * p->sx);
                    loc.m[0][2] = sy * p->sx;
                    loc.m[0][3] = 0.0f;
                    loc.m[1][0] = (sy * sx * cz + sz * cx) * p->sy;
                    loc.m[1][1] = (cz * cx * p->sy) - (sz * sy * sx * p->sy);
                    loc.m[1][2] = -(sx * cy * p->sy);
                    loc.m[1][3] = 0.0f;
                    loc.m[2][0] = (sz * sx * p->sz) - (sy * cz * cx * p->sz);
                    loc.m[2][1] = (sz * sy * cx + sx * cz) * p->sz;
                    loc.m[2][2] = cy * cx * p->sz;
                    loc.m[2][3] = 0.0f;
                    loc.m[3][0] = p->px;
                    loc.m[3][1] = p->py;
                    loc.m[3][2] = p->pz;
                    loc.m[3][3] = 1.0f;
                    m_worldMat = PD8_MatMul(m_parent->UpdateMatrix(), loc);
                } else {
                    m_worldMat = PD8_MatMul(m_parent->UpdateMatrix(), *m_localMat);
                }
            } else {
                if (m_prs) {
                    PD8_prs *p = m_prs;
                    float cx = (float)cos(p->rx);
                    float cy = (float)cos(p->ry);
                    float cz = (float)cos(p->rz);
                    float sx = (float)sin(p->rx);
                    float sy = (float)sin(p->ry);
                    float sz = (float)sin(p->rz);
                    m_worldMat.m[0][0] = cz * cy * p->sx;
                    m_worldMat.m[0][1] = -(sz * cy * p->sx);
                    m_worldMat.m[0][2] = sy * p->sx;
                    m_worldMat.m[0][3] = 0.0f;
                    m_worldMat.m[1][0] = (sy * sx * cz + sz * cx) * p->sy;
                    m_worldMat.m[1][1] = (cz * cx * p->sy) - (sz * sy * sx * p->sy);
                    m_worldMat.m[1][2] = -(sx * cy * p->sy);
                    m_worldMat.m[1][3] = 0.0f;
                    m_worldMat.m[2][0] = (sz * sx * p->sz) - (sy * cz * cx * p->sz);
                    m_worldMat.m[2][1] = (sz * sy * cx + sx * cz) * p->sz;
                    m_worldMat.m[2][2] = cy * cx * p->sz;
                    m_worldMat.m[2][3] = 0.0f;
                    m_worldMat.m[3][0] = p->px;
                    m_worldMat.m[3][1] = p->py;
                    m_worldMat.m[3][2] = p->pz;
                    m_worldMat.m[3][3] = 1.0f;
                } else {
                    m_worldMat = *m_localMat;
                }
            }
        }
    }
    return m_worldMat;
}

// FUNCTION: PD3D8 0x10004220
BOOL WINAPI DllMain(HINSTANCE hinst, DWORD reason, LPVOID reserved)
{
    g_heap = GetProcessHeap();
    switch (reason) {
    case DLL_PROCESS_ATTACH: {
        g_1003b1b8 = (unsigned long)hinst;
        DWORD *tbl;
        int cnt;
        if (get_image_import_address_table(hinst, NULL, &tbl, &cnt) == 0) {
            g_1003b188 = cnt * 4;
            g_100628d8 = (unsigned long)malloc(g_1003b188);
            memcpy((void *)g_100628d8, tbl, g_1003b188);
            PD8_Free(tbl);
        }
        break;
    }
    case DLL_PROCESS_DETACH:
        if (g_100628d8) {
            free((void *)g_100628d8);
            g_100628d8 = 0;
        }
        g_1003b188 = 0;
        OutputDebugStringA("Pd3d8.dll: Leaks check\n");
        break;
    }
    return TRUE;
}

// FUNCTION: PD3D8 0x100042e0
int PD8_GetFVFVertexSize(DWORD fvf)
{
    int sz = 0;
    if (fvf & 0x40)
        sz += 4;
    if (fvf & 0x10)
        sz += 12;
    if (fvf & 0x80)
        sz += 4;
    if (fvf & 0x02)
        sz += 12;
    if (fvf & 0x04)
        sz += 16;

    DWORD tc = fvf & 0xf00;
    int n = 0;
    if (tc == 0x000)
        n = 0;
    else if (tc == 0x100)
        n = 1;
    else if (tc == 0x200)
        n = 2;
    else if (tc == 0x300)
        n = 3;
    else if (tc == 0x400)
        n = 4;
    else if (tc == 0x500)
        n = 5;
    else if (tc == 0x600)
        n = 6;
    else if (tc == 0x700)
        n = 7;
    else if (tc == 0x800)
        n = 8;

    return sz + n * 8;
}

// FUNCTION: PD3D8 0x100043a0
int PD8_Get_D3DFORMAT_info(D3DFORMAT fmt, PD8_fmtInfo *out)
{
    switch (fmt) {
    case 30: // D3DFMT_X4R4G4B4
        out->aLoss = 32;
        out->aShift = 0;
        out->rLoss = 4;
        out->rShift = 8;
        out->gLoss = 4;
        out->gShift = 4;
        out->bLoss = 4;
        out->bShift = 0;
        out->bpp = 16;
        return 1;
    case 26: // D3DFMT_A4R4G4B4
        out->aLoss = 4;
        out->aShift = 12;
        out->rLoss = 4;
        out->rShift = 8;
        out->gLoss = 4;
        out->gShift = 4;
        out->bLoss = 4;
        out->bShift = 0;
        out->bpp = 16;
        return 1;
    case 24: // D3DFMT_X1R5G5B5
        out->aLoss = 32;
        out->aShift = 0;
        out->rLoss = 3;
        out->rShift = 10;
        out->gLoss = 3;
        out->gShift = 5;
        out->bLoss = 3;
        out->bShift = 0;
        out->bpp = 16;
        return 1;
    case 25: // D3DFMT_A1R5G5B5
        out->aLoss = 7;
        out->aShift = 15;
        out->rLoss = 3;
        out->rShift = 10;
        out->gLoss = 3;
        out->gShift = 5;
        out->bLoss = 3;
        out->bShift = 0;
        out->bpp = 16;
        return 1;
    case 23: // D3DFMT_R5G6B5
        out->aLoss = 32;
        out->aShift = 0;
        out->rLoss = 3;
        out->rShift = 11;
        out->gLoss = 2;
        out->gShift = 5;
        out->bLoss = 3;
        out->bShift = 0;
        out->bpp = 16;
        return 1;
    case 20: // D3DFMT_R8G8B8
        out->aLoss = 32;
        out->aShift = 0;
        out->rLoss = 0;
        out->rShift = 16;
        out->gLoss = 0;
        out->gShift = 8;
        out->bLoss = 0;
        out->bShift = 0;
        out->bpp = 24;
        return 1;
    case 22: // D3DFMT_X8R8G8B8
        out->aLoss = 32;
        out->aShift = 0;
        out->rLoss = 0;
        out->rShift = 16;
        out->gLoss = 0;
        out->gShift = 8;
        out->bLoss = 0;
        out->bShift = 0;
        out->bpp = 32;
        return 1;
    case 21: // D3DFMT_A8R8G8B8
        out->aLoss = 0;
        out->aShift = 24;
        out->rLoss = 0;
        out->rShift = 16;
        out->gLoss = 0;
        out->gShift = 8;
        out->bLoss = 0;
        out->bShift = 0;
        out->bpp = 32;
        return 1;
    default:
        LG(1, "PD8_Get_D3DFORMAT_info failed, format; %d", fmt);
        return 0;
    }
}
