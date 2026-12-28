// pd3d8.dll - device caps logger (PD8_LogCaps) and particle system renderer (I3D_Driver::Vf054).

#include <math.h>
#include <stdio.h>
#include <string.h>
#include "driver.h"

struct PD8_capFlag {
    DWORD flag;
    char name[0x34];
};

// GLOBAL: PD3D8 0x10032200
static const PD8_capFlag g_capCaps[1] = {
    { 0x00020000, "D3DCAPS_READ_SCANLINE" },
};
// GLOBAL: PD3D8 0x10032238
static const PD8_capFlag g_capCaps2[4] = {
    { 0x00100000, "D3DCAPS2_CANCALIBRATEGAMMA" },
    { 0x00080000, "D3DCAPS2_CANRENDERWINDOWED" },
    { 0x00020000, "D3DCAPS2_FULLSCREENGAMMA" },
    { 0x00000002, "D3DCAPS2_NO2DDURING3DSCENE" },
};
// GLOBAL: PD3D8 0x10032318
static const PD8_capFlag g_capPresInt[5] = {
    { 0x80000000, "D3DPRESENT_INTERVAL_IMMEDIATE" },
    { 0x00000001, "D3DPRESENT_INTERVAL_ONE" },
    { 0x00000002, "D3DPRESENT_INTERVAL_TWO" },
    { 0x00000004, "D3DPRESENT_INTERVAL_THREE" },
    { 0x00000008, "D3DPRESENT_INTERVAL_FOUR" },
};
// GLOBAL: PD3D8 0x10032430
static const PD8_capFlag g_capCursor[2] = {
    { 0x00000001, "D3DCURSORCAPS_COLOR" },
    { 0x00000002, "D3DCURSORCAPS_LOWRES" },
};
// GLOBAL: PD3D8 0x100324a0
static const PD8_capFlag g_capDev[18] = {
    { 0x00020000, "D3DDEVCAPS_CANBLTSYSTONONLOCAL" },
    { 0x00000800, "D3DDEVCAPS_CANRENDERAFTERFLIP" },
    { 0x00000400, "D3DDEVCAPS_DRAWPRIMTLVERTEX" },
    { 0x00000010, "D3DDEVCAPS_EXECUTESYSTEMMEMORY" },
    { 0x00000020, "D3DDEVCAPS_EXECUTEVIDEOMEMORY" },
    { 0x00080000, "D3DDEVCAPS_HWRASTERIZATION" },
    { 0x00010000, "D3DDEVCAPS_HWTRANSFORMANDLIGHT" },
    { 0x01000000, "D3DDEVCAPS_NPATCHES" },
    { 0x00100000, "D3DDEVCAPS_PUREDEVICE" },
    { 0x00200000, "D3DDEVCAPS_QUINTICRTPATCHES" },
    { 0x00400000, "D3DDEVCAPS_RTPATCHES" },
    { 0x00800000, "D3DDEVCAPS_RTPATCHHANDLEZERO" },
    { 0x00004000, "D3DDEVCAPS_SEPARATETEXTUREMEMORIES" },
    { 0x00001000, "D3DDEVCAPS_TEXTURENONLOCALVIDMEM" },
    { 0x00000100, "D3DDEVCAPS_TEXTURESYSTEMMEMORY" },
    { 0x00000200, "D3DDEVCAPS_TEXTUREVIDEOMEMORY" },
    { 0x00000040, "D3DDEVCAPS_TLVERTEXSYSTEMMEMORY" },
    { 0x00000080, "D3DDEVCAPS_TLVERTEXVIDEOMEMORY" },
};
// GLOBAL: PD3D8 0x10032890
static const PD8_capFlag g_capPMisc[10] = {
    { 0x00000800, "D3DPMISCCAPS_BLENDOP " },
    { 0x00000100, "D3DPMISCCAPS_CLIPPLANESCALEDPOINTS" },
    { 0x00000200, "D3DPMISCCAPS_CLIPTLVERTS " },
    { 0x00000080, "D3DPMISCCAPS_COLORWRITEENABLE " },
    { 0x00000040, "D3DPMISCCAPS_CULLCCW " },
    { 0x00000020, "D3DPMISCCAPS_CULLCW " },
    { 0x00000010, "D3DPMISCCAPS_CULLNONE " },
    { 0x00000004, "D3DPMISCCAPS_LINEPATTERNREP " },
    { 0x00000002, "D3DPMISCCAPS_MASKZ " },
    { 0x00000400, "D3DPMISCCAPS_TSSARGTEMP " },
};
// GLOBAL: PD3D8 0x10032ac0
static const PD8_capFlag g_capRaster[16] = {
    { 0x00020000, "D3DPRASTERCAPS_ANISOTROPY " },
    { 0x00001000, "D3DPRASTERCAPS_ANTIALIASEDGES " },
    { 0x00400000, "D3DPRASTERCAPS_COLORPERSPECTIVE " },
    { 0x00000001, "D3DPRASTERCAPS_DITHER " },
    { 0x00010000, "D3DPRASTERCAPS_FOGRANGE " },
    { 0x00000100, "D3DPRASTERCAPS_FOGTABLE " },
    { 0x00000080, "D3DPRASTERCAPS_FOGVERTEX " },
    { 0x00002000, "D3DPRASTERCAPS_MIPMAPLODBIAS " },
    { 0x00000008, "D3DPRASTERCAPS_PAT " },
    { 0x00800000, "D3DPRASTERCAPS_STRETCHBLTMULTISAMPLE" },
    { 0x00040000, "D3DPRASTERCAPS_WBUFFER " },
    { 0x00100000, "D3DPRASTERCAPS_WFOG " },
    { 0x00004000, "D3DPRASTERCAPS_ZBIAS " },
    { 0x00008000, "D3DPRASTERCAPS_ZBUFFERLESSHSR " },
    { 0x00200000, "D3DPRASTERCAPS_ZFOG " },
    { 0x00000010, "D3DPRASTERCAPS_ZTEST " },
};
// GLOBAL: PD3D8 0x10032e40
static const PD8_capFlag g_capCmp[8] = {
    { 0x00000080, "D3DPCMPCAPS_ALWAYS " },
    { 0x00000004, "D3DPCMPCAPS_EQUAL " },
    { 0x00000010, "D3DPCMPCAPS_GREATER " },
    { 0x00000040, "D3DPCMPCAPS_GREATEREQUAL" },
    { 0x00000002, "D3DPCMPCAPS_LESS " },
    { 0x00000008, "D3DPCMPCAPS_LESSEQUAL " },
    { 0x00000001, "D3DPCMPCAPS_NEVER " },
    { 0x00000020, "D3DPCMPCAPS_NOTEQUAL " },
};
// GLOBAL: PD3D8 0x10033000
static const PD8_capFlag g_capBlend[13] = {
    { 0x00001000, "D3DPBLENDCAPS_BOTHINVSRCALPHA" },
    { 0x00000800, "D3DPBLENDCAPS_BOTHSRCALPHA " },
    { 0x00000040, "D3DPBLENDCAPS_DESTALPHA " },
    { 0x00000100, "D3DPBLENDCAPS_DESTCOLOR " },
    { 0x00000080, "D3DPBLENDCAPS_INVDESTALPHA " },
    { 0x00000200, "D3DPBLENDCAPS_INVDESTCOLOR " },
    { 0x00000020, "D3DPBLENDCAPS_INVSRCALPHA " },
    { 0x00000008, "D3DPBLENDCAPS_INVSRCCOLOR " },
    { 0x00000002, "D3DPBLENDCAPS_ONE " },
    { 0x00000010, "D3DPBLENDCAPS_SRCALPHA " },
    { 0x00000400, "D3DPBLENDCAPS_SRCALPHASAT " },
    { 0x00000004, "D3DPBLENDCAPS_SRCCOLOR " },
    { 0x00000001, "D3DPBLENDCAPS_ZERO " },
};
// GLOBAL: PD3D8 0x100332d8
static const PD8_capFlag g_capShade[4] = {
    { 0x00004000, "D3DPSHADECAPS_ALPHAGOURAUDBLEND " },
    { 0x00000008, "D3DPSHADECAPS_COLORGOURAUDRGB " },
    { 0x00080000, "D3DPSHADECAPS_FOGGOURAUD " },
    { 0x00000200, "D3DPSHADECAPS_SPECULARGOURAUDRGB" },
};
// GLOBAL: PD3D8 0x100333b8
static const PD8_capFlag g_capTex[15] = {
    { 0x00000004, "D3DPTEXTURECAPS_ALPHA " },
    { 0x00000080, "D3DPTEXTURECAPS_ALPHAPALETTE " },
    { 0x00000800, "D3DPTEXTURECAPS_CUBEMAP " },
    { 0x00020000, "D3DPTEXTURECAPS_CUBEMAP_POW2 " },
    { 0x00010000, "D3DPTEXTURECAPS_MIPCUBEMAP " },
    { 0x00004000, "D3DPTEXTURECAPS_MIPMAP " },
    { 0x00008000, "D3DPTEXTURECAPS_MIPVOLUMEMAP " },
    { 0x00000100, "D3DPTEXTURECAPS_NONPOW2CONDITIONAL " },
    { 0x00000001, "D3DPTEXTURECAPS_PERSPECTIVE " },
    { 0x00000002, "D3DPTEXTURECAPS_POW2 " },
    { 0x00000400, "D3DPTEXTURECAPS_PROJECTED " },
    { 0x00000020, "D3DPTEXTURECAPS_SQUAREONLY " },
    { 0x00000040, "D3DPTEXTURECAPS_TEXREPEATNOTSCALEDBYSIZE" },
    { 0x00002000, "D3DPTEXTURECAPS_VOLUMEMAP " },
    { 0x00040000, "D3DPTEXTURECAPS_VOLUMEMAP_POW2 " },
};
// GLOBAL: PD3D8 0x10033700
static const PD8_capFlag g_capTFilter[10] = {
    { 0x08000000, "D3DPTFILTERCAPS_MAGFAFLATCUBIC " },
    { 0x04000000, "D3DPTFILTERCAPS_MAGFANISOTROPIC " },
    { 0x10000000, "D3DPTFILTERCAPS_MAGFGAUSSIANCUBIC" },
    { 0x02000000, "D3DPTFILTERCAPS_MAGFLINEAR " },
    { 0x01000000, "D3DPTFILTERCAPS_MAGFPOINT " },
    { 0x00000400, "D3DPTFILTERCAPS_MINFANISOTROPIC " },
    { 0x00000200, "D3DPTFILTERCAPS_MINFLINEAR " },
    { 0x00000100, "D3DPTFILTERCAPS_MINFPOINT " },
    { 0x00020000, "D3DPTFILTERCAPS_MIPFLINEAR " },
    { 0x00010000, "D3DPTFILTERCAPS_MIPFPOINT " },
};
// GLOBAL: PD3D8 0x10033930
static const PD8_capFlag g_capTAddr[6] = {
    { 0x00000008, "D3DPTADDRESSCAPS_BORDER " },
    { 0x00000004, "D3DPTADDRESSCAPS_CLAMP " },
    { 0x00000010, "D3DPTADDRESSCAPS_INDEPENDENTUV" },
    { 0x00000002, "D3DPTADDRESSCAPS_MIRROR " },
    { 0x00000020, "D3DPTADDRESSCAPS_MIRRORONCE " },
    { 0x00000001, "D3DPTADDRESSCAPS_WRAP " },
};
// GLOBAL: PD3D8 0x10033a80
static const PD8_capFlag g_capLine[5] = {
    { 0x00000008, "D3DLINECAPS_ALPHACMP" },
    { 0x00000004, "D3DLINECAPS_BLEND " },
    { 0x00000010, "D3DLINECAPS_FOG " },
    { 0x00000001, "D3DLINECAPS_TEXTURE " },
    { 0x00000002, "D3DLINECAPS_ZTEST " },
};
// GLOBAL: PD3D8 0x10033b98
static const PD8_capFlag g_capStencil[8] = {
    { 0x00000080, "D3DSTENCILCAPS_DECR " },
    { 0x00000010, "D3DSTENCILCAPS_DECRSAT" },
    { 0x00000040, "D3DSTENCILCAPS_INCR " },
    { 0x00000008, "D3DSTENCILCAPS_INCRSAT" },
    { 0x00000020, "D3DSTENCILCAPS_INVERT " },
    { 0x00000001, "D3DSTENCILCAPS_KEEP " },
    { 0x00000004, "D3DSTENCILCAPS_REPLACE" },
    { 0x00000002, "D3DSTENCILCAPS_ZERO " },
};
// GLOBAL: PD3D8 0x10033d58
static const PD8_capFlag g_capFVF[2] = {
    { 0x00080000, "D3DFVFCAPS_DONOTSTRIPELEMENTS" },
    { 0x00100000, "D3DFVFCAPS_PSIZE " },
};
// GLOBAL: PD3D8 0x10033dc8
static const PD8_capFlag g_capTexOp[26] = {
    { 0x00000040, "D3DTEXOPCAPS_ADD " },
    { 0x00000080, "D3DTEXOPCAPS_ADDSIGNED " },
    { 0x00000100, "D3DTEXOPCAPS_ADDSIGNED2X " },
    { 0x00000400, "D3DTEXOPCAPS_ADDSMOOTH " },
    { 0x00008000, "D3DTEXOPCAPS_BLENDCURRENTALPHA " },
    { 0x00000800, "D3DTEXOPCAPS_BLENDDIFFUSEALPHA " },
    { 0x00002000, "D3DTEXOPCAPS_BLENDFACTORALPHA " },
    { 0x00001000, "D3DTEXOPCAPS_BLENDTEXTUREALPHA " },
    { 0x00004000, "D3DTEXOPCAPS_BLENDTEXTUREALPHAPM " },
    { 0x00200000, "D3DTEXOPCAPS_BUMPENVMAP " },
    { 0x00400000, "D3DTEXOPCAPS_BUMPENVMAPLUMINANCE " },
    { 0x00000001, "D3DTEXOPCAPS_DISABLE " },
    { 0x00800000, "D3DTEXOPCAPS_DOTPRODUCT3 " },
    { 0x02000000, "D3DTEXOPCAPS_LERP " },
    { 0x00000008, "D3DTEXOPCAPS_MODULATE " },
    { 0x00000010, "D3DTEXOPCAPS_MODULATE2X " },
    { 0x00000020, "D3DTEXOPCAPS_MODULATE4X " },
    { 0x00020000, "D3DTEXOPCAPS_MODULATEALPHA_ADDCOLOR " },
    { 0x00040000, "D3DTEXOPCAPS_MODULATECOLOR_ADDALPHA " },
    { 0x00080000, "D3DTEXOPCAPS_MODULATEINVALPHA_ADDCOLOR" },
    { 0x00100000, "D3DTEXOPCAPS_MODULATEINVCOLOR_ADDALPHA" },
    { 0x01000000, "D3DTEXOPCAPS_MULTIPLYADD " },
    { 0x00010000, "D3DTEXOPCAPS_PREMODULATE " },
    { 0x00000002, "D3DTEXOPCAPS_SELECTARG1 " },
    { 0x00000004, "D3DTEXOPCAPS_SELECTARG2 " },
    { 0x00000200, "D3DTEXOPCAPS_SUBTRACT " },
};
// GLOBAL: PD3D8 0x10034378
static const PD8_capFlag g_capVtxP[7] = {
    { 0x00000008, "D3DVTXPCAPS_DIRECTIONALLIGHTS" },
    { 0x00000020, "D3DVTXPCAPS_LOCALVIEWER " },
    { 0x00000002, "D3DVTXPCAPS_MATERIALSOURCE7 " },
    { 0x00000010, "D3DVTXPCAPS_POSITIONALLIGHTS " },
    { 0x00000001, "D3DVTXPCAPS_TEXGEN " },
    { 0x00000040, "D3DVTXPCAPS_TWEENING " },
    { 0x00000080, "D3DVTXPCAPS_NO_VSDT_UBYTE4 " },
};

