// pd3d8.dll - SPO sector assignment (1000e8c0), state block builder (Vf163), and lightmap loader (1000d8b0).

#include <string.h>
#include "driver.h"

static inline S_vector TransformPoint3(const S_vector *v, const D3DMATRIX *m)
{
    S_vector r;
    if (!m) {
        r = *v;
        return r;
    }
    float invW = 1.0f / (v->x * m->m[0][3] + v->y * m->m[1][3] + v->z * m->m[2][3] + m->m[3][3]);
    r.x = (v->x * m->m[0][0] + v->y * m->m[1][0] + v->z * m->m[2][0] + m->m[3][0]) * invW;
    r.y = (v->x * m->m[0][1] + v->y * m->m[1][1] + v->z * m->m[2][1] + m->m[3][1]) * invW;
    r.z = (v->x * m->m[0][2] + v->y * m->m[1][2] + v->z * m->m[2][2] + m->m[3][2]) * invW;
    return r;
}

struct PD8_objBBox {
    S_vector m_local[8];            // +0x00
    S_vector m_world[8];            // +0x60
    PD8_frame *m_frame;             // +0xc0
    unsigned long m_flags;          // +0xc4
};

// STUB: PD3D8 0x1000e8c0 inlined UpdateMatrix / loop register layout
void I3D_obj::Sub_1000e8c0()
{
    for (PD8_link *it = (PD8_link *)m_3c; it; it = it->m_next)
        COM_SPO_RemoveItem(it->m_item, this);

    PD8_link *newList = NULL;
    unsigned long numSectors = COM_SPO_GetNumberOfSectors();
    void **sectors = (void **)HeapAlloc(g_heap, 0, numSectors * 4);
    COM_SPO_GetAllSectorPointers(sectors, numSectors);

    PD8_objBBox *bb = (PD8_objBBox *)_10;
    if ((bb->m_flags & 4) || (bb->m_frame->m_flags & 4) || (bb->m_frame->m_parent && bb->m_frame->m_parent->HasFlag4())) {
        bb->m_flags &= ~4;
        bb->m_frame->UpdateMatrix();
        const D3DMATRIX *mat = &bb->m_frame->m_worldMat;
        for (int c = 0; c < 8; c++)
            bb->m_world[c] = TransformPoint3(&bb->m_local[c], mat);
    }

    S_vector objMin = bb->m_world[0];
    S_vector objMax = bb->m_world[0];
    for (int c = 1; c < 8; c++) {
        if (bb->m_world[c].x < objMin.x) objMin.x = bb->m_world[c].x;
        if (bb->m_world[c].y < objMin.y) objMin.y = bb->m_world[c].y;
        if (bb->m_world[c].z < objMin.z) objMin.z = bb->m_world[c].z;
        if (bb->m_world[c].x > objMax.x) objMax.x = bb->m_world[c].x;
        if (bb->m_world[c].y > objMax.y) objMax.y = bb->m_world[c].y;
        if (bb->m_world[c].z > objMax.z) objMax.z = bb->m_world[c].z;
    }

    for (unsigned long s = 0; s < numSectors; s++) {
        s_NOD *nod = COM_SPO_GetSPOSectorNOD(sectors[s]);
        s_NOD *nod2 = COM_SPO_GetSPOSectorNOD(sectors[s]);
        BYTE *geom = *(BYTE **)((BYTE *)nod2 + 0x80);
        BYTE *hull = *(BYTE **)(geom + 0x0c);
        int inside = 0;

        if (!hull) {
            for (int k = 0; k < 8; k++) {
                if (COM_SPO_FindSectorFromPoint((c_Vector3 *)&bb->m_world[k]) == sectors[s]) {
                    inside = 1;
                    break;
                }
            }
        } else {
            S_vector *verts = *(S_vector **)(hull + 8);
            PD8_frame *sfr = *(PD8_frame **)((BYTE *)nod + 4);
            sfr->UpdateMatrix();
            S_vector p0 = TransformPoint3(&verts[0], &sfr->m_worldMat);
            S_vector secMin = p0;
            S_vector secMax = p0;

            unsigned int numVerts = *(WORD *)(hull + 2);
            for (unsigned int v = 1; v < numVerts; v++) {
                verts = *(S_vector **)(hull + 8);
                sfr = *(PD8_frame **)((BYTE *)nod + 4);
                sfr->UpdateMatrix();
                S_vector p = TransformPoint3(&verts[v], &sfr->m_worldMat);
                if (p.x < secMin.x) secMin.x = p.x;
                if (p.y < secMin.y) secMin.y = p.y;
                if (p.z < secMin.z) secMin.z = p.z;
                if (p.x > secMax.x) secMax.x = p.x;
                if (p.y > secMax.y) secMax.y = p.y;
                if (p.z > secMax.z) secMax.z = p.z;
            }

            if (objMin.x <= secMax.x && objMin.y <= secMax.y && objMin.z <= secMax.z
                && objMax.x >= secMin.x && objMax.y >= secMin.y && objMax.z >= secMin.z)
            {
                inside = 1;
            }
        }

        if (inside) {
            PD8_link *node = m_3c;
            if (node) {
                m_3c = node->m_next;
            } else {
                node = (PD8_link *)HeapAlloc(g_heap, 0, sizeof(PD8_link));
            }
            node->m_item = sectors[s];
            node->m_next = newList;
            newList = node;

            if (m_item) {
                BYTE *col = (BYTE *)m_item;
                *(void **)(col + 4) = COM_SPO_InsertItem(
                    sectors[s], this,
                    *(_collision_design_template **)(col + 8),
                    (s_SPO_Location *)(col + 0x0c));
            }
        }
    }

    while (m_3c) {
        PD8_link *node = m_3c;
        m_3c = node->m_next;
        HeapFree(g_heap, 0, node);
    }
    m_3c = newList;

    if (sectors)
        HeapFree(g_heap, 0, sectors);
}

