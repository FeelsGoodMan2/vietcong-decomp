// pd3d8.dll - the parts of the DirectX 8 SDK headers (d3d8.h) the driver uses.
// VC6 ships without them; the method order follows d3d8.h, the parameter
// types are simplified where the exact type does not matter for codegen.
#ifndef PD3D8_DX8_H
#define PD3D8_DX8_H

#include <windows.h>

#define D3D_SDK_VERSION 220

typedef DWORD D3DFORMAT;
typedef DWORD D3DCOLOR;
typedef DWORD D3DRENDERSTATETYPE;
typedef DWORD D3DTRANSFORMSTATETYPE;
typedef DWORD D3DTEXTURESTAGESTATETYPE;
typedef DWORD D3DPRIMITIVETYPE;

#define D3DFMT_INDEX16          101
#define D3DPOOL_MANAGED         1
#define D3DUSAGE_WRITEONLY      8
#define D3DTS_WORLD             256

// D3DRENDERSTATETYPE values used by the driver
#define D3DRS_ZENABLE           7
#define D3DRS_FILLMODE          8
#define D3DRS_LASTPIXEL         16
#define D3DRS_CULLMODE          22
#define D3DRS_FOGENABLE         28

// D3DTEXTURESTAGESTATETYPE values used by the driver
#define D3DTSS_ADDRESSU         13
#define D3DTSS_ADDRESSV         14
#define D3DTSS_MAGFILTER        16
#define D3DTSS_MINFILTER        17
#define D3DTSS_MIPFILTER        18

#define D3DRS_LIGHTING          137
#define D3DRS_AMBIENT           139
#define D3DRS_FOGCOLOR          34
#define D3DRS_FOGSTART          36
#define D3DRS_FOGEND            37

#define D3DLOCK_READONLY        0x10
#define D3DFMT_X8R8G8B8         22
#define D3DFMT_R5G6B5           23
#define D3DPT_TRIANGLELIST      4
#define D3DFVF_TLVERTEX1        0x144

#define D3DCLEAR_TARGET         1
#define D3DCLEAR_ZBUFFER        2

typedef struct _D3DVIEWPORT8 {
    DWORD X;
    DWORD Y;
    DWORD Width;
    DWORD Height;
    float MinZ;
    float MaxZ;
} D3DVIEWPORT8;

typedef struct _D3DCOLORVALUE {
    float r, g, b, a;
} D3DCOLORVALUE;

typedef struct _D3DVECTOR {
    float x, y, z;
} D3DVECTOR;

#define D3DLIGHT_DIRECTIONAL    3

// SIZE 0x68
typedef struct _D3DLIGHT8 {
    DWORD Type;
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Ambient;
    D3DVECTOR Position;
    D3DVECTOR Direction;
    float Range;
    float Falloff;
    float Attenuation0;
    float Attenuation1;
    float Attenuation2;
    float Theta;
    float Phi;
} D3DLIGHT8;

// SIZE 0x44
typedef struct _D3DMATERIAL8 {
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Ambient;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Emissive;
    float Power;
} D3DMATERIAL8;

typedef struct _D3DMATRIX {
    float m[4][4];
} D3DMATRIX;

