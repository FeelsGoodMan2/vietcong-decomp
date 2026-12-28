// pd3d8.dll - material copy, wind/UV animation, PRS matrix, point transform, block extraction.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

static inline char *DupMapStr(const char *s)
{
    if (!s)
        return NULL;
    char *p = (char *)HeapAlloc(g_heap, 0, strlen(s) + 1);
    strcpy(p, s);
    return p;
}

// FUNCTION: PD3D8 0x1000d020
void PD8_CopyMaterial(I3D_material *dst, const I3D_material *src)
{
    memset(dst, 0, sizeof(I3D_material));
    if (!src)
        return;

    dst->m_00 = src->m_00;
    dst->m_04 = src->m_04;
    strcpy(dst->m_name, src->m_name);

    if (src->m_maps[0]) {
        dst->m_maps[0] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[0]) + 1);
        strcpy(dst->m_maps[0], src->m_maps[0]);
    } else {
        dst->m_maps[0] = NULL;
    }

    if (src->m_maps[3]) {
        dst->m_maps[3] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[3]) + 1);
        strcpy(dst->m_maps[3], src->m_maps[3]);
    } else {
        dst->m_maps[3] = NULL;
    }

    if (src->m_maps[1]) {
        dst->m_maps[1] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[1]) + 1);
        strcpy(dst->m_maps[1], src->m_maps[1]);
    } else {
        dst->m_maps[1] = NULL;
    }

    if (src->m_maps[2]) {
        dst->m_maps[2] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[2]) + 1);
        strcpy(dst->m_maps[2], src->m_maps[2]);
    } else {
        dst->m_maps[2] = NULL;
    }

    if (src->m_maps[4]) {
        dst->m_maps[4] = (char *)HeapAlloc(g_heap, 0, strlen(src->m_maps[4]) + 1);
        strcpy(dst->m_maps[4], src->m_maps[4]);
    } else {
        dst->m_maps[4] = NULL;
    }

    dst->m_3c = src->m_3c;
    dst->m_tex = src->m_tex;
    dst->m_48 = src->m_48;
    dst->m_44 = src->m_44;
    dst->m_50 = src->m_50;
    dst->m_54 = src->m_54;
    dst->m_4c = src->m_4c;
    dst->m_58 = src->m_58;
    dst->m_5c = src->m_5c;
    dst->m_64 = src->m_64;
    dst->m_60 = src->m_60;
    dst->m_68 = src->m_68;
    dst->m_6c = src->m_6c;
    dst->m_70 = src->m_70;
    dst->m_71 = src->m_71;
}

struct PD8_windData {
    unsigned long m_flags;          // +0x00
    S_vector m_phase;               // +0x04
    S_vector m_freq;                // +0x10
    S_vector m_amp;                 // +0x1c
    S_vector m_baseRot;             // +0x28
    float m_burst;                  // +0x34
    float m_burstAmp;               // +0x38
    float m_burstDecay;             // +0x3c
};

