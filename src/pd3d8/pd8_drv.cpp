// pd3d8.dll - small I3D_Driver methods: getters and setters of driver state.

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver.h"

// GLOBAL: PD3D8 0x1003ab0c
IDirect3DDevice8 *g_d3dDevice;

// GLOBAL: PD3D8 0x1005ba74
HWND g_hwnd;

// GLOBAL: PD3D8 0x1005b238
HINSTANCE g_hinst;

// GLOBAL: PD3D8 0x1003ab04
int g_1003ab04;

// GLOBAL: PD3D8 0x1003ab08
int g_1003ab08;

// GLOBAL: PD3D8 0x1003aac8
I3D_state g_state;

// GLOBAL: PD3D8 0x1003b184
int g_1003b184;

// GLOBAL: PD3D8 0x1003b1a0
int g_1003b1a0;

// GLOBAL: PD3D8 0x1003b1c4
HRESULT g_sceneResult;

// GLOBAL: PD3D8 0x10062960
int g_10062960;

// GLOBAL: PD3D8 0x1006295c
int g_1006295c;

// GLOBAL: PD3D8 0x1005b1f8
unsigned char g_1005b1f8[0x40];

// GLOBAL: PD3D8 0x1005bb38
unsigned char g_1005bb38[0x40];

// GLOBAL: PD3D8 0x100321f4
float g_100321f4 = 1.0f;

// GLOBAL: PD3D8 0x100321f8
int g_100321f8 = 1;

// GLOBAL: PD3D8 0x1005bac0
int g_1005bac0;

// GLOBAL: PD3D8 0x1005bb0c
unsigned long g_1005bb0c;

// GLOBAL: PD3D8 0x10035d2c
int g_10035d2c = 1;

// GLOBAL: PD3D8 0x10036078
int g_10036078 = 1;

// GLOBAL: PD3D8 0x10072b00
unsigned long g_10072b00;

// GLOBAL: PD3D8 0x10072b14
HRESULT g_stageResult;

// GLOBAL: PD3D8 0x10072b18
unsigned long g_fillMode;

// GLOBAL: PD3D8 0x10072b1c
int g_zEnable;

// GLOBAL: PD3D8 0x10072b20
unsigned long g_cullMode;

// GLOBAL: PD3D8 0x10072b24
unsigned long g_fogEnable;

// GLOBAL: PD3D8 0x100729e8
int g_100729e8;

// GLOBAL: PD3D8 0x10072af0
int g_10072af0;

// GLOBAL: PD3D8 0x10072af4
HRESULT g_lastResult;

// GLOBAL: PD3D8 0x10072af8
int g_10072af8;

// GLOBAL: PD3D8 0x10083178
unsigned int g_10083178;

// GLOBAL: PD3D8 0x10083388
int g_10083388;

// GLOBAL: PD3D8 0x10083394
int g_numMaterials;

// GLOBAL: PD3D8 0x10084528
PD8_texture *g_mtex[2500];

// GLOBAL: PD3D8 0x10086c38
PD8_texRefList g_texRefs;

// GLOBAL: PD3D8 0x1008ba60
int g_1008ba60;

// GLOBAL: PD3D8 0x1003a950
PD8_list g_list;

// GLOBAL: PD3D8 0x1003b180
HANDLE g_heap;

// GLOBAL: PD3D8 0x1003b188
unsigned long g_1003b188;

// GLOBAL: PD3D8 0x1003b1b8
unsigned long g_1003b1b8;

// GLOBAL: PD3D8 0x100628d8
unsigned long g_100628d8;

// GLOBAL: PD3D8 0x100321f0
int g_100321f0 = 1;

// GLOBAL: PD3D8 0x10072b08
PD8_fog g_fog;

// GLOBAL: PD3D8 0x1003ab40
D3DMATRIX g_identity;

// GLOBAL: PD3D8 0x100729bc
HRESULT g_transformResult;

// GLOBAL: PD3D8 0x1003ab10
void *g_1003ab10;

// GLOBAL: PD3D8 0x1005babc
int g_1005babc;

// GLOBAL: PD3D8 0x10062958
int g_10062958;

// GLOBAL: PD3D8 0x10062944
int g_10062944;

// GLOBAL: PD3D8 0x1005bb48
float g_1005bb48;

// GLOBAL: PD3D8 0x1005bb4c
float g_1005bb4c;

// GLOBAL: PD3D8 0x10083170
unsigned int g_maxTextureWidth;

// GLOBAL: PD3D8 0x10083174
unsigned int g_maxTextureHeight;

// GLOBAL: PD3D8 0x1008317c
unsigned long g_1008317c;

// GLOBAL: PD3D8 0x10062968
int g_10062968;

// GLOBAL: PD3D8 0x1003ab38
unsigned int g_1003ab38;

// GLOBAL: PD3D8 0x100321c8
float g_100321c8[10] = { 1.0f, 1.0f, 1.0f, 2.0f, 2.4f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };

// GLOBAL: PD3D8 0x1003ab14
int g_1003ab14[9];

// GLOBAL: PD3D8 0x10062f1c
unsigned int g_10062f1c;

// GLOBAL: PD3D8 0x10062dd0
unsigned char g_10062dd0[20 * 16];

// GLOBAL: PD3D8 0x10062980
unsigned long g_10062980[276];

// GLOBAL: PD3D8 0x100729f0
DWORD g_vsh[64];

// GLOBAL: PD3D8 0x1003618c
float g_vidmemFillRate;

// GLOBAL: PD3D8 0x10036190
int g_10036190;

// GLOBAL: PD3D8 0x1005b1cc
PD8_font *g_fonts[10];

// GLOBAL: PD3D8 0x1008ba5c
unsigned int g_numTexdbs;

// GLOBAL: PD3D8 0x10083398
PD8_texdb *g_texdbs[1024];

// GLOBAL: PD3D8 0x10082f6c
char g_levelDir[0x200];

// GLOBAL: PD3D8 0x10083184
char g_subLevelDir[0x200];

// GLOBAL: PD3D8 0x10072b4c
char g_texPath[1024];

// GLOBAL: PD3D8 0x1003b1cc
unsigned short g_charMap[0x10000];

// GLOBAL: PD3D8 0x1005ba78
D3DDISPLAYMODE g_displayMode;

// GLOBAL: PD3D8 0x1005bac8
PD8_fontDesc g_fontDesc;

// GLOBAL: PD3D8 0x1005bad8
D3DPRESENT_PARAMETERS g_present;

// GLOBAL: PD3D8 0x1005bb10
int g_fontTex[10];

// GLOBAL: PD3D8 0x1006296c
unsigned int g_numFonts;

// GLOBAL: PD3D8 0x1008ba64
unsigned int g_vidmemTotal;

// GLOBAL: PD3D8 0x10072b28
PD8_texStats g_texStats;

// GLOBAL: PD3D8 0x10072f4c
I3D_material *g_matList[16384];

// GLOBAL: PD3D8 0x10072b48
HRESULT g_texResult;

// GLOBAL: PD3D8 0x10035dfc
static const DWORD g_zBufferTypes[2] = { 1, 2 };

// GLOBAL: PD3D8 0x1003b1bc
float g_scaleX;

// GLOBAL: PD3D8 0x1003b1c0
float g_scaleY;

// GLOBAL: PD3D8 0x1003b1c8
PD8_initInfo *g_initInfo;

// GLOBAL: PD3D8 0x1005ba10
char g_className[0x64];

// GLOBAL: PD3D8 0x1005b240
PD8_sprite g_sprites[100];

// GLOBAL: PD3D8 0x100729c0
IDirect3DBaseTexture8 *g_100729c0;

// GLOBAL: PD3D8 0x10062f20
IDirect3DBaseTexture8 *g_10062f20;

// GLOBAL: PD3D8 0x100729cc
unsigned long g_shaders[2][3];

// GLOBAL: PD3D8 0x1003ab80
D3DGAMMARAMP g_gammaRamp;

// GLOBAL: PD3D8 0x10072b04
int g_filterMode;

// GLOBAL: PD3D8 0x100628dc
IDirect3D8 *g_d3d;

// GLOBAL: PD3D8 0x1008ba68
int g_1008ba68;

// FUNCTION: PD3D8 0x10007770
int I3D_Driver::Vf002()
{
    return g_1003ab08;
}

// FUNCTION: PD3D8 0x10005430
int I3D_Driver::Vf004()
{
    return m_004;
}

// FUNCTION: PD3D8 0x10005cf0
int I3D_Driver::BeginScene()
{
    HRESULT hr = g_d3dDevice->BeginScene();
    g_sceneResult = hr;
    return hr >= 0;
}

// FUNCTION: PD3D8 0x10005d10
int I3D_Driver::EndScene()
{
    HRESULT hr = g_d3dDevice->EndScene();
    g_sceneResult = hr;
    return hr >= 0;
}

// FUNCTION: PD3D8 0x10005e20
void I3D_Driver::Vf011(const I3D_state *state)
{
    g_state = *state;
}

// FUNCTION: PD3D8 0x10005ea0
const char *I3D_Driver::GetDriverName()
{
    return "Direct3D 8.0";
}

// FUNCTION: PD3D8 0x10005e80
unsigned int I3D_Driver::Vf015()
{
    return g_10062960;
}

// FUNCTION: PD3D8 0x10005e90
unsigned int I3D_Driver::Vf016()
{
    return g_1006295c;
}

// FUNCTION: PD3D8 0x10006970
void I3D_Driver::SetTitle(const char *text)
{
    SetWindowTextA(g_hwnd, text);
}

// FUNCTION: PD3D8 0x10006020
void I3D_Driver::Vf020()
{
    g_1003b184 = 0;
    g_1003b1a0 = 0;
}

// FUNCTION: PD3D8 0x10006030
int I3D_Driver::Vf021(int *out)
{
    if (*out)
        *out = g_1003b1a0;
    return g_1003b184;
}

// FUNCTION: PD3D8 0x10005ce0
int I3D_Driver::Vf022()
{
    return g_1003ab04 == 0;
}

// Also slots 136 and 174.
// FUNCTION: PD3D8 0x100039f0
void I3D_Driver::Vf023()
{
}

// FUNCTION: PD3D8 0x10005e00
HWND I3D_Driver::GetHwnd()
{
    return g_hwnd;
}

// FUNCTION: PD3D8 0x10005e10
HINSTANCE I3D_Driver::GetHinstance()
{
    return g_hinst;
}

// FUNCTION: PD3D8 0x100061d0
void *I3D_Driver::Vf026()
{
    return g_1005b1f8;
}

// FUNCTION: PD3D8 0x10006050
void *I3D_Driver::Vf028()
{
    return g_1005bb38;
}

// FUNCTION: PD3D8 0x10009c80
float I3D_Driver::Vf030()
{
    return g_100321f4;
}

// FUNCTION: PD3D8 0x100068c0
void I3D_Driver::Vf034(int v)
{
    g_100321f8 = v;
}

// FUNCTION: PD3D8 0x100068d0
int I3D_Driver::Vf035()
{
    return g_100321f8;
}

// FUNCTION: PD3D8 0x10007780
void I3D_Driver::Vf036(int v)
{
    g_1005bac0 = v;
}

// FUNCTION: PD3D8 0x1001a190
void I3D_Driver::MATLIST_CheckRelease()
{
    if (g_numMaterials > 0)
        LG(1, "I3D_Driver::MATLIST_CheckRelease: %d unreleased materials", g_numMaterials);
}