// SIZE 0xd4
typedef struct _D3DCAPS8 {
    DWORD DeviceType;
    UINT AdapterOrdinal;
    DWORD Caps;
    DWORD Caps2;
    DWORD Caps3;
    DWORD PresentationIntervals;
    DWORD CursorCaps;
    DWORD DevCaps;
    DWORD PrimitiveMiscCaps;
    DWORD RasterCaps;
    DWORD ZCmpCaps;
    DWORD SrcBlendCaps;
    DWORD DestBlendCaps;
    DWORD AlphaCmpCaps;
    DWORD ShadeCaps;
    DWORD TextureCaps;
    DWORD TextureFilterCaps;
    DWORD CubeTextureFilterCaps;
    DWORD VolumeTextureFilterCaps;
    DWORD TextureAddressCaps;
    DWORD VolumeTextureAddressCaps;
    DWORD LineCaps;
    DWORD MaxTextureWidth;
    DWORD MaxTextureHeight;
    DWORD MaxVolumeExtent;
    DWORD MaxTextureRepeat;
    DWORD MaxTextureAspectRatio;
    DWORD MaxAnisotropy;
    float MaxVertexW;
    float GuardBandLeft;
    float GuardBandTop;
    float GuardBandRight;
    float GuardBandBottom;
    float ExtentsAdjust;
    DWORD StencilCaps;
    DWORD FVFCaps;
    DWORD TextureOpCaps;
    DWORD MaxTextureBlendStages;
    DWORD MaxSimultaneousTextures;
    DWORD VertexProcessingCaps;
    DWORD MaxActiveLights;
    DWORD MaxUserClipPlanes;
    DWORD MaxVertexBlendMatrices;
    DWORD MaxVertexBlendMatrixIndex;
    float MaxPointSize;
    DWORD MaxPrimitiveCount;
    DWORD MaxVertexIndex;
    DWORD MaxStreams;
    DWORD MaxStreamStride;
    DWORD VertexShaderVersion;
    DWORD MaxVertexShaderConst;
    DWORD PixelShaderVersion;
    float MaxPixelShaderValue;
} D3DCAPS8;

typedef struct _D3DRECT {
    LONG x1;
    LONG y1;
    LONG x2;
    LONG y2;
} D3DRECT;

typedef struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
} D3DGAMMARAMP;

typedef struct _D3DDEVICE_CREATION_PARAMETERS {
    UINT AdapterOrdinal;
    DWORD DeviceType;
    HWND hFocusWindow;
    DWORD BehaviorFlags;
} D3DDEVICE_CREATION_PARAMETERS;

#pragma pack(push, 4)
typedef struct _D3DADAPTER_IDENTIFIER8 {
    char Driver[512];
    char Description[512];
    LARGE_INTEGER DriverVersion;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    GUID DeviceIdentifier;
    DWORD WHQLLevel;
} D3DADAPTER_IDENTIFIER8;
#pragma pack(pop)

#define D3DENUM_NO_WHQL_LEVEL   2

typedef struct _D3DDISPLAYMODE {
    UINT Width;
    UINT Height;
    UINT RefreshRate;
    D3DFORMAT Format;
} D3DDISPLAYMODE;

typedef struct _D3DPRESENT_PARAMETERS_ {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    DWORD MultiSampleType;
    DWORD SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    D3DFORMAT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT FullScreen_PresentationInterval;
} D3DPRESENT_PARAMETERS;

#define D3D_SDK_VERSION                     220
#define D3DADAPTER_DEFAULT                  0
#define D3DDEVTYPE_HAL                      1
#define D3DSWAPEFFECT_DISCARD               1
#define D3DFMT_D16                          80
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x20

struct IDirect3DDevice8;