static __forceinline void LogCapTable(FILE *fp, const char *title, DWORD bits, const PD8_capFlag *tbl, int count)
{
    fprintf(fp, "%s\n", title);
    for (unsigned int i = 0; i < count; i++)
        fprintf(fp, "%s%s: %d\n", "  ", tbl[i].name, (bits & tbl[i].flag) ? 1 : 0);
}

// STUB: PD3D8 0x10006a70 one lea scheduled after the al test instead of before
void PD8_LogCaps()
{
    LG(13, "LogCaps");
    LG(3, "GetCreationParameters");
    D3DDEVICE_CREATION_PARAMETERS cp;
    g_sceneResult = g_d3dDevice->GetCreationParameters(&cp);

    LG(3, "GetAdapterIdentifier");
    D3DADAPTER_IDENTIFIER8 id;
    g_sceneResult = g_d3d->GetAdapterIdentifier(cp.AdapterOrdinal, D3DENUM_NO_WHQL_LEVEL, &id);

    if (id.VendorId == 0x104a && id.DeviceId == 0x10)
        g_gpuQuirk = 1;
    else if (id.VendorId == 0x1039 && id.DeviceId == 0x330)
        g_gpuQuirk = 2;

    LG(3, "sprintf");
    char path[0x100];
    sprintf(path, "dev\\logs\\%s %08x%08x.txt", id.Description, id.DriverVersion.HighPart, id.DriverVersion.LowPart);
    for (char *p = path; *p; p++) {
        if (*p < '!' || *p == '=' || *p == '/')
            *p = '_';
    }

    if (BF_FileExist(path)) {
        LG(13, "LogCaps - fileexists");
        return;
    }

    LG(3, "Creating file: %s", path);
    FILE *fp = fopen(path, "wt");
    if (!fp) {
        LG(3, "Cannot create file");
        return;
    }

    fprintf(fp, "Ptero-Engine-II : D3D8 Device Caps\n\n");

    char compName[250];
    char userName[250];
    DWORD sz = 249;
    GetComputerNameA(compName, &sz);
    sz = 249;
    GetUserNameA(userName, &sz);

    SYSTEMTIME st;
    GetLocalTime(&st);
    fprintf(fp, "Date: %02d-%02d-%d\n", st.wMonth, st.wDay, st.wYear);
    fprintf(fp, "Time: %02d:%02d:%02d\n", st.wHour, st.wMinute, st.wSecond);
    fprintf(fp, "Computer/User: %s / %s\n", compName, userName);
    fprintf(fp, "\n\n");
    fprintf(fp, "Device info\n");
    fprintf(fp, "Description: %s\n", id.Description);
    fprintf(fp, "Driver: %s\n", id.Driver);
    fprintf(fp, "DriverVersion.wProduct: %d\n", HIWORD(id.DriverVersion.HighPart));
    fprintf(fp, "DriverVersion.wVersion: %d\n", id.DriverVersion.HighPart & 0xffff);
    fprintf(fp, "DriverVersion.wSubVersion: %d\n", id.DriverVersion.LowPart >> 16);
    fprintf(fp, "DriverVersion.wBuild: %d\n", id.DriverVersion.LowPart & 0xffff);
    fprintf(fp, "dwVendorId: %d\n", id.VendorId);
    fprintf(fp, "dwDeviceId: %d\n", id.DeviceId);
    fprintf(fp, "dwSubSysId: %d\n", id.SubSysId);
    fprintf(fp, "dwRevision: %d\n", id.Revision);
    fprintf(fp, "DeviceIdentifier: %s\n", COM_Get_GUID_str(&id.DeviceIdentifier));
    fprintf(fp, "\n");
    fprintf(fp, "Available texture memory: %d MB\n", g_d3dDevice->GetAvailableTextureMem() >> 20);
    fprintf(fp, "\n");

    D3DCAPS8 caps;
    memset(&caps, 0, sizeof(caps));
    g_sceneResult = g_d3dDevice->GetDeviceCaps(&caps);

    fprintf(fp, "AdapterOrdinal: %d\n", caps.AdapterOrdinal);
    fprintf(fp, "MaxTextureWidth: %d\n", caps.MaxTextureWidth);
    fprintf(fp, "MaxTextureHeight: %d\n", caps.MaxTextureHeight);
    fprintf(fp, "MaxVolumeExtent: %d\n", caps.MaxVolumeExtent);
    fprintf(fp, "MaxTextureRepeat: %d\n", caps.MaxTextureRepeat);
    fprintf(fp, "MaxTextureAspectRatio: %d\n", caps.MaxTextureAspectRatio);
    fprintf(fp, "MaxAnisotropy: %d\n", caps.MaxAnisotropy);
    fprintf(fp, "MaxVertexW: %4.2f\n", (double)caps.MaxVertexW);
    fprintf(fp, "GuardBandLeft: %f\n", (double)caps.GuardBandLeft);
    fprintf(fp, "GuardBandTop: %f\n", (double)caps.GuardBandTop);
    fprintf(fp, "GuardBandRight: %f\n", (double)caps.GuardBandRight);
    fprintf(fp, "GuardBandBottom: %f\n", (double)caps.GuardBandBottom);
    fprintf(fp, "ExtentsAdjust: %f\n", (double)caps.ExtentsAdjust);
    fprintf(fp, "MaxTextureBlendStages: %d\n", caps.MaxTextureBlendStages);
    fprintf(fp, "MaxSimultaneousTextures %d\n", caps.MaxSimultaneousTextures);
    fprintf(fp, "MaxActiveLights: %d\n", caps.MaxActiveLights);
    fprintf(fp, "MaxUserClipPlanes: %d\n", caps.MaxUserClipPlanes);
    fprintf(fp, "MaxVertexBlendMatrices: %d\n", caps.MaxVertexBlendMatrices);
    fprintf(fp, "MaxVertexBlendMatrixIndex: %d\n", caps.MaxVertexBlendMatrixIndex);
    fprintf(fp, "MaxPointSize: %2.2f\n", (double)caps.MaxPointSize);
    fprintf(fp, "MaxPrimitiveCount: %d\n", caps.MaxPrimitiveCount);
    fprintf(fp, "MaxVertexIndex: %d\n", caps.MaxVertexIndex);
    fprintf(fp, "MaxStreams: %d\n", caps.MaxStreams);
    fprintf(fp, "MaxStreamStride: %d\n", caps.MaxStreamStride);
    fprintf(fp, "VertexShaderVersion: %d.%d\n", (caps.VertexShaderVersion >> 8) & 0xff, caps.VertexShaderVersion & 0xff);
    fprintf(fp, "MaxVertexShaderConst: %d\n", caps.MaxVertexShaderConst);
    fprintf(fp, "PixelShaderVersion: %d.%d\n", (caps.PixelShaderVersion >> 8) & 0xff, caps.PixelShaderVersion & 0xff);
    fprintf(fp, "MaxPixelShaderValue: %2.2f\n", (double)caps.MaxPixelShaderValue);

    LogCapTable(fp, " Caps", caps.Caps, g_capCaps, 1);
    LogCapTable(fp, " Caps2", caps.Caps2, g_capCaps2, 4);
    LogCapTable(fp, " PresentationIntervals", caps.PresentationIntervals, g_capPresInt, 5);
    LogCapTable(fp, " CursorCaps", caps.CursorCaps, g_capCursor, 2);
    LogCapTable(fp, " DevCaps", caps.DevCaps, g_capDev, 18);
    LogCapTable(fp, " PrimitiveMiscCaps", caps.PrimitiveMiscCaps, g_capPMisc, 10);
    LogCapTable(fp, " RasterCaps", caps.RasterCaps, g_capRaster, 16);
    LogCapTable(fp, " ZCmpCaps", caps.ZCmpCaps, g_capCmp, 8);
    LogCapTable(fp, " SrcBlendCaps", caps.SrcBlendCaps, g_capBlend, 13);
    LogCapTable(fp, " DestBlendCaps", caps.DestBlendCaps, g_capBlend, 13);
    LogCapTable(fp, " AlphaCmpCaps", caps.AlphaCmpCaps, g_capCmp, 8);
    LogCapTable(fp, " ShadeCaps", caps.ShadeCaps, g_capShade, 4);
    LogCapTable(fp, " TextureCaps", caps.TextureCaps, g_capTex, 15);
    LogCapTable(fp, " TextureFilterCaps", caps.TextureFilterCaps, g_capTFilter, 10);
    LogCapTable(fp, " CubeTextureFilterCaps", caps.CubeTextureFilterCaps, g_capTFilter, 10);
    LogCapTable(fp, " VolumeTextureFilterCaps", caps.VolumeTextureFilterCaps, g_capTFilter, 10);
    LogCapTable(fp, " TextureAddressCaps", caps.TextureAddressCaps, g_capTAddr, 6);
    LogCapTable(fp, " VolumeTextureAddressCaps", caps.VolumeTextureAddressCaps, g_capTAddr, 6);
    LogCapTable(fp, " LineCaps", caps.LineCaps, g_capLine, 5);
    LogCapTable(fp, " StencilCaps", caps.StencilCaps, g_capStencil, 8);
    LogCapTable(fp, " FVFCaps", caps.FVFCaps, g_capFVF, 2);
    fprintf(fp, "  D3DFVFCAPS_TEXCOORDCOUNTMASK: %x\n", caps.FVFCaps & 0xffff);
    LogCapTable(fp, " TextureOpCaps", caps.TextureOpCaps, g_capTexOp, 26);
    LogCapTable(fp, " VertexProcessingCaps", caps.VertexProcessingCaps, g_capVtxP, 7);

    fclose(fp);
    LG(13, "LogCaps done");
}