// FUNCTION: PD3D8 0x1001a320
void I3D_Driver::Vf047(I3D_material *mat)
{
    mat->m_refs++;
}

// FUNCTION: PD3D8 0x100159a0
int I3D_Driver::Vf072()
{
    return g_cullMode;
}

// FUNCTION: PD3D8 0x10015a00
void I3D_Driver::Vf078(unsigned long v)
{
    g_fillMode = v;
    g_d3dDevice->SetRenderState(D3DRS_FILLMODE, v);
}

// FUNCTION: PD3D8 0x100159f0
unsigned long I3D_Driver::Vf079()
{
    return g_fillMode;
}

// FUNCTION: PD3D8 0x10015ed0
void I3D_Driver::Vf080(unsigned long v)
{
    g_fogEnable = v;
    g_d3dDevice->SetRenderState(D3DRS_FOGENABLE, v);
}

// FUNCTION: PD3D8 0x10015ef0
unsigned long I3D_Driver::Vf083()
{
    return g_fogEnable;
}

// FUNCTION: PD3D8 0x10015fa0
void I3D_Driver::Vf084(int v)
{
    g_100729e8 = v;
}

// FUNCTION: PD3D8 0x10015fb0
int I3D_Driver::Vf085()
{
    return g_100729e8;
}

// FUNCTION: PD3D8 0x10015a50
int I3D_Driver::Vf087()
{
    return g_zEnable;
}

// FUNCTION: PD3D8 0x10015a60
void I3D_Driver::Vf088(unsigned long v)
{
    g_10072b00 = v;
    g_d3dDevice->SetRenderState(D3DRS_LASTPIXEL, v);
}

// FUNCTION: PD3D8 0x10015a80
unsigned long I3D_Driver::Vf089()
{
    return g_10072b00;
}

// FUNCTION: PD3D8 0x1000b1b0
void I3D_Driver::Vf094(int v)
{
    g_10035d2c = v;
}

// FUNCTION: PD3D8 0x10016d60
int I3D_Driver::Vf097()
{
    return 2500;
}

// FUNCTION: PD3D8 0x10018f60
void I3D_Driver::Vf104(int tex)
{
    g_mtex[tex]->m_refs++;
}

// FUNCTION: PD3D8 0x10019340
int I3D_Driver::Vf109()
{
    return g_10083178;
}

// FUNCTION: PD3D8 0x1001ac80
int I3D_Driver::Vf116(int tex)
{
    if (g_mtex[tex])
        return g_mtex[tex]->m_2c + 1;
    return -1;
}

// FUNCTION: PD3D8 0x10009170
int I3D_Driver::Vf122()
{
    return g_1008ba60;
}

// FUNCTION: PD3D8 0x1001b7a0
void I3D_Driver::Vf123(int v)
{
    g_10036078 = v;
}

// FUNCTION: PD3D8 0x1001b7b0
int I3D_Driver::Vf124()
{
    return g_10036078;
}

// FUNCTION: PD3D8 0x1001b820
int I3D_Driver::Vf131()
{
    return g_10083388;
}

// FUNCTION: PD3D8 0x10014410
void I3D_Driver::Vf159(IUnknown *obj)
{
    obj->Release();
}

// FUNCTION: PD3D8 0x100086b0
void I3D_Driver::Vf162(const unsigned long *v)
{
    g_1005bb0c = *v;
}

// FUNCTION: PD3D8 0x10015470
void I3D_Driver::Vf164(unsigned long token)
{
    g_lastResult = g_d3dDevice->ApplyStateBlock(token);
}

// FUNCTION: PD3D8 0x10015490
void I3D_Driver::Vf165(unsigned long token)
{
    g_lastResult = g_d3dDevice->DeleteStateBlock(token);
}

// FUNCTION: PD3D8 0x100146c0
void I3D_Driver::Vf167(int a, int b)
{
    g_10072af8 = a;
    g_10072af0 = b;
}

// FUNCTION: PD3D8 0x10003490
int I3D_Driver::Vf170(int a, int b)
{
    return g_list.Add(a, (I3D_obj *)b);
}

// FUNCTION: PD3D8 0x100034b0
int I3D_Driver::Vf171(int a)
{
    return g_list.Remove(a);
}

// FUNCTION: PD3D8 0x100034d0
int I3D_Driver::Vf172()
{
    return g_list.Vf10002a20();
}

// FUNCTION: PD3D8 0x100034e0
int I3D_Driver::Vf173()
{
    return g_list.Vf10002990();
}

// FUNCTION: PD3D8 0x100034f0
void *I3D_Driver::Vf175(I3D_obj *obj)
{
    obj->m_flags |= 4;
    return g_list.Insert(obj);
}

// FUNCTION: PD3D8 0x10003760
int I3D_Driver::Vf183(int a)
{
    return g_list.Vf10002640(a);
}

// FUNCTION: PD3D8 0x10003800
int I3D_Driver::Vf186(int a, int b, int c)
{
    return g_list.Vf100031a0(a, b, c);
}

// FUNCTION: PD3D8 0x10005e40
void I3D_Driver::Vf012(I3D_state *state)
{
    *state = g_state;
    state->m_data[11] = g_1003b1b8;
    state->m_data[12] = g_100628d8;
    state->m_data[13] = g_1003b188;
}

// FUNCTION: PD3D8 0x10009c40
int I3D_Driver::Vf029(float v)
{
    if (v > 0.0f && g_1005bb4c * v >= g_1005bb48) {
        g_100321f4 = v;
        return 1;
    }
    return 0;
}

// FUNCTION: PD3D8 0x10007790
int I3D_Driver::Vf037()
{
    D3DCAPS8 caps;
    if (g_d3dDevice) {
        g_d3dDevice->GetDeviceCaps(&caps);
        return (caps.MaxVertexBlendMatrixIndex + 1) >> 1;
    }
    return 0;
}

// The original masks CursorCaps with 0xff before testing bit 0; not reproduced yet.
// STUB: PD3D8 0x10008d50
int I3D_Driver::Vf040()
{
    D3DCAPS8 caps;
    g_10062958 = 0;
    g_10062944 = 0;
    g_d3dDevice->GetDeviceCaps(&caps);
    return (caps.CursorCaps & 0xff) & 1;
}

// FUNCTION: PD3D8 0x100127d0
int I3D_Driver::Vf051()
{
    if (g_d3dDevice->TestCooperativeLevel() == 0 && g_100321f0 == 1)
        return 1;
    return 0;
}

// FUNCTION: PD3D8 0x10015970
void I3D_Driver::Vf071(unsigned long v)
{
    if (g_cullMode != v) {
        g_cullMode = v;
        g_d3dDevice->SetRenderState(D3DRS_CULLMODE, v);
    }
}

// FUNCTION: PD3D8 0x100159b0
void I3D_Driver::Vf073(unsigned long stage, unsigned long mode)
{
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSU, mode);
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSV, mode);
}

// FUNCTION: PD3D8 0x10013a70
void I3D_Driver::Vf076(const D3DMATRIX *m)
{
    if (!m)
        m = &g_identity;
    g_transformResult = g_d3dDevice->SetTransform(D3DTS_WORLD, m);
}

// FUNCTION: PD3D8 0x10012340
void I3D_Driver::Vf077(const D3DMATRIX **m, int count)
{
    for (int i = 0; i < count; i++)
        g_d3dDevice->SetTransform(D3DTS_WORLD + i, m[i]);
}

// FUNCTION: PD3D8 0x10015f70
void I3D_Driver::Vf082(PD8_fog *out)
{
    *out = g_fog;
}

// FUNCTION: PD3D8 0x10015a20
void I3D_Driver::Vf086(int v)
{
    g_zEnable = v;
    g_d3dDevice->SetRenderState(D3DRS_ZENABLE, v == 1);
}

// FUNCTION: PD3D8 0x1000b170
void I3D_Driver::Vf092(PD8_refObj *obj, int *out, int c)
{
    obj->m_0c++;
    *out = 0;
    if (obj->m_10 <= 0)
        obj->m_10++;
}

// FUNCTION: PD3D8 0x100180e0
int I3D_Driver::Vf099(const char *name, char *path)
{
    if (!*name)
        return 0;
    return Vf129(name, path) != 0;
}

// FUNCTION: PD3D8 0x1001b410
void I3D_Driver::Vf118(int tex)
{
    if (g_mtex[tex] && g_mtex[tex]->m_08) {
        g_mtex[tex]->m_08->Release();
        g_mtex[tex]->m_08 = NULL;
    }
}

// FUNCTION: PD3D8 0x1001b770
void I3D_Driver::Vf121()
{
    for (unsigned int i = 1; i < (unsigned int)g_10083388; i++)
        Vf118(i);
}

// FUNCTION: PD3D8 0x100088b0
void I3D_Driver::Vf144()
{
    if (g_1003ab10) {
        HeapFree(g_heap, 0, g_1003ab10);
        g_1003ab10 = NULL;
    }
    g_1005babc = 0;
}

// FUNCTION: PD3D8 0x100092b0
void I3D_Driver::Vf148(int color)
{
    for (int i = 0; i < 3; i++) {
        Vf010(0, 0, Vf015(), Vf016(), 1, color, 0.0f);
        Vf005();
    }
}

// FUNCTION: PD3D8 0x100142b0
BYTE *I3D_Driver::Vf152(PD8_vb *vb, UINT offset, UINT size, int d)
{
    if (!vb->m_data)
        g_lastResult = vb->m_vb->Lock(offset, size, &vb->m_data, 0);
    return vb->m_data;
}

// FUNCTION: PD3D8 0x100142e0
BYTE *I3D_Driver::Vf153(PD8_vb *vb)
{
    BYTE *data = Vf152(vb, 0, 0, 1);
    memset(data, 0, vb->m_size);
    return data;
}

// FUNCTION: PD3D8 0x10014320
void I3D_Driver::Vf154(PD8_vb *vb)
{
    if (vb->m_data) {
        g_lastResult = vb->m_vb->Unlock();
        vb->m_data = NULL;
    }
}

// FUNCTION: PD3D8 0x10014350
void I3D_Driver::Vf155(PD8_vb *vb)
{
    Vf154(vb);
    vb->m_vb->Release();
    if (vb)
        HeapFree(g_heap, 0, vb);
}

// FUNCTION: PD3D8 0x10014380
IDirect3DIndexBuffer8 *I3D_Driver::Vf156(UINT length, int b, int flags)
{
    IDirect3DIndexBuffer8 *ib;
    DWORD usage = 0;
    if (flags & 2)
        usage = D3DUSAGE_WRITEONLY;
    g_lastResult = g_d3dDevice->CreateIndexBuffer(length, usage, D3DFMT_INDEX16, D3DPOOL_MANAGED, &ib);
    return ib;
}

// FUNCTION: PD3D8 0x100143c0
BYTE *I3D_Driver::Vf157(IDirect3DIndexBuffer8 *ib, UINT offset, UINT size, int d)
{
    BYTE *data;
    g_lastResult = ib->Lock(offset, size, &data, 0);
    return data;
}

// FUNCTION: PD3D8 0x100143f0
void I3D_Driver::Vf158(IDirect3DIndexBuffer8 *ib)
{
    g_lastResult = ib->Unlock();
}

// FUNCTION: PD3D8 0x10003600
int I3D_Driver::Vf179(PD8_item *item, float *a, float *b)
{
    if (item->m_flags & 2)
        return 0;
    if (a)
        *a = item->m_params->GetNear();
    if (b)
        *b = item->m_params->GetFar();
    return 1;
}

