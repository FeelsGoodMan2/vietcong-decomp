// Registers the GUI "UniPage" functions for the scripts.
#include <windows.h>
#include <stdio.h>

struct s_GAM_sndWndData;
class c_GAM_api;
class c_GUI_pageEl;
struct s_GUI_el7;
struct s_GUI_el8;
class c_GAM_apiNode;
class c_GUI_uniPageP;
struct s_GUI_rcP;
struct s_GUI_rcEl;
struct s_GAM_outPair;
struct s_SC_DebriefInfo;

__declspec(dllimport) int SCR_EnableFnToScript(int h, char *name, void *fn);
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void OSI_Set(char *fmt, ...);
__declspec(dllimport) char *UTXT_Get(unsigned long id);
__declspec(dllimport) unsigned short *WTXT_Get(unsigned long id);

void GAM_ListTick(s_GAM_sndWndData *d, int mask);    // 0x1001e380
int GAM_API_1001e460(c_GAM_api *p, int a);    // 0x1001e460
int GAM_PageAddEl7(c_GUI_pageEl *p, s_GUI_el7 *s);    // 0x1001e520
int GAM_PageAddEl8(c_GUI_pageEl *p, s_GUI_el8 *s);    // 0x1001e470
int GAM_API_1001e5d0(c_GAM_api *p, int a);    // 0x1001e5d0
int GAM_API_1001eac0(c_GAM_apiNode *p, int a, int b, int c);    // 0x1001eac0
int GAM_API_1001eae0(c_GAM_apiNode *p, int a, int b, int c);    // 0x1001eae0
int GAM_API_1001eb00(c_GAM_apiNode *p, int a, int b, int c);    // 0x1001eb00
void GAM_API_1001eb20();    // 0x1001eb20
void GAM_API_1001eb80();    // 0x1001eb80
int GAM_API_1001ebe0(c_GAM_apiNode *p, int a, int b, int c);    // 0x1001ebe0
void GAM_API_1001ec00();    // 0x1001ec00
int GAM_API_1001ec70(c_GAM_api *p, int a, int b);    // 0x1001ec70
int GAM_API_1001ec50(c_GAM_apiNode *p, int a, int b, int c);    // 0x1001ec50
int GAM_API_1001e5e0(c_GAM_api *p, int a, int b);    // 0x1001e5e0
int GAM_API_1001e600(c_GAM_apiNode *p, unsigned int i, int c);    // 0x1001e600
void GAM_API_1001e640();    // 0x1001e640
void GAM_API_1001e680();    // 0x1001e680
int GAM_API_1001e6d0(c_GAM_apiNode *p, unsigned int i, int c);    // 0x1001e6d0
void GAM_API_1001e710();    // 0x1001e710
int GAM_API_1001e760(c_GAM_apiNode *p, unsigned int i);    // 0x1001e760
void GAM_API_1001e7a0();    // 0x1001e7a0
int GAM_API_1001e7f0(c_GAM_apiNode *p, unsigned int i, int v);    // 0x1001e7f0
int GAM_API_1001e840(c_GAM_apiNode *p, int a, int b);    // 0x1001e840
int GAM_API_1001e860(c_GAM_apiNode *p, int a, int b);    // 0x1001e860
int GAM_API_1001e880(c_GAM_api *p, int a);    // 0x1001e880
int GAM_API_1001e8a0(c_GAM_api *p, int a);    // 0x1001e8a0
int GAM_API_1001e8c0(c_GAM_apiNode *p);    // 0x1001e8c0
int GAM_API_1001e8d0(c_GAM_apiNode *p, int v);    // 0x1001e8d0
int GAM_API_1001e900(c_GAM_apiNode *p, int a, int b);    // 0x1001e900
void GAM_PageSetFlow(c_GUI_uniPageP *p, s_GUI_rcP *s);    // 0x1001e920
int GAM_PageAddFlow(c_GUI_uniPageP *p, s_GUI_rcP *s);    // 0x1001ec90
int GAM_PageSetRect(c_GUI_pageEl *p, unsigned int i, s_GUI_rcEl *s);    // 0x1001ee00
void GAM_API_1001eec0(s_GAM_outPair *p);    // 0x1001eec0
void GAM_API_1001eef0(s_GAM_outPair *p);    // 0x1001eef0
int GAM_sscanf(const char *s, const char *fmt, ...);    // 0x10023390
void SC_ZeroMem(void *p, unsigned int size);    // 0x101b8cb0
void SC_Debrief_Get(s_SC_DebriefInfo *out);    // 0x101bfac0
int SC_ggi(unsigned int id);    // 0x101b8c00
void SC_sgi(unsigned int id, int v);    // 0x101b8bc0
int GAM_StrToWcs(unsigned short *dst, const char *src);    // 0x100239b0
void SC_SND_MusicPlay(unsigned long a, unsigned long b);    // 0x101bd7e0