struct PD8_sbDesc {
    unsigned int m_count;           // +0x00
    unsigned int *m_stages;         // +0x04
    unsigned int *m_ids;            // +0x08
    unsigned int *m_values;         // +0x0c
};

static inline DWORD MapCompFunc(unsigned int v)
{
    switch (v) {
    case 1: return 2;
    case 2: return 3;
    case 3: return 4;
    case 4: return 5;
    case 5: return 7;
    case 6: return 6;
    case 7: return 8;
    default:
        LG(1, "PD8_GetCOMPFUNC_from_i3d: %d", v);
        return 1;
    }
}

// STUB: PD3D8 0x10014a60 switch jump table / register layout in state block builder
unsigned long I3D_Driver::Vf163(int a, int b)
{
    const PD8_sbDesc *desc = (const PD8_sbDesc *)a;
    int *outUsesTexTransform = (int *)b;

    g_lastResult = g_d3dDevice->BeginStateBlock();
    *outUsesTexTransform = 0;

    unsigned int maxStage = 0;
    static const DWORD zbufTypes[2] = { 1, 2 };

    for (unsigned int i = 0; i < desc->m_count; i++) {
        unsigned int id = desc->m_ids[i];
        unsigned int val = desc->m_values[i];

        switch (id) {
        case 1:
            g_d3dDevice->SetRenderState(14, val);
            break;
        case 2:
            g_d3dDevice->SetRenderState(D3DRS_ZENABLE, val ? zbufTypes[g_100729e8] : 0);
            break;
        case 3:
            g_d3dDevice->SetRenderState(23, MapCompFunc(val));
            break;
        case 11:
            g_d3dDevice->SetRenderState(15, val);
            break;
        case 12:
            g_d3dDevice->SetRenderState(25, MapCompFunc(val));
            break;
        case 13:
            g_d3dDevice->SetRenderState(24, val);
            break;
        case 20: {
            DWORD cull;
            if (val == 1)
                cull = 1;
            else if (val == 2)
                cull = 2;
            else if (val == 3)
                cull = 3;
            else {
                LG(1, "I3D_Driver::SB_Create : I3D_SB_ITEM_ID_CULLMODE : %d", val);
                cull = 1;
            }
            g_d3dDevice->SetRenderState(D3DRS_CULLMODE, cull);
            break;
        }
        case 21:
            switch (val) {
            case 1:
                g_d3dDevice->SetRenderState(27, 1);
                g_d3dDevice->SetRenderState(19, 1);
                g_d3dDevice->SetRenderState(20, 3);
                break;
            case 2:
                g_d3dDevice->SetRenderState(27, 1);
                g_d3dDevice->SetRenderState(19, 5);
                g_d3dDevice->SetRenderState(20, 2);
                break;
            case 3:
                g_d3dDevice->SetRenderState(27, 1);
                g_d3dDevice->SetRenderState(19, 5);
                g_d3dDevice->SetRenderState(20, 6);
                break;
            case 4:
                g_d3dDevice->SetRenderState(27, 1);
                g_d3dDevice->SetRenderState(19, 3);
                g_d3dDevice->SetRenderState(20, 4);
                break;
            }
            break;
        case 101: {
            unsigned int stage = desc->m_stages[i];
            if (maxStage < stage + 1)
                maxStage = stage + 1;
            switch (val) {
            case 11:
                g_d3dDevice->SetTextureStageState(stage, 1, 4);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 4, 4);
                g_d3dDevice->SetTextureStageState(stage, 5, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, stage ? 1 : 0);
                g_d3dDevice->SetTextureStageState(stage, 6, stage ? 1 : 0);
                break;
            case 12:
                g_d3dDevice->SetTextureStageState(stage, 1, 7);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 4, 4);
                g_d3dDevice->SetTextureStageState(stage, 5, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, stage ? 1 : 0);
                g_d3dDevice->SetTextureStageState(stage, 6, stage ? 1 : 0);
                break;
            case 13:
                g_d3dDevice->SetTextureStageState(stage, 1, 4);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 4, 7);
                g_d3dDevice->SetTextureStageState(stage, 5, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, stage ? 1 : 0);
                g_d3dDevice->SetTextureStageState(stage, 6, stage ? 1 : 0);
                break;
            case 14:
                g_d3dDevice->SetTextureStageState(stage, 1, 11);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 4, 4);
                g_d3dDevice->SetTextureStageState(stage, 5, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, stage ? 1 : 0);
                g_d3dDevice->SetTextureStageState(stage, 6, stage ? 1 : 0);
                break;
            case 15:
                g_d3dDevice->SetTextureStageState(stage, 1, 4);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 4, 2);
                g_d3dDevice->SetTextureStageState(stage, 5, 1);
                g_d3dDevice->SetTextureStageState(stage, 3, stage ? 1 : 0);
                break;
            case 16:
                g_d3dDevice->SetTextureStageState(stage, 1, 13);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, 1);
                g_d3dDevice->SetTextureStageState(stage, 4, 2);
                g_d3dDevice->SetTextureStageState(stage, 5, 1);
                g_d3dDevice->SetTextureStageState(stage, 6, 1);
                break;
            case 17:
                g_d3dDevice->SetTextureStageState(stage, 1, 4);
                g_d3dDevice->SetTextureStageState(stage, 2, 0);
                g_d3dDevice->SetTextureStageState(stage, 3, 1);
                g_d3dDevice->SetTextureStageState(stage, 4, 2);
                g_d3dDevice->SetTextureStageState(stage, 5, 1);
                g_d3dDevice->SetTextureStageState(stage, 6, 1);
                break;
            case 18:
                g_d3dDevice->SetTextureStageState(stage, 1, 4);
                g_d3dDevice->SetTextureStageState(stage, 2, 2);
                g_d3dDevice->SetTextureStageState(stage, 3, 1);
                if (stage == 0) {
                    g_d3dDevice->SetTextureStageState(stage, 4, 2);
                    g_d3dDevice->SetTextureStageState(stage, 5, 2);
                } else {
                    g_d3dDevice->SetTextureStageState(stage, 4, 4);
                    g_d3dDevice->SetTextureStageState(stage, 5, 2);
                    g_d3dDevice->SetTextureStageState(stage, 6, 1);
                }
                break;
            case 19:
                g_d3dDevice->SetTextureStageState(stage, 1, 3);
                g_d3dDevice->SetTextureStageState(stage, 2, stage ? 1 : 0);
                g_d3dDevice->SetTextureStageState(stage, 3, 2);
                break;
            }
            break;
        }
        case 102: {
            unsigned int stage = desc->m_stages[i];
            if (maxStage < stage + 1)
                maxStage = stage + 1;
            if (val < 100) {
                g_d3dDevice->SetTextureStageState(stage, 24, 0);
                g_d3dDevice->SetTextureStageState(stage, 11, val);
            } else {
                D3DMATRIX texMat;
                texMat.m[0][0] = 0.5f;  texMat.m[0][1] = 0.0f;  texMat.m[0][2] = 0.0f; texMat.m[0][3] = 0.0f;
                texMat.m[1][0] = 0.0f;  texMat.m[1][1] = -0.5f; texMat.m[1][2] = 0.0f; texMat.m[1][3] = 0.0f;
                texMat.m[2][0] = 0.0f;  texMat.m[2][1] = 0.0f;  texMat.m[2][2] = 1.0f; texMat.m[2][3] = 0.0f;
                texMat.m[3][0] = 1.0f;  texMat.m[3][1] = 1.0f;  texMat.m[3][2] = 0.0f; texMat.m[3][3] = 1.0f;
                g_d3dDevice->SetTransform(16 + stage, &texMat);
                g_d3dDevice->SetTextureStageState(stage, 24, 2);
                g_d3dDevice->SetTextureStageState(stage, 11, 0x30000);
                *outUsesTexTransform = 1;
            }
            break;
        }
        }
    }

    for (unsigned int s = maxStage; s < (unsigned int)Vf109(); s++) {
        g_d3dDevice->SetTextureStageState(s, 24, 0);
        g_d3dDevice->SetTextureStageState(s, 11, s);
        g_d3dDevice->SetTextureStageState(s, 1, 1);
        g_d3dDevice->SetTextureStageState(s, 4, 1);
    }

    DWORD token = 0;
    g_lastResult = g_d3dDevice->EndStateBlock(&token);
    LG(4, "SB created: %d", token);
    return token;
}

