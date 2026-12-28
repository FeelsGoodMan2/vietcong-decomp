// pd3d8.dll - light activation, adapter enumeration, device reset/mode toggle, and camera setup.

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "driver.h"

// FUNCTION: PD3D8 0x10001d30
int PD8_list::SetupLights(const PD8_sphere *sph, int useGlobal, int useShadowMap, PD8_link *sectors, int useAmbient)
{
    int i;

    if (useGlobal) {
        for (i = 0; i < m_0c; i++) {
            if (!(((PD8_item **)m_14)[i]->m_flags & 1)) {
                g_d3dDevice->LightEnable(((PD8_item **)m_14)[i]->m_id, TRUE);
                ((PD8_item **)m_14)[i]->m_flags |= 1;
            }
        }
        g_d3dDevice->LightEnable(0, TRUE);
        if (useAmbient)
            g_d3dDevice->SetRenderState(D3DRS_AMBIENT, m_ambient);
    } else {
        for (i = 0; i < m_0c; i++) {
            if (((PD8_item **)m_14)[i]->m_flags & 1) {
                g_d3dDevice->LightEnable(((PD8_item **)m_14)[i]->m_id, FALSE);
                ((PD8_item **)m_14)[i]->m_flags &= ~1;
            }
        }
        g_d3dDevice->LightEnable(0, FALSE);
        g_d3dDevice->SetRenderState(D3DRS_AMBIENT, 0xff000000);
    }

    if (m_capacity > m_0c) {
        st3box box;
        box.min[0] = sph->m_pos.x - sph->m_rad;
        box.min[1] = sph->m_pos.y - sph->m_rad;
        box.min[2] = sph->m_pos.z - sph->m_rad;
        box.max[0] = sph->m_pos.x + sph->m_rad;
        box.max[1] = sph->m_pos.y + sph->m_rad;
        box.max[2] = sph->m_pos.z + sph->m_rad;

        int count = 0;
        if (useGlobal)
            count = gt3search(m_lodTable0, &box, (void **)g_lightSearchBuf, 500);
        count += gt3search(m_lodTable1, &box, (void **)(g_lightSearchBuf + count), 500 - count);

        for (i = 0; i < count; ) {
            if ((g_lightSearchBuf[i]->m_flags & 0x80000000) || !g_lightSearchBuf[i]->CalcInfluence(sph)) {
                g_lightSearchBuf[i] = g_lightSearchBuf[--count];
            } else {
                i++;
            }
        }

        for (i = 0; i < count; ) {
            if (g_lightSearchBuf[i]->m_flags & 8) {
                int matched = 0;
                for (PD8_link *s = sectors; s; s = s->m_next) {
                    PD8_link *ls = g_lightSearchBuf[i]->m_keys;
                    while (ls) {
                        if (ls->m_item == s->m_item)
                            break;
                        ls = ls->m_next;
                    }
                    if (ls) {
                        matched = 1;
                        break;
                    }
                }
                if (!matched) {
                    g_lightSearchBuf[i] = g_lightSearchBuf[--count];
                } else {
                    i++;
                }
            } else {
                i++;
            }
        }

        if (count > m_capacity - m_0c) {
            for (i = 0; i < m_capacity - m_0c; i++) {
                int best = FindBestLight(&g_lightSearchBuf[i], count - i) + i;
                if (i != best) {
                    PD8_item *tmp = g_lightSearchBuf[i];
                    g_lightSearchBuf[i] = g_lightSearchBuf[best];
                    g_lightSearchBuf[best] = tmp;
                }
            }
            count = i;
        }

        while (m_10 > m_0c) {
            m_10--;
            int j;
            for (j = 0; j < count; j++) {
                if (g_lightSearchBuf[j] == ((PD8_item **)m_14)[m_10])
                    break;
            }
            if (j == count) {
                g_d3dDevice->LightEnable(((PD8_item **)m_14)[m_10]->m_id, FALSE);
                ((PD8_item **)m_14)[m_10]->m_flags &= ~1;
            }
        }

        while (count > 0) {
            count--;
            PD8_item *it = g_lightSearchBuf[count];
            if (!(it->m_flags & 1)) {
                g_d3dDevice->LightEnable(it->m_id, TRUE);
                it->m_flags |= 1;
            }
            ((PD8_item **)m_14)[m_10++] = it;
        }

        if (useShadowMap == 1) {
            COM_SHM_InitPos((c_Vector3 *)sph);
            D3DLIGHT8 dl;
            dl = m_light;
            float f = COM_SHM_IsLightActive(0xff);
            dl.Diffuse.r *= f;
            dl.Diffuse.g *= f;
            dl.Diffuse.b *= f;
            g_d3dDevice->SetLight(0, &dl);
            m_8c |= 4;

            for (i = 0; i < m_10; i++) {
                PD8_item *it = ((PD8_item **)m_14)[i];
                dl = it->m_light;
                f = COM_SHM_IsLightActive((unsigned char)it->m_id);
                dl.Diffuse.r *= f;
                dl.Diffuse.g *= f;
                dl.Diffuse.b *= f;
                g_d3dDevice->SetLight(it->m_id, &dl);
                it->m_flags |= 4;
            }
        } else {
            if (m_8c & 4) {
                g_d3dDevice->SetLight(0, &m_light);
                m_8c &= ~4;
            }
            for (i = 0; i < m_10; i++) {
                if (((PD8_item **)m_14)[i]->m_flags & 4) {
                    g_d3dDevice->SetLight(((PD8_item **)m_14)[i]->m_id, &((PD8_item **)m_14)[i]->m_light);
                    ((PD8_item **)m_14)[i]->m_flags &= ~4;
                }
            }
        }
    }

    return 1;
}

