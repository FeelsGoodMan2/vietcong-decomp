// pd3d8.dll - mesh builder (PD8_BuildMesh), texture loader (Vf101), and LDT geometry exporter (I3D_obj::Vf010).

#include <stdio.h>
#include <string.h>
#include "driver.h"

// STUB: PD3D8 0x1000b1e0 register/loop scheduling in mesh block builder
void *PD8_BuildMesh(const I3D_meshDesc *desc, int c, I3D_obj *obj)
{
    PD8_mesh *mesh = (PD8_mesh *)HeapAlloc(g_heap, 0, sizeof(PD8_mesh));
    mesh->m_0c = 1;
    mesh->m_10 = 1;
    mesh->m_numBlocks = desc->m_numParts;

    unsigned int blkBytes = desc->m_numParts * sizeof(PD8_meshBlock);
    mesh->m_blocks = (PD8_meshBlock *)HeapAlloc(g_heap, 0, blkBytes);
    memset(mesh->m_blocks, 0, blkBytes);
    mesh->m_08 = (int)HeapAlloc(g_heap, 0, desc->m_numParts * 4);
    I3D_material **matArr = (I3D_material **)mesh->m_08;

    for (unsigned int i = 0; i < desc->m_numParts; i++) {
        PD8_meshBlock *blk = &mesh->m_blocks[i];
        PD8_meshPart *part = &desc->m_parts[i];

        if (part->m_mat) {
            blk->m_mat = g_driver->Vf043(part->m_mat);
            matArr[i] = blk->m_mat;
        } else {
            blk->m_mat = NULL;
            matArr[i] = NULL;
        }

        blk->m_08 = part->m_numFaces;
        blk->m_0c = part->m_numVerts;
        blk->m_40 = 0;
        blk->m_28 = 0;
        blk->m_2c = 0;
        blk->m_vbStride = part->m_stride;
        blk->m_posOff = 0;
        blk->m_34 = 0;
        blk->m_normOff = 0;
        blk->m_3c = 0;
        blk->m_5c = part->m_fvf;
        blk->m_50 = NULL;
        blk->m_54 = NULL;
        blk->m_48 = NULL;

        if ((part->m_fvf & 0xf00) < 1) {
            blk->m_5c |= 0x100;
            blk->m_28 = 1;
            blk->m_50 = HeapAlloc(g_heap, 0, part->m_numVerts * 8);
            blk->m_vbStride += 8;
        }

        blk->m_vb = NULL;
        blk->m_ib = NULL;

        const BYTE *srcVerts = part->m_verts;
        unsigned int off = 0;

        if (part->m_fvf & 0x0e) {
            blk->m_44 = (S_vector *)HeapAlloc(g_heap, 0, part->m_numVerts * 12);
            for (unsigned int v = 0; v < part->m_numVerts; v++) {
                const S_vector *sv = (const S_vector *)(srcVerts + v * part->m_stride);
                blk->m_44[v] = *sv;
            }
            blk->m_posOff = 0;
            blk->m_2c = 0;
            blk->m_48 = NULL;
            off = 12;

            switch (part->m_fvf & 0x0e) {
            case 6:  blk->m_2c = 1; break;
            case 8:  blk->m_2c = 2; break;
            case 10: blk->m_2c = 3; break;
            case 12: blk->m_2c = 4; break;
            }

            if (blk->m_2c > 0) {
                blk->m_48 = (unsigned long *)HeapAlloc(g_heap, 0, blk->m_2c * part->m_numVerts * 4);
                for (unsigned int v = 0; v < part->m_numVerts; v++) {
                    memcpy(&blk->m_48[v * blk->m_2c], srcVerts + v * part->m_stride + 12, blk->m_2c * 4);
                }
                blk->m_34 = 12;
                off = 12 + blk->m_2c * 4;
            }
        }

        if (part->m_fvf & 0x10) {
            blk->m_4c = (S_vector *)HeapAlloc(g_heap, 0, part->m_numVerts * 12);
            for (unsigned int v = 0; v < part->m_numVerts; v++) {
                const S_vector *sn = (const S_vector *)(srcVerts + v * part->m_stride + off);
                blk->m_4c[v] = *sn;
            }
            blk->m_normOff = off;
            off += 12;
        }

        blk->m_28 = (part->m_fvf >> 8) & 0xf;
        if (!blk->m_50)
            blk->m_50 = HeapAlloc(g_heap, 0, part->m_numVerts * blk->m_28 * 8);
        if (!blk->m_54 && *(const int *)((const BYTE *)desc + 0x7c) == 1)
            blk->m_54 = HeapAlloc(g_heap, 0, part->m_numVerts * 8);

        if (part->m_fvf & 0xf00) {
            unsigned int lmIdx = 0;
            DWORD *uvDst = (DWORD *)blk->m_50;
            DWORD *lmDst = (DWORD *)blk->m_54;
            for (unsigned int v = 0; v < part->m_numVerts; v++) {
                for (unsigned int t = 0; t < blk->m_28; t++) {
                    const DWORD *st = (const DWORD *)(srcVerts + v * part->m_stride + off + t * 8);
                    uvDst[(v * blk->m_28 + t) * 2] = st[0];
                    uvDst[(v * blk->m_28 + t) * 2 + 1] = st[1];
                    if (t + 1 == blk->m_28 && lmDst) {
                        lmDst[lmIdx++] = uvDst[(v * blk->m_28 + t) * 2];
                        lmDst[lmIdx++] = uvDst[(v * blk->m_28 + t) * 2 + 1];
                    }
                }
            }
        }

        blk->m_3c = off;
        if (blk->m_mat) {
            if (blk->m_mat->m_maps[0]) blk->_04 |= 0x200;
            if (blk->m_mat->m_maps[1]) blk->_04 |= 0x400;
            if (blk->m_mat->m_maps[2]) blk->_04 |= 0x800;
            if (blk->m_mat->m_3c)      blk->_04 |= 0x100;
            if (blk->m_mat->m_maps[3]) blk->_04 |= 0x1000;
            if (blk->m_mat->m_maps[4]) {
                if (!(blk->m_mat->m_00 & 8))
                    blk->_04 |= 0x100;
                else
                    blk->_04 |= 0x2000;
            }
        }

        blk->m_58 = HeapAlloc(g_heap, 0, part->m_numFaces * 12);
        WORD *idxDst = (WORD *)blk->m_58;
        const DWORD *idxSrc = part->m_indices;
        for (unsigned int f = 0; f < part->m_numFaces; f++) {
            idxDst[f * 3 + 0] = (WORD)idxSrc[f * 3 + 0];
            idxDst[f * 3 + 1] = (WORD)idxSrc[f * 3 + 2];
            idxDst[f * 3 + 2] = (WORD)idxSrc[f * 3 + 1];
        }

        if (blk->_04 & 0x200)  blk->m_40 += 2;
        if (blk->_04 & 0x100)  blk->m_40 += 1;
        if (blk->_04 & 0x400)  blk->m_40 += 4;
        if (blk->_04 & 0x800)  blk->m_40 += 8;
        if (blk->_04 & 0x1000) {
            if (blk->m_mat->m_60 & 0x800000)
                blk->m_40 += 0x40;
            else
                blk->m_40 += 0x10;
        }
        if (blk->_04 & 0x2000) blk->m_40 += 0x20;

        blk->CreateBuffers();
        BES_CalculateBSphere((I3D_CreateObjectProp *)desc, i, (c_Vector3 *)&blk->m_spherePos, &blk->m_sphereRad, NULL);
    }

    if (g_numMeshes == g_maxMeshes) {
        g_maxMeshes += 500;
        PD8_mesh **newArr = (PD8_mesh **)HeapAlloc(g_heap, 0, g_maxMeshes * 4);
        for (unsigned int k = 0; k < g_numMeshes; k++)
            newArr[k] = g_meshes[k];
        if (g_meshes)
            HeapFree(g_heap, 0, g_meshes);
        g_meshes = newArr;
    }

    g_meshes[g_numMeshes++] = mesh;
    return mesh;
}

