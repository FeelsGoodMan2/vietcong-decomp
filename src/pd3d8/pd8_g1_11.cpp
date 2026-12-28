// pd3d8.dll - DrawPrimitiveUP, particle VB/rot table init, TransformPoints, VSH, shader render, stage state, texRefList.

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "driver.h"

// FUNCTION: PD3D8 0x100125c0
int I3D_Driver::Vf050(const void *verts, int primCount, DWORD fvf, int primType, int tex, int f, int g, int h)
{
    if (!Vf051())
        return 0;
    if ((unsigned int)primCount <= 0)
        return 1;

    g_d3dDevice->SetRenderState(0x97, 0);
    g_d3dDevice->SetRenderState(0xa7, 0);
    g_d3dDevice->SetRenderState(D3DRS_LIGHTING, 0);

    unsigned long savedFog = Vf083();
    if (h == 1)
        Vf080(0);
    else
        Vf080(savedFog);

    Vf075(0, tex);
    COM_EXCP_SetProc(0, 0x5d09817);
    Vf075(1, 0);
    COM_EXCP_SetProc(0, 0x5d09818);
    COM_EXCP_SetProc(1, g_100729e8);
    COM_EXCP_SetProc(2, f);
    COM_EXCP_SetProc(0, 0x3a25f0f0);
    COM_EXCP_SetProc(3, ((unsigned long *)g_10072af0)[g_100729e8 * 10 + f]);
    COM_EXCP_SetProc(0, 0x3a25f0f1);
    Vf164(((unsigned long *)g_10072af0)[g_100729e8 * 10 + f]);
    COM_EXCP_SetProc(0, 0x3a25f0f2);

    if (g) {
        g_1003b184 += primCount;
        g_1003b1a0++;
    }

    COM_EXCP_SetProc(0, 0x3a25f0f3);
    int stride = PD8_GetFVFVertexSize(fvf);
    g_transformResult = g_d3dDevice->SetVertexShader(fvf);
    COM_EXCP_SetProc(0, 0x3a25f0f4);
    g_transformResult = g_d3dDevice->DrawPrimitiveUP(primType, primCount, verts, stride);
    COM_EXCP_SetProc(0, 0x3a25f0f5);
    g_d3dDevice->SetRenderState(D3DRS_LIGHTING, 1);
    COM_EXCP_SetProc(0, 0x3a25f0f6);
    Vf080(savedFog);
    COM_EXCP_SetProc(0, 0x5d09819);
    return 1;
}

// STUB: PD3D8 0x10012800 rotation table loop simplified without D3DMATRIX temp
void PD8_ReleaseShaders()
{
    if (g_100729c0) {
        g_100729c0->Release();
        g_100729c0 = NULL;
    }
    if (g_10062f20) {
        g_10062f20->Release();
        g_10062f20 = NULL;
    }

    int i, j;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (g_shaders[i][j]) {
                g_driver->Vf165(g_shaders[i][j]);
                g_shaders[i][j] = 0;
            }
        }
    }

    for (j = 0; j < 3; j++) {
        char path[128];
        unsigned long sb[2];
        sprintf(path, "ini\\%s\\shader_ptc%d.txt", "shaders2", j);
        if (COM_SB_CreateFromFile(path, sb)) {
            g_shaders[0][j] = sb[0];
            g_shaders[1][j] = sb[1];
        }
    }

    g_transformResult = g_d3dDevice->CreateVertexBuffer(6000, 0x218, 2, 2, (IDirect3DVertexBuffer8 **)&g_100729c0);
    if (FAILED(g_transformResult))
        return;

    g_transformResult = g_d3dDevice->CreateVertexBuffer(8000, 0x210, 4, 2, (IDirect3DVertexBuffer8 **)&g_10062f20);
    if (FAILED(g_transformResult))
        return;

    LG(3, "PTC_Render VB created");

    float angle = -1.57079637f;
    for (i = 0; i < 360; i++) {
        float c = (float)cos(angle);
        float s = (float)sin(angle);
        g_ptcRotTable[i][0] = s;
        g_ptcRotTable[i][1] = c;
        g_ptcRotTable[i][2] = c;
        g_ptcRotTable[i][3] = -s;
        angle += 0.0174532924f;
    }
}