// STUB: PD3D8 0x10012b00 codegen/stack layout diff (18.8%, emutest 0 DIFF)
void I3D_Driver::Vf054(int a)
{
    if (!Vf051())
        return;

    g_d3dDevice->SetRenderState(0x99, 1);
    g_d3dDevice->SetRenderState(0x97, 0);
    g_d3dDevice->SetRenderState(0x88, 0);

    PD8_camera cam;
    memcpy(&cam, g_driver->Vf028(), sizeof(cam));
    float invAspect = 1.0f / *(float *)&cam._1c[0];

    for (unsigned int ei = 0; ei < 512; ei++) {
        s_EFF *ef = &eff[ei];
        if (!ef->m_type)
            continue;

        s_TEFF *te = &teff[ef->m_type];
        S_vector pos;
        if (ef->m_frame) {
            ef->m_frame->UpdateMatrix();
            pos = PD8_GetMatPos(&ef->m_frame->m_worldMat);
        } else {
            pos = ef->m_pos;
        }

        if (!REN_sphere_visible((c_Vector3 *)&pos, te->m_rad))
            continue;

        float fogAlpha = 1.0f;
        if (ef->m_sector) {
            BYTE *sec = (BYTE *)SPO_GetSectorUserData(ef->m_sector);
            if (*(int *)(sec + 0x30)) {
                float f0 = COM_REN_GetSceneLightFog()->m_24 * *(float *)(sec + 0x40);
                float f1 = COM_REN_GetSceneLightFog()->m_24 * *(float *)(sec + 0x44);
                float dx = pos.x - cam.m_pos.x;
                float dy = pos.y - cam.m_pos.y;
                float dz = pos.z - cam.m_pos.z;
                float dist = (float)sqrt(dx * dx + dy * dy + dz * dz);
                if (dist >= f0) {
                    if (dist > f1)
                        continue;
                    fogAlpha = 1.0f - (dist - f0) / (f1 - f0);
                }
            }
        } else {
            COM_message("Ptc without sector");
        }

        for (unsigned int em = 0; em < te->m_numEmitters; em++) {
            unsigned int nPtc = ef->m_ptcCounts[em];
            IDirect3DVertexBuffer8 *srcVb = (IDirect3DVertexBuffer8 *)g_100729c0;
            IDirect3DVertexBuffer8 *dstVb = (IDirect3DVertexBuffer8 *)g_10062f20;

            BYTE *vbPtr = NULL;
            g_transformResult = srcVb->Lock(0, 0, &vbPtr, 0x2000);
            S_vector *vOut = (S_vector *)vbPtr;
            BYTE *ptcBuf = ef->m_ptcArrays[em];
            unsigned int active = 0;
            unsigned int k;
            for (k = 0; k < nPtc; k++) {
                BYTE *p = ptcBuf + k * 0x50;
                if (*(DWORD *)p) {
                    *vOut++ = *(S_vector *)(p + 0x20);
                    active++;
                }
            }
            g_transformResult = srcVb->Unlock();
            if (!active)
                continue;

            g_transformResult = g_d3dDevice->SetTextureStageState(1, 11, 1);
            if (ef->m_frame) {
                ef->m_frame->UpdateMatrix();
                Vf076(&ef->m_frame->m_worldMat);
            } else {
                Vf076(NULL);
            }

            g_transformResult = g_d3dDevice->SetStreamSource(0, srcVb, 12);
            g_transformResult = g_d3dDevice->SetVertexShader(2);
            g_transformResult = g_d3dDevice->ProcessVertices(0, 0, active, dstVb, 0);
            if (FAILED(g_transformResult))
                return;

            g_1003b184 += active;
            g_1003b1a0++;

            BYTE *xfPtr = NULL;
            g_transformResult = dstVb->Lock(0, active * 16, &xfPtr, D3DLOCK_READONLY);
            const float *xf = (const float *)xfPtr;

            BYTE *emDesc = te->m_emitters + em * 0x78;
            s_PTC_SPRITE *baseSp = &PTC_sprite[*(unsigned int *)(emDesc + 0x30)];
            s_PTC_SPRITE *curSp = baseSp;

            unsigned int nVerts = 0;
            for (k = 0; k < nPtc; k++) {
                BYTE *p = ptcBuf + k * 0x50;
                if (!*(DWORD *)p)
                    continue;

                float sx = xf[0];
                float sy = xf[1];
                float sz = xf[2];
                float rhw = xf[3];
                xf += 4;

                if (sz <= 0.1f || sz >= 1.0f)
                    continue;

                DWORD col = *(DWORD *)(p + 0x1c);
                if (fogAlpha != 1.0f) {
                    unsigned int alpha = (unsigned int)((double)(col >> 24) * fogAlpha);
                    col = (alpha << 24) + (col & 0xffffff);
                }

                int rotIdx = (int)(*(float *)(p + 0x10) * -57.2957802f);
                const float *rot = g_ptcRotTable[-rotIdx];

                if (baseSp->m_frames) {
                    float t = (float)fmod(*(float *)(p + 4), baseSp->m_aspectOrDur) / baseSp->m_aspectOrDur;
                    unsigned int fIdx = (unsigned int)(t * (float)baseSp->m_numFrames);
                    curSp = &PTC_sprite[baseSp->m_frames[fIdx]];
                } else {
                    curSp = baseSp;
                }

                float halfW = rhw * 100.0f * *(float *)(p + 0x18) * g_scaleX * invAspect;
                float halfH = halfW * curSp->m_aspectOrDur;

                PD8_tlVertex *v = &g_ptcVerts[nVerts];
                // v0: (-halfW, -halfH)
                v[0].x = sx - halfW * rot[0] - halfH * rot[2];
                v[0].y = sy - halfW * rot[1] - halfH * rot[3];
                v[0].z = sz; v[0].rhw = rhw; v[0].color = col;
                v[0].u = curSp->m_u0; v[0].v = curSp->m_v0;

                // v1: (-halfW, +halfH)
                v[1].x = sx - halfW * rot[0] + halfH * rot[2];
                v[1].y = sy - halfW * rot[1] + halfH * rot[3];
                v[1].z = sz; v[1].rhw = rhw; v[1].color = col;
                v[1].u = curSp->m_u0; v[1].v = curSp->m_v1;

                // v2: (+halfW, -halfH)
                v[2].x = sx + halfW * rot[0] - halfH * rot[2];
                v[2].y = sy + halfW * rot[1] - halfH * rot[3];
                v[2].z = sz; v[2].rhw = rhw; v[2].color = col;
                v[2].u = curSp->m_u1; v[2].v = curSp->m_v0;

                // v3 = v2, v4 = v1
                v[3] = v[2];
                v[4] = v[1];

                // v5: (+halfW, +halfH)
                v[5].x = sx + halfW * rot[0] + halfH * rot[2];
                v[5].y = sy + halfW * rot[1] + halfH * rot[3];
                v[5].z = sz; v[5].rhw = rhw; v[5].color = col;
                v[5].u = curSp->m_u1; v[5].v = curSp->m_v1;

                nVerts += 6;
            }

            g_transformResult = dstVb->Unlock();
            if (nVerts > 0) {
                if (g_state.m_data[0] == 2) {
                    Vf075(0, 0);
                    COM_EXCP_SetProc(0, 0x5d0981a);
                } else {
                    Vf075(0, PTC_tex[curSp->m_numFrames]);
                    COM_EXCP_SetProc(0, 0x5d0981b);
                }
                Vf075(1, 0);
                COM_EXCP_SetProc(0, 0x5d0981c);

                unsigned int shIdx = *(unsigned int *)(emDesc + 0x34);
                g_driver->Vf164(g_shaders[g_100729e8][shIdx]);
                g_transformResult = g_d3dDevice->SetVertexShader(D3DFVF_TLVERTEX1);
                g_transformResult = g_d3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, nVerts / 3, g_ptcVerts, sizeof(PD8_tlVertex));
            }
        }
    }

    g_d3dDevice->SetRenderState(0x99, 0);
    g_d3dDevice->SetRenderState(0x88, 1);
}