// FUNCTION: PD3D8 0x10003720
int I3D_Driver::Vf181(PD8_item *item, const S_vector *v)
{
    if (item->m_flags & 2)
        return 0;
    item->m_params->m_34 = *v;
    return 1;
}

// FUNCTION: PD3D8 0x10003880
int I3D_Driver::Vf188(I3D_obj *obj, int b)
{
    return obj->m_item->Vf10001850(b);
}

// FUNCTION: PD3D8 0x100038a0
void I3D_Driver::Vf189(I3D_obj *obj, int on)
{
    if (on == 1)
        obj->m_item->m_flags |= 8;
    else
        obj->m_item->m_flags &= ~8;
}

// The original loads the whole dword and masks it with 0xff; not reproduced yet.
// STUB: PD3D8 0x100038d0
int I3D_Driver::Vf190(I3D_obj *obj)
{
    return (unsigned char)obj->m_item->m_flags >> 3 & 1;
}

// FUNCTION: PD3D8 0x100038f0
int I3D_Driver::Vf191(I3D_obj *obj)
{
    if (obj->m_item->m_flags & 8)
        return (int)obj->m_item->m_keys;
    return 0;
}

// FUNCTION: PD3D8 0x10003910
void I3D_Driver::Vf192(I3D_obj *obj, int v)
{
    obj->m_item->m_8c = v;
}

// FUNCTION: PD3D8 0x10003930
void I3D_Driver::Vf193(I3D_obj *obj, int on)
{
    if (on == 1) {
        obj->m_item->m_flags |= 0x80000000;
        obj->m_flags |= 0x80000000;
    } else {
        obj->m_item->m_flags &= 0x7fffffff;
        obj->m_flags &= 0x7fffffff;
    }
}

// FUNCTION: PD3D8 0x10003970
unsigned long I3D_Driver::Vf194(I3D_obj *obj)
{
    return obj->m_item->m_flags >> 31;
}

// FUNCTION: PD3D8 0x10003dc0
void I3D_Driver::Vf198(int a, void **item, PD8_link **link)
{
    if (*item && *link) {
        *link = (*link)->m_next;
        if (!*link)
            *item = NULL;
        else
            *item = (*link)->m_item;
    } else {
        *item = NULL;
        *link = NULL;
    }
}

// FUNCTION: PD3D8 0x10005d30
int I3D_Driver::Vf009(DWORD x, DWORD y, DWORD w, DWORD h, float minZ, float maxZ)
{
    D3DVIEWPORT8 vp;
    vp.X = x;
    vp.Y = y;
    vp.Width = w;
    vp.Height = h;
    vp.MinZ = minZ;
    vp.MaxZ = maxZ;
    HRESULT hr = g_d3dDevice->SetViewport(&vp);
    g_sceneResult = hr;
    return hr >= 0;
}

// FUNCTION: PD3D8 0x10008930
int I3D_Driver::Vf038()
{
    D3DCAPS8 caps;
    if (g_d3dDevice) {
        g_d3dDevice->GetDeviceCaps(&caps);
        if (caps.Caps2 & 0x20000)
            return 1;
        if (caps.Caps2 & 0x100000)
            return 1;
    }
    return 0;
}

// FUNCTION: PD3D8 0x1000a8a0
int I3D_Driver::Vf059(int i)
{
    if (g_10062968)
        return (int)(g_1003ab38 * g_100321c8[i]);
    return g_1003ab14[i];
}

// FUNCTION: PD3D8 0x1000a960
float I3D_Driver::FntGetWidth(int fnt, float scale, const char *text)
{
    PD8_font *font = g_fonts[fnt];
    if (!font) {
        LG(11, "FntGetWidth: fnt_nr %d not valid", fnt);
        return 0.0f;
    }
    float w = 0.0f;
    for (short i = 0; text[i]; i++)
        w += scale * font->m_chars[(unsigned char)text[i]].m_width;
    return w;
}

// FUNCTION: PD3D8 0x10015870
void I3D_Driver::Vf070(int mode)
{
    unsigned int i;
    switch (mode) {
    case 0:
        for (i = 0; i < 8; i++)
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MIPFILTER, 0);
        break;
    case 1:
        for (i = 0; i < 8; i++)
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MIPFILTER, 2);
        break;
    }
}

// FUNCTION: PD3D8 0x1000b840
void I3D_Driver::Vf091(const I3D_meshDesc *desc, I3D_obj *obj, int c)
{
    if (desc->m_numParts > 0) {
        obj->m_1c = PD8_BuildMesh(desc, c, obj);
        obj->m_flags = 0;
    } else {
        obj->m_1c = NULL;
        obj->m_flags = 0;
    }
}

// FUNCTION: PD3D8 0x10018f80
int I3D_Driver::Vf105(int tex, int *w, int *h)
{
    if (!g_mtex[tex])
        return 0;
    if (g_mtex[tex]->m_anim)
        tex = *g_mtex[tex]->m_anim->m_frames;
    *w = g_mtex[tex]->m_width;
    *h = g_mtex[tex]->m_height;
    return 1;
}

// FUNCTION: PD3D8 0x1001ac30
void I3D_Driver::Vf113()
{
    COM_INFW_Create();
    for (unsigned int i = 1; i < (unsigned int)g_10083388; i++) {
        if (g_mtex[i] && g_mtex[i]->m_lightmap)
            PD8_GenerateLightmap(g_mtex[i]->m_lightmap, i);
    }
    COM_INFW_Release();
}

// FUNCTION: PD3D8 0x10017980
void I3D_Driver::TEX_SetLevelDirectory(const char *dir)
{
    if (strlen(dir) >= 0x200) {
        COM_message("I3D_Driver::TEX_SetLevelDirectory failed");
        return;
    }
    strcpy(g_levelDir, dir);
}

// FUNCTION: PD3D8 0x100179e0
void I3D_Driver::TEX_SetSubLevelDirectory(const char *dir)
{
    if (strlen(dir) >= 0x200) {
        COM_message("I3D_Driver::TEX_SetSubLevelDirectory failed");
        return;
    }
    strcpy(g_subLevelDir, dir);
}

// FUNCTION: PD3D8 0x1001b7c0
void I3D_Driver::Vf125(float rate, int b)
{
    if (rate > 0.0f && rate <= 1.0f)
        g_vidmemFillRate = rate;
    else
        COM_message("PD8_TEX_SetVidmemFillRate(%2.2f) failed", rate);
    g_10036190 = b;
}

// FUNCTION: PD3D8 0x1001c7e0
void I3D_Driver::Vf128()
{
    for (unsigned int i = 0; i < g_numTexdbs; i++) {
        g_texdbs[i]->Close();
        if (g_texdbs[i]) {
            HeapFree(g_heap, 0, g_texdbs[i]);
            g_texdbs[i] = NULL;
        }
    }
    g_numTexdbs = 0;
}

// FUNCTION: PD3D8 0x1001b830
const char *I3D_Driver::Vf132(int tex)
{
    if (g_mtex[tex + 1])
        return g_mtex[tex + 1]->m_name;
    return NULL;
}

// FUNCTION: PD3D8 0x1001b850
char *I3D_Driver::Vf133(int tex)
{
    PD8_texture *t = g_mtex[tex + 1];
    if (t && t->m_anim && t->m_name && *t->m_name == '*')
        return TEX_FindFile(t->m_name + 1, g_texPath) == 1 ? g_texPath : NULL;
    return NULL;
}

// The original loads the whole dword and masks only AL; not reproduced yet.
// STUB: PD3D8 0x100088e0
int I3D_Driver::Vf137()
{
    if (g_maxTextureWidth < 0x400)
        return 1;
    if (g_maxTextureHeight < 0x400)
        return 1;
    if (g_10083178 < 2)
        return 1;
    return ((unsigned char)g_1008317c & 0x1f) != 0x1f;
}

// FUNCTION: PD3D8 0x100141e0
PD8_vb *I3D_Driver::Vf150(UINT size, int flags)
{
    DWORD usage = 0;
    PD8_vb *vb = (PD8_vb *)HeapAlloc(g_heap, usage, sizeof(PD8_vb));
    vb->m_data = (BYTE *)usage;
    vb->m_vb = (IDirect3DVertexBuffer8 *)usage;
    vb->m_size = size;
    if (flags & 2)
        usage = D3DUSAGE_WRITEONLY;
    g_lastResult = g_d3dDevice->CreateVertexBuffer(size, usage, 0, D3DPOOL_MANAGED, &vb->m_vb);
    return vb;
}

// FUNCTION: PD3D8 0x10014670
void I3D_Driver::VSH_Release(int vsh)
{
    if (!vsh)
        return;
    if (!g_vsh[vsh]) {
        LG(1, "VSH_Release: Uninited VSH (%d)", vsh);
        return;
    }
    g_lastResult = g_d3dDevice->DeleteVertexShader(g_vsh[vsh]);
    g_vsh[vsh] = 0;
}

// FUNCTION: PD3D8 0x100146e0
void I3D_Driver::SH_UnregisterBasics(int a, int b)
{
    if (g_10072af8 != a)
        LG(1, "SH_UnregisterBasics failed 1");
    g_10072af8 = 0;
    if (g_10072af0 != b)
        LG(1, "SH_UnregisterBasics failed 2");
    g_10072af0 = 0;
}

// FUNCTION: PD3D8 0x10003510
int I3D_Driver::Vf176(PD8_item *item, float a, float b, float c)
{
    if (item->m_flags & 2)
        return 0;
    item->m_params->m_00 = a;
    item->m_params->m_04 = b;
    item->m_params->m_08 = c;
    item->m_params->m_flags |= 4;
    return 1;
}

// FUNCTION: PD3D8 0x10003560
int I3D_Driver::Vf177(PD8_item *item, float *a, float *b, float *c)
{
    if (item->m_flags & 2)
        return 0;
    if (a)
        *a = item->m_params->m_00;
    if (b)
        *b = item->m_params->m_04;
    if (c)
        *c = item->m_params->m_08;
    return 1;
}

// FUNCTION: PD3D8 0x100035b0
int I3D_Driver::Vf178(PD8_item *item, float a, float b)
{
    if (item->m_flags & 2)
        return 0;
    item->m_params->SetNear(a);
    item->m_params->SetFar(b);
    return 1;
}

// FUNCTION: PD3D8 0x10003780
int I3D_Driver::Vf184(PD8_itemParams **params, char *ids, int max)
{
    int n = 0;
    for (PD8_item *it = (PD8_item *)g_list.m_first; it && n < max; it = it->m_next) {
        params[n] = it->m_params;
        ids[n] = (char)it->m_id;
        n++;
    }
    return n;
}

// FUNCTION: PD3D8 0x100037c0
PD8_itemParams *I3D_Driver::Vf185(int id)
{
    PD8_item *it;
    for (it = (PD8_item *)g_list.m_first; it; it = it->m_next)
        if (it->m_id == id)
            return it->m_params;
    for (it = (PD8_item *)g_list.m_second; it; it = it->m_next)
        if (it->m_id == id)
            return it->m_params;
    return NULL;
}