// STUB: PD3D8 0x10013cc0 register allocation and stack slot layout
void I3D_Driver::Vf138(int a, int b, int c, int d, int e)
{
    BYTE *p;
    unsigned int count = (unsigned int)a;

    g_d3dDevice->SetRenderState(0x99, 1);
    g_d3dDevice->SetRenderState(0x88, 0);
    g_d3dDevice->SetRenderState(0x97, 0);
    g_d3dDevice->SetRenderState(0xa7, 0);
    g_d3dDevice->SetTextureStageState(0, 11, 0);
    g_d3dDevice->SetTextureStageState(1, 11, 1);

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_100729c0)->Lock(
        0, count * 12, &p, 0x2000);
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "Lock Source", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    unsigned int i = count;
    if (i > 0) {
        const S_vector *src = (const S_vector *)b;
        do {
            *(S_vector *)p = *src++;
            p += 12;
        } while (--i);
    }

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_100729c0)->Unlock();
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "Unlock Source", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    Vf076((const D3DMATRIX *)e);

    g_transformResult = g_d3dDevice->SetStreamSource(
        0, (IDirect3DVertexBuffer8 *)g_100729c0, 12);
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "SetStreamSource", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    g_transformResult = g_d3dDevice->SetVertexShader(2);
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "SetVertexShader", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    g_transformResult = g_d3dDevice->ProcessVertices(
        0, 0, count, (IDirect3DVertexBuffer8 *)g_10062f20, 0);
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "ProcessVertices", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_10062f20)->Lock(
        0, count * 16, &p, D3DLOCK_READONLY);
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "Lock dest", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    i = count;
    if (i > 0) {
        S_vector *dst = (S_vector *)c;
        float *rhw = (float *)d;
        do {
            *dst++ = *(S_vector *)p;
            if (rhw)
                *rhw++ = *(float *)(p + 12);
            p += 16;
        } while (--i);
    }

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_10062f20)->Unlock();
    if (FAILED(g_transformResult)) {
        MessageBoxA(g_driver->GetHwnd(), "Unlock dest", "TransformPoints", 0);
        PostQuitMessage(0);
        return;
    }

    g_d3dDevice->SetRenderState(0x99, 0);
    g_d3dDevice->SetRenderState(0x88, 1);
}

// STUB: PD3D8 0x10014010 register allocation and stack slot layout
void I3D_Driver::Vf139(int a, int b, int c, int d, int e, int f)
{
    unsigned int count = (unsigned int)a;

    g_d3dDevice->SetRenderState(0x99, 1);
    g_d3dDevice->SetRenderState(0x88, 0);
    g_d3dDevice->SetRenderState(0x97, 0);
    g_d3dDevice->SetRenderState(0xa7, 0);

    BYTE *p;
    g_transformResult = ((IDirect3DVertexBuffer8 *)g_100729c0)->Lock(
        0, count * 12, &p, 0x2000);

    if (count > 0) {
        const S_vector *src = (const S_vector *)b;
        unsigned int i = count;
        do {
            *(S_vector *)p = *src++;
            p += 12;
        } while (--i);
    }

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_100729c0)->Unlock();

    Vf076((const D3DMATRIX *)e);

    g_transformResult = g_d3dDevice->SetStreamSource(
        0, (IDirect3DVertexBuffer8 *)g_100729c0, 12);
    g_transformResult = g_d3dDevice->SetVertexShader(2);
    g_transformResult = g_d3dDevice->ProcessVertices(
        0, 0, count, (IDirect3DVertexBuffer8 *)g_10062f20, 0);

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_10062f20)->Lock(
        0, count * 16, &p, D3DLOCK_READONLY);

    if (count > 0) {
        float *rhw = (float *)d;
        S_vector *dst = (S_vector *)c;
        do {
            *dst++ = *(S_vector *)p;
            if (rhw)
                *rhw++ = *(float *)(p + 12);
            p += 16;
        } while (--count);
    }

    g_transformResult = ((IDirect3DVertexBuffer8 *)g_10062f20)->Unlock();

    g_d3dDevice->SetRenderState(0x99, 0);
    g_d3dDevice->SetRenderState(0x88, 1);
}