static inline UINT GetFormatBpp(D3DFORMAT fmt)
{
    switch (fmt) {
    case 20:
        return 24;
    case 21:
    case 22:
    case 62:
    case 63:
    case 64:
    case 65:
        return 32;
    case 23:
    case 24:
    case 25:
    case 26:
    case 29:
    case 30:
    case 40:
    case 51:
    case 60:
    case 61:
        return 16;
    case 27:
    case 28:
    case 41:
    case 50:
    case 52:
        return 8;
    default:
        return 0;
    }
}

// STUB: PD3D8 0x10004550 switch table and loop register allocation in adapter enum
int I3D_Driver::Vf000(int a, int b)
{
    int devId = a;
    PD8_devList *outList = (PD8_devList *)b;

    g_d3d = Direct3DCreate8(D3D_SDK_VERSION);
    if (!g_d3d) {
        LG(1, "Direct3DCreate8 failed");
        return 0;
    }

    UINT numAdapters = g_d3d->GetAdapterCount();
    for (UINT adapter = 0; adapter < numAdapters; adapter++) {
        D3DADAPTER_IDENTIFIER8 id;
        g_sceneResult = g_d3d->GetAdapterIdentifier(adapter, D3DENUM_NO_WHQL_LEVEL, &id);
        if (FAILED(g_sceneResult))
            continue;

        LG(3, "D3D8 device detected: %s", id.Description);

        PD8_devInfo *dev = (PD8_devInfo *)HeapAlloc(g_heap, 0, 0x284);
        outList->m_items[outList->m_count] = dev;
        *(int *)((BYTE *)dev + 0x200) = devId;
        dev->m_adapter = (UINT *)HeapAlloc(g_heap, 0, 4);
        *dev->m_adapter = adapter;
        sprintf((char *)dev, "D3D8: %s", id.Description);
        dev->m_numModes = 0;

        UINT numModes = g_d3d->GetAdapterModeCount(adapter);
        for (UINT m = 0; m < numModes; m++) {
            D3DDISPLAYMODE dm;
            g_sceneResult = g_d3d->EnumAdapterModes(adapter, m, &dm);
            if (FAILED(g_sceneResult) || dm.Width < 800 || dm.Height < 600)
                continue;

            unsigned int r;
            for (r = 0; r < dev->m_numModes; r++) {
                PD8_modeFull *mf = (PD8_modeFull *)dev->m_modes[r];
                if (mf->m_width == dm.Width && mf->m_height == dm.Height)
                    break;
            }

            if (r < dev->m_numModes) {
                PD8_modeFull *mf = (PD8_modeFull *)dev->m_modes[r];
                UINT bpp = GetFormatBpp(dm.Format);
                unsigned int d;
                for (d = 0; d < mf->m_numDepths; d++) {
                    if (mf->m_depths[d].m_bpp == bpp)
                        break;
                }
                if (d < mf->m_numDepths) {
                    PD8_modeDepth *md = &mf->m_depths[d];
                    unsigned int k;
                    for (k = 0; k < md->m_numRefreshes; k++) {
                        if (md->m_refreshes[k] == dm.RefreshRate)
                            break;
                    }
                    if (k < md->m_numRefreshes) {
                        LG(2, "Same mode found!");
                    } else if (md->m_numRefreshes < 10) {
                        md->m_refreshes[md->m_numRefreshes++] = dm.RefreshRate;
                    } else {
                        LG(2, "I3D_MAX_RES_REFRESH reached");
                    }
                } else if (mf->m_numDepths < 4) {
                    PD8_modeDepth *md = &mf->m_depths[mf->m_numDepths++];
                    md->m_bpp = bpp;
                    md->m_format = dm.Format;
                    md->m_numRefreshes = 1;
                    md->m_refreshes[0] = dm.RefreshRate;
                } else {
                    LG(2, "I3D_MAX_RES_DEPTH reached");
                }
            } else if (dev->m_numModes < 30) {
                PD8_modeFull *mf = (PD8_modeFull *)HeapAlloc(g_heap, 0, sizeof(PD8_modeFull));
                dev->m_modes[dev->m_numModes++] = (PD8_mode *)mf;
                mf->m_width = dm.Width;
                mf->m_height = dm.Height;
                mf->m_numDepths = 1;
                mf->m_depths[0].m_bpp = GetFormatBpp(dm.Format);
                mf->m_depths[0].m_format = dm.Format;
                mf->m_depths[0].m_numRefreshes = 1;
                mf->m_depths[0].m_refreshes[0] = dm.RefreshRate;
            } else {
                LG(2, "I3D_MAX_RESOLUTION reached");
            }
        }
        outList->m_count++;
    }

    if (g_d3d) {
        g_d3d->Release();
        g_d3d = NULL;
    }
    return 1;
}