// FUNCTION: PD3D8 0x10003820
void I3D_Driver::Vf187(I3D_obj *obj, int key)
{
    PD8_item *item = obj->m_item;
    if (!(item->m_flags & 8))
        return;
    PD8_link *l;
    for (l = item->m_keys; l; l = l->m_next)
        if ((int)l->m_item == key)
            return;
    l = (PD8_link *)HeapAlloc(g_heap, 0, sizeof(PD8_link));
    if (!l)
        return;
    l->m_item = (void *)key;
    l->m_next = item->m_keys;
    item->m_keys = l;
}

// FUNCTION: PD3D8 0x10003980
void I3D_Driver::Vf195(int *first, int *second)
{
    PD8_item *it;
    if (first) {
        *first = 0;
        for (it = (PD8_item *)g_list.m_first; it; it = it->m_next)
            (*first)++;
    }
    if (second) {
        *second = 0;
        for (it = (PD8_item *)g_list.m_second; it; it = it->m_next)
            (*second)++;
    }
}

// FUNCTION: PD3D8 0x10012380
int I3D_Driver::Vf199(const void *a, const void *b, unsigned int count)
{
    if (count > 20)
        count = 20;
    g_10062f1c = count;
    memcpy(g_10062dd0, a, count * 16);
    memcpy(g_10062980, b, count * 4);
    return 1;
}

// FUNCTION: PD3D8 0x10005d90
int I3D_Driver::Vf010(LONG x1, LONG y1, LONG x2, LONG y2, DWORD flags, DWORD color, float z)
{
    D3DRECT rect;
    DWORD clear = 0;
    if (flags & 1)
        clear = D3DCLEAR_TARGET;
    if (flags & 2)
        clear |= D3DCLEAR_ZBUFFER;
    rect.x1 = x1;
    rect.x2 = x2;
    rect.y1 = y1;
    rect.y2 = y2;
    g_sceneResult = g_d3dDevice->Clear(1, &rect, clear, color, z, 0);
    return 1;
}

// Loop shape (pointer-bounded, counter from 1) not reproduced yet.
// STUB: PD3D8 0x10008980
void I3D_Driver::Vf039(WORD gamma)
{
    unsigned int i = 1;
    unsigned int n = (unsigned short)gamma;
    WORD *p = g_gammaRamp.red;

    while (p < g_gammaRamp.red + 256) {
        WORD v;
        if (n > 0xffff)
            v = 0xffff;
        else
            v = (WORD)((i * (unsigned short)gamma) & 0xffff);

        p[0] = v;
        p[256] = v;
        p[512] = p[0];

        p++;
        i++;
        n += (unsigned short)gamma;
    }

    g_d3dDevice->SetGammaRamp(0, &g_gammaRamp);
}

// FUNCTION: PD3D8 0x10009100
void I3D_Driver::Vf042()
{
    for (int i = 0; i < g_10062958; i++) {
        PD8_sprite *s = &g_sprites[i];
        if (s->m_data) {
            HeapFree(g_heap, 0, s->m_data);
            s->m_data = NULL;
        }
        if (s->m_tex)
            s->m_tex->Release();
    }
    g_10062958 = 0;
    g_10062944 = 0;
}

// FUNCTION: PD3D8 0x10013c50
void I3D_Driver::Vf053()
{
    if (g_100729c0) {
        g_100729c0->Release();
        g_100729c0 = NULL;
    }
    if (g_10062f20) {
        g_10062f20->Release();
        g_10062f20 = NULL;
    }
    for (unsigned int i = 0; i < 2; i++) {
        for (unsigned int j = 0; j < 3; j++) {
            if (g_shaders[i][j]) {
                g_driver->Vf165(g_shaders[i][j]);
                g_shaders[i][j] = 0;
            }
        }
    }
}

// FUNCTION: PD3D8 0x1000a8f0
int I3D_Driver::FntGetIndexToWidth(int fnt, float scale, float width, const char *text)
{
    PD8_font *font = g_fonts[fnt];
    if (!font) {
        LG(11, "FntGetIndexToWidth: fnt_nr %d not valid", fnt);
        return 0;
    }
    float w = 0.0f;
    short i;
    for (i = 0; text[i]; i++) {
        w += scale * font->m_chars[(unsigned char)text[i]].m_width;
        if (w > width)
            break;
    }
    return i;
}

// FUNCTION: PD3D8 0x100157f0
void I3D_Driver::Vf069(int mode)
{
    unsigned int i;
    if (g_filterMode == mode)
        return;
    g_filterMode = mode;
    switch (mode) {
    case 0:
        for (i = 0; i < 8; i++) {
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MAGFILTER, 1);
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MINFILTER, 1);
        }
        break;
    case 1:
        for (i = 0; i < 8; i++) {
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MAGFILTER, 2);
            g_d3dDevice->SetTextureStageState(i, D3DTSS_MINFILTER, 2);
        }
        break;
    }
}

// FUNCTION: PD3D8 0x10015f00
void I3D_Driver::Vf081(const PD8_fog *fog)
{
    g_fog = *fog;
    g_d3dDevice->SetRenderState(D3DRS_FOGCOLOR, fog->m_color);
    g_d3dDevice->SetRenderState(D3DRS_FOGSTART, F2DW(fog->m_start));
    g_d3dDevice->SetRenderState(D3DRS_FOGEND, F2DW(fog->m_end));
}

// FUNCTION: PD3D8 0x10016ce0
void I3D_Driver::Vf096()
{
    Vf128();
    if (g_mtex[0]) {
        g_mtex[0]->m_04->Release();
        if (g_mtex[0])
            HeapFree(g_heap, 0, g_mtex[0]);
        g_mtex[0] = NULL;
    }
    for (unsigned int i = 0; i < 2500; i++) {
        if (g_mtex[i])
            LG(1, "Unreleased texture found: %s (RefCount: %d, id: %d)", g_mtex[i]->m_name, g_mtex[i]->m_refs, i);
    }
}

// FUNCTION: PD3D8 0x1001c750
int I3D_Driver::Vf127(const char *name)
{
    PD8_texdb *db = (PD8_texdb *)HeapAlloc(g_heap, 0, 0x1010);
    g_texdbs[g_numTexdbs] = db;
    memset(db, 0, 0x1010);
    if (g_texdbs[g_numTexdbs]->Open(name)) {
        g_numTexdbs++;
        return 1;
    }
    if (g_texdbs[g_numTexdbs]) {
        HeapFree(g_heap, 0, g_texdbs[g_numTexdbs]);
        g_texdbs[g_numTexdbs] = NULL;
    }
    return 0;
}

// Byte-register scheduling not reproduced yet.
// STUB: PD3D8 0x10015b10
void I3D_Driver::Vf130(DWORD stage, BYTE flags)
{
    unsigned int n = (unsigned char)~flags;
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSU, ((n & 1) << 1) | 1);
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSV, (n & 2) | 1);
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_MIPFILTER, (n >> 3) & 2);
}

// FUNCTION: PD3D8 0x10009c90
void I3D_Driver::Vf149(PD8_adapterInfo *out)
{
    D3DDEVICE_CREATION_PARAMETERS cp;
    D3DADAPTER_IDENTIFIER8 id;
    g_sceneResult = g_d3dDevice->GetCreationParameters(&cp);
    g_sceneResult = g_d3d->GetAdapterIdentifier(cp.AdapterOrdinal, D3DENUM_NO_WHQL_LEVEL, &id);
    if (g_sceneResult < 0) {
        out->m_name = "er";
        out->m_04 = g_1008ba68;
        return;
    }
    out->m_name = id.Description;
    out->m_04 = g_1008ba68;
}

// FUNCTION: PD3D8 0x10014230
void I3D_Driver::Vf151(PD8_vb *vb, const BYTE *src, UINT count, UINT size, UINT srcStride)
{
    BYTE *dst = Vf152(vb, 0, count * size, 1);
    for (UINT i = 0; i < count; i++) {
        memcpy(dst, src, size);
        dst += size;
        src += srcStride;
    }
    Vf154(vb);
}

// FUNCTION: PD3D8 0x10003640
int I3D_Driver::Vf180(PD8_item *item, const S_vector *v, float f, const S_vector *v2)
{
    if (item->m_flags & 2)
        return 0;
    item->m_params->m_28 = *v;
    item->m_params->SetRange(f);
    if (v2)
        item->m_params->m_34 = *v2;
    return 1;
}

// FUNCTION: PD3D8 0x100036b0
int I3D_Driver::Vf182(PD8_item *item, S_vector *v, float *f, S_vector *v2)
{
    if (item->m_flags & 2)
        return 0;
    if (v)
        *v = item->m_params->m_28;
    if (f)
        *f = item->m_params->GetRange();
    if (v2)
        *v2 = item->m_params->m_34;
    return 1;
}

// FUNCTION: PD3D8 0x10009920
HBITMAP I3D_Driver::BB_GetContentImage(int w, int h)
{
    HBITMAP bb = Vf201();
    if (!bb) {
        LG(1, "I3D_Driver::BB_GetContentImage(int,int) : Cannot get backbuffer image.");
        return NULL;
    }
    HBITMAP img = (HBITMAP)CopyImage(bb, IMAGE_BITMAP, w, h, LR_CREATEDIBSECTION);
    if (!img) {
        DeleteObject(bb);
        LG(1, "I3D_Driver::BB_GetContentImage(int,int) : Cannot stretch backbuffer image to specified size.");
        return NULL;
    }
    DeleteObject(bb);
    return img;
}

// FUNCTION: PD3D8 0x1000ac70
float I3D_Driver::FntGetWidthW(int fnt, float scale, const unsigned short *text)
{
    if (g_10062968) {
        scale *= g_100321c8[fnt];
        fnt = 9;
    }
    PD8_font *font = g_fonts[fnt];
    if (!font) {
        LG(11, "FntGetWidth: fnt_nr %d not valid", fnt);
        return 0.0f;
    }
    float w = 0.0f;
    for (short i = 0; text[i]; i++)
        w += scale * font->m_chars[g_charMap[text[i]]].m_width;
    return w;
}

// Register allocation differs (original pushes esi/edi before the font check).
// STUB: PD3D8 0x1000ad10
int I3D_Driver::FntGetIndexToWidthW(int fnt, float scale, float width, const unsigned short *text)
{
    PD8_font *font;
    float w;
    short i;
    if (g_10062968) {
        scale *= g_100321c8[fnt];
        fnt = 9;
    }
    font = g_fonts[fnt];
    if (!font) {
        LG(11, "FntGetIndexToWidth: fnt_nr %d not valid", fnt);
        return 0;
    }
    w = 0.0f;
    for (i = 0; text[i]; i++) {
        w += scale * font->m_chars[g_charMap[text[i]]].m_width;
        if (w > width)
            break;
    }
    return i;
}

// FUNCTION: PD3D8 0x1000a9c0
int I3D_Driver::Vf067(const PD8_fontDesc *desc)
{
    g_fontDesc.m_name = (char *)HeapAlloc(g_heap, 0, strlen(desc->m_name) + 1);
    strcpy(g_fontDesc.m_name, desc->m_name);
    g_fontDesc.m_04 = desc->m_04;
    g_fontDesc.m_count = desc->m_count;
    g_fontDesc.m_data = HeapAlloc(g_heap, 0, desc->m_count * 8);
    memcpy(g_fontDesc.m_data, desc->m_data, desc->m_count * 8);
    return 1;
}