// FUNCTION: GAME 0x1001e0e0
int GAM_UniPage_Setup(int h)
{
    SCR_EnableFnToScript(h, "UP_ReleaseData(*structc_GUI_UniPage,unsignedlong)void", GAM_ListTick);
    SCR_EnableFnToScript(h, "UP_CreateFont(*structc_GUI_UniPage,*s_upFont)int", GAM_API_1001e460);
    SCR_EnableFnToScript(h, "UP_CreatePicture(*structc_GUI_UniPage,*s_upPicture)int", GAM_PageAddEl7);
    SCR_EnableFnToScript(h, "UP_CreateText(*structc_GUI_UniPage,*s_upText)int", GAM_PageAddEl8);
    SCR_EnableFnToScript(h, "UP_CreateButton(*structc_GUI_UniPage,*s_upButton)int", GAM_API_1001e5d0);
    SCR_EnableFnToScript(h, "UP_SetTextParams(*structc_GUI_UniPage,unsignedlong,*s_upText,unsignedlong)unsignedchar", GAM_API_1001eac0);
    SCR_EnableFnToScript(h, "UP_SetPictureParams(*structc_GUI_UniPage,unsignedlong,*s_upPicture,unsignedlong)unsignedchar", GAM_API_1001eae0);
    SCR_EnableFnToScript(h, "UP_SetButtonParams(*structc_GUI_UniPage,unsignedlong,*s_upButton,unsignedlong)unsignedchar", GAM_API_1001eb00);
    SCR_EnableFnToScript(h, "UP_HideButton(*structc_GUI_UniPage,unsignedlong,unsignedchar)unsignedchar", GAM_API_1001eb20);
    SCR_EnableFnToScript(h, "UP_DisableButton(*structc_GUI_UniPage,unsignedlong,unsignedchar)unsignedchar", GAM_API_1001eb80);
    SCR_EnableFnToScript(h, "UP_SetButtonColors(*structc_GUI_UniPage,unsignedlong,*enumGUI_ITEM_INDEX,unsignedlong)unsignedchar", GAM_API_1001ebe0);
    SCR_EnableFnToScript(h, "UP_SetButtonOnTop(*structc_GUI_UniPage,unsignedlong)unsignedchar", GAM_API_1001ec00);
    SCR_EnableFnToScript(h, "UP_SetStaticBackground(*structc_GUI_UniPage,*char,unsignedlong)unsignedchar", GAM_API_1001ec70);
    SCR_EnableFnToScript(h, "UP_SetButtonSound(*structc_GUI_UniPage,unsignedlong,unsignedlong,unsignedlong)unsignedchar", GAM_API_1001ec50);
    SCR_EnableFnToScript(h, "UP_lb_Create(*structc_GUI_UniPage,*s_upListBox,unsignedlong)unsignedlong", GAM_API_1001e5e0);
    SCR_EnableFnToScript(h, "UP_lb_AddString(*structc_GUI_UniPage,unsignedlong,*char)unsignedlong", GAM_API_1001e600);
    SCR_EnableFnToScript(h, "UP_lb_AddString(*structc_GUI_UniPage,unsignedlong,*unsignedshort)unsignedlong", GAM_API_1001e640);
    SCR_EnableFnToScript(h, "UP_lb_SetData(*structc_GUI_UniPage,unsignedlong,unsignedlong,unsignedlong)unsignedchar", GAM_API_1001e680);
    SCR_EnableFnToScript(h, "UP_lb_GetData(*structc_GUI_UniPage,unsignedlong,unsignedlong)unsignedlong", GAM_API_1001e6d0);
    SCR_EnableFnToScript(h, "UP_lb_SetCurSel(*structc_GUI_UniPage,unsignedlong,unsignedlong)unsignedchar", GAM_API_1001e710);
    SCR_EnableFnToScript(h, "UP_lb_GetCurSel(*structc_GUI_UniPage,unsignedlong)unsignedlong", GAM_API_1001e760);
    SCR_EnableFnToScript(h, "UP_lb_SetColor(*structc_GUI_UniPage,unsignedlong,unsignedlong,unsignedlong)unsignedchar", GAM_API_1001e7a0);
    SCR_EnableFnToScript(h, "UP_lb_UseItemColors(*structc_GUI_UniPage,unsignedlong,unsignedchar)unsignedchar", GAM_API_1001e7f0);
    SCR_EnableFnToScript(h, "UP_lb_SetHeader(*structc_GUI_UniPage,unsignedlong,*char)unsignedchar", GAM_API_1001e840);
    SCR_EnableFnToScript(h, "UP_lb_SetHeader(*structc_GUI_UniPage,unsignedlong,*unsignedshort)unsignedchar", GAM_API_1001e860);
    SCR_EnableFnToScript(h, "UP_AddText(*structc_GUI_UniPage,*s_upCText)int", GAM_API_1001e880);
    SCR_EnableFnToScript(h, "UP_AddPicture(*structc_GUI_UniPage,*s_upCPicture)int", GAM_API_1001e8a0);
    SCR_EnableFnToScript(h, "UP_GetNumPages(*structc_GUI_UniPage)int", GAM_API_1001e8c0);
    SCR_EnableFnToScript(h, "UP_ShowPage(*structc_GUI_UniPage,int)int", GAM_API_1001e8d0);
    SCR_EnableFnToScript(h, "UP_GetVisiblePage(*structc_GUI_UniPage,*s_UP_GetElement,*s_UP_GetElement)int", GAM_API_1001e900);
    SCR_EnableFnToScript(h, "UP_SetClippingRect(*structc_GUI_UniPage,*s_Rect)void", GAM_PageSetFlow);
    SCR_EnableFnToScript(h, "UP_AddColumn(*structc_GUI_UniPage,*s_upColumn)int", GAM_PageAddFlow);
    SCR_EnableFnToScript(h, "UP_SetColumn(*structc_GUI_UniPage,unsignedlong,*s_upColumn)int", GAM_PageSetRect);
    SCR_EnableFnToScript(h, "UP_StartLevel(*structc_GUI_UniPage)void", GAM_API_1001eec0);
    SCR_EnableFnToScript(h, "UP_Cancel(*structc_GUI_UniPage)void", GAM_API_1001eef0);
    SCR_EnableFnToScript(h, "COM_message(*char,...)void", COM_message);
    SCR_EnableFnToScript(h, "OSI_Set(*char,...)void", OSI_Set);
    SCR_EnableFnToScript(h, "sprintf(*char,*constchar,...)int", sprintf);
    SCR_EnableFnToScript(h, "W_WStrPrintf(*unsignedshort,*unsignedshort,...)void", GAM_sscanf);
    SCR_EnableFnToScript(h, "ZeroMem(*void,unsignedlong)void", SC_ZeroMem);
    SCR_EnableFnToScript(h, "UTXT_Get(unsignedlong)*char", UTXT_Get);
    SCR_EnableFnToScript(h, "WTXT_Get(unsignedlong)*unsignedshort", WTXT_Get);
    SCR_EnableFnToScript(h, "SC_Debrief_Get(*s_SC_DebriefInfo)void", SC_Debrief_Get);
    SCR_EnableFnToScript(h, "SC_ggi(unsignedlong)int", SC_ggi);
    SCR_EnableFnToScript(h, "SC_sgi(unsignedlong,int)void", SC_sgi);
    SCR_EnableFnToScript(h, "W_WStrAnsiToUnicode(*unsignedshort,*char)unsignedlong", GAM_StrToWcs);
    SCR_EnableFnToScript(h, "SC_SND_MusicPlay(unsignedlong,unsignedlong)void", SC_SND_MusicPlay);
    return 0;
}
