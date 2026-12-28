// Group 21: PD8_meshBlock::Render (0x1000ff30)
#include "driver.h"
#include <math.h>
#include <string.h>

static __forceinline void PD8_EnsureFrameScale(PD8_frame *frame)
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
        float maxYZ = (frame->m_worldScale.y > frame->m_worldScale.z)
            ? frame->m_worldScale.y : frame->m_worldScale.z;
        frame->m_maxScale = (frame->m_worldScale.x > maxYZ)
            ? frame->m_worldScale.x : maxYZ;
    }
}

static void PD8_ApplyNormalizeNormals(PD8_frame *frame)
{
    PD8_EnsureFrameScale(frame);
    S_vector sc = frame->m_worldScale;
    DWORD norm = (sc.x == 1.0f && sc.y == 1.0f && sc.z == 1.0f) ? 0 : 1;
    g_d3dDevice->SetRenderState(0x8f, norm);
}

static S_vector PD8_XformPointHomog(const S_vector &v, const D3DMATRIX *m)
{
    if (!m)
        return v;
    float invW = 1.0f / (v.x * m->m[0][3] + v.y * m->m[1][3] + v.z * m->m[2][3] + m->m[3][3]);
    S_vector r;
    r.x = (v.x * m->m[0][0] + v.y * m->m[1][0] + v.z * m->m[2][0] + m->m[3][0]) * invW;
    r.y = (v.x * m->m[0][1] + v.y * m->m[1][1] + v.z * m->m[2][1] + m->m[3][1]) * invW;
    r.z = (v.x * m->m[0][2] + v.y * m->m[1][2] + v.z * m->m[2][2] + m->m[3][2]) * invW;
    return r;
}

static __forceinline DWORD PD8_PackARGB255(float r, float g, float b)
{
    DWORD cr = (DWORD)(int)(r * 255.0f);
    DWORD cg = (DWORD)(int)(g * 255.0f);
    DWORD cb = (DWORD)(int)(b * 255.0f);
    return 0xff000000 | ((cr & 0xff) << 16) | ((cg & 0xff) << 8) | (cb & 0xff);
}