struct PD8_streamDesc {
    DWORD stream;                   // +0x00
    DWORD type;                     // +0x04
};

// FUNCTION: PD3D8 0x10014420
int I3D_Driver::Vf160(int a, int b)
{
    unsigned int numStreams = (unsigned int)a;
    if (!numStreams) {
        LG(2, "Shader with no streams not supported");
        return 0;
    }

    unsigned int slot;
    for (slot = 1; slot < 64; slot++) {
        if (!g_vsh[slot])
            break;
    }
    if (slot == 64) {
        LG(1, "To many VertexShaders");
        return 0;
    }

    DWORD decl[256];
    DWORD strides[16];
    int declIdx = 0;
    const PD8_streamDesc *sd = (const PD8_streamDesc *)b;
    for (unsigned int i = 0; i < numStreams; i++) {
        decl[declIdx++] = sd[i].stream | 0x20000000;
        switch (sd[i].type) {
        case 1:  decl[declIdx] = 0x40020000; strides[i] = 12; break;
        case 2:  decl[declIdx] = 0x40020001; strides[i] = 16; break;
        case 5:  decl[declIdx] = 0x40020003; strides[i] = 12; break;
        case 3:  decl[declIdx] = 0x40040005; strides[i] = 4; break;
        case 4:  decl[declIdx] = 0x40040006; strides[i] = 4; break;
        case 10: decl[declIdx] = 0x40010007; strides[i] = 8; break;
        case 11: decl[declIdx] = 0x40010008; strides[i] = 8; break;
        case 12: decl[declIdx] = 0x40010009; strides[i] = 8; break;
        case 13: decl[declIdx] = 0x4001000a; strides[i] = 8; break;
        case 14: decl[declIdx] = 0x4001000b; strides[i] = 8; break;
        case 15: decl[declIdx] = 0x4001000c; strides[i] = 8; break;
        case 16: decl[declIdx] = 0x4001000d; strides[i] = 8; break;
        case 17: decl[declIdx] = 0x4001000e; strides[i] = 8; break;
        default:
            LG(1, "Unknown stream type: %d", sd[i].type);
            decl[declIdx] = 0;
            strides[i] = 0;
            break;
        }
        declIdx++;
    }
    decl[declIdx] = 0xffffffff;

    g_lastResult = g_d3dDevice->CreateVertexShader(decl, NULL, &g_vsh[slot], 0);
    if (FAILED(g_lastResult))
        return 0;
    return slot;
}

struct PD8_renderPassItem {
    unsigned long m_flags;          // +0x00
    PD8_shader *m_shader;           // +0x04
    unsigned char _08[0x44];
    IDirect3DIndexBuffer8 *m_ib;    // +0x4c
    unsigned char _50[0x84];
    UINT m_baseVertex;              // +0xd4
    UINT m_primCount;               // +0xd8
    UINT m_numVerts;                // +0xdc
};