// FUNCTION: PD3D8 0x100158c0
void I3D_Driver::Vf074(int on)
{
    if (on) {
        if (g_state.m_data[0]) {
            g_fillMode = 2;
            g_d3dDevice->SetRenderState(D3DRS_FILLMODE, 2);
        } else {
            g_fillMode = 3;
            g_d3dDevice->SetRenderState(D3DRS_FILLMODE, 3);
        }
        Vf069(g_state.m_data[1]);
    } else {
        g_fillMode = 3;
        g_d3dDevice->SetRenderState(D3DRS_FILLMODE, 3);
        Vf069(1);
    }
}

// FUNCTION: PD3D8 0x100185c0
int I3D_Driver::Vf102(const char *name, int b)
{
    char path[256];
    sprintf(path, "%s.dds", name);
    if (BF_FileExist(path))
        return Vf101(path, b, 0);
    sprintf(path, "%s.tga", name);
    return Vf101(path, b, 0);
}

// FUNCTION: PD3D8 0x10003d20
void I3D_Driver::Vf197(PD8_node *node, void **a, void **b)
{
    while (node->m_14 == 2)
        node = node->m_visual->m_first->m_80;
    if (node->m_visual->m_flags & 0x80000) {
        PD8_child *c;
        for (c = node->m_visual->m_first; c; c = c->m_next) {
            if (c->m_type == 13)
                break;
        }
        if (c) {
            *a = c->m_80->m_00;
            *b = node->m_3c;
            return;
        }
    } else {
        void **pair = node->m_3c;
        if (!pair && node->m_44)
            pair = node->m_44->m_1c;
        if (pair) {
            *a = pair[0];
            *b = pair[1];
            return;
        }
    }
    *a = NULL;
    *b = NULL;
}

// FUNCTION: PD3D8 0x100051f0
int I3D_Driver::Vf006(PD8_devList *list, int freeList)
{
    for (unsigned int i = 0; i < list->m_count; i++) {
        PD8_devInfo *it = list->m_items[i];
        if (it->m_adapter) {
            HeapFree(g_heap, 0, it->m_adapter);
            it->m_adapter = NULL;
        }
        for (unsigned int j = 0; j < it->m_numModes; j++) {
            if (it->m_modes[j])
                HeapFree(g_heap, 0, it->m_modes[j]);
        }
        if (it)
            HeapFree(g_heap, 0, it);
    }
    if (freeList && list)
        HeapFree(g_heap, 0, list);
    return 1;
}

// FUNCTION: PD3D8 0x100067e0
void I3D_Driver::Vf033(float *x, float *y, float *w, float *h)
{
    int n = Vf032();
    if (n % 2) {
        *w = (float)Vf015() / n;
        *h = (float)Vf016();
        *x = ((float)Vf015() - *w) * 0.5f;
    } else {
        *w = (float)Vf015() / n;
        *h = (float)Vf016();
        *x = (float)Vf015() * 0.5f - *w;
    }
    *y = 0;
}

// FUNCTION: PD3D8 0x10009eb0
void I3D_Driver::I3D_InitFonts()
{
    unsigned long count;
    Vf058(0);
    PD8_fontEntry *fonts = (PD8_fontEntry *)INI_read_file("ini\\fonts.ini", "FONT", "si", &count, 0);
    if (count > 10) {
        LG(11, "I3D_InitFonts: too many fonts (%d), maximum: %d", count, 10);
        count = 10;
    }
    for (unsigned int i = 0; i < count; i++)
        PD8_InitFont(i, &fonts[i], fonts[i].m_40);
    g_numFonts = count;
    INI_release(fonts);
    if (g_fontDesc.m_name) {
        Vf068(&g_fontDesc);
        return;
    }
    g_10062968 = 0;
    unsigned int c;
    for (c = 0; c < 255; c++)
        g_charMap[c] = c;
    for (c = 255; c < 0xffff; c++)
        g_charMap[c] = ' ';
}

// FUNCTION: PD3D8 0x10009f90
void I3D_Driver::Vf058(int all)
{
    if (all) {
        if (g_fontDesc.m_name) {
            HeapFree(g_heap, 0, g_fontDesc.m_name);
            g_fontDesc.m_name = NULL;
        }
        if (g_fontDesc.m_data) {
            HeapFree(g_heap, 0, g_fontDesc.m_data);
            g_fontDesc.m_data = NULL;
        }
        g_fontDesc.m_04 = 0;
        g_fontDesc.m_count = 0;
    }
    for (unsigned int i = 0; i < g_numFonts; i++) {
        g_driver->TEX_Release(g_fontTex[i]);
        if (g_fonts[i]) {
            HeapFree(g_heap, 0, g_fonts[i]);
            g_fonts[i] = NULL;
        }
    }
    if (g_fonts[9]) {
        if (g_fontTex[9])
            g_driver->TEX_Release(g_fontTex[9]);
        if (g_fonts[9]) {
            HeapFree(g_heap, 0, g_fonts[9]);
            g_fonts[9] = NULL;
        }
    }
}

// The original keeps an unused frame counter alive on the stack.
// STUB: PD3D8 0x1001a5f0
void I3D_Driver::Vf107(float dt)
{
    COM_EXCP_SetProc(0, 0x45afb50);
    for (unsigned int i = 1; i < 2500; i++) {
        if (g_mtex[i] && g_mtex[i]->m_anim) {
            COM_EXCP_SetProc(0, 0x45afb51);
            COM_EXCP_SetProc(1, *(unsigned long *)&dt);
            COM_EXCP_SetProc(2, (unsigned long)g_mtex[i]);
            COM_EXCP_SetProc(3, (unsigned long)g_mtex[i]->m_anim);
            PD8_texAnim *a = g_mtex[i]->m_anim;
            a->m_time += dt;
            while (a->m_time >= a->m_durations[a->m_cur]) {
                a->m_time -= a->m_durations[a->m_cur];
                if (++a->m_cur == a->m_count)
                    a->m_cur = 0;
            }
            COM_EXCP_SetProc(0, 0x45afb52);
        }
    }
    COM_EXCP_SetProc(0, 0x45afb59);
}

// FUNCTION: PD3D8 0x1001b680
void I3D_Driver::Vf120()
{
    PD8_TexPrepare();
    unsigned int total = 0;
    unsigned int i;
    for (i = 1; i < (unsigned int)g_10083388; i++) {
        if (g_mtex[i])
            total++;
    }
    COM_LDR_IncRefCount();
    unsigned int done = 0;
    for (i = 1; i < (unsigned int)g_10083388; i++) {
        if (!g_mtex[i])
            continue;
        if (g_mtex[i]->m_38 == 1)
            Vf118(i);
        if (!g_mtex[i]->m_08)
            Vf117(i);
        done++;
        COM_LDR_UpdPerc((float)done * 60.0f / total + 40.0f);
        COM_LDR_DoRender(1);
    }
    COM_LDR_DecRefCount();
}

// Only the memcpy length register differs (eax vs edx).
// STUB: PD3D8 0x100087d0
void I3D_Driver::Vf143()
{
    IDirect3DSurface8 *surf;
    D3DLOCKED_RECT lr;
    D3DSURFACE_DESC desc;
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &surf);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 001");
        return;
    }
    g_sceneResult = surf->GetDesc(&desc);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 003");
        surf->Release();
        return;
    }
    g_sceneResult = surf->LockRect(&lr, NULL, 0);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 002");
    } else {
        memcpy(lr.pBits, g_1003ab10, g_1005babc);
        g_sceneResult = surf->UnlockRect();
        if (g_sceneResult < 0)
            LG(1, "I3D_Driver::SaveScr() 003");
    }
    surf->Release();
}

// FUNCTION: PD3D8 0x10006990
void I3D_Driver::Vf146(char *buf, unsigned int size)
{
    D3DDEVICE_CREATION_PARAMETERS cp;
    D3DADAPTER_IDENTIFIER8 id;
    g_sceneResult = g_d3dDevice->GetCreationParameters(&cp);
    g_sceneResult = g_d3d->GetAdapterIdentifier(cp.AdapterOrdinal, D3DENUM_NO_WHQL_LEVEL, &id);
    if (g_sceneResult < 0) {
        *buf = 0;
        return;
    }
    if (strlen(id.Description) >= size) {
        memcpy(buf, id.Description, size - 1);
        buf[size - 1] = 0;
    } else {
        strcpy(buf, id.Description);
    }
}

// Stack layout differs: the original keeps the bitmap and the row size in locals.
// STUB: PD3D8 0x10009990
int I3D_Driver::BB_StoreContentImage(int w, int h, BYTE *out)
{
    HBITMAP bmp = BB_GetContentImage(w, h);
    if (!bmp) {
        LG(1, "I3D_Driver::BB_StoreContentImage() : Cannot get backbuffer stretched image.");
        return 0;
    }
    DIBSECTION ds;
    GetObjectA(bmp, sizeof(ds), &ds);
    BYTE *src = (BYTE *)ds.dsBm.bmBits + (ds.dsBm.bmHeight - 1) * ds.dsBm.bmWidthBytes;
    for (int y = ds.dsBm.bmHeight - 1; y >= 0; y--) {
        for (int x = 0; x < ds.dsBm.bmWidth; x++)
            ((PD8_rgb *)out)[x] = ((PD8_rgb *)src)[x];
        out += ds.dsBm.bmWidth * 3;
        src -= ds.dsBm.bmWidthBytes;
    }
    DeleteObject(bmp);
    return 1;
}

// FUNCTION: PD3D8 0x100066f0
int I3D_Driver::Vf032()
{
    float aspect = (float)g_driver->Vf015() / (float)g_driver->Vf016();
    float a = aspect * 0.75f;
    int i;
    for (i = 1; i < 4; i++) {
        if ((float)i - 0.01f < a && (float)i + 0.01f > a)
            return i;
    }
    a = aspect * 0.6f;
    for (i = 1; i < 4; i++) {
        if ((float)i - 0.01f < a && (float)i + 0.01f > a)
            return i;
    }
    return 1;
}

// Same memcpy register difference as Vf143 (probably one cause for both).
// STUB: PD3D8 0x100086c0
void I3D_Driver::SaveScr()
{
    IDirect3DSurface8 *surf;
    D3DLOCKED_RECT lr;
    D3DSURFACE_DESC desc;
    Vf144();
    g_sceneResult = g_d3dDevice->GetBackBuffer(0, 0, &surf);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 001");
        return;
    }
    g_sceneResult = surf->GetDesc(&desc);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 003");
        surf->Release();
        return;
    }
    g_sceneResult = surf->LockRect(&lr, NULL, D3DLOCK_READONLY);
    if (g_sceneResult < 0) {
        LG(1, "I3D_Driver::SaveScr() 002");
    } else {
        g_1005babc = desc.Height * lr.Pitch;
        g_1003ab10 = HeapAlloc(g_heap, 0, g_1005babc);
        memcpy(g_1003ab10, lr.pBits, g_1005babc);
        g_sceneResult = surf->UnlockRect();
        if (g_sceneResult < 0)
            LG(1, "I3D_Driver::SaveScr() 003");
    }
    surf->Release();
}

// FUNCTION: PD3D8 0x10009180
int I3D_Driver::Vf147(const char *name)
{
    PD8_tlVertex v[6];
    int tex = Vf101(name, 0x21, 0);
    v[0].x = 0.0f;
    v[0].y = 0.0f;
    v[1].x = 1.0f;
    v[1].y = 0.0f;
    v[2].x = 0.0f;
    v[2].y = 1.0f;
    v[5].x = 1.0f;
    v[5].y = 1.0f;
    v[3] = v[2];
    v[4] = v[1];
    int i;
    for (i = 0; i < 6; i++) {
        v[i].u = v[i].x;
        v[i].v = v[i].y;
        v[i].z = 0.0f;
        v[i].rhw = 1.0f;
        v[i].color = 0xffffffff;
        v[i].x *= Vf015();
        v[i].y *= Vf016();
    }
    for (i = 0; i < 3; i++) {
        Vf050(v, 2, D3DFVF_TLVERTEX1, D3DPT_TRIANGLELIST, tex, 0, 0, 1);
        Vf005();
    }
    TEX_Release(tex);
    return 0;
}