// STUB: PD3D8 0x1000d250 float scheduling and stack slot layout
void I3D_obj::UpdateWindAnim(int checkZones)
{
    if (!g_1005bb0c)
        return;
    if (!REN_GetVideoOpt()->m_30)
        return;

    PD8_windData *w = (PD8_windData *)m_2c;
    if (w->m_flags & 1) {
        PD8_prs *prs = m_08->m_frame->m_prs;
        S_vector r;
        r.x = prs->rx;
        r.y = prs->ry;
        r.z = prs->rz;
        w->m_baseRot = r;
        w->m_flags &= ~1;
    }

    if (*(float *)&g_1005bac0 <= 0.0f)
        return;

    w->m_phase.x += *(float *)&g_1005bac0 * w->m_freq.x;
    w->m_phase.y += *(float *)&g_1005bac0 * w->m_freq.y;
    w->m_phase.z += *(float *)&g_1005bac0 * w->m_freq.z;

    if (checkZones && w->m_burst <= 0.0f && g_10062f1c != 0) {
        PD8_objBounds *b = m_0c;
        if ((b->m_flags & 4) || (b->m_frame->m_flags & 4) ||
            (b->m_frame->m_parent && b->m_frame->m_parent->HasFlag4())) {
            b->m_flags &= ~4;
            b->m_frame->UpdateMatrix();
            b->m_worldPos = PD8_TransformPoint(&b->m_localPos, &b->m_frame->m_worldMat);
        }

        S_vector wp = b->m_worldPos;
        b->m_frame->UpdateScale(NULL);
        float rad = b->m_frame->m_maxScale * b->m_rad;

        const PD8_sphere *zone = (const PD8_sphere *)g_10062dd0;
        unsigned int i = 0;
        while (i < g_10062f1c) {
            float rsum = rad + zone->m_rad;
            float dx = wp.x - zone->m_pos.x;
            float dy = wp.y - zone->m_pos.y;
            float dz = wp.z - zone->m_pos.z;
            if (dx * dx + dy * dy + dz * dz < rsum * rsum) {
                w->m_burst = 1.0f;
                w->m_burstAmp = (((float)rand() * 6.10370189e-05f - 1.0f) * 0.2f + 1.0f) *
                    *(float *)&g_10062980[i] + 4.0f;
                w->m_burstDecay = ((float)rand() * 6.10370189e-05f - 1.0f) * 0.3f + 1.0f;
                break;
            }
            ++i;
            ++zone;
        }
    }

    w->m_burst -= *(float *)&g_1005bac0 * w->m_burstDecay;
    float env;
    if (w->m_burst >= 0.8f)
        env = (1.0f - w->m_burst) * 5.0f;
    else if (w->m_burst > 0.0f)
        env = w->m_burst * 1.25f;
    else
        env = 0.0f;

    float scale = env * w->m_burstAmp + 1.0f;
    PD8_frame *frame = m_08->m_frame;
    frame->m_prs->rx = (float)sin(w->m_phase.x) * w->m_amp.x * scale + w->m_baseRot.x;
    frame->m_prs->ry = (float)sin(w->m_phase.y) * w->m_amp.y * scale + w->m_baseRot.y;
    frame->m_prs->rz = (float)sin(w->m_phase.z) * w->m_amp.z * scale + w->m_baseRot.z;
    frame->m_flags |= 4;
}

// SIZE 0x24
struct PD8_uvLayer {
    BYTE m_waveMode;                // +0x00
    BYTE m_sinU;                    // +0x01
    BYTE m_sinV;                    // +0x02
    BYTE _03;
    float m_u;                      // +0x04
    float m_v;                      // +0x08
    float m_periodU;                // +0x0c
    float m_periodV;                // +0x10
    float m_baseU;                  // +0x14
    float m_ampU;                   // +0x18
    float m_baseV;                  // +0x1c
    float m_ampV;                   // +0x20
};

struct PD8_uvAnim {
    float m_time;                   // +0x00
    BYTE m_enabled[3];              // +0x04
    BYTE _07;
    PD8_uvLayer m_layers[3];        // +0x08
};

// FUNCTION: PD3D8 0x1000d560
void I3D_obj::UpdateUVAnim()
{
    PD8_uvAnim *a = (PD8_uvAnim *)m_2c;
    a->m_time += *(float *)&g_1005bac0;

    for (unsigned int i = 0; i < 3; i++) {
        if (!a->m_enabled[i])
            continue;
        PD8_uvLayer *l = &a->m_layers[i];
        if (l->m_waveMode) {
            if (l->m_ampU != 0.0f) {
                if (l->m_sinU) {
                    l->m_u = (float)sin((float)fmod(a->m_time, l->m_periodU) * 6.28318548f / l->m_periodU) * l->m_ampU + l->m_baseU;
                } else {
                    float t = (float)fmod(a->m_time, l->m_periodU) / l->m_periodU;
                    if (t < 0.5f)
                        l->m_u = (t * l->m_ampU) * 2.0f + l->m_baseU;
                    else
                        l->m_u = (1.0f - (t - 0.5f) * 2.0f) * l->m_ampU + l->m_baseU;
                }
            }
            if (l->m_ampV != 0.0f) {
                if (l->m_sinV) {
                    l->m_v = (float)sin((float)fmod(a->m_time, l->m_periodV) * 6.28318548f / l->m_periodV) * l->m_ampV + l->m_baseV;
                } else {
                    float t = (float)fmod(a->m_time, l->m_periodV) / l->m_periodV;
                    if (t < 0.5f)
                        l->m_v = (t * l->m_ampV) * 2.0f + l->m_baseV;
                    else
                        l->m_v = (1.0f - (t - 0.5f) * 2.0f) * l->m_ampV + l->m_baseV;
                }
            }
        } else {
            l->m_u += *(float *)&g_1005bac0 * l->m_periodU;
            l->m_v += *(float *)&g_1005bac0 * l->m_periodV;
        }
    }
}