// STUB: PD3D8 0x10014730 float scheduling and register allocation in env-map setup
void I3D_Driver::Vf169(int a)
{
    PD8_renderPassItem *item = (PD8_renderPassItem *)a;
    g_lastResult = g_d3dDevice->SetIndices(item->m_ib, item->m_baseVertex);

    if (item->m_flags & 2) {
        if (g_cullMode == 3)
            PD8_SetCullMode(2);
    } else {
        if (g_cullMode == 2)
            PD8_SetCullMode(3);
    }

    unsigned int p = 0;
    unsigned int passStateOffset = 0;
    while (p < item->m_shader->m_numPasses) {
        PD8_shPass *pass = &item->m_shader->m_passes[p];
        g_driver->Vf164(item->m_shader->m_passes[0].m_stateBlocks[
            g_100729e8 + passStateOffset]);

        if ((unsigned long)pass->m_material & 0x78) {
            S_vector up = ((PD8_camera *)Vf028())->m_up;
            S_vector dir = ((PD8_camera *)Vf028())->m_dir;
            D3DMATRIX m;
            m.m[0][0] = up.z * dir.y - up.y * dir.z;
            m.m[0][1] = up.x * dir.z - up.z * dir.x;
            m.m[0][2] = up.y * dir.x - up.x * dir.y;
            m.m[0][3] = 0.0f;
            m.m[1][0] = dir.x;
            m.m[1][1] = dir.y;
            m.m[1][2] = dir.z;
            m.m[1][3] = 0.0f;
            m.m[2][0] = up.x;
            m.m[2][1] = up.y;
            m.m[2][2] = up.z;
            m.m[2][3] = 0.0f;
            m.m[3][0] = (float)fmod(((PD8_camera *)Vf028())->m_pos.z +
                ((PD8_camera *)Vf028())->m_pos.x, 5.0) * 0.2f;
            m.m[3][1] = (float)fmod(((PD8_camera *)Vf028())->m_pos.z +
                ((PD8_camera *)Vf028())->m_pos.y, 5.0) * 0.2f;
            m.m[3][2] = 0.0f;
            m.m[3][3] = 1.0f;

            unsigned long passFlags =
                (unsigned long)item->m_shader->m_passes[0].m_material;
            if (passFlags & 0x08)
                g_d3dDevice->SetTransform(0x10, &m);
            if (passFlags & 0x10)
                g_d3dDevice->SetTransform(0x11, &m);
            if (passFlags & 0x20)
                g_d3dDevice->SetTransform(0x12, &m);
            if (passFlags & 0x40)
                g_d3dDevice->SetTransform(0x13, &m);
        }

        g_driver->Vf075(0, 0);
        COM_EXCP_SetProc(0, 0x5d0981e);

        if (item->m_flags & 9) {
            if (item->m_flags & 1) {
                g_d3dDevice->SetRenderState(0x0e, 0);
            } else {
                g_d3dDevice->SetRenderState(0x1b, 1);
                g_d3dDevice->SetRenderState(0x13, 5);
                g_d3dDevice->SetRenderState(0x14, 2);
            }
        }

        g_lastResult = g_d3dDevice->DrawIndexedPrimitive(
            D3DPT_TRIANGLELIST, 0, item->m_numVerts, 0, item->m_primCount);
        g_1003b184 += item->m_primCount;
        g_1003b1a0++;

        p++;
        passStateOffset += 9;
    }
}

struct PD8_uvAnimStage {
    float m_time;                   // +0x00
    BYTE m_enabled[3];              // +0x04
    BYTE _07;
    unsigned char _08[4];
    float m_u0, m_v0;               // +0x0c, +0x10
    unsigned char _14[0x1c];
    float m_u1, m_v1;               // +0x30, +0x34
    unsigned char _38[0x1c];
    float m_u2, m_v2;               // +0x54, +0x58
};