// Video memory taken by all mip levels of a texture.
static inline unsigned int TexMemSize(const PD8_texture *t)
{
    unsigned int size = 0;
    for (unsigned int l = t->m_firstLevel; l < (unsigned int)t->m_2c; l++) {
        unsigned int w = (unsigned int)t->m_width >> l;
        if (!w)
            w = 1;
        unsigned int h = (unsigned int)t->m_height >> l;
        if (!h)
            h = 1;
        size += t->m_bpp * h * w >> 3;
    }
    return size;
}

// FUNCTION: PD3D8 0x10019350
PD8_texStats *I3D_Driver::Vf110()
{
    if (g_1008ba60 == 1) {
        unsigned int used = 0;
        for (unsigned int i = 1; i < (unsigned int)g_10083388; i++)
            used += g_mtex[i] ? TexMemSize(g_mtex[i]) : 0;
        unsigned int maxUsed = (unsigned int)(g_vidmemTotal * g_vidmemFillRate);
        OSI_Set("Vidmem - totalfree: %3.2f, used: %3.2f, maxused: %3.2f",
            g_vidmemTotal * 9.5367431640625e-07f, used * 9.5367431640625e-07f, maxUsed * 9.5367431640625e-07f);
    }
    return &g_texStats;
}

// FUNCTION: PD3D8 0x1001b2c0
void I3D_Driver::Vf117(int tex)
{
    PD8_texture *t = g_mtex[tex];
    if (!t || t->m_anim)
        return;
    if (!t->m_04) {
        if (t->m_lightmap)
            PD8_GenerateLightmap(t->m_lightmap, tex);
        else
            Vf101(t->m_name, t->m_40, tex);
        if (!g_mtex[tex]->m_04) {
            LG(1, "I3D_Driver::TEX_Attach(%d) - cannot load source system memory texture => ATTACH FAILED!", tex);
            LG(1, "                           - setting scale_changed to false to prevent next attaching tries!", tex);
            g_mtex[tex]->m_38 = 0;
            return;
        }
    }
    t = g_mtex[tex];
    unsigned int w = (unsigned int)t->m_width >> t->m_firstLevel;
    if (!w)
        w = 1;
    unsigned int h = (unsigned int)t->m_height >> t->m_firstLevel;
    if (!h)
        h = 1;
    unsigned int levels;
    if (t->m_lightmap)
        levels = 1;
    else
        levels = t->m_2c - t->m_firstLevel;
    g_texResult = g_d3dDevice->CreateTexture(w, h, levels, 0, t->m_format, 0, &t->m_08);
    if (g_texResult < 0) {
        g_mtex[tex]->m_04->Release();
        g_mtex[tex]->m_04 = NULL;
        g_mtex[tex]->m_38 = 0;
        return;
    }
    g_d3dDevice->UpdateTexture(g_mtex[tex]->m_04, g_mtex[tex]->m_08);
    g_mtex[tex]->m_04->Release();
    g_mtex[tex]->m_04 = NULL;
    g_mtex[tex]->m_38 = 0;
}

// FUNCTION: PD3D8 0x10013aa0
static LRESULT WINAPI MsgProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

// Left over from the DirectX 8 SDK "Tutorial 05: Textures" sample.
// FUNCTION: PD3D8 0x10013ae0
void I3D_Driver::Vf135()
{
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, MsgProc, 0, 0, GetModuleHandleA(NULL),
                      NULL, NULL, NULL, NULL, "D3D Tutorial", NULL };
    RegisterClassExA(&wc);
    HWND hWnd = CreateWindowA("D3D Tutorial", "D3D Tutorial 05: Textures", WS_OVERLAPPEDWINDOW,
                              100, 100, 300, 300, GetDesktopWindow(), NULL, wc.hInstance, NULL);
    ShowWindow(hWnd, SW_SHOWDEFAULT);
    UpdateWindow(hWnd);
    g_d3d = Direct3DCreate8(D3D_SDK_VERSION);
    D3DDISPLAYMODE d3ddm;
    g_d3d->GetAdapterDisplayMode(D3DADAPTER_DEFAULT, &d3ddm);
    D3DPRESENT_PARAMETERS d3dpp;
    memset(&d3dpp, 0, sizeof(d3dpp));
    d3dpp.Windowed = TRUE;
    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.BackBufferFormat = d3ddm.Format;
    d3dpp.EnableAutoDepthStencil = TRUE;
    d3dpp.AutoDepthStencilFormat = D3DFMT_D16;
    g_d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, hWnd, D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &g_d3dDevice);
    g_d3dDevice->SetRenderState(D3DRS_CULLMODE, 1);
    g_d3dDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
    g_d3dDevice->SetRenderState(D3DRS_ZENABLE, g_zBufferTypes[g_100729e8]);
}

// FUNCTION: PD3D8 0x10006060
void I3D_Driver::Vf031(const PD8_camera *cam, S_vector *pos, S_vector *dir, S_vector *up, float *x, float *y, float *zn, float *zf)
{
    float w = (float)Vf015();
    float h = (float)Vf016();
    if (pos)
        *pos = cam->m_pos;
    if (dir)
        *dir = cam->m_dir;
    if (up)
        *up = cam->m_up;
    float fov = cam->m_fov * 0.79786f;
    float ty = (float)tan(fov * 0.5f) * cam->m_near;
    float tx;
    if (Vf035() == 1) {
        float r = (Vf015() * h) / (Vf016() * w);
        tx = ty * (Vf032() * r * 1.333333f);
    } else {
        tx = ty * cam->m_aspect;
    }
    if (x)
        *x = tx;
    if (y)
        *y = ty;
    if (zn)
        *zn = cam->m_near;
    if (zf)
        *zf = cam->m_far;
}

// FUNCTION: PD3D8 0x1001a1b0
void I3D_Driver::Vf049(void (*callback)(const char *path))
{
    for (int i = 0; i < g_numMaterials; i++) {
        I3D_material *mat = g_matList[i];
        char name[MAX_PATH];
        if (g_driver->Vf099(mat->m_name, name))
            callback(name);
        char map0[MAX_PATH];
        if (mat->m_maps[0] && g_driver->Vf099(mat->m_maps[0], map0))
            callback(map0);
        char map1[MAX_PATH];
        if (mat->m_maps[1] && g_driver->Vf099(mat->m_maps[1], map1))
            callback(map1);
        char map2[MAX_PATH];
        if (mat->m_maps[2] && g_driver->Vf099(mat->m_maps[2], map2))
            callback(map2);
        char map3[MAX_PATH];
        if (mat->m_maps[3] && g_driver->Vf099(mat->m_maps[3], map3))
            callback(map3);
        char map4[MAX_PATH];
        if (mat->m_maps[4] && g_driver->Vf099(mat->m_maps[4], map4))
            callback(map4);
    }
}

// Only the scheduling of the first fmul in the fprintf arguments differs.
// STUB: PD3D8 0x1001a6d0
void I3D_Driver::Vf111()
{
    FILE *f = fopen("tex_log.txt", "wt");
    memset(&g_texStats, 0, sizeof(g_texStats));
    for (unsigned int i = 1; i < (unsigned int)g_10083388; i++) {
        PD8_texture *t = g_mtex[i];
        if (!t)
            continue;
        unsigned int bits = t->m_bpp * t->m_width * t->m_height;
        unsigned int pixels = t->m_width * t->m_height;
        if (t->m_flags & 2) {
            bits = bits * 4 / 3;
            pixels = pixels * 4 / 3;
        }
        if (t->m_lightmap) {
            g_texStats.m_lmBytes += bits >> 3;
            g_texStats.m_lmPixels += pixels;
            g_texStats.m_lmCount++;
        } else {
            g_texStats.m_bytes += bits >> 3;
            g_texStats.m_pixels += pixels;
            g_texStats.m_count++;
            fprintf(f, "%d) %3.2f  %3.2f (%s)\n", g_texStats.m_count,
                g_texStats.m_pixels / 1048576.0f, pixels / 1048576.0f, t->m_name);
        }
    }
    fclose(f);
}

// FUNCTION: PD3D8 0x100039e0
void PD8_ClearList()
{
    g_list.Clear();
}

// FUNCTION: PD3D8 0x100052c0
int I3D_Driver::Release()
{
    LG(13, "I3D_Release");
    PD8_ClearList();
    m_004 = 0;
    Vf042();
    Vf144();
    if (g_driver && g_d3dDevice) {
        for (unsigned int i = 0; i < 8; i++) {
            g_driver->Vf075(i, 0);
            COM_EXCP_SetProc(0, 0x5d09814);
            COM_EXCP_SetProc(1, i);
        }
        g_sceneResult = g_d3dDevice->SetIndices(NULL, 0);
        g_sceneResult = g_d3dDevice->SetVertexShader(2);
    }
    Vf058(1);
    Vf096();
    MATLIST_CheckRelease();
    if (g_d3dDevice) {
        g_d3dDevice->Release();
        g_d3dDevice = NULL;
    }
    if (g_d3d) {
        g_d3d->Release();
        g_d3d = NULL;
    }
    LG(13, "PD8_Release_Window");
    if (!DestroyWindow(g_hwnd))
        LG(10, "DestroyWindow(ghwnd)");
    if (!g_initInfo) {
        LG(10, "PD8_Release_Window: PD8_init_info==NULL");
    } else if (UnregisterClassA(g_className, g_hinst)) {
        LG(13, "UnregisterClass");
    } else {
        LG(10, "UnregisterClass");
    }
    g_hwnd = NULL;
    LG(13, "PD8_Release_Window done");
    ClipCursor(NULL);
    return 1;
}

// FUNCTION: PD3D8 0x10005eb0
int I3D_Driver::Reset()
{
    D3DDISPLAYMODE dm;
    D3DPRESENT_PARAMETERS pp;
    UINT *adapter = g_initInfo->m_dev->m_adapter;
    pp.BackBufferWidth = g_10062960;
    pp.BackBufferHeight = g_1006295c;
    if (g_initInfo->m_fullscreen) {
        pp.BackBufferFormat = g_initInfo->m_dev->m_modes[g_initInfo->m_adapter][g_initInfo->m_mode].m_format;
        pp.Windowed = FALSE;
        pp.FullScreen_RefreshRateInHz = g_initInfo->m_dev->m_modes[g_initInfo->m_adapter][g_initInfo->m_mode].m_refresh[g_initInfo->m_refresh];
    } else {
        g_sceneResult = g_d3d->GetAdapterDisplayMode(*adapter, &dm);
        if (g_sceneResult < 0)
            return 0;
        pp.BackBufferFormat = dm.Format;
        pp.Windowed = TRUE;
        pp.FullScreen_RefreshRateInHz = 0;
    }
    pp.BackBufferCount = (g_initInfo->m_tripleBuffer != 0) + 1;
    pp.MultiSampleType = 0;
    pp.SwapEffect = 2;
    pp.hDeviceWindow = g_hwnd;
    pp.EnableAutoDepthStencil = TRUE;
    switch (g_initInfo->m_dev->m_modes[g_initInfo->m_adapter][g_initInfo->m_mode].m_depth) {
    case 16:
        pp.AutoDepthStencilFormat = D3DFMT_D16;
        break;
    case 32:
        pp.AutoDepthStencilFormat = 71;
        break;
    default:
        LG(2, "No Depth buffer created, depth: %d", g_initInfo->m_dev->m_modes[g_initInfo->m_adapter][g_initInfo->m_mode].m_depth);
        pp.AutoDepthStencilFormat = 0;
        break;
    }
    pp.Flags = 0;
    pp.FullScreen_PresentationInterval = 0;
    g_sceneResult = g_d3dDevice->Reset(&pp);
    if (g_sceneResult >= 0)
        LG(3, "d3d8Device->Reset ok");
    return 1;
}