// STUB: PD3D8 0x1000d690 register allocation in string append loop
void I3D_obj::GetDebugMatString(char *buf)
{
    PD8_mesh *mesh = m_meshes[0];
    int pos = strlen(buf);
    PD8_meshBlock *blk = mesh->m_blocks;

    for (unsigned int i = 0; i < mesh->m_numBlocks; i++, blk++) {
        I3D_material *mat = blk->m_mat;
        char c;

        if (!mat) {
            c = 'X';
        } else {
            switch (mat->m_04) {
            case 0: c = 'N'; break;
            case 2: c = '3'; break;
            case 3: c = '0'; break;
            case 4: c = '2'; break;
            case 1: c = '1'; break;
            case 5: c = '4'; break;
            }
        }

        buf[pos++] = c;
        char tmp[16];
        sprintf(tmp, "%d", blk->m_40);
        memcpy(&buf[pos], tmp, strlen(tmp));
        pos += strlen(tmp);
    }

    buf[pos] = 0;
}

// STUB: PD3D8 0x1000e200 float operand order in homogeneous multiply
S_vector PD8_TransformPoint(const S_vector *v, const D3DMATRIX *m)
{
    if (!m)
        return *v;

    S_vector r;
    float invW = 1.0f / ((m->m[2][3] * v->z + m->m[0][3] * v->x) + m->m[1][3] * v->y + m->m[3][3]);
    r.x = ((m->m[2][0] * v->z + m->m[1][0] * v->y) + v->x * m->m[0][0] + m->m[3][0]) * invW;
    r.y = ((m->m[2][1] * v->z + m->m[0][1] * v->x) + m->m[1][1] * v->y + m->m[3][1]) * invW;
    r.z = ((m->m[2][2] * v->z + m->m[0][2] * v->x) + m->m[1][2] * v->y + m->m[3][2]) * invW;
    return r;
}

// STUB: PD3D8 0x1000e3e0 register allocation in all-blocks loop
void I3D_obj::GetBlockData(PD8_blockData *data)
{
    PD8_mesh *mesh = m_meshes[0];
    if (data->m_block < mesh->m_numBlocks) {
        PD8_meshBlock *blk = &mesh->m_blocks[data->m_block];
        unsigned int faces = blk->m_08;
        if (data->m_numFaces < faces) {
            data->m_numFaces = faces;
            data->m_valid = 0;
            return;
        }
        data->m_numFaces = faces;
        data->m_valid = 1;
        S_vector *dst = data->m_verts;
        unsigned int i;
        for (i = 0; i < blk->m_08 * 3; i++) {
            unsigned short idx = ((const unsigned short *)blk->m_58)[i];
            *dst++ = blk->m_44[idx];
        }
        if (data->m_faceMats) {
            for (i = 0; i < blk->m_08; i++)
                data->m_faceMats[i] = blk->m_mat;
        }
        return;
    }

    unsigned int total = 0;
    unsigned int b;
    for (b = 0; b < mesh->m_numBlocks; b++)
        total += mesh->m_blocks[b].m_08;
    if (data->m_numFaces < total) {
        data->m_numFaces = total;
        data->m_valid = 0;
        return;
    }

    data->m_numFaces = total;
    data->m_valid = 1;
    S_vector *dst = data->m_verts;
    unsigned int matIdx = 0;
    for (b = 0; b < mesh->m_numBlocks; b++) {
        PD8_meshBlock *blk = &mesh->m_blocks[b];
        unsigned int i;
        for (i = 0; i < blk->m_08 * 3; i++) {
            unsigned short idx = ((const unsigned short *)blk->m_58)[i];
            *dst++ = blk->m_44[idx];
        }
        if (data->m_faceMats) {
            for (i = 0; i < blk->m_08; i++)
                data->m_faceMats[matIdx++] = blk->m_mat;
        }
    }
}