// STUB: PD3D8 0x10015b90 register allocation and switch jump table layout
void PD8_BuildStageState(int a, PD8_stageState *st, void *matFlagsPtr, int d, int e)
{
    static const DWORD zBufTypes[2] = { 1, 2 };
    int alphaMode = 0;
    DWORD alphaRef = 0;
    DWORD zWrite = 1;
    DWORD cull = 3;

    if (g_state.m_data[0] != 2) {
        I3D_material *mat = (I3D_material *)a;
        if (mat) {
            PD8_uvAnimStage *uv = (PD8_uvAnimStage *)d;
            st->m_tex[0] = mat->m_tex;
            st->m_mode[0] = mat->m_5c;
            if (uv) {
                st->m_hasUv[0] = uv->m_enabled[0];
                if (st->m_hasUv[0]) {
                    st->m_uv[0][0] = uv->m_u0;
                    st->m_uv[0][1] = uv->m_v0;
                }
            } else {
                st->m_hasUv[0] = 0;
            }

            int stage = 1;
            if (mat->m_maps[3]) {
                st->m_tex[1] = mat->m_44;
                st->m_mode[1] = mat->m_60;
                if (uv) {
                    st->m_hasUv[1] = uv->m_enabled[2];
                    if (st->m_hasUv[1]) {
                        st->m_uv[1][0] = uv->m_u2;
                        st->m_uv[1][1] = uv->m_v2;
                    }
                } else {
                    st->m_hasUv[1] = 0;
                }
                stage = 2;
            }
            if (mat->m_maps[0]) {
                st->m_tex[stage] = mat->m_48;
                st->m_mode[stage] = mat->m_64;
                if (uv) {
                    st->m_hasUv[stage] = uv->m_enabled[1];
                    if (st->m_hasUv[stage]) {
                        st->m_uv[stage][0] = uv->m_u1;
                        st->m_uv[stage][1] = uv->m_v1;
                    }
                } else {
                    st->m_hasUv[stage] = 0;
                }
                stage++;
            }
            if (mat->m_maps[1]) {
                st->m_tex[stage] = mat->m_50;
                st->m_mode[stage] = 3;
                st->m_hasUv[stage] = 0;
                stage++;
            }
            if (mat->m_maps[2]) {
                st->m_tex[stage] = mat->m_54;
                st->m_mode[stage] = 3;
                st->m_hasUv[stage] = 0;
                stage++;
            }
            if (mat->m_4c) {
                st->m_tex[stage] = mat->m_4c;
                st->m_mode[stage] = 0;
                st->m_hasUv[stage] = 0;
            }

            switch (mat->m_04) {
            case 1: {
                alphaMode = 1;
                BYTE al = (BYTE)e;
                if (al > 1)
                    alphaRef = (DWORD)al - 1;
                if (al > 0xfd && alphaRef > 100)
                    alphaRef = 100;
                break;
            }
            case 3:
                alphaMode = 1;
                break;
            case 4:
            case 5:
                alphaMode = 1;
                zWrite = 0;
                break;
            }

            if (mat->m_00 & 1)
                cull = 1;
        }
        if (g_state.m_data[0] != 0)
            cull = 1;
    } else {
        cull = 1;
    }

    if (g_cullMode != cull) {
        g_cullMode = cull;
        g_d3dDevice->SetRenderState(D3DRS_CULLMODE, cull);
    }

    BYTE flags = (BYTE)(DWORD)matFlagsPtr;
    if (flags & 1) {
        switch (alphaMode) {
        case 0:
            g_d3dDevice->SetRenderState(0x0f, 0);
            break;
        case 1:
            g_d3dDevice->SetRenderState(0x0f, 1);
            g_d3dDevice->SetRenderState(0x18, alphaRef);
            g_d3dDevice->SetRenderState(0x19, 5);
            break;
        case 2:
            g_d3dDevice->SetRenderState(0x0f, 1);
            g_d3dDevice->SetRenderState(0x18, alphaRef);
            g_d3dDevice->SetRenderState(0x19, 3);
            break;
        case 3:
            g_d3dDevice->SetRenderState(0x0f, 1);
            g_d3dDevice->SetRenderState(0x18, alphaRef);
            g_d3dDevice->SetRenderState(0x19, 2);
            break;
        }
    }

    if (flags & 2) {
        g_d3dDevice->SetRenderState(0x0e, zWrite);
        g_d3dDevice->SetRenderState(D3DRS_ZENABLE, zBufTypes[g_100729e8]);
        g_d3dDevice->SetRenderState(0x17, 4);
    }

    if (flags & 4) {
        g_d3dDevice->SetRenderState(0x1b, 1);
        g_d3dDevice->SetRenderState(0x13, 5);
        g_d3dDevice->SetRenderState(0x14, 6);
    }
}

