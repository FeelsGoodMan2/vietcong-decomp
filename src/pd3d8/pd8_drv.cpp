// pd3d8.dll - small I3D_Driver methods: getters and setters of driver state.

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
float g_100321f4;

// GLOBAL: PD3D8 0x100321f8
int g_100321f8;

// GLOBAL: PD3D8 0x1005bac0
int g_1005bac0;

// GLOBAL: PD3D8 0x1005bb0c
unsigned long g_1005bb0c;

// GLOBAL: PD3D8 0x10035d2c
int g_10035d2c;

// GLOBAL: PD3D8 0x10036078
int g_10036078;

// GLOBAL: PD3D8 0x10072b00
unsigned long g_10072b00;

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
int g_10083178;

// GLOBAL: PD3D8 0x10083388
int g_10083388;

// GLOBAL: PD3D8 0x10083394
int g_numMaterials;

// GLOBAL: PD3D8 0x10084528
PD8_texture *g_mtex[1];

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
int g_100321f0;

// GLOBAL: PD3D8 0x10072b08
S_vector g_10072b08;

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
int I3D_Driver::Vf015()
{
    return g_10062960;
}

// FUNCTION: PD3D8 0x10005e90
int I3D_Driver::Vf016()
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
    return (unsigned char)caps.CursorCaps & 1;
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
void I3D_Driver::Vf082(S_vector *out)
{
    *out = g_10072b08;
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
        Vf010(0, 0, Vf015(), Vf016(), 1, color, 0);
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
        return obj->m_item->m_90;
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
