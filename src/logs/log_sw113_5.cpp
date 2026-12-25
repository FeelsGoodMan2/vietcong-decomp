// logs.dll: finds the Windows mixer controls used for the sound options.
#include <windows.h>
#include <mmsystem.h>
#include <string.h>

typedef unsigned long ulong;

struct s_SNDctl {               // 0x18 bytes
    int m_used;                 // +0x00
    ulong m_id;                 // +0x04
    ulong m_items;              // +0x08
    ulong m_chans;              // +0x0c
    int m_idx;                  // +0x10
    ulong m_flags;              // +0x14
};

extern HMIXER g_10ff875c;
extern int g_10ff7db0;          // Windows XP or newer
extern s_SNDctl g_10ff7dc0[9];  // playback volumes
extern s_SNDctl g_10ff7ec0[9];  // recording volumes
extern s_SNDctl g_10ff7ea8;     // recording source mux
extern ulong g_10ff8790;        // recording sources
extern s_SNDctl g_10ff8720;
extern s_SNDctl g_10ff87a0;
extern s_SNDctl g_10ff87d0;
extern s_SNDctl g_10ff87e8;
extern s_SNDctl g_10ff8800;
extern s_SNDctl g_10ff8818;
extern s_SNDctl g_10ff8830;
extern s_SNDctl g_10ff8848;
extern s_SNDctl g_10ff8878;
extern s_SNDctl g_10ff8890;

void LOG_10130670(void *p, ulong n); // 0x10130670
int LOG_10113910(MIXERLINE *line, s_SNDctl *c, int idx, ulong type); // 0x10113910

static __forceinline void MIX_Find(MIXERLINE *line, s_SNDctl *c, int idx, ulong type)
{
    MIXERLINECONTROLS lc;
    MIXERCONTROL mc;
    mc.cbStruct = sizeof(mc);
    lc.dwLineID = line->dwLineID;
    lc.cbmxctrl = sizeof(mc);
    lc.cbStruct = sizeof(lc);
    lc.cControls = line->cControls;
    lc.pamxctrl = &mc;
    lc.dwControlType = type;
    if (mixerGetLineControls((HMIXEROBJ)g_10ff875c, &lc, MIXER_GETLINECONTROLSF_ONEBYTYPE) == 0) {
        c->m_id = mc.dwControlID;
        c->m_chans = line->cChannels;
        c->m_items = mc.cMultipleItems;
        c->m_idx = idx;
        c->m_flags = mc.fdwControl;
        c->m_used = 1;
    }
}

// STUB: LOGS 0x101139c0 written from the disassembly
int LOG_101139c0()
{
    LOG_10130670(g_10ff7dc0, 0xd8);
    LOG_10130670(g_10ff7ec0, 0xd8);
    HMIXER mix;
    if (mixerOpen(&mix, 0, 0, 0, 0))
        return 0;
    OSVERSIONINFO ver;
    ver.dwOSVersionInfoSize = sizeof(ver);
    GetVersionEx(&ver);
    g_10ff7db0 = 0;
    if (ver.dwMajorVersion == 5 && ver.dwMinorVersion > 0)
        g_10ff7db0 = 1;
    MIXERLINE line;
    LOG_10130670(&line, sizeof(line));
    line.cbStruct = sizeof(line);
    line.dwComponentType = MIXERLINE_COMPONENTTYPE_DST_SPEAKERS;
    if (mixerGetLineInfo((HMIXEROBJ)mix, &line, MIXER_GETLINEINFOF_COMPONENTTYPE)) {
        mixerClose(mix);
        return 0;
    }
    ulong n = line.cConnections;
    g_10ff875c = mix;
    MIX_Find(&line, &g_10ff87a0, 0, 0x50030002);
    MIX_Find(&line, &g_10ff8720, 0, 0x50030003);
    MIX_Find(&line, &g_10ff7dc0[8], 0, 0x50030001);
    MIX_Find(&line, &g_10ff8878, 0, 0x20010002);
    ulong i;
    for (i = 0; i < n; i++) {
        line.dwSource = i;
        if (mixerGetLineInfo((HMIXEROBJ)mix, &line, MIXER_GETLINEINFOF_SOURCE))
            continue;
        switch (line.dwComponentType) {
        case 0x1003:
            MIX_Find(&line, &g_10ff7dc0[1], i, 0x50030001);
            g_10ff7dc0[1].m_flags &= ~1;
            MIX_Find(&line, &g_10ff87d0, i, 0x20010002);
            MIX_Find(&line, &g_10ff8890, i, 0x20010001);
            break;
        case 0x1002:
            MIX_Find(&line, &g_10ff7dc0[2], i, 0x50030001);
            MIX_Find(&line, &g_10ff87e8, i, 0x20010002);
            break;
        case 0x1004:
            MIX_Find(&line, &g_10ff7dc0[5], i, 0x50030001);
            MIX_Find(&line, &g_10ff8830, i, 0x20010002);
            break;
        case 0x1005:
            LOG_10113910(&line, &g_10ff7dc0[4], i, 0x50030001);
            LOG_10113910(&line, &g_10ff8818, i, 0x20010002);
            break;
        case 0x1008:
            LOG_10113910(&line, &g_10ff7dc0[3], i, 0x50030001);
            LOG_10113910(&line, &g_10ff8800, i, 0x20010002);
            break;
        case 0x1009:
            LOG_10113910(&line, &g_10ff7dc0[6], i, 0x50030001);
            LOG_10113910(&line, &g_10ff8848, i, 0x20010002);
            break;
        }
    }
    LOG_10130670(&line, sizeof(line));
    line.cbStruct = sizeof(line);
    line.dwComponentType = MIXERLINE_COMPONENTTYPE_DST_WAVEIN;
    if (mixerGetLineInfo((HMIXEROBJ)mix, &line, MIXER_GETLINEINFOF_COMPONENTTYPE)) {
        mixerClose(mix);
        return 0;
    }
    n = line.cConnections;
    g_10ff8790 = n;
    LOG_10113910(&line, &g_10ff7ea8, 0, 0x70010001);
    for (i = 0; i < n; i++) {
        line.dwSource = i;
        if (mixerGetLineInfo((HMIXEROBJ)mix, &line, MIXER_GETLINEINFOF_SOURCE))
            continue;
        switch (line.dwComponentType) {
        case 0x1003:
            LOG_10113910(&line, &g_10ff7ec0[1], i, 0x50030001);
            g_10ff7ec0[1].m_flags &= ~1;
            break;
        case 0x1002:
            LOG_10113910(&line, &g_10ff7ec0[2], i, 0x50030001);
            break;
        case 0x1004:
            LOG_10113910(&line, &g_10ff7ec0[5], i, 0x50030001);
            break;
        case 0x1005:
            LOG_10113910(&line, &g_10ff7ec0[4], i, 0x50030001);
            break;
        case 0x1008:
            LOG_10113910(&line, &g_10ff7ec0[3], i, 0x50030001);
            break;
        case 0x1009:
            LOG_10113910(&line, &g_10ff7ec0[3], i, 0x50030001);   // slot 3 again, as in the original
            break;
        }
    }
    return 1;
}