// STUB: PD3D8 0x10015fc0 register allocation in binary search loop
int PD8_texRefList::Find(const char *name)
{
    if (!name)
        return 0;

    int hi = m_count;
    int len = strlen(name);
    int lo = 0;
    hi--;

    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        PD8_texture *tex = g_mtex[m_refs[mid].m_tex];
        if (!tex) {
            COM_message("ERROR[%d]: s_TEX_NamesTable::GetTextureID(\"%s\"): PD8_mtex[%d]==0x00000000", 0xd2, name, m_refs[mid].m_tex);
            LG(1, "ERROR[%d]: s_TEX_NamesTable::GetTextureID(\"%s\"): PD8_mtex[%d]==0x00000000", 0xd3, name, m_refs[mid].m_tex);
            return 0;
        }

        int mlen = m_refs[mid].m_04;
        const char *mname = (const char *)tex->m_0c;
        if (len < mlen) {
            hi = mid - 1;
        } else if (len > mlen) {
            lo = mid + 1;
        } else {
            int i = len;
            int j = mlen;
            --i;
            --j;
            if (i < 0 || j < 0)
                return m_refs[mid].m_tex;

            while (i >= 0) {
                int c1 = toupper(name[i]);
                int c2 = toupper(mname[j]);
                if (c1 < c2) {
                    hi = mid - 1;
                    break;
                }
                c1 = toupper(name[i]);
                c2 = toupper(mname[j]);
                if (c1 > c2) {
                    lo = mid + 1;
                    break;
                }
                --i;
                --j;
            }
            if (i < 0)
                return m_refs[mid].m_tex;
        }
    }
    return 0;
}

// STUB: PD3D8 0x10016120 register allocation in binary search and shift loop
int PD8_texRefList::Insert(int texId)
{
    const char *name = (const char *)g_mtex[texId]->m_0c;
    if (!name)
        return 0;

    int len = strlen(name);
    int lo = 0;
    int hi = m_count - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        PD8_texture *tex = g_mtex[m_refs[mid].m_tex];
        if (!tex) {
            COM_message("ERROR[%d]: s_TEX_NamesTable::InsertTextureName(\"%s\"): PD8_mtex[%d]==0x00000000", 0x103, name, m_refs[mid].m_tex);
            LG(1, "ERROR[%d]: s_TEX_NamesTable::InsertTextureName(\"%s\"): PD8_mtex[%d]==0x00000000", 0x104, name, m_refs[mid].m_tex);
            return 0;
        }

        const char *mname = (const char *)tex->m_0c;
        int mlen = m_refs[mid].m_04;
        if (len < mlen) {
            hi = mid - 1;
            continue;
        }
        if (len > mlen) {
            lo = mid + 1;
            continue;
        }

        int i = len - 1;
        int j = mlen - 1;
        while (i >= 0 && j >= 0) {
            if (toupper(name[i]) < toupper(mname[j])) {
                hi = mid - 1;
                break;
            }
            if (toupper(name[i]) > toupper(mname[j])) {
                lo = mid + 1;
                break;
            }
            i--;
            j--;
        }
        if (i < 0 || j < 0)
            return m_refs[mid].m_tex;
    }

    for (int k = m_count; k > lo; k--)
        m_refs[k] = m_refs[k - 1];
    m_count++;
    m_refs[lo].m_tex = texId;
    m_refs[lo].m_04 = len;
    return m_refs[lo].m_tex;
}