// STUB: PD3D8 0x10005620 register scheduling in device reset / mode toggle
int I3D_Driver::Vf018()
{
    if (Vf022() == 1) {
        if (g_100321fc == 1) {
            g_savedPresent = g_present;
            GetWindowRect(GetHwnd(), &g_savedWinRect);
            GetClientRect(GetHwnd(), &g_savedClientRect);
            g_present.BackBufferWidth = 800;
            g_present.BackBufferHeight = 600;
            g_present.BackBufferFormat = D3DFMT_R5G6B5;
            g_present.Windowed = FALSE;
            g_present.FullScreen_RefreshRateInHz = 60;
            g_present.FullScreen_PresentationInterval = 0x80000000;
            g_present.SwapEffect = 2;
            g_present.BackBufferCount = 2;
            g_100321fc = 0;
        } else {
            g_present = g_savedPresent;
            g_100321fc = 1;
        }
        g_10062960 = g_present.BackBufferWidth;
        g_1006295c = g_present.BackBufferHeight;
        SetWindowLongA(GetHwnd(), GWL_STYLE, 8);
        SetWindowPos(GetHwnd(), HWND_TOPMOST, 0, 0, g_10062960, g_1006295c, SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    } else {
        if (g_100321fc == 1) {
            g_savedPresent = g_present;
            g_savedClientRect.left = 0;
            g_savedClientRect.top = 0;
            g_savedClientRect.right = 800;
            g_savedClientRect.bottom = 600;
            g_savedWinRect.left = 0;
            g_savedWinRect.top = 50;
            g_savedWinRect.right = g_savedWinRect.left + GetSystemMetrics(SM_CXFRAME) * 2 + g_savedClientRect.right;
            g_savedWinRect.bottom = ((GetMenu(GetHwnd()) == NULL) ? 0 : GetSystemMetrics(SM_CYMENU))
                                  + GetSystemMetrics(SM_CYFRAME) * 2
                                  + GetSystemMetrics(SM_CYCAPTION)
                                  + g_savedWinRect.top
                                  + g_savedClientRect.bottom;
            g_present.BackBufferHeight = g_savedClientRect.bottom;
            g_present.BackBufferWidth = g_savedClientRect.right;
            g_present.BackBufferFormat = g_displayMode.Format;
            g_present.Windowed = TRUE;
            g_present.FullScreen_RefreshRateInHz = 0;
            g_present.FullScreen_PresentationInterval = 0;
            g_present.SwapEffect = 3;
            g_present.BackBufferCount = 1;
            g_100321fc = 0;
        } else {
            g_present = g_savedPresent;
            g_100321fc = 1;
        }
        g_1006295c = g_present.BackBufferHeight;
        g_10062960 = g_present.BackBufferWidth;
        SetWindowLongA(GetHwnd(), GWL_STYLE, WS_OVERLAPPEDWINDOW);
        SetWindowPos(GetHwnd(), HWND_NOTOPMOST,
                     g_savedWinRect.left, g_savedWinRect.top,
                     g_savedWinRect.right - g_savedWinRect.left,
                     g_savedWinRect.bottom - g_savedWinRect.top,
                     SWP_FRAMECHANGED | SWP_SHOWWINDOW);
    }

    g_100321f0 = 0;
    g_1003ab04 = (g_1003ab04 == 0);
    if (g_1008ba60)
        g_driver->Vf121();

    COM_SH_Release();
    unsigned int i, j;
    for (i = 0; i < g_numMeshes; i++) {
        for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
            g_meshes[i]->m_blocks[j].ReleaseBuffers();
    }

    g_driver->Vf042();
    PD8_ReleaseFontVBs();
    LG(3, "Reseting device");
    g_sceneResult = g_d3dDevice->Reset(&g_present);
    LG(3, "Reset res: %s", DXGetErrorString8A(g_sceneResult));
    if (FAILED(g_sceneResult)) {
        LG(0, "d3d8Device->Reset() failed");
        return 0;
    }

    PD8_SetDefaultStates();
    if (g_1008ba60)
        g_driver->Vf120();

    COM_SH_Init(0);
    for (i = 0; i < g_numMeshes; i++) {
        for (j = 0; j < g_meshes[i]->m_numBlocks; j++)
            g_meshes[i]->m_blocks[j].CreateBuffers();
    }

    PD8_ReleaseShaders();
    g_list.ResetLights();
    g_100321f0 = 1;
    Vf009(0, 0, g_10062960, g_1006295c, 0.0f, 1.0f);

    if (Vf022() == 1) {
        SetWindowLongA(GetHwnd(), GWL_STYLE, WS_OVERLAPPEDWINDOW);
        SetWindowPos(GetHwnd(), HWND_NOTOPMOST,
                     g_savedWinRect.left, g_savedWinRect.top,
                     g_savedWinRect.right - g_savedWinRect.left,
                     g_savedWinRect.bottom - g_savedWinRect.top,
                     SWP_FRAMECHANGED | SWP_SHOWWINDOW);
        Sleep(50);
    }

    return 1;
}

// STUB: PD3D8 0x100061e0 vector/float scheduling in camera matrix setup
void I3D_Driver::Vf027(int a)
{
    const PD8_camera *cam = (const PD8_camera *)a;

    if (cam->m_fov < 0.2f)
        g_driver->Vf084(1);
    else
        g_driver->Vf084(0);

    memcpy(g_1005bb38, cam, 0x40);

    S_vector dir = cam->m_dir;
    S_vector up = cam->m_up;
    up.x = -up.x;

    S_vector pos = cam->m_pos;
    S_vector target;
    target.x = -(cam->m_pos.x + dir.x);
    target.y = cam->m_pos.y + dir.y;
    target.z = cam->m_pos.z + dir.z;
    pos.x = -pos.x;

    D3DMATRIX view;
    memset(&view, 0, sizeof(view));
    view.m[0][0] = 1.0f;
    view.m[1][1] = 1.0f;
    view.m[2][2] = 1.0f;
    view.m[3][3] = 1.0f;

    S_vector zaxis = target - pos;
    zaxis.Normalize();
    S_vector xaxis = up.Cross(zaxis);
    S_vector yaxis = zaxis.Cross(xaxis);
    xaxis.Normalize();
    yaxis.Normalize();

    view.m[0][0] = xaxis.x; view.m[0][1] = yaxis.x; view.m[0][2] = zaxis.x;
    view.m[1][0] = xaxis.y; view.m[1][1] = yaxis.y; view.m[1][2] = zaxis.y;
    view.m[2][0] = xaxis.z; view.m[2][1] = yaxis.z; view.m[2][2] = zaxis.z;
    view.m[3][0] = -(pos.x * xaxis.x + pos.y * xaxis.y + pos.z * xaxis.z);
    view.m[3][1] = -yaxis.Dot(pos);
    view.m[3][2] = -zaxis.Dot(pos);

    float scrW = (float)g_driver->Vf015();
    float scrH = (float)g_driver->Vf016();
    float aspect;
    if (Vf035() == 1) {
        float r = (Vf015() * scrH) / (Vf016() * scrW);
        aspect = (float)Vf032() * r * 1.33333302f;
    } else {
        aspect = cam->m_aspect;
    }

    float zfar = g_100321f4 * cam->m_far;
    float znear = cam->m_near;
    float h = 1.0f / (float)tan(cam->m_fov * 0.797860026f * 0.5f);
    float q = zfar / (zfar - znear);

    D3DMATRIX proj;
    memset(&proj, 0, sizeof(proj));
    proj.m[0][0] = h / aspect;
    proj.m[1][1] = h;
    proj.m[2][2] = q;
    proj.m[2][3] = 1.0f;
    proj.m[3][2] = -q * znear;

    view.m[0][0] = -view.m[0][0];
    view.m[0][1] = -view.m[0][1];
    view.m[0][2] = -view.m[0][2];
    view.m[0][3] = -view.m[0][3];

    g_sceneResult = g_d3dDevice->SetTransform(2, &view);
    g_sceneResult = g_d3dDevice->SetTransform(3, &proj);

    D3DMATRIX vp;
    memset(&vp, 0, sizeof(vp));
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            for (int k = 0; k < 4; k++)
                vp.m[i][j] += view.m[i][k] * proj.m[k][j];
        }
    }
    memcpy(g_1005b1f8, &vp, sizeof(vp));
}