// FUNCTION: PD3D8 0x100039d0
void PD8_InitList()
{
    g_list.Init();
}

// The push of info for PD8_InitWindow is scheduled one instruction earlier.
// STUB: PD3D8 0x10005070
int I3D_Driver::Init(PD8_initInfo *info)
{
    g_initInfo = info;
    m_texStats = info->m_texStats;
    g_1008ba60 = info->m_texStats != 0;
    LG(13, "I3D_Init");
    PD8_mode *mode = info->m_dev->m_modes[info->m_adapter];
    g_10062960 = mode->m_width;
    g_1006295c = mode->m_height;
    g_scaleX = g_10062960 * (1.0f / 640);
    g_scaleY = g_1006295c * (1.0f / 480);
    g_hinst = info->m_hinst;
    strcpy(g_className, info->m_className);
    if (!PD8_InitWindow(info))
        return 0;
    g_1003ab04 = info->m_fullscreen;
    g_1003ab08 = info->m_extraHeight;
    if (!PD8_Init_D3D(info))
        return 0;
    D3DMATRIX m;
    memset(&m, 0, sizeof(m));
    for (int i = 0; i < 4; i++)
        m.m[i][i] = 1.0f;
    g_identity = m;
    LG(13, "I3D_Init done");
    PD8_LogCaps();
    ClipCursor(NULL);
    if (g_1003ab04) {
        RECT r;
        r.left = 0;
        r.right = g_10062960 - 1;
        r.top = 0;
        r.bottom = g_1006295c - 1;
        ClipCursor(&r);
    }
    PD8_InitList();
    return 1;
}

// FUNCTION: PD3D8 0x100154b0
int I3D_Driver::SH_Validate(const PD8_shader *sh, const int *textures)
{
    PD8_stageState st;
    PD8_BuildStageState(0, &st, sh->m_passes[0].m_material, 0, 0xff);
    for (unsigned int i = 0; i < sh->m_numPasses; i++) {
        g_driver->Vf164(sh->m_passes[i].m_stateBlocks[g_100729e8]);
        unsigned int j;
        for (j = 0; j < sh->m_passes[i].m_numStages; j++) {
            g_driver->Vf075(j, textures[j]);
            COM_EXCP_SetProc(0, 0x5d09821);
            PD8_SetStageOps(j, 0);
        }
        g_driver->Vf075(sh->m_passes[i].m_numStages, 0);
        COM_EXCP_SetProc(0, 0x5d09822);
        DWORD passes;
        g_lastResult = g_d3dDevice->ValidateDevice(&passes);
        if (g_lastResult < 0) {
            LG(1, "SH_Validate, phase: %d", i);
            return 0;
        }
        for (j = 0; j < sh->m_passes[i].m_numStages; j++)
            g_driver->Vf075(j, 0);
        COM_EXCP_SetProc(0, 0x5d09824);
    }
    return 1;
}

// FUNCTION: PD3D8 0x1001a570
void PD8_texAnim::Release()
{
    for (unsigned int i = 0; i < (unsigned int)m_count; i++) {
        if ((unsigned int)m_frames[i] > 0)
            g_driver->TEX_Release(m_frames[i]);
    }
    if (m_durations) {
        HeapFree(g_heap, 0, m_durations);
        m_durations = NULL;
    }
    if (m_frames) {
        HeapFree(g_heap, 0, m_frames);
        m_frames = NULL;
    }
    PD8_texAnim *self = this;
    if (self)
        HeapFree(g_heap, 0, self);
}

// FUNCTION: PD3D8 0x10018de0
void I3D_Driver::TEX_Release(int tex)
{
    PD8_texture *t = g_mtex[tex];
    if (!t) {
        LG(11, "PD8_mtex[%d] == NULL", tex);
        return;
    }
    if (--t->m_refs)
        return;
    for (unsigned int i = 0; i < 8; i++)
        Vf075(i, 0);
    COM_EXCP_SetProc(0, 0x5d0982a);
    if (t->m_anim) {
        t->m_anim->Release();
        t->m_anim = NULL;
    }
    if (t->m_04) {
        t->m_04->Release();
        t->m_04 = NULL;
    }
    if (t->m_08) {
        t->m_08->Release();
        t->m_08 = NULL;
    }
    COM_EXCP_SetProc(0, 0x3a25f1a4);
    if (t->m_name) {
        HeapFree(g_heap, 0, t->m_name);
        t->m_name = NULL;
    }
    COM_EXCP_SetProc(0, 0x3a25f1a5);
    if (t->m_0c) {
        HeapFree(g_heap, 0, t->m_0c);
        t->m_0c = NULL;
    }
    COM_EXCP_SetProc(0, 0x3a25f1a6);
    if (g_mtex[tex]) {
        HeapFree(g_heap, 0, g_mtex[tex]);
        g_mtex[tex] = NULL;
    }
    COM_EXCP_SetProc(0, 0x3a25f1a7);
    PD8_Nop();
    COM_EXCP_SetProc(0, 0x3a25f1a8);
    for (int j = 0; j < g_texRefs.m_count; j++) {
        if (g_texRefs.m_refs[j].m_tex == tex) {
            for (j++; j < g_texRefs.m_count; j++)
            {
                PD8_texRef *r = &g_texRefs.m_refs[j - 1];
                r[0] = r[1];
            }
            g_texRefs.m_count--;
            break;
        }
    }
    COM_EXCP_SetProc(0, 0x3a25f1a9);
}

// FUNCTION: PD3D8 0x10009a70
int I3D_Driver::BB_GetPixelColorRGB(unsigned int x, unsigned int y, BYTE *rgb)
{
    if (x > Vf015() || y > Vf016())
        return -1;
    if (!rgb)
        return -2;
    IDirect3DSurface8 *bb;
    if (g_d3dDevice->GetBackBuffer(0, 0, &bb) < 0) {
        LG(1, "I3D_Driver::BB_GetPixelColorRGB() : Cannot get backbuffer.");
        return 0;
    }
    D3DLOCKED_RECT lr;
    D3DSURFACE_DESC desc;
    if (bb->GetDesc(&desc) < 0) {
        LG(1, "I3D_Driver::BB_GetPixelColorRGB() : Cannot get backbuffer info.");
        bb->Release();
        return 0;
    }
    if (bb->LockRect(&lr, NULL, D3DLOCK_READONLY) < 0) {
        LG(1, "I3D_Driver::BB_GetPixelColorRGB() : Cannot lock backbuffer.");
        bb->Release();
        return 0;
    }
    *(DWORD *)rgb = 0;
    switch (desc.Format) {
    case D3DFMT_R5G6B5: {
        WORD p = ((WORD *)((BYTE *)lr.pBits + lr.Pitch * y))[x];
        rgb[0] = (BYTE)p << 3;
        rgb[1] = (BYTE)(p >> 5) << 2;
        rgb[2] = (BYTE)(p >> 11) << 3;
        break;
    }
    case D3DFMT_X8R8G8B8: {
        BYTE *p = (BYTE *)&((DWORD *)((BYTE *)lr.pBits + lr.Pitch * y))[x];
        rgb[0] = p[0];
        rgb[1] = p[1];
        rgb[2] = p[2];
        break;
    }
    default:
        LG(1, "I3D_Driver::BB_GetPixelColorRGB() : Backbuffer has unsuported pixel format (valid are D3DFMT_R5G6B5 and D3DFMT_X8R8G8B8).");
        return -3;
    }
    bb->UnlockRect();
    bb->Release();
    return 0;
}

// FUNCTION: PD3D8 0x1001a330
void I3D_Driver::Vf048(I3D_material *mat)
{
    if (mat)
        mat->Release();
}

// FUNCTION: PD3D8 0x10013c40
void I3D_Driver::Vf052()
{
    PD8_ReleaseShaders();
}

// FUNCTION: PD3D8 0x1000b1c0
I3D_obj *I3D_Driver::Vf090()
{
    return new I3D_obj;
}

// FUNCTION: PD3D8 0x1000b190
int I3D_Driver::Vf093(PD8_refObj *obj, int a)
{
    return obj->Release(a);
}

// FUNCTION: PD3D8 0x10017650
int I3D_Driver::Vf108(const char *name)
{
    return g_texRefs.Find(name);
}

// Recompiles to a branchless setl/and select; the original branches.
// STUB: PD3D8 0x10009c10
DWORD I3D_Driver::Vf134()
{
    DWORD avail;
    DWORD total;
    if (PD8_GetVidMem(&total, &avail) >= 0)
        return total;
    return 0;
}

// FUNCTION: PD3D8 0x10001970
void PD8_list::Init()
{
    m_first = NULL;
    m_second = NULL;
    m_capacity = 7;
    m_0c = 0;
    m_10 = 0;
    m_18 = 1;
    m_19 = 1;
    m_14 = (DWORD *)operator new(m_capacity * sizeof(DWORD));
    st3box box;
    box.min[0] = -1.0f;
    box.min[1] = -1.0f;
    box.min[2] = -1.0f;
    box.max[0] = 1.0f;
    box.max[1] = 1.0f;
    box.max[2] = 1.0f;
    m_lodTable0 = gt3create(&box);
    gt3newtable(m_lodTable0, 1.0f, 0.0f, 27.0f);
    gt3newtable(m_lodTable0, 5.0f, 27.0f, 3375.0f);
    gt3newtable(m_lodTable0, 10.0f, 3375.0f, 27000.0f);
    gt3newtable(m_lodTable0, 50.0f, 27000.0f, 1e20f);
    m_lodTable1 = gt3create(&box);
    gt3newtable(m_lodTable1, 1.0f, 0.0f, 27.0f);
    gt3newtable(m_lodTable1, 5.0f, 27.0f, 3375.0f);
    gt3newtable(m_lodTable1, 10.0f, 3375.0f, 27000.0f);
    gt3newtable(m_lodTable1, 50.0f, 27000.0f, 1e20f);

    memset(&m_light, 0, sizeof(m_light));
    m_light.Type = D3DLIGHT_DIRECTIONAL;
    m_light.Diffuse.r = 1.0f;
    m_light.Diffuse.g = 1.0f;
    m_light.Diffuse.b = 1.0f;
    m_light.Diffuse.a = 1.0f;
    m_light.Specular.r = 1.0f;
    m_light.Specular.g = 1.0f;
    m_light.Specular.b = 1.0f;
    m_light.Specular.a = 1.0f;
    m_light.Ambient.r = 0.0f;
    m_light.Ambient.g = 0.0f;
    m_light.Ambient.b = 0.0f;
    m_light.Ambient.a = 0.0f;
    m_light.Position.x = 0.0f;
    m_light.Position.y = 0.0f;
    m_light.Position.z = 0.0f;
    m_light.Direction.x = 1.0f;
    m_light.Direction.y = 1.0f;
    m_light.Direction.z = -1.0f;
    m_light.Range = 0.0f;
    m_light.Falloff = 1.0f;
    m_light.Attenuation0 = 0.0f;
    m_light.Attenuation1 = 0.0f;
    m_light.Attenuation2 = 0.0f;
    m_light.Theta = 0.0f;
    m_light.Phi = 0.0f;
    m_8c = 6;

    memset(&m_material, 0, sizeof(m_material));
    m_material.Diffuse.r = 1.0f;
    m_material.Diffuse.g = 1.0f;
    m_material.Diffuse.b = 1.0f;
    m_material.Diffuse.a = 1.0f;
    m_material.Ambient.r = 1.0f;
    m_material.Ambient.g = 1.0f;
    m_material.Ambient.b = 1.0f;
    m_material.Ambient.a = 1.0f;
    m_material.Specular.r = 1.0f;
    m_material.Specular.g = 1.0f;
    m_material.Specular.b = 1.0f;
    m_material.Specular.a = 1.0f;
    m_material.Power = 1.0f;
    m_ambient = 0xff323232;
}