// STUB: PD3D8 0x10018650 stack/register scheduling in texture loader
int I3D_Driver::Vf101(const char *name, int flags, int origSlot)
{
    char fullPath[0x124];
    char shortName[0x124];
    char msg[0x100];
    int searchFlag = flags & 2;

    if (searchFlag) {
        if (!origSlot) {
            int found = g_driver->Vf108(name);
            if (found) {
                Vf104(found);
                return found;
            }
        }
        if (name[0] == '*') {
            int slot = PD8_LoadIFL(name, flags, origSlot);
            if (slot)
                g_texRefs.Insert(slot);
            return slot;
        }
        fullPath[0] = '\0';
        if (!Vf099(name, fullPath)) {
            LG(1, "I3D_Driver::TEX_Load: failed to find texture '%s'", name);
            return 0;
        }
        COM_TXT_ConvertToSmallCaseString(fullPath);
        strcpy(shortName, fullPath);
        COM_TXT_leave_filename(shortName);
    } else {
        strcpy(shortName, name);
        COM_TXT_leave_filename(shortName);
        if (!origSlot) {
            int found = g_driver->Vf108(shortName);
            if (found) {
                Vf104(found);
                return found;
            }
        }
        strcpy(fullPath, name);
    }

    if (!BF_FileExist(fullPath)) {
        LG(11, "Texture not found: %s", fullPath);
        return 0;
    }

    COM_INFW_SetText("TEX_Load: %s", fullPath);
    sprintf(msg, "Loading texture: %s", name);
    COM_LDR_UpdTxt(msg);
    COM_CSM_Tick((unsigned long)fullPath, 0);

    st_img_imageinfo img;
    img.m_00 = (g_texInitFlags & 1) ? 0 : g_1008317c;

    if (g_1008ba60) {
        if (!origSlot) {
            img.m_data = NULL;
            IMG_GetImageInfo(fullPath, &img);
            if (img.m_bpp == 4)
                img.m_flags |= 1;
        } else {
            char *existing = g_mtex[origSlot]->m_name;
            int dot = strlen(existing) - 1;
            while (dot >= 0 && existing[dot] != '.')
                dot--;
            if (dot >= 0 && stricmp(existing + dot, ".dds") == 0 && g_mtex[origSlot]->m_firstLevel > 0) {
                if (!IMG_LoadDDSFromNthMipmap(g_mtex[origSlot]->m_name, &img, g_mtex[origSlot]->m_firstLevel)) {
                    LG(11, "Texture load failed: %s", g_mtex[origSlot]->m_name);
                    return 0;
                }
            } else {
                if (!IMG_LoadImage(fullPath, &img)) {
                    LG(11, "Texture load failed: %s", fullPath);
                    return 0;
                }
            }
        }
    } else {
        if (!IMG_LoadImage(fullPath, &img)) {
            LG(11, "Texture load failed: %s", fullPath);
            return 0;
        }
    }

    if (!COM_is_pow2(img.m_height) || !COM_is_pow2(img.m_width)) {
        LG(11, "Texture wrong size: %s  (%d x %d)", fullPath, img.m_width, img.m_height);
        if (img.m_data)
            IMG_Free(img.m_data);
        return 0;
    }

    if (img.m_width > g_maxTextureWidth || img.m_height > g_maxTextureHeight) {
        if (img.m_format != 0) {
            COM_message("ToDo: I3D_Driver::TEX_Load 001");
        } else if (!g_1008ba60 || img.m_data) {
            PD8_DownsampleImage(&img, g_maxTextureWidth, g_maxTextureHeight);
        }
    }

    int mipmap = (~flags) & 1;
    int slot;
    if (img.m_format == 0) {
        slot = PD8_CreateTexFromImg(&img, mipmap, origSlot);
    } else {
        slot = PD8_CreateTexFromDDS(&img, mipmap, origSlot);
        if (!(flags & 1) && (unsigned int)g_mtex[slot]->m_2c < 2) {
            LG(2, "I3D_Driver::TEX_Load(): Texture '%s' with only one mipmap detected. Potential maker of 'Out of memory' error.", fullPath);
        }
    }

    if (!origSlot) {
        if (g_1008ba60)
            LG(13, "Texture %s checked : %d", fullPath, slot);
        else
            LG(13, "Texture %s loaded : %d", fullPath, slot);

        if ((unsigned int)slot >= (unsigned int)g_10083388)
            g_10083388 = slot + 1;

        if (g_1008ba60) {
            int len = strlen(fullPath) + 1;
            g_mtex[slot]->m_name = (char *)HeapAlloc(g_heap, 0, len);
            memcpy(g_mtex[slot]->m_name, fullPath, len);

            len = strlen(name) + 1;
            g_mtex[slot]->m_0c = HeapAlloc(g_heap, 0, len);
            memcpy(g_mtex[slot]->m_0c, name, len);
        } else {
            if (searchFlag)
                COM_TXT_CutFilenameExtension(shortName);

            int len = strlen(shortName) + 1;
            g_mtex[slot]->m_name = (char *)HeapAlloc(g_heap, 0, len);
            memcpy(g_mtex[slot]->m_name, shortName, len);

            len = strlen(shortName) + 1;
            g_mtex[slot]->m_0c = HeapAlloc(g_heap, 0, len);
            memcpy(g_mtex[slot]->m_0c, shortName, len);
        }
    } else {
        if (g_1008ba60)
            LG(13, "Texture %s loaded : %d", fullPath, origSlot);
        else
            LG(13, "Texture %s reloaded : %d", fullPath, origSlot);
    }

    if (img.m_data)
        IMG_Free(img.m_data);

    PD8_Nop();
    g_texRefs.Insert(slot);

    if (g_1008ba60 && slot) {
        int cleanFlags = flags & ~2;
        g_mtex[slot]->m_40 = cleanFlags;
        if (cleanFlags & 4)
            g_mtex[slot]->m_3c = 1;
        else if (cleanFlags & 8)
            g_mtex[slot]->m_3c = 2;
        else if (cleanFlags & 0x10)
            g_mtex[slot]->m_3c = 3;
        else if (cleanFlags & 0x20)
            g_mtex[slot]->m_3c = 1000;
        else
            g_mtex[slot]->m_3c = 0;
    }

    return slot;
}

