// pd3d8.dll - font printf / unicode font rendering, and I3D_obj light-query / vertex-lock methods.

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "driver.h"
#include "fmtargs.h"

// Original used inline asm to forward varargs to sprintf; written with vsprintf.
// FUNCTION: PD3D8 0x1000a770
void __cdecl I3D_Driver::Vf063(float x, float y, int fnt, float sx, float sy, DWORD color, const char *fmt, ...)
{
    char buf[1000];
    FMT_SPRINTF(buf, fmt)
    Vf062(x, y, fnt, sx, sy, color, buf);
}

struct PD8_uniGlyph {
    unsigned short code;            // +0x00
    unsigned short x;               // +0x02
    unsigned short y;               // +0x04
    unsigned short w;               // +0x06
};

// FUNCTION: PD3D8 0x1000aa60
int I3D_Driver::Vf068(const PD8_fontDesc *desc)
{
    g_fontTex[9] = Vf101(desc->m_name, 0x11, 0);
    st_img_imageinfo img;
    IMG_GetImageInfo(desc->m_name, &img);
    if (!g_fontTex[9]) {
        COM_message("I3D_Driver::FntInitUnicode failed");
        return 0;
    }

    float invW = 1.0f / (float)img.m_width;
    float invH = 1.0f / (float)img.m_height;
    g_1003ab38 = desc->m_04;
    g_fonts[9] = (PD8_font *)HeapAlloc(g_heap, 0, desc->m_count * sizeof(PD8_fontChar));

    for (unsigned int i = 0; i < (unsigned int)desc->m_count; i++) {
        g_fonts[9]->m_chars[i].m_u0 = (float)((const PD8_uniGlyph *)desc->m_data)[i].x;
        g_fonts[9]->m_chars[i].m_v0 = (float)((const PD8_uniGlyph *)desc->m_data)[i].y;
        g_fonts[9]->m_chars[i].m_u1 = (float)(((const PD8_uniGlyph *)desc->m_data)[i].x +
                                                  ((const PD8_uniGlyph *)desc->m_data)[i].w);
        g_fonts[9]->m_chars[i].m_v1 =
            (float)(((const PD8_uniGlyph *)desc->m_data)[i].y + (unsigned int)desc->m_04);
        g_fonts[9]->m_chars[i].m_width = (float)((const PD8_uniGlyph *)desc->m_data)[i].w;
        g_fonts[9]->m_chars[i].m_height = (float)(unsigned int)desc->m_04;
        g_fonts[9]->m_chars[i].m_u0 *= invW;
        g_fonts[9]->m_chars[i].m_v0 *= invH;
        g_fonts[9]->m_chars[i].m_u1 *= invW;
        g_fonts[9]->m_chars[i].m_v1 *= invH;
    }

    memset(g_charMap, 0, sizeof(g_charMap) - sizeof(unsigned short));
    for (unsigned int j = 0; j < (unsigned int)desc->m_count; j++)
        g_charMap[((const PD8_uniGlyph *)desc->m_data)[j].code] = (unsigned short)j;

    g_10062968 = 1;
    return 1;
}

// STUB: PD3D8 0x1000adb0 register allocation and float scheduling in quad emit
void I3D_Driver::Vf066(float x, float y, int fnt, float sx, float sy, DWORD color, const unsigned short *text)
{
    if (g_10062968) {
        sx *= g_100321c8[fnt];
        sy *= g_100321c8[fnt];
        fnt = 9;
    }

    PD8_font *font = g_fonts[fnt];
    if (!font) {
        LG(11, "I3D_FntWrite: fnt_nr %d not valid", fnt);
        return;
    }

    float cx = x;
    float cy = y;
    if (g_10062968)
        cy = y - (float)fmod(y, 1.0);

    short vcount = 0;
    short idx = 0;
    while (text[idx]) {
        unsigned short gi = g_charMap[text[idx]];
        PD8_fontChar *g = &font->m_chars[gi];
        float gw = sx * g->m_width;
        if (g_10062968)
            cx = cx - (float)fmod(cx, 1.0);
        float gh = sy * g->m_height;
        float u0 = g->m_u0;
        float v0 = g->m_v0;
        float u1 = g->m_u1;
        float v1 = g->m_v1;

        if (vcount + 6 > 1000) {
            g_driver->Vf050(g_fontVerts, vcount / 3, D3DFVF_TLVERTEX1, D3DPT_TRIANGLELIST, g_fontTex[fnt], 3, 0, 1);
            vcount = 0;
        }

        g_fontVerts[vcount].x = cx;
        g_fontVerts[vcount].y = cy;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = cx + gw;
        g_fontVerts[vcount].y = cy + gh;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v1;
        vcount++;

        g_fontVerts[vcount].x = cx;
        g_fontVerts[vcount].y = cy + gh;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v1;
        vcount++;

        g_fontVerts[vcount].x = cx;
        g_fontVerts[vcount].y = cy;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u0;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = cx + gw;
        g_fontVerts[vcount].y = cy;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v0;
        vcount++;

        g_fontVerts[vcount].x = cx + gw;
        g_fontVerts[vcount].y = cy + gh;
        g_fontVerts[vcount].z = 0.0f;
        g_fontVerts[vcount].rhw = 1.0f;
        g_fontVerts[vcount].color = color;
        g_fontVerts[vcount].u = u1;
        g_fontVerts[vcount].v = v1;
        vcount++;

        cx += gw;
        idx++;
    }

    if (vcount > 0)
        g_driver->Vf050(g_fontVerts, vcount / 3, D3DFVF_TLVERTEX1, D3DPT_TRIANGLELIST, g_fontTex[fnt], g_10062968 ? 8 : 3, 0, 1);
}