// FUNCTION: PD3D8 0x1000e5a0
void I3D_obj::CopyPropsFrom(const I3D_obj *src)
{
    if (m_lodType == 1) {
        PD8_lodGroup *dstLg = m_18;
        PD8_lodGroup *srcLg = src->m_18;
        for (unsigned int i = 0; i < dstLg->m_count; i++)
            dstLg->m_08[i] = srcLg->m_08[i];
        dstLg->m_00 = srcLg->m_00;
    }
    m_objFlags = src->m_objFlags;
    m_28->m_14 = src->m_28->m_14;
    m_28->m_18 = src->m_28->m_18;
    m_28->m_14 = (m_28->m_14 > 0.0f) ? m_28->m_14 : 0.0f;
    m_28->m_18 = (m_28->m_18 > 0.0f) ? m_28->m_18 : 0.0f;
    m_28->m_0c = src->m_28->m_0c;
    m_28->m_10 = src->m_28->m_10;
}

// FUNCTION: PD3D8 0x1000e660
void PD8_BuildPRSMatrix(D3DMATRIX *out, float rx, float ry, float rz, float sx, float sy, float sz, float px, float py, float pz)
{
    float cx = (float)cos(rx);
    float cy = (float)cos(ry);
    float cz = (float)cos(rz);
    float sinx = (float)sin(rx);
    float siny = (float)sin(ry);
    float sinz = (float)sin(rz);

    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = px;
    out->m[3][1] = py;
    out->m[3][2] = pz;
    out->m[3][3] = 1.0f;

    out->m[0][0] = cz * cy * sx;
    out->m[0][1] = -(sinz * cy * sx);
    out->m[0][2] = siny * sx;

    out->m[1][0] = (siny * sinx * cz + sinz * cx) * sy;
    out->m[1][1] = (cz * cx * sy) - (sinz * siny * sinx * sy);
    out->m[1][2] = -(sinx * cy * sy);

    out->m[2][0] = (sinz * sinx * sz) - (siny * cz * cx * sz);
    out->m[2][1] = (sinz * siny * cx + sinx * cz) * sz;
    out->m[2][2] = cy * cx * sz;
}

// STUB: PD3D8 0x1000e7b0 register allocation in UV copy loop
void I3D_obj::ExtractVertsUV(PD8_vertUvOut *out)
{
    PD8_mesh *mesh = m_meshes[0];
    out->m_numVerts = 0;
    if (!out->m_buf) {
        for (unsigned int i = 0; i < mesh->m_numBlocks; i++)
            out->m_numVerts += mesh->m_blocks[i].m_08 * 3;
        return;
    }

    BYTE *dst = out->m_buf;
    for (unsigned int i = 0; i < mesh->m_numBlocks; i++) {
        PD8_meshBlock *blk = &mesh->m_blocks[i];
        out->m_numVerts += blk->m_08 * 3;
        for (unsigned int k = 0; k < blk->m_08 * 3; k++) {
            // Original bug: indexes blk->m_58 by outer block index i instead of k.
            unsigned short idx = ((const unsigned short *)blk->m_58)[i];
            *(S_vector *)dst = blk->m_44[idx];
            *(DWORD *)(dst + 12) = 0xffffffff;
            dst += 16;
            unsigned short idx2 = ((const unsigned short *)blk->m_58)[i];
            const float *uv = &((const float *)blk->m_50)[idx2 * blk->m_28 * 2];
            *(float *)dst = uv[0];
            *(float *)(dst + 4) = uv[1];
            dst += 8;
        }
    }
}
