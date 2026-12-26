// pd3d8.dll - globals added for decompiled functions (wg1).

#include "driver.h"

// GLOBAL: PD3D8 0x100321fc
int g_100321fc = 1;

// GLOBAL: PD3D8 0x1003607c
char g_texExts[3][5] = { "dds", "tga", "bmp" };

// GLOBAL: PD3D8 0x1003608c
D3DFORMAT g_texFmtTable[2][2][8] = {
    {
        { 23, 24, 25, 30, 26, 20, 22, 21 },
        { 26, 29, 25, 21,  0,  0,  0,  0 }
    },
    {
        { 20, 22, 21, 23, 24, 25, 30,  0 },
        { 21, 26, 29, 25,  0,  0,  0,  0 }
    }
};

// GLOBAL: PD3D8 0x1003610c
unsigned int g_texBppTable[2][2][8] = {
    {
        { 16, 16, 16, 16, 16, 24, 32, 32 },
        { 16, 16, 16, 32,  0,  0,  0,  0 }
    },
    {
        { 24, 32, 32, 16, 16, 16, 16,  0 },
        { 32, 16, 16, 16,  0,  0,  0,  0 }
    }
};

// GLOBAL: PD3D8 0x1003618c
float g_1003618c = 0.8f;

// GLOBAL: PD3D8 0x10039d70
char g_iatError[1024];

// GLOBAL: PD3D8 0x1003a174
PD8_item *g_lightSearchBuf[500];

// GLOBAL: PD3D8 0x1003a948
PD8_link g_1003a948;

// GLOBAL: PD3D8 0x1003b1a8
RECT g_savedWinRect;

// GLOBAL: PD3D8 0x1003b190
PD8_movieBuf g_movieBuf;

// GLOBAL: PD3D8 0x1005b1f4
unsigned int g_movieFrame;

// GLOBAL: PD3D8 0x1005ba88
D3DPRESENT_PARAMETERS g_savedPresent;

// GLOBAL: PD3D8 0x1005bb78
PD8_tlVertex g_fontVerts[1000];

// GLOBAL: PD3D8 0x10062970
int g_gpuQuirk;

// GLOBAL: PD3D8 0x10062974
int g_movieActive;

// GLOBAL: PD3D8 0x10062f28
PD8_tlVertex g_ptcVerts[1500];

// GLOBAL: PD3D8 0x10062948
RECT g_savedClientRect;

// GLOBAL: PD3D8 0x10062978
int g_movieNum;

// GLOBAL: PD3D8 0x10062f10
unsigned int g_maxMeshes;

// GLOBAL: PD3D8 0x10062f14
unsigned int g_numMeshes;

// GLOBAL: PD3D8 0x10062f18
PD8_mesh **g_meshes;

// GLOBAL: PD3D8 0x1006d338
float g_ptcRotTable[360][4];

// GLOBAL: PD3D8 0x10072b40
unsigned int g_texBpp[2];

// GLOBAL: PD3D8 0x10082f4c
int g_boundTex[8];

// GLOBAL: PD3D8 0x10083180
unsigned int g_squareOnlyTex;

// GLOBAL: PD3D8 0x10083384
unsigned int g_texInitFlags;

// GLOBAL: PD3D8 0x1008338c
D3DFORMAT g_texFmt[2];

// GLOBAL: PD3D8 0x10084398
int g_texPending[100];

// GLOBAL: PD3D8 0x1008ba6c
char g_1008ba6c[1];

// GLOBAL: PD3D8 0x100321b4
int g_100321b4 = 1;