static inline S_vector TransformPoint(const S_vector &v, const D3DMATRIX *m)
{
    S_vector r;
    if (!m) {
        r = v;
        return r;
    }
    float invW = 1.0f / (v.z * m->m[2][3] + v.y * m->m[1][3] + v.x * m->m[0][3] + m->m[3][3]);
    r.x = (v.z * m->m[2][0] + v.y * m->m[1][0] + v.x * m->m[0][0] + m->m[3][0]) * invW;
    r.y = (v.z * m->m[2][1] + v.y * m->m[1][1] + v.x * m->m[0][1] + m->m[3][1]) * invW;
    r.z = (v.z * m->m[2][2] + v.y * m->m[1][2] + v.x * m->m[0][2] + m->m[3][2]) * invW;
    return r;
}

static inline float GetFrameMaxScale(PD8_frame *frame)
{
    if ((frame->m_flags & 8) || (frame->m_parent && frame->m_parent->HasFlag8())) {
        for (unsigned int i = 0; i < frame->m_numDeps; i++)
            *frame->m_deps[i] |= 8;
        frame->m_flags &= ~8;
        if (frame->m_parent) {
            frame->m_parent->UpdateScale(&frame->m_worldScale);
            if (frame->m_prs) {
                frame->m_worldScale.x *= frame->m_prs->sx;
                frame->m_worldScale.y *= frame->m_prs->sy;
                frame->m_worldScale.z *= frame->m_prs->sz;
            }
        } else if (frame->m_prs) {
            frame->m_worldScale.x = frame->m_prs->sx;
            frame->m_worldScale.y = frame->m_prs->sy;
            frame->m_worldScale.z = frame->m_prs->sz;
        } else {
            frame->m_worldScale.x = 1.0f;
            frame->m_worldScale.y = 1.0f;
            frame->m_worldScale.z = 1.0f;
        }
        float maxYZ = (frame->m_worldScale.z < frame->m_worldScale.y) ? frame->m_worldScale.y : frame->m_worldScale.z;
        frame->m_maxScale = (frame->m_worldScale.x > maxYZ) ? frame->m_worldScale.x : maxYZ;
    }
    return frame->m_maxScale;
}

// STUB: PD3D8 0x1000b8d0 inline helper stack layout and register allocation
void I3D_obj::Vf003(int *outFirst, int *outSecond)
{
    *outFirst = 0;
    *outSecond = 0;
    int meshIdx = (g_10035d2c && m_meshes[1]) ? 1 : 0;
    PD8_mesh *mesh = m_meshes[meshIdx];
    if (!mesh)
        return;

    for (unsigned int i = 0; i < mesh->m_numBlocks; i++) {
        int c1, c2;
        if (m_objFlags & 0x800) {
            g_list.CountLights((const PD8_sphere *)m_2c, m_3c, &c1, &c2);
        } else {
            PD8_frame *frame = m_08->m_frame;
            S_vector pos = mesh->m_blocks[i].m_spherePos;
            frame->UpdateMatrix();
            PD8_sphere sph;
            sph.m_pos = TransformPoint(pos, &frame->m_worldMat);
            sph.m_rad = GetFrameMaxScale(m_08->m_frame) * mesh->m_blocks[i].m_sphereRad;
            g_list.CountLights(&sph, m_3c, &c1, &c2);
        }
        if (*outFirst < c1)
            *outFirst = c1;
        if (*outSecond < c2)
            *outSecond = c2;
    }
}

// STUB: PD3D8 0x1000bbd0 inline helper stack layout and register allocation
int I3D_obj::Vf004(int onlyFirst, PD8_itemParams **outParams, int maxOut)
{
    int total = 0;
    int meshIdx = (g_10035d2c && m_meshes[1]) ? 1 : 0;
    PD8_mesh *mesh = m_meshes[meshIdx];
    if (!mesh)
        return 0;

    for (unsigned int i = 0; i < mesh->m_numBlocks; i++) {
        if (m_objFlags & 0x800) {
            total += g_list.GetLights((const PD8_sphere *)m_2c, onlyFirst, m_3c, &outParams[total], maxOut - total);
        } else {
            PD8_frame *frame = m_08->m_frame;
            S_vector pos = mesh->m_blocks[i].m_spherePos;
            frame->UpdateMatrix();
            PD8_sphere sph;
            sph.m_pos = TransformPoint(pos, &frame->m_worldMat);
            sph.m_rad = GetFrameMaxScale(m_08->m_frame) * mesh->m_blocks[i].m_sphereRad;
            total += g_list.GetLights(&sph, onlyFirst, m_3c, &outParams[total], maxOut - total);
        }
    }
    return total;
}