struct IDirect3D8 {
    virtual HRESULT __stdcall QueryInterface(const IID &riid, void **ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall RegisterSoftwareDevice(void *init) = 0;
    virtual UINT __stdcall GetAdapterCount() = 0;
    virtual HRESULT __stdcall GetAdapterIdentifier(UINT adapter, DWORD flags, D3DADAPTER_IDENTIFIER8 *id) = 0;
    virtual UINT __stdcall GetAdapterModeCount(UINT adapter) = 0;
    virtual HRESULT __stdcall EnumAdapterModes(UINT adapter, UINT mode, D3DDISPLAYMODE *dm) = 0;
    virtual HRESULT __stdcall GetAdapterDisplayMode(UINT adapter, D3DDISPLAYMODE *dm) = 0;
    virtual HRESULT __stdcall CheckDeviceType(UINT adapter, DWORD type, D3DFORMAT dfmt, D3DFORMAT bbfmt, BOOL windowed) = 0;
    virtual HRESULT __stdcall CheckDeviceFormat(UINT adapter, DWORD type, D3DFORMAT afmt, DWORD usage, DWORD rtype, D3DFORMAT cfmt) = 0;
    virtual HRESULT __stdcall CheckDeviceMultiSampleType(UINT adapter, DWORD type, D3DFORMAT fmt, BOOL windowed, DWORD ms) = 0;
    virtual HRESULT __stdcall CheckDepthStencilMatch(UINT adapter, DWORD type, D3DFORMAT afmt, D3DFORMAT rtfmt, D3DFORMAT dsfmt) = 0;
    virtual HRESULT __stdcall GetDeviceCaps(UINT adapter, DWORD type, D3DCAPS8 *caps) = 0;
    virtual HANDLE __stdcall GetAdapterMonitor(UINT adapter) = 0;
    virtual HRESULT __stdcall CreateDevice(UINT adapter, DWORD type, HWND focus, DWORD flags, D3DPRESENT_PARAMETERS *pp, IDirect3DDevice8 **dev) = 0;
};

extern "C" IDirect3D8 * __stdcall Direct3DCreate8(UINT sdkVersion);

typedef struct _D3DSURFACE_DESC {
    DWORD Format;
    DWORD Type;
    DWORD Usage;
    DWORD Pool;
    UINT Size;
    DWORD MultiSampleType;
    UINT Width;
    UINT Height;
} D3DSURFACE_DESC;

typedef struct _D3DLOCKED_RECT {
    INT Pitch;
    void *pBits;
} D3DLOCKED_RECT;

struct IDirect3DSurface8 {
    virtual HRESULT __stdcall QueryInterface(const IID &riid, void **ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetDevice(struct IDirect3DDevice8 **dev) = 0;
    virtual HRESULT __stdcall SetPrivateData(const GUID &guid, const void *data, DWORD size, DWORD flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(const GUID &guid, void *data, DWORD *size) = 0;
    virtual HRESULT __stdcall FreePrivateData(const GUID &guid) = 0;
    virtual HRESULT __stdcall GetContainer(const IID &riid, void **container) = 0;
    virtual HRESULT __stdcall GetDesc(D3DSURFACE_DESC *desc) = 0;
    virtual HRESULT __stdcall LockRect(D3DLOCKED_RECT *locked, const RECT *rect, DWORD flags) = 0;
    virtual HRESULT __stdcall UnlockRect() = 0;
};

struct IDirect3DTexture8;

// Resource interfaces: IUnknown, IDirect3DResource8, then their own methods.
struct IDirect3DResource8 {
    virtual HRESULT __stdcall QueryInterface(const IID &riid, void **ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual HRESULT __stdcall GetDevice(struct IDirect3DDevice8 **dev) = 0;
    virtual HRESULT __stdcall SetPrivateData(const GUID &guid, const void *data, DWORD size, DWORD flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(const GUID &guid, void *data, DWORD *size) = 0;
    virtual HRESULT __stdcall FreePrivateData(const GUID &guid) = 0;
    virtual DWORD __stdcall SetPriority(DWORD priority) = 0;
    virtual DWORD __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual DWORD __stdcall GetType() = 0;
};

struct IDirect3DVertexBuffer8 : IDirect3DResource8 {
    virtual HRESULT __stdcall Lock(UINT offset, UINT size, BYTE **data, DWORD flags) = 0;
    virtual HRESULT __stdcall Unlock() = 0;
    virtual HRESULT __stdcall GetDesc(void *desc) = 0;
};

struct IDirect3DIndexBuffer8 : IDirect3DResource8 {
    virtual HRESULT __stdcall Lock(UINT offset, UINT size, BYTE **data, DWORD flags) = 0;
    virtual HRESULT __stdcall Unlock() = 0;
    virtual HRESULT __stdcall GetDesc(void *desc) = 0;
};

struct IDirect3DBaseTexture8 : IDirect3DResource8 {
    virtual DWORD __stdcall SetLOD(DWORD lod) = 0;
    virtual DWORD __stdcall GetLOD() = 0;
    virtual DWORD __stdcall GetLevelCount() = 0;
};

struct IDirect3DTexture8 : IDirect3DBaseTexture8 {
    virtual HRESULT __stdcall GetLevelDesc(UINT level, D3DSURFACE_DESC *desc) = 0;
    virtual HRESULT __stdcall GetSurfaceLevel(UINT level, IDirect3DSurface8 **surface) = 0;
    virtual HRESULT __stdcall LockRect(UINT level, D3DLOCKED_RECT *locked, const RECT *rect, DWORD flags) = 0;
    virtual HRESULT __stdcall UnlockRect(UINT level) = 0;
    virtual HRESULT __stdcall AddDirtyRect(const RECT *dirty) = 0;
};

struct IDirect3DDevice8 {
    // IUnknown
    virtual HRESULT __stdcall QueryInterface(const IID &riid, void **ppv) = 0;
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    // IDirect3DDevice8
    virtual HRESULT __stdcall TestCooperativeLevel() = 0;
    virtual UINT __stdcall GetAvailableTextureMem() = 0;
    virtual HRESULT __stdcall ResourceManagerDiscardBytes(DWORD bytes) = 0;
    virtual HRESULT __stdcall GetDirect3D(IDirect3D8 **d3d) = 0;
    virtual HRESULT __stdcall GetDeviceCaps(D3DCAPS8 *caps) = 0;
    virtual HRESULT __stdcall GetDisplayMode(void *mode) = 0;
    virtual HRESULT __stdcall GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *params) = 0;
    virtual HRESULT __stdcall SetCursorProperties(UINT x, UINT y, IDirect3DSurface8 *bitmap) = 0;
    virtual void __stdcall SetCursorPosition(UINT x, UINT y, DWORD flags) = 0;
    virtual BOOL __stdcall ShowCursor(BOOL show) = 0;
    virtual HRESULT __stdcall CreateAdditionalSwapChain(void *params, void **swapChain) = 0;
    virtual HRESULT __stdcall Reset(D3DPRESENT_PARAMETERS *params) = 0;
    virtual HRESULT __stdcall Present(const RECT *src, const RECT *dst, HWND wnd, const RGNDATA *dirty) = 0;
    virtual HRESULT __stdcall GetBackBuffer(UINT index, DWORD type, IDirect3DSurface8 **surface) = 0;
    virtual HRESULT __stdcall GetRasterStatus(void *status) = 0;
    virtual void __stdcall SetGammaRamp(DWORD flags, const D3DGAMMARAMP *ramp) = 0;
    virtual void __stdcall GetGammaRamp(void *ramp) = 0;
    virtual HRESULT __stdcall CreateTexture(UINT w, UINT h, UINT levels, DWORD usage, D3DFORMAT fmt, DWORD pool, IDirect3DTexture8 **tex) = 0;
    virtual HRESULT __stdcall CreateVolumeTexture(UINT w, UINT h, UINT d, UINT levels, DWORD usage, D3DFORMAT fmt, DWORD pool, void **tex) = 0;
    virtual HRESULT __stdcall CreateCubeTexture(UINT size, UINT levels, DWORD usage, D3DFORMAT fmt, DWORD pool, void **tex) = 0;
    virtual HRESULT __stdcall CreateVertexBuffer(UINT len, DWORD usage, DWORD fvf, DWORD pool, IDirect3DVertexBuffer8 **vb) = 0;
    virtual HRESULT __stdcall CreateIndexBuffer(UINT len, DWORD usage, D3DFORMAT fmt, DWORD pool, IDirect3DIndexBuffer8 **ib) = 0;
    virtual HRESULT __stdcall CreateRenderTarget(UINT w, UINT h, D3DFORMAT fmt, DWORD ms, BOOL lockable, IDirect3DSurface8 **surface) = 0;
    virtual HRESULT __stdcall CreateDepthStencilSurface(UINT w, UINT h, D3DFORMAT fmt, DWORD ms, IDirect3DSurface8 **surface) = 0;
    virtual HRESULT __stdcall CreateImageSurface(UINT w, UINT h, D3DFORMAT fmt, IDirect3DSurface8 **surface) = 0;
    virtual HRESULT __stdcall CopyRects(IDirect3DSurface8 *src, const RECT *srcRects, UINT n, IDirect3DSurface8 *dst, const POINT *dstPoints) = 0;
    virtual HRESULT __stdcall UpdateTexture(IDirect3DBaseTexture8 *src, IDirect3DBaseTexture8 *dst) = 0;
    virtual HRESULT __stdcall GetFrontBuffer(IDirect3DSurface8 *dst) = 0;
    virtual HRESULT __stdcall SetRenderTarget(IDirect3DSurface8 *rt, IDirect3DSurface8 *zs) = 0;
    virtual HRESULT __stdcall GetRenderTarget(IDirect3DSurface8 **rt) = 0;
    virtual HRESULT __stdcall GetDepthStencilSurface(IDirect3DSurface8 **zs) = 0;
    virtual HRESULT __stdcall BeginScene() = 0;
    virtual HRESULT __stdcall EndScene() = 0;
    virtual HRESULT __stdcall Clear(DWORD count, const D3DRECT *rects, DWORD flags, DWORD color, float z, DWORD stencil) = 0;
    virtual HRESULT __stdcall SetTransform(D3DTRANSFORMSTATETYPE state, const D3DMATRIX *m) = 0;
    virtual HRESULT __stdcall GetTransform(D3DTRANSFORMSTATETYPE state, void *m) = 0;
    virtual HRESULT __stdcall MultiplyTransform(D3DTRANSFORMSTATETYPE state, const void *m) = 0;
    virtual HRESULT __stdcall SetViewport(const D3DVIEWPORT8 *vp) = 0;
    virtual HRESULT __stdcall GetViewport(void *vp) = 0;
    virtual HRESULT __stdcall SetMaterial(const void *mat) = 0;
    virtual HRESULT __stdcall GetMaterial(void *mat) = 0;
    virtual HRESULT __stdcall SetLight(DWORD index, const void *light) = 0;
    virtual HRESULT __stdcall GetLight(DWORD index, void *light) = 0;
    virtual HRESULT __stdcall LightEnable(DWORD index, BOOL enable) = 0;
    virtual HRESULT __stdcall GetLightEnable(DWORD index, BOOL *enable) = 0;
    virtual HRESULT __stdcall SetClipPlane(DWORD index, const float *plane) = 0;
    virtual HRESULT __stdcall GetClipPlane(DWORD index, float *plane) = 0;
    virtual HRESULT __stdcall SetRenderState(D3DRENDERSTATETYPE state, DWORD value) = 0;
    virtual HRESULT __stdcall GetRenderState(D3DRENDERSTATETYPE state, DWORD *value) = 0;
    virtual HRESULT __stdcall BeginStateBlock() = 0;
    virtual HRESULT __stdcall EndStateBlock(DWORD *token) = 0;
    virtual HRESULT __stdcall ApplyStateBlock(DWORD token) = 0;
    virtual HRESULT __stdcall CaptureStateBlock(DWORD token) = 0;
    virtual HRESULT __stdcall DeleteStateBlock(DWORD token) = 0;
    virtual HRESULT __stdcall CreateStateBlock(DWORD type, DWORD *token) = 0;
    virtual HRESULT __stdcall SetClipStatus(const void *status) = 0;
    virtual HRESULT __stdcall GetClipStatus(void *status) = 0;
    virtual HRESULT __stdcall GetTexture(DWORD stage, IDirect3DBaseTexture8 **tex) = 0;
    virtual HRESULT __stdcall SetTexture(DWORD stage, IDirect3DBaseTexture8 *tex) = 0;
    virtual HRESULT __stdcall GetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD *value) = 0;
    virtual HRESULT __stdcall SetTextureStageState(DWORD stage, D3DTEXTURESTAGESTATETYPE type, DWORD value) = 0;
    virtual HRESULT __stdcall ValidateDevice(DWORD *passes) = 0;
    virtual HRESULT __stdcall GetInfo(DWORD id, void *data, DWORD size) = 0;
    virtual HRESULT __stdcall SetPaletteEntries(UINT palette, const PALETTEENTRY *entries) = 0;
    virtual HRESULT __stdcall GetPaletteEntries(UINT palette, PALETTEENTRY *entries) = 0;
    virtual HRESULT __stdcall SetCurrentTexturePalette(UINT palette) = 0;
    virtual HRESULT __stdcall GetCurrentTexturePalette(UINT *palette) = 0;
    virtual HRESULT __stdcall DrawPrimitive(D3DPRIMITIVETYPE type, UINT start, UINT count) = 0;
    virtual HRESULT __stdcall DrawIndexedPrimitive(D3DPRIMITIVETYPE type, UINT minIndex, UINT numVerts, UINT start, UINT count) = 0;
    virtual HRESULT __stdcall DrawPrimitiveUP(D3DPRIMITIVETYPE type, UINT count, const void *data, UINT stride) = 0;
    virtual HRESULT __stdcall DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE type, UINT minIndex, UINT numVerts, UINT count, const void *indices, D3DFORMAT fmt, const void *data, UINT stride) = 0;
    virtual HRESULT __stdcall ProcessVertices(UINT src, UINT dst, UINT count, IDirect3DVertexBuffer8 *vb, DWORD flags) = 0;
    virtual HRESULT __stdcall CreateVertexShader(const DWORD *decl, const DWORD *func, DWORD *handle, DWORD usage) = 0;
    virtual HRESULT __stdcall SetVertexShader(DWORD handle) = 0;
    virtual HRESULT __stdcall GetVertexShader(DWORD *handle) = 0;
    virtual HRESULT __stdcall DeleteVertexShader(DWORD handle) = 0;
    virtual HRESULT __stdcall SetVertexShaderConstant(DWORD reg, const void *data, DWORD count) = 0;
    virtual HRESULT __stdcall GetVertexShaderConstant(DWORD reg, void *data, DWORD count) = 0;
    virtual HRESULT __stdcall GetVertexShaderDeclaration(DWORD handle, void *data, DWORD *size) = 0;
    virtual HRESULT __stdcall GetVertexShaderFunction(DWORD handle, void *data, DWORD *size) = 0;
    virtual HRESULT __stdcall SetStreamSource(UINT stream, IDirect3DVertexBuffer8 *vb, UINT stride) = 0;
    virtual HRESULT __stdcall GetStreamSource(UINT stream, IDirect3DVertexBuffer8 **vb, UINT *stride) = 0;
    virtual HRESULT __stdcall SetIndices(IDirect3DIndexBuffer8 *ib, UINT baseVertex) = 0;
    virtual HRESULT __stdcall GetIndices(IDirect3DIndexBuffer8 **ib, UINT *baseVertex) = 0;
    virtual HRESULT __stdcall CreatePixelShader(const DWORD *func, DWORD *handle) = 0;
    virtual HRESULT __stdcall SetPixelShader(DWORD handle) = 0;
    virtual HRESULT __stdcall GetPixelShader(DWORD *handle) = 0;
    virtual HRESULT __stdcall DeletePixelShader(DWORD handle) = 0;
    virtual HRESULT __stdcall SetPixelShaderConstant(DWORD reg, const void *data, DWORD count) = 0;
    virtual HRESULT __stdcall GetPixelShaderConstant(DWORD reg, void *data, DWORD count) = 0;
    virtual HRESULT __stdcall GetPixelShaderFunction(DWORD handle, void *data, DWORD *size) = 0;
    virtual HRESULT __stdcall DrawRectPatch(UINT handle, const float *segs, const void *info) = 0;
    virtual HRESULT __stdcall DrawTriPatch(UINT handle, const float *segs, const void *info) = 0;
    virtual HRESULT __stdcall DeletePatch(UINT handle) = 0;
};

#endif