// FUNCTION: PD3D8 0x100033d0
void PD8_list::Clear()
{
    while (m_first)
        Remove((int)((PD8_item *)m_first)->m_params);
    while (m_second)
        Vf10002640((int)m_second);
    if (m_14) {
        operator delete(m_14);
        m_14 = NULL;
    }
    if (m_lodTable0)
        m_lodTable0 = gt3delete(m_lodTable0);
    if (m_lodTable1)
        m_lodTable1 = gt3delete(m_lodTable1);
    m_capacity = 0;
    m_0c = 0;
    m_10 = 0;
    m_18 = 1;
    m_19 = 1;
}

// The original evaluates all three modes up front, each from its own reload
// of the flags byte (the same pattern as Vf190).
// STUB: PD3D8 0x10015a90
void PD8_SetStageOps(int stage, int flags)
{
    int f = (unsigned char)flags;
    int addressU = (((unsigned char)~f & 1) << 1) | 1;
    int addressV = ((unsigned char)~f & 2) | 1;
    int mipFilter = ((unsigned char)~f >> 3) & 2;

    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSU, addressU);
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_ADDRESSV, addressV);
    g_d3dDevice->SetTextureStageState(stage, D3DTSS_MIPFILTER, mipFilter);
}

// The window and client RECTs swap stack slots; declaration order and scope
// do not move them.
// STUB: PD3D8 0x100049e0
int PD8_InitWindow(PD8_initInfo *info)
{
    RECT pos;
    WNDCLASSA wc;
    LG(13, "Creating window");
    COM_WPOS_Get(1, &pos, NULL);
    if (!info->m_fullscreen) {
        wc.style = CS_DBLCLKS;
        wc.lpfnWndProc = info->m_wndProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = info->m_hinst;
        wc.hIcon = info->m_icon;
        wc.hCursor = NULL;
        wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    } else {
        wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
        wc.lpfnWndProc = info->m_wndProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = info->m_hinst;
        wc.hIcon = info->m_icon;
        wc.hCursor = NULL;
        wc.hbrBackground = (HBRUSH)GetStockObject(NULL_BRUSH);
    }
    wc.lpszMenuName = NULL;
    wc.lpszClassName = info->m_className;
    if (!RegisterClassA(&wc)) {
        LG(10, "RegisterClass() failed");
        return 0;
    }
    LG(13, "Class registered");
    if (!info->m_fullscreen) {
        PD8_mode *mode = info->m_dev->m_modes[info->m_adapter];
        g_hwnd = CreateWindowExA(0, info->m_className, info->m_className, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
            0, 0, mode->m_width, mode->m_height, NULL, NULL, info->m_hinst, NULL);
    } else {
        g_hwnd = CreateWindowExA(WS_EX_TOPMOST, info->m_className, info->m_className, WS_POPUP,
            0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), NULL, NULL, info->m_hinst, NULL);
    }
    SendMessageA(g_hwnd, WM_SETICON, ICON_BIG, (LPARAM)info->m_icon);
    SendMessageA(g_hwnd, WM_SETICON, ICON_SMALL, (LPARAM)info->m_icon);
    if (!g_hwnd)
        return 0;
    if (!info->m_fullscreen) {
        RECT client;
        RECT window;
        GetWindowRect(g_hwnd, &window);
        GetClientRect(g_hwnd, &client);
        unsigned int w = g_10062960 - client.right - window.left + client.left + window.right;
        unsigned int h = info->m_extraHeight - client.bottom - window.top + client.top + window.bottom + g_1006295c;
        SetWindowPos(g_hwnd, NULL, (GetSystemMetrics(SM_CXSCREEN) >> 1) - (w >> 1),
            (GetSystemMetrics(SM_CYSCREEN) >> 1) - (h >> 1), w, h, SWP_NOZORDER);
        if (pos.left || pos.top)
            SetWindowPos(g_hwnd, NULL, pos.left, pos.top, 0, 0, SWP_NOSIZE);
    }
    ShowWindow(g_hwnd, SW_SHOW);
    UpdateWindow(g_hwnd);
    LG(13, "Window created, hwnd: 0x%08X", g_hwnd);
    return 1;
}

// FUNCTION: PD3D8 0x10004c50
int PD8_Init_D3D(PD8_initInfo *info)
{
    g_d3d = Direct3DCreate8(D3D_SDK_VERSION);
    if (!g_d3d) {
        LG(1, "Direct3DCreate8 failed");
        return 0;
    }
    LG(3, "STENTE: PD8_Init_D3D() -> Direct3D8 created");
    UINT *adapter = info->m_dev->m_adapter;
    g_d3d->GetAdapterDisplayMode(*adapter, &g_displayMode);
    g_present.BackBufferWidth = g_10062960;
    g_present.BackBufferHeight = g_1006295c;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.BackBufferWidth = %d", g_present.BackBufferWidth);
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.BackBufferHeight = %d", g_present.BackBufferHeight);
    if (info->m_fullscreen) {
        g_present.BackBufferFormat = info->m_dev->m_modes[info->m_adapter][info->m_mode].m_format;
        g_present.Windowed = FALSE;
        g_present.FullScreen_RefreshRateInHz = info->m_dev->m_modes[info->m_adapter][info->m_mode].m_refresh[info->m_refresh];
        g_present.FullScreen_PresentationInterval = 0x80000000;
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.BackBufferFormat = %d", g_present.BackBufferFormat);
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.Windowed = FALSE");
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.FullScreen_RefreshRateInHz = %d", g_present.FullScreen_RefreshRateInHz);
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE");
    } else {
        D3DDISPLAYMODE dm;
        g_sceneResult = g_d3d->GetAdapterDisplayMode(*adapter, &dm);
        if (g_sceneResult < 0)
            return 0;
        g_present.BackBufferFormat = dm.Format;
        g_present.Windowed = TRUE;
        g_present.FullScreen_RefreshRateInHz = 0;
        g_present.FullScreen_PresentationInterval = 0;
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.BackBufferFormat = %d", dm.Format);
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.Windowed = TRUE");
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.FullScreen_RefreshRateInHz = 0");
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.FullScreen_PresentationInterval = D3DPRESENT_INTERVAL_DEFAULT");
    }
    g_present.MultiSampleType = 0;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.MultiSampleType = D3DMULTISAMPLE_NONE");
    if (info->m_fullscreen) {
        g_present.SwapEffect = 2;
        g_present.BackBufferCount = (info->m_tripleBuffer != 0) + 1;
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.SwapEffect = D3DSWAPEFFECT_FLIP");
    } else {
        g_present.SwapEffect = 3;
        g_present.BackBufferCount = 1;
        LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.SwapEffect = D3DSWAPEFFECT_COPY");
    }
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.BackBufferCount = %d", g_present.BackBufferCount);
    g_present.hDeviceWindow = g_hwnd;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.hDeviceWindow = 0x%x", g_hwnd);
    g_present.EnableAutoDepthStencil = TRUE;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.EnableAutoDepthStencil = TRUE");
    D3DFORMAT depth;
    if (info->m_fullscreen) {
        switch (info->m_dev->m_modes[info->m_adapter][info->m_mode].m_depth) {
        case 16:
        case 32:
            depth = D3DFMT_D16;
            break;
        default:
            LG(2, "No Depth buffer created, depth: %d", info->m_dev->m_modes[info->m_adapter][info->m_mode].m_depth);
            depth = 0;
            break;
        }
    } else {
        depth = D3DFMT_D16;
    }
    g_present.AutoDepthStencilFormat = depth;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.AutoDepthStencilFormat = %d", depth);
    g_present.Flags = 1;
    LG(3, "STENTE: PD8_Init_D3D() -> d3dpresent.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER");
    g_sceneResult = g_d3d->CreateDevice(*adapter, 1, g_hwnd, 0x20, &g_present, &g_d3dDevice);
    if (g_sceneResult < 0)
        return 0;
    if (!g_d3dDevice)
        return 0;
    LG(3, "STENTE: PD8_Init_D3D() -> d3d8Device created");
    PD8_GetVidMem((DWORD *)&g_1008ba68, (DWORD *)&g_vidmemTotal);
    FILE *f = fopen("texmem.txt", "rb");
    if (f) {
        char buf[100];
        buf[fread(buf, 1, 99, f)] = 0;
        fclose(f);
        unsigned int fake = atoi(buf);
        if (fake > 2000000 && fake < g_vidmemTotal) {
            g_vidmemTotal = fake;
            LG(3, "============ Videomem size fake: %d ===============", fake);
        }
    }
    D3DVIEWPORT8 vp;
    vp.X = 0;
    vp.Y = 0;
    vp.Width = g_10062960;
    vp.Height = g_1006295c;
    vp.MinZ = 0.0f;
    vp.MaxZ = 1.0f;
    g_sceneResult = g_d3dDevice->SetViewport(&vp);
    if (g_sceneResult < 0) {
        LG(10, "SetViewport()");
        return 0;
    }
    LG(13, "STENTE: PD8_Init_D3D() -> Viewport set");
    PD8_SetDefaultStates();
    LG(13, "STENTE: PD8_Init_D3D() -> PD8_Init_D3D done");
    return 1;
}

// FUNCTION: PD3D8 0x100156c0
bool PD8_SetDefaultStates()
{
    g_filterMode = -1;
    g_d3dDevice->SetRenderState(29, FALSE);
    g_d3dDevice->SetRenderState(151, 0);
    g_d3dDevice->SetRenderState(152, 0);
    g_d3dDevice->SetRenderState(9, 2);
    g_d3dDevice->SetRenderState(26, TRUE);
    for (unsigned int i = 0; i < 8; i++)
        g_stageResult = g_d3dDevice->SetTextureStageState(i, D3DTSS_MIPFILTER, 0);
    g_d3dDevice->SetRenderState(143, FALSE);
    g_driver->Vf069(1);
    g_d3dDevice->SetRenderState(48, TRUE);
    g_d3dDevice->SetRenderState(140, 3);
    g_driver->Vf080(0);
    if (g_cullMode != 3) {
        g_cullMode = 3;
        g_d3dDevice->SetRenderState(D3DRS_CULLMODE, 3);
    }
    g_d3dDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
    return true;
}