static inline S_vector TransformVec4(const S_vector *v, const D3DMATRIX *m)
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

// STUB: PD3D8 0x1000c860 matrix/loop scheduling in LDT geometry exporter
int I3D_obj::Vf010(int a, int b, int c, int d, int e, int f, int g)
{
    PD8_mesh *mesh = m_meshes[0];
    if (!mesh || !mesh->m_numBlocks)
        return 0;

    void ***outListPtr = (void ***)a;
    unsigned int *outCount = (unsigned int *)b;

    void **newList = (void **)HeapAlloc(g_heap, 0, (*outCount + mesh->m_numBlocks) * 4);
    memcpy(newList, *outListPtr, *outCount * 4);
    if (*outListPtr) {
        HeapFree(g_heap, 0, *outListPtr);
        *outListPtr = NULL;
    }
    *outListPtr = newList;

    PD8_frame *frame = m_08->m_frame;
    frame->UpdateMatrix();
    const D3DMATRIX *worldMat = &frame->m_worldMat;

    D3DMATRIX normBase = frame->UpdateMatrix();
    normBase.m[3][0] = 0.0f;
    normBase.m[3][1] = 0.0f;
    normBase.m[3][2] = 0.0f;

    float sx, sy, sz;
    PD8_ExtractMatrixScale(&normBase, &sx, &sy, &sz);

    D3DMATRIX invScale;
    memset(&invScale, 0, sizeof(invScale));
    invScale.m[0][0] = 1.0f / sx;
    invScale.m[1][1] = 1.0f / sy;
    invScale.m[2][2] = 1.0f / sz;
    invScale.m[3][3] = 1.0f;

    D3DMATRIX normMat;
    memset(&normMat, 0, sizeof(normMat));
    for (int r = 0; r < 4; r++) {
        for (int col = 0; col < 4; col++) {
            for (int k = 0; k < 4; k++)
                normMat.m[r][col] += invScale.m[r][k] * normBase.m[k][col];
        }
    }

    __int64 baseId = ((__int64)(int)this) * 0x100000000I64;

    for (unsigned int bi = 0; bi < mesh->m_numBlocks; bi++) {
        PD8_meshBlock *blk = &mesh->m_blocks[bi];
        BYTE *dst = (BYTE *)HeapAlloc(g_heap, 0, 0x50);
        newList[*outCount] = dst;
        memset(dst, 0, 0x50);
        (*outCount)++;

        *(__int64 *)(dst + 0x10) = baseId + (__int64)(int)blk;
        *(I3D_obj **)(dst + 0x18) = this;
        *(int *)(dst + 0x1c) = c;
        *(int *)(dst + 0x20) = d;
        *(int *)(dst + 0x24) = m_28->m_0c;
        *(int *)(dst + 0x00) = e;
        *(int *)(dst + 0x08) = f;
        *(int *)(dst + 0x0c) = g;
        *(float *)(dst + 0x28) = (float)(unsigned int)m_28->m_10 * 0.01f;
        *(I3D_material **)(dst + 0x2c) = blk->m_mat;
        *(unsigned int *)(dst + 0x30) = blk->m_08;

        S_vector *outPos = (S_vector *)HeapAlloc(g_heap, 0, blk->m_08 * 36);
        float *outUv = (float *)HeapAlloc(g_heap, 0, blk->m_08 * 24);
        S_vector *outNorm = (S_vector *)HeapAlloc(g_heap, 0, blk->m_08 * 36);
        void *buf44 = HeapAlloc(g_heap, 0, blk->m_08 * 24);
        void *buf48 = HeapAlloc(g_heap, 0, blk->m_08 * 4);

        *(S_vector **)(dst + 0x34) = outPos;
        *(S_vector **)(dst + 0x38) = outNorm;
        *(float **)(dst + 0x3c) = outUv;
        *(void **)(dst + 0x44) = buf44;
        *(void **)(dst + 0x48) = buf48;

        const WORD *indices = (const WORD *)blk->m_58;
        const DWORD *srcUv = (const DWORD *)blk->m_50;
        for (unsigned int fi = 0; fi < blk->m_08; fi++) {
            for (int vi = 0; vi < 3; vi++) {
                unsigned int idx = indices[fi * 3 + vi];
                outPos[fi * 3 + vi] = TransformVec4(&blk->m_44[idx], worldMat);
                outNorm[fi * 3 + vi] = TransformVec4(&blk->m_4c[idx], &normMat);
                ((DWORD *)outUv)[(fi * 3 + vi) * 2 + 0] = srcUv[idx * blk->m_28 * 2 + 0];
                ((DWORD *)outUv)[(fi * 3 + vi) * 2 + 1] = srcUv[idx * blk->m_28 * 2 + 1];
            }
        }
    }

    return 0;
}