// STUB: PD3D8 0x1000ff30 inlined frame helpers/stack layout differ (18.3%, emutest 0 DIFF with --vcall)
void PD8_meshBlock::Render(struct I3D_obj *obj, int flags)
{
    PD8_shader *sh = ((PD8_shader **)g_10072af8)[m_40];
    if (!sh)
        return;

    int zEnable = 1;
    int fogModified = 0;
    int sunModified = 0;
    int numSavedLights = 0;
    PD8_fog savedFog;
    D3DLIGHT8 savedSun;
    PD8_item *savedLightPtr[8];
    float savedLightR[8];
    float savedLightG[8];
    float savedLightB[8];

    unsigned long renderFlags = 0;
    if (flags & 2)
        renderFlags = 0x10;
    if (flags & 1)
        renderFlags |= 1;
    if ((obj->m_objFlags & 0x0f000000) == 0x03000000)
        renderFlags |= 2;
    if (m_mat) {
        if (m_mat->m_04 == 0)
            renderFlags |= 4;
        else if (m_mat->m_04 == 5)
            renderFlags |= 8;
    }

    g_d3dDevice->SetIndices(m_ib, 0);
    g_d3dDevice->SetStreamSource(0, m_vb, m_vbStride);
    g_d3dDevice->SetVertexShader(m_5c);

    if (renderFlags & 2) {
        if (g_cullMode == 3)
            PD8_SetCullMode(2);
    } else {
        if (g_cullMode == 2)
            PD8_SetCullMode(3);
    }

    // Walk up LOD proxy chain if m_lodType == 2
    I3D_obj *curObj = obj;
    while (curObj->m_lodType == 2) {
        PD8_visual *v = (PD8_visual *)curObj->m_08;
        curObj = (I3D_obj *)v->m_first->m_80;
    }

    PD8_link *secList = NULL;
    PD8_link tmpLink;
    PD8_visual *vis = (PD8_visual *)curObj->m_08;
    if (vis->m_flags & 0x80000) {
        PD8_child *ch = vis->m_first;
        while (ch && ch->m_type != 13)
            ch = ch->m_next;
        if (ch) {
            tmpLink.m_item = ch->m_80->m_00;
            tmpLink.m_next = curObj->m_3c;
            secList = &tmpLink;
        }
    } else if (curObj->m_3c) {
        secList = curObj->m_3c;
    } else if (curObj->m_44) {
        secList = *(PD8_link **)((BYTE *)curObj->m_44 + 0x1c);
    }

    DWORD ambColor;
    if (secList) {
        float ambR = 0.0f, ambG = 0.0f, ambB = 0.0f;
        int ambCnt = 0;
        float dirDifR = 0.0f, dirDifG = 0.0f, dirDifB = 0.0f;
        float dirX = 0.0f, dirY = 0.0f, dirZ = 0.0f;
        int dirCnt = 0;
        float fogR = 0.0f, fogG = 0.0f, fogB = 0.0f;
        float fogStart = 0.0f, fogEnd = 0.0f;
        int fogCnt = 0;

        for (PD8_link *s = secList; s; s = s->m_next) {
            // Note: original queries secList->m_item rather than s->m_item
            BYTE *ud = (BYTE *)SPO_GetSectorUserData(secList->m_item);
            if (!ud)
                continue;
            if (*(int *)(ud + 0x04) == 1) {
                ambR += *(float *)(ud + 0x08);
                ambG += *(float *)(ud + 0x0c);
                ambB += *(float *)(ud + 0x10);
                ambCnt++;
            }
            if (*(int *)(ud + 0x14) == 1) {
                dirDifR += *(float *)(ud + 0x24);
                dirDifG += *(float *)(ud + 0x28);
                dirDifB += *(float *)(ud + 0x2c);
                dirX += *(float *)(ud + 0x18);
                dirY += *(float *)(ud + 0x1c);
                dirZ += *(float *)(ud + 0x20);
                dirCnt++;
            }
            if (*(int *)(ud + 0x30) == 1) {
                fogR += *(float *)(ud + 0x34);
                fogG += *(float *)(ud + 0x38);
                fogB += *(float *)(ud + 0x3c);
                fogStart += *(float *)(ud + 0x40);
                fogEnd += *(float *)(ud + 0x44);
                fogCnt++;
            }
        }

        if (ambCnt > 1) {
            float inv = 1.0f / (float)ambCnt;
            ambR *= inv;
            ambG *= inv;
            ambB *= inv;
        }
        ambColor = PD8_PackARGB255(ambR, ambG, ambB);

        if (!COM_REN_GetHelpLightState()) {
            savedSun = g_list.m_light;
            sunModified = 1;
            if (dirCnt == 0) {
                g_list.m_light.Diffuse.r = 0.0f;
                g_list.m_light.Diffuse.g = 0.0f;
                g_list.m_light.Diffuse.b = 0.0f;
                g_list.m_light.Direction.x = 0.0f;
                g_list.m_light.Direction.y = 0.0f;
                g_list.m_light.Direction.z = -1.0f;
            } else if (dirCnt == 1) {
                g_list.m_light.Diffuse.r = dirDifR;
                g_list.m_light.Diffuse.g = dirDifG;
                g_list.m_light.Diffuse.b = dirDifB;
                g_list.m_light.Direction.x = dirX;
                g_list.m_light.Direction.y = dirY;
                g_list.m_light.Direction.z = dirZ;
            } else {
                float inv = 1.0f / (float)dirCnt;
                g_list.m_light.Diffuse.r = dirDifR * inv;
                g_list.m_light.Diffuse.g = dirDifG * inv;
                g_list.m_light.Diffuse.b = dirDifB * inv;
                g_list.m_light.Direction.x = dirX * inv;
                g_list.m_light.Direction.y = dirY * inv;
                g_list.m_light.Direction.z = dirZ * inv;
            }
            g_d3dDevice->SetLight(0, &g_list.m_light);
        }

        PD8_camera *cam = (PD8_camera *)g_driver->Vf028();
        if (cam->m_3c == 0) {
            savedFog = g_fog;
            fogModified = 1;
            if (fogCnt == 0) {
                if (g_fogEnable == 1)
                    g_d3dDevice->SetRenderState(0x1c, 0);
            } else {
                if (fogCnt >= 2) {
                    float inv = 1.0f / (float)fogCnt;
                    fogR *= inv;
                    fogG *= inv;
                    fogB *= inv;
                    float scale = inv * COM_REN_GetSceneLightFog()->m_24;
                    g_fog.m_start = scale * fogStart;
                    g_fog.m_end = scale * fogEnd;
                    DWORD r = (DWORD)(int)(fogR * 255.0f) & 0xff;
                    DWORD g = (DWORD)(int)(fogG * 255.0f) & 0xff;
                    DWORD b = (DWORD)(int)(fogB * 255.0f) & 0xff;
                    g_fog.m_color = (r << 16) | (g << 8) | b;
                    PD8_SetFogStart(F2DW(g_fog.m_start));
                    PD8_SetFogEnd(F2DW(g_fog.m_end));
                    PD8_SetFogColor(g_fog.m_color);
                }
                if (g_fogEnable == 0)
                    g_d3dDevice->SetRenderState(0x1c, 1);
            }
        }
    } else {
        ambColor = g_list.m_ambient;
    }

    // Lighting and material setup
    if (obj->m_28 && obj->m_28->m_04) {
        g_list.DisableAllLights();
        g_d3dDevice->SetRenderState(0x8b, (DWORD)obj->m_28->m_04);
        D3DMATERIAL8 mat = g_list.m_material;
        mat.Diffuse.a = (float)obj->m_28->m_08 * (1.0f / 255.0f);
        g_d3dDevice->SetMaterial(&mat);
        PD8_ApplyNormalizeNormals(obj->m_08->m_frame);
    } else if (obj->_24) {
        PD8_frame *frame = obj->m_08->m_frame;
        frame->UpdateMatrix();
        PD8_sphere sph;
        sph.m_pos = PD8_XformPointHomog(m_spherePos, &frame->m_worldMat);
        PD8_EnsureFrameScale(frame);
        sph.m_rad = frame->m_maxScale * m_sphereRad;

        g_list.SetupLights(&sph, 0, 0, secList, 0);
        g_list.DisableLights(0);

        float *lm = (float *)obj->_24;
        PD8_objProps *props = obj->m_28;
        float sAmb = props->m_18 * lm[0];
        float sSun = props->m_14 * lm[1];
        float r = (float)((ambColor >> 16) & 0xff) * (1.0f / 255.0f) * sAmb
            + sSun * g_list.m_light.Diffuse.r + lm[2];
        float g = (float)((ambColor >> 8) & 0xff) * (1.0f / 255.0f) * sAmb
            + sSun * g_list.m_light.Diffuse.g + lm[3];
        float b = (float)(ambColor & 0xff) * (1.0f / 255.0f) * sAmb
            + sSun * g_list.m_light.Diffuse.b + lm[4];
        if (r > 1.0f)
            r = 1.0f;
        if (g > 1.0f)
            g = 1.0f;
        if (b > 1.0f)
            b = 1.0f;
        g_d3dDevice->SetRenderState(0x8b, PD8_PackARGB255(r, g, b));

        D3DMATERIAL8 mat = g_list.m_material;
        mat.Diffuse.a = (float)props->m_08 * (1.0f / 255.0f);
        g_d3dDevice->SetMaterial(&mat);
        PD8_ApplyNormalizeNormals(obj->m_08->m_frame);
    } else {
        int useGlobal = (!m_mat || !m_mat->m_4c || (m_mat->m_00 & 8)) ? 1 : 0;
        int useShadowMap = (obj->m_objFlags >> 10) & 1;

        if (obj->m_objFlags & 0x800) {
            g_list.SetupLights((const PD8_sphere *)obj->m_2c, useGlobal, useShadowMap, secList, 0);
        } else {
            PD8_frame *frame = obj->m_08->m_frame;
            if (!(frame->m_flags & 2)) {
                if ((frame->m_flags & 4) || (frame->m_parent && frame->m_parent->HasFlag4())) {
                    for (unsigned int di = 0; di < frame->m_numDeps; di++)
                        *frame->m_deps[di] |= 4;
                    frame->m_flags &= ~4;
                    if (frame->m_parent) {
                        D3DMATRIX localM;
                        if (frame->m_prs) {
                            PD8_BuildPRSMatrix(&localM,
                                frame->m_prs->rx, frame->m_prs->ry, frame->m_prs->rz,
                                frame->m_prs->sx, frame->m_prs->sy, frame->m_prs->sz,
                                frame->m_prs->px, frame->m_prs->py, frame->m_prs->pz);
                        } else {
                            localM = *frame->m_localMat;
                        }
                        D3DMATRIX parentM = frame->m_parent->UpdateMatrix();
                        frame->m_worldMat = PD8_MatMul(parentM, localM);
                    } else if (frame->m_prs) {
                        PD8_BuildPRSMatrix(&frame->m_worldMat,
                            frame->m_prs->rx, frame->m_prs->ry, frame->m_prs->rz,
                            frame->m_prs->sx, frame->m_prs->sy, frame->m_prs->sz,
                            frame->m_prs->px, frame->m_prs->py, frame->m_prs->pz);
                    } else {
                        frame->m_worldMat = *frame->m_localMat;
                    }
                }
            }
            PD8_sphere sph;
            sph.m_pos = PD8_XformPointHomog(m_spherePos, &frame->m_worldMat);
            PD8_EnsureFrameScale(frame);
            sph.m_rad = frame->m_maxScale * m_sphereRad;
            g_list.SetupLights(&sph, useGlobal, useShadowMap, secList, 0);
        }

        PD8_ApplyNormalizeNormals(obj->m_08->m_frame);

        D3DMATERIAL8 mat = g_list.m_material;
        if (obj->m_28) {
            PD8_objProps *props = obj->m_28;
            float ar = (float)((ambColor >> 16) & 0xff) * (1.0f / 255.0f) * props->m_18;
            if (ar > 1.0f)
                ar = 1.0f;
            float ag = (float)((ambColor >> 8) & 0xff) * (1.0f / 255.0f) * props->m_18;
            if (ag > 1.0f)
                ag = 1.0f;
            float ab = (float)(ambColor & 0xff) * (1.0f / 255.0f) * props->m_18;
            // Note: original checks ag > 1.0f again instead of ab > 1.0f
            if (ag > 1.0f)
                ag = 1.0f;

            int i;
            for (i = 0; i < g_list.m_10; i++) {
                PD8_item *it = ((PD8_item **)g_list.m_14)[i];
                if (!(it->m_flags & 2))
                    break;
            }
            if (i == g_list.m_10) {
                mat.Diffuse.r = g_list.m_material.Diffuse.r * props->m_14;
                mat.Diffuse.g = g_list.m_material.Diffuse.g * props->m_14;
                mat.Diffuse.b = g_list.m_material.Diffuse.b * props->m_14;
                mat.Diffuse.a = (float)props->m_08 * (1.0f / 255.0f);
            } else {
                if (props->m_14 < 1.0f) {
                    savedLightPtr[0] = NULL;
                    savedLightR[0] = g_list.m_light.Diffuse.r;
                    savedLightG[0] = g_list.m_light.Diffuse.g;
                    savedLightB[0] = g_list.m_light.Diffuse.b;
                    numSavedLights = 1;
                    g_list.m_light.Diffuse.r *= props->m_14;
                    g_list.m_light.Diffuse.g *= props->m_14;
                    g_list.m_light.Diffuse.b *= props->m_14;
                    g_d3dDevice->SetLight(0, &g_list.m_light);

                    for (int j = 0; j < g_list.m_10; j++) {
                        PD8_item *it = ((PD8_item **)g_list.m_14)[j];
                        if (it->m_flags & 2) {
                            savedLightPtr[numSavedLights] = it;
                            savedLightR[numSavedLights] = it->m_light.Diffuse.r;
                            savedLightG[numSavedLights] = it->m_light.Diffuse.g;
                            savedLightB[numSavedLights] = it->m_light.Diffuse.b;
                            numSavedLights++;
                            it->m_light.Diffuse.r *= props->m_14;
                            it->m_light.Diffuse.g *= props->m_14;
                            it->m_light.Diffuse.b *= props->m_14;
                            g_d3dDevice->SetLight(it->m_id, &it->m_light);
                        }
                    }
                }
                mat.Diffuse.r = g_list.m_material.Diffuse.r;
                mat.Diffuse.g = g_list.m_material.Diffuse.g;
                mat.Diffuse.b = g_list.m_material.Diffuse.b;
                mat.Diffuse.a = (float)props->m_08 * (1.0f / 255.0f);
            }
            if (!m_mat || !m_mat->m_4c || (m_mat->m_00 & 8))
                g_d3dDevice->SetRenderState(0x8b, PD8_PackARGB255(ar, ag, ab));
        } else {
            mat.Diffuse.r = g_list.m_material.Diffuse.r;
            mat.Diffuse.g = g_list.m_material.Diffuse.g;
            mat.Diffuse.b = g_list.m_material.Diffuse.b;
            mat.Diffuse.a = 1.0f;
            if (!m_mat || !m_mat->m_4c || (m_mat->m_00 & 8))
                g_d3dDevice->SetRenderState(0x8b, ambColor);
        }
        g_d3dDevice->SetMaterial(&mat);
    }

    // Multi-pass fog color gamma adjustment
    unsigned int fogPasses = sh->m_numPasses - sh->m_08;
    if (fogPasses > 1) {
        float invP = 1.0f / (float)fogPasses;
        DWORD fc = g_fog.m_color;
        DWORD r = (DWORD)(int)(pow((double)(((fc >> 16) & 0xff) * (1.0f / 255.0f)), (double)invP) * 255.0f) & 0xff;
        DWORD g = (DWORD)(int)(pow((double)(((fc >> 8) & 0xff) * (1.0f / 255.0f)), (double)invP) * 255.0f) & 0xff;
        DWORD b = (DWORD)(int)(pow((double)((fc & 0xff) * (1.0f / 255.0f)), (double)invP) * 255.0f) & 0xff;
        PD8_SetFogColor((r << 16) | (g << 8) | b);
    }

    // Shader passes
    for (unsigned int pass = 0; pass < sh->m_numPasses; pass++) {
        PD8_shPass *p = &sh->m_passes[pass];
        g_driver->Vf164(p->m_stateBlocks[g_100729e8]);

        void *uvAnim = (obj->m_objFlags & 0x40) ? obj->m_2c : NULL;
        PD8_stageState st;
        memset(&st, 0, sizeof(st));
        int alpha = obj->m_28 ? (int)obj->m_28->m_08 : 0xff;
        PD8_BuildStageState((int)m_mat, &st, p->m_material, (int)uvAnim, alpha);

        unsigned int *stageSlots = (unsigned int *)p->_14;
        for (unsigned int stage = 0; stage < p->m_numStages; stage++) {
            unsigned int slot = stageSlots[stage];
            g_driver->Vf075(stage, st.m_tex[slot]);
            COM_EXCP_SetProc(0, 0x5d09815);
            COM_EXCP_SetProc(1, stage);
            PD8_SetStageOps(stage, st.m_mode[slot]);

            if (pass == 0) {
                if (renderFlags & 4)
                    g_d3dDevice->SetTextureStageState(stage, 5, 0);
                else
                    g_d3dDevice->SetTextureStageState(stage, 5, 2);
            }

            if (st.m_hasUv[slot]) {
                D3DMATRIX uvMat;
                uvMat.m[0][0] = 1.0f; uvMat.m[0][1] = 0.0f; uvMat.m[0][2] = 0.0f; uvMat.m[0][3] = 0.0f;
                uvMat.m[1][0] = 0.0f; uvMat.m[1][1] = 1.0f; uvMat.m[1][2] = 0.0f; uvMat.m[1][3] = 0.0f;
                uvMat.m[2][0] = st.m_uv[slot][0]; uvMat.m[2][1] = st.m_uv[slot][1];
                uvMat.m[2][2] = 1.0f; uvMat.m[2][3] = 0.0f;
                uvMat.m[3][0] = 0.0f; uvMat.m[3][1] = 0.0f; uvMat.m[3][2] = 0.0f; uvMat.m[3][3] = 1.0f;
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)(0x10 + stage), &uvMat);
                g_d3dDevice->SetTextureStageState(stage, 0x18, 2);
            }

            if (stage == 0 && m_10) {
                float *off = (float *)m_10;
                D3DMATRIX uvMat2;
                uvMat2.m[0][0] = 1.0f; uvMat2.m[0][1] = 0.0f; uvMat2.m[0][2] = 0.0f; uvMat2.m[0][3] = 0.0f;
                uvMat2.m[1][0] = 0.0f; uvMat2.m[1][1] = 1.0f; uvMat2.m[1][2] = 0.0f; uvMat2.m[1][3] = 0.0f;
                uvMat2.m[2][0] = off[0]; uvMat2.m[2][1] = off[1];
                uvMat2.m[2][2] = 1.0f; uvMat2.m[2][3] = 0.0f;
                uvMat2.m[3][0] = 0.0f; uvMat2.m[3][1] = 0.0f; uvMat2.m[3][2] = 0.0f; uvMat2.m[3][3] = 1.0f;
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)0x10, &uvMat2);
                g_d3dDevice->SetTextureStageState(0, 0x18, 2);
            }
        }

        g_driver->Vf075(p->m_numStages, 0);
        COM_EXCP_SetProc(0, 0x5d09816);

        if ((unsigned long)p->m_material & 0x78) {
            PD8_camera *camUp = (PD8_camera *)g_driver->Vf028();
            PD8_camera *camDir = (PD8_camera *)g_driver->Vf028();
            S_vector up = camUp->m_up;
            S_vector dir = camDir->m_dir;

            D3DMATRIX envMat;
            envMat.m[0][0] = up.z * dir.y - up.y * dir.z;
            envMat.m[0][1] = up.x * dir.z - up.z * dir.x;
            envMat.m[0][2] = up.y * dir.x - up.x * dir.y;
            envMat.m[0][3] = 0.0f;
            envMat.m[1][0] = dir.x;
            envMat.m[1][1] = dir.y;
            envMat.m[1][2] = dir.z;
            envMat.m[1][3] = 0.0f;
            envMat.m[2][0] = up.x;
            envMat.m[2][1] = up.y;
            envMat.m[2][2] = up.z;
            envMat.m[2][3] = 0.0f;

            PD8_camera *c1 = (PD8_camera *)g_driver->Vf028();
            PD8_camera *c2 = (PD8_camera *)g_driver->Vf028();
            envMat.m[3][0] = (float)(fmod((double)(c1->m_pos.z + c2->m_pos.x), 5.0) * 0.2f);
            PD8_camera *c3 = (PD8_camera *)g_driver->Vf028();
            PD8_camera *c4 = (PD8_camera *)g_driver->Vf028();
            envMat.m[3][1] = (float)(fmod((double)(c3->m_pos.z + c4->m_pos.y), 5.0) * 0.2f);
            envMat.m[3][2] = 0.0f;
            envMat.m[3][3] = 1.0f;

            // Note: original tests sh->m_passes[0].m_material for individual stage bits
            unsigned long pass0Flags = (unsigned long)sh->m_passes[0].m_material;
            if (pass0Flags & 0x08)
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)0x10, &envMat);
            if (pass0Flags & 0x10)
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)0x11, &envMat);
            if (pass0Flags & 0x20)
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)0x12, &envMat);
            if (pass0Flags & 0x40)
                g_d3dDevice->SetTransform((D3DTRANSFORMSTATETYPE)0x13, &envMat);
        }

        if (renderFlags & 9) {
            if (renderFlags & 1) {
                g_d3dDevice->SetRenderState(0x0e, 0);
            } else {
                g_d3dDevice->SetRenderState(0x1b, 1);
                g_d3dDevice->SetRenderState(0x13, 5);
                g_d3dDevice->SetRenderState(0x14, 2);
            }
        }

        if ((renderFlags & 0x10) && zEnable == 1) {
            g_d3dDevice->SetRenderState(7, 0);
            zEnable = 0;
        }

        if (m_mat->m_04 == 1 && obj->m_28->m_08 > 0xfd)
            g_d3dDevice->SetRenderState(0x1b, 0);

        if (m_40 == 0x43 && pass == 2)
            PD8_SetFogColor(g_fog.m_color);

        if (g_gpuQuirk == 1 && m_mat->m_04 != 0) {
            g_d3dDevice->SetTextureStageState(0, 0x12, 0);
            g_d3dDevice->DrawIndexedPrimitive(4, 0, m_0c, 0, m_08);
            g_d3dDevice->SetTextureStageState(0, 0x12, 2);
        } else {
            if (g_gpuQuirk == 2 && obj->m_28 && obj->m_28->m_08 > 1)
                g_d3dDevice->SetRenderState(0x18, (DWORD)obj->m_28->m_08 - 2);
            g_d3dDevice->DrawIndexedPrimitive(4, 0, m_0c, 0, m_08);
        }

        g_1003b184 += m_08;
        g_1003b1a0++;
    }

    // Restore state
    if (fogModified == 1) {
        g_fog = savedFog;
        PD8_SetFogStart(F2DW(g_fog.m_start));
        PD8_SetFogEnd(F2DW(g_fog.m_end));
        PD8_SetFogColor(g_fog.m_color);
        g_d3dDevice->SetRenderState(0x1c, g_fogEnable);
    }

    if (sh->m_numPasses > 1)
        PD8_SetFogColor(g_fog.m_color);

    if (!zEnable)
        g_d3dDevice->SetRenderState(7, 1);

    if (sunModified == 1) {
        g_list.m_light = savedSun;
        g_d3dDevice->SetLight(0, &g_list.m_light);
    }

    for (int k = 0; k < numSavedLights; k++) {
        PD8_item *it = savedLightPtr[k];
        if (!it) {
            g_list.m_light.Diffuse.r = savedLightR[k];
            g_list.m_light.Diffuse.g = savedLightG[k];
            g_list.m_light.Diffuse.b = savedLightB[k];
            g_d3dDevice->SetLight(0, &g_list.m_light);
        } else {
            it->m_light.Diffuse.r = savedLightR[k];
            it->m_light.Diffuse.g = savedLightG[k];
            it->m_light.Diffuse.b = savedLightB[k];
            g_d3dDevice->SetLight(it->m_id, &it->m_light);
        }
    }
}