struct PD8_blockLockInfo {
    int m_blockIdx;                 // +0x00
    unsigned int m_numVerts;        // +0x04
    unsigned int m_08;              // +0x08
    S_vector *m_verts;              // +0x0c
    S_vector *m_norms;              // +0x10
    void *m_14;                     // +0x14
    D3DMATRIX *m_worldMat;          // +0x18
};

// STUB: PD3D8 0x1000bf30 stack layout and register allocation in inlined UpdateMatrix
int I3D_obj::Vf008(void *infoPtr)
{
    PD8_blockLockInfo *info = (PD8_blockLockInfo *)infoPtr;
    PD8_meshBlock *blk = &m_meshes[0]->m_blocks[info->m_blockIdx];
    info->m_numVerts = blk->m_0c;
    info->m_08 = 0;
    info->m_verts = blk->m_44;
    info->m_norms = blk->m_4c;
    info->m_14 = &blk->_04;

    PD8_frame *frame = m_08->m_frame;
    if (!(frame->m_flags & 2)) {
        if ((frame->m_flags & 4) || (frame->m_parent && frame->m_parent->HasFlag4())) {
            for (unsigned int i = 0; i < frame->m_numDeps; i++)
                *frame->m_deps[i] |= 4;
            frame->m_flags &= ~4;
            if (frame->m_parent) {
                if (frame->m_prs) {
                    PD8_prs *p = frame->m_prs;
                    float sz = p->sz;
                    float sy = p->sy;
                    float sx = p->sx;
                    float rz = p->rz;
                    float ry = p->ry;
                    float rx = p->rx;
                    float cx = (float)cos(rx);
                    float cy = (float)cos(ry);
                    float cz = (float)cos(rz);
                    float snx = (float)sin(rx);
                    float sny = (float)sin(ry);
                    float snz = (float)sin(rz);
                    D3DMATRIX loc;
                    loc.m[0][0] = cz * cy * sx;
                    loc.m[0][1] = -snz * cy * sx;
                    loc.m[0][2] = sny * sx;
                    loc.m[0][3] = 0.0f;
                    loc.m[1][0] = (sny * snx * cz + snz * cx) * sy;
                    loc.m[1][1] = (cz * cx - snz * sny * snx) * sy;
                    loc.m[1][2] = -snx * cy * sy;
                    loc.m[1][3] = 0.0f;
                    loc.m[2][0] = (snz * snx - sny * cz * cx) * sz;
                    loc.m[2][1] = (snz * sny * cx + snx * cz) * sz;
                    loc.m[2][2] = cy * cx * sz;
                    loc.m[2][3] = 0.0f;
                    loc.m[3][0] = p->px;
                    loc.m[3][1] = p->py;
                    loc.m[3][2] = p->pz;
                    loc.m[3][3] = 1.0f;
                    frame->m_worldMat = PD8_MatMul(frame->m_parent->UpdateMatrix(), loc);
                } else {
                    frame->m_worldMat = PD8_MatMul(frame->m_parent->UpdateMatrix(), *frame->m_localMat);
                }
            } else {
                if (frame->m_prs) {
                    PD8_prs *p = frame->m_prs;
                    PD8_BuildPRSMatrix(&frame->m_worldMat, p->rx, p->ry, p->rz, p->sx, p->sy, p->sz, p->px, p->py, p->pz);
                } else {
                    frame->m_worldMat = *frame->m_localMat;
                }
            }
        }
    }

    info->m_worldMat = &frame->m_worldMat;
    return 1;
}

// STUB: PD3D8 0x1000c1e0 minor register choice in second VB copy loop
int I3D_obj::Vf009(int blockIdx)
{
    PD8_meshBlock *blk = &m_meshes[0]->m_blocks[blockIdx];
    BYTE *data;
    blk->m_vb->Lock(0, 0, &data, 0);
    unsigned int i;
    for (i = 0; i < blk->m_0c; i++)
        *(S_vector *)(data + blk->m_posOff + i * blk->m_vbStride) = blk->m_44[i];
    blk->m_vb->Unlock();

    blk->m_vb->Lock(0, 0, &data, 0);
    for (i = 0; i < blk->m_0c; i++)
        *(S_vector *)(data + blk->m_normOff + i * blk->m_vbStride) = blk->m_4c[i];
    blk->m_vb->Unlock();
    return 1;
}