// STUB: PD3D8 0x1000d8b0 stack/loop register layout in lightmap loader
void I3D_obj::Sub_1000d8b0(void *param)
{
    *(int *)((BYTE *)param + 8) = 0;
    if (_24)
        return;

    s_I3D_LM_loaded *lm = LDT_LoadLightData(
        *(char **)param,
        *(unsigned long *)((BYTE *)param + 4),
        *(unsigned __int64 *)((BYTE *)m_08 + 0x50),
        this);
    if (!lm)
        return;

    PD8_mesh *mesh = m_meshes[0];
    unsigned int totalFaces = 0;
    unsigned int bi;
    for (bi = 0; bi < mesh->m_numBlocks; bi++)
        totalFaces += mesh->m_blocks[bi].m_08;

    if (totalFaces != lm->m_numFaces) {
        LG(2, "I3D_obj::_LoadLM: faces!=lm_faces (%d != %d)", totalFaces, lm->m_numFaces);
        LDT_ReleaseLoaded(lm);
        return;
    }

    BYTE descBuf[0x80];
    memset(descBuf, 0, sizeof(descBuf));
    I3D_meshDesc *newDesc = (I3D_meshDesc *)descBuf;
    newDesc->m_parts = (PD8_meshPart *)HeapAlloc(g_heap, 0, mesh->m_numBlocks * 100 * sizeof(PD8_meshPart));
    BYTE *tmpVerts = (BYTE *)HeapAlloc(g_heap, 0, 0x186a00);

    unsigned int faceBase = 0;
    for (bi = 0; bi < mesh->m_numBlocks; bi++) {
        PD8_meshBlock *blk = &mesh->m_blocks[bi];
        for (unsigned int fi = 0; fi < blk->m_08; fi++) {
            unsigned int gf = faceBase + fi;
            unsigned long lmId = lm->m_faceLmIds[gf];
            if (!lmId)
                continue;

            unsigned long lmW, lmH;
            LDT_GetMetrics(lmId, &lmW, &lmH);
            float invW = 1.0f / (float)lmW;
            float invH = 1.0f / (float)lmH;

            PD8_meshPart *dp = &newDesc->m_parts[newDesc->m_numParts];
            memset(dp, 0, sizeof(PD8_meshPart));
            dp->m_fvf = 0x12;

            unsigned int texCount = blk->m_mat->m_maps[4] ? (blk->m_28 - 1) : blk->m_28;
            switch (texCount) {
            case 0: dp->m_fvf |= 0x100; break;
            case 1: dp->m_fvf |= 0x200; break;
            case 2: dp->m_fvf |= 0x300; break;
            case 3: dp->m_fvf |= 0x400; break;
            default:
                COM_message("I3D_obj::RecreateBlocksLM failed 001: %d", blk->m_28);
                break;
            }
            dp->m_stride = PD8_GetFVFVertexSize(dp->m_fvf);

            BYTE *vp = tmpVerts;
            const WORD *indices = (const WORD *)blk->m_58;
            const DWORD *srcUv = (const DWORD *)blk->m_50;
            unsigned int copyUvs = blk->m_mat->m_maps[4] ? (blk->m_28 - 1) : blk->m_28;

            for (unsigned int fj = fi; fj < blk->m_08; fj++) {
                unsigned int gf2 = faceBase + fj;
                if (lm->m_faceLmIds[gf2] != lmId)
                    continue;

                for (int v = 0; v < 3; v++) {
                    unsigned int idx = indices[fj * 3 + v];
                    *(S_vector *)vp = blk->m_44[idx];
                    vp += 12;
                    *(S_vector *)vp = blk->m_4c[idx];
                    vp += 12;
                    for (unsigned int t = 0; t < copyUvs; t++) {
                        ((DWORD *)vp)[0] = srcUv[(idx * blk->m_28 + t) * 2 + 0];
                        ((DWORD *)vp)[1] = srcUv[(idx * blk->m_28 + t) * 2 + 1];
                        vp += 8;
                    }
                    float u = lm->m_uvs[(gf2 * 3 + v) * 2 + 0] * invW;
                    float tv = lm->m_uvs[(gf2 * 3 + v) * 2 + 1] * invH;
                    ((float *)vp)[0] = u;
                    ((float *)vp)[1] = tv;
                    vp += 8;
                }

                dp->m_numFaces++;
                lm->m_faceLmIds[gf2] = 0;
            }

            if (dp->m_numFaces > 0) {
                DWORD *newIdx = (DWORD *)HeapAlloc(g_heap, 0, dp->m_numFaces * 12);
                dp->m_indices = newIdx;
                for (unsigned int k = 0; k < dp->m_numFaces; k++) {
                    newIdx[k * 3 + 0] = k * 3 + 0;
                    newIdx[k * 3 + 1] = k * 3 + 2;
                    newIdx[k * 3 + 2] = k * 3 + 1;
                }
                dp->m_numVerts = dp->m_numFaces * 3;
                unsigned int vbytes = dp->m_numFaces * 3 * dp->m_stride;
                BYTE *newVerts = (BYTE *)HeapAlloc(g_heap, 0, vbytes);
                dp->m_verts = newVerts;
                memcpy(newVerts, tmpVerts, vbytes);

                dp->m_mat = (I3D_material *)HeapAlloc(g_heap, 0, sizeof(I3D_material));
                PD8_CopyMaterial(dp->m_mat, blk->m_mat);
                if (dp->m_mat->m_maps[4]) {
                    HeapFree(g_heap, 0, dp->m_mat->m_maps[4]);
                    dp->m_mat->m_maps[4] = NULL;
                    dp->m_mat->m_00 &= ~8;
                    dp->m_mat->m_3c = 0;
                    dp->m_mat->m_4c = 0;
                }
                dp->m_mat->m_3c = lmId;

                newDesc->m_numParts++;
                if (newDesc->m_numParts == 100) {
                    COM_message("I3D_obj::_LoadLM() failed 002");
                    break;
                }
            }
        }
        faceBase += blk->m_08;
    }

    if (tmpVerts)
        HeapFree(g_heap, 0, tmpVerts);

    if (m_meshes[1])
        ((PD8_refObj *)m_meshes[1])->Release((int)this);

    *(void **)(descBuf + 0x04) = (void *)m_30;
    *(int *)(descBuf + 0x7c) = 1;
    m_meshes[1] = (PD8_mesh *)PD8_BuildMesh(newDesc, (int)m_08, this);
    LDT_ReleaseLoaded(lm);
    *(int *)((BYTE *)param + 8) = 1;

    for (unsigned int p = 0; p < newDesc->m_numParts; p++) {
        PD8_meshPart *dp = &newDesc->m_parts[p];
        if (dp->m_mat->m_maps[0]) { HeapFree(g_heap, 0, dp->m_mat->m_maps[0]); dp->m_mat->m_maps[0] = NULL; }
        if (dp->m_mat->m_maps[1]) { HeapFree(g_heap, 0, dp->m_mat->m_maps[1]); dp->m_mat->m_maps[1] = NULL; }
        if (dp->m_mat->m_maps[2]) { HeapFree(g_heap, 0, dp->m_mat->m_maps[2]); dp->m_mat->m_maps[2] = NULL; }
        if (dp->m_mat->m_maps[3]) { HeapFree(g_heap, 0, dp->m_mat->m_maps[3]); dp->m_mat->m_maps[3] = NULL; }
        if (dp->m_mat) { HeapFree(g_heap, 0, dp->m_mat); dp->m_mat = NULL; }
        if (dp->m_indices) { HeapFree(g_heap, 0, (void *)dp->m_indices); dp->m_indices = NULL; }
        if (dp->m_verts) { HeapFree(g_heap, 0, (void *)dp->m_verts); dp->m_verts = NULL; }
    }
    if (newDesc->m_parts)
        HeapFree(g_heap, 0, newDesc->m_parts);
}
