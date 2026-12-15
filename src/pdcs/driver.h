// pdcs.dll - "Faked driver": an I3D driver implementation that renders nothing
// (reports 640x480, ignores most calls). Used by the dedicated server.
//
// The real I3D interface method names are unknown for now, so virtual methods
// are named by their vtable slot (VfNNN). Many slots share one body because
// the linker folded identical functions (/OPT:ICF); each body is defined once,
// under the lowest slot that uses it.
#ifndef PDCS_DRIVER_H
#define PDCS_DRIVER_H

#include <windows.h>

// logs.dll
__declspec(dllimport) void COM_message(char *fmt, ...);
__declspec(dllimport) void LG(unsigned long level, char *fmt, ...);

// SIZE 0x3c+ (only the fields used so far)
struct I3DINIT {
    unsigned char _pad0[0x88];
    unsigned long m_088;            // +0x88, stored by Vf001
};

// SIZE 0x38
struct PDCS_state {
    unsigned long m_data[14];
};

struct PDCS_counted {
    unsigned char _pad0[0x74];
    unsigned long m_074;            // +0x74, incremented by Vf047
};

// VTABLE: PDCS 0x10009460
// SIZE 0x48
class PDCS_object {
public:
    virtual void Vf000();
    unsigned char m_data[0x44];
};

// VTABLE: PDCS 0x10009118
// SIZE 0x10
class PDCS_driver {
public:
    PDCS_driver() { m_004 = 0; }

    virtual int Vf000(int a, int b);
    virtual int Vf001(const I3DINIT *init);
    virtual int Vf002();
    virtual int Vf003();
    virtual unsigned long Vf004();
    virtual int Vf005();
    virtual int Vf006(int a, int b);
    virtual void Vf007();
    virtual void Vf008();
    virtual int Vf009(int a, int b, int c, int d, int e, int f);
    virtual int Vf010(int a, int b, int c, int d, int e, int f, int g);
    virtual void Vf011(const PDCS_state *state);
    virtual void Vf012(PDCS_state *state);
    virtual const char *Vf013();
    virtual void Vf014();
    virtual int Vf015();
    virtual int Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019(int a);
    virtual void Vf020();
    virtual int Vf021(int a);
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual unsigned long Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void *Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031(int a, int b, int c, int d, int e, int f, int g, int h);
    virtual void Vf032();
    virtual void Vf033(float *x, float *y, float *sx, float *sy);
    virtual int Vf034(int a);
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041(int a, int b, int c);
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047(PDCS_counted *obj);
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual PDCS_object *Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual void Vf134();
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual void Vf140();
    virtual void Vf141();
    virtual void Vf142();
    virtual void Vf143();
    virtual void Vf144();
    virtual void Vf145();
    virtual void Vf146();
    virtual void Vf147();
    virtual void Vf148();
    virtual void Vf149();
    virtual void Vf150();
    virtual void Vf151();
    virtual void Vf152();
    virtual void Vf153();
    virtual void Vf154();
    virtual void Vf155();
    virtual void Vf156();
    virtual void Vf157();
    virtual void Vf158();
    virtual void Vf159();
    virtual void Vf160();
    virtual void Vf161();
    virtual void Vf162();
    virtual void Vf163();
    virtual void Vf164();
    virtual void Vf165();
    virtual void Vf166();
    virtual void Vf167();
    virtual void Vf168();
    virtual void Vf169();
    virtual void Vf170();
    virtual void Vf171();
    virtual void Vf172();
    virtual void Vf173();
    virtual void Vf174();
    virtual void Vf175();
    virtual void Vf176();
    virtual void Vf177();
    virtual void Vf178();
    virtual void Vf179();
    virtual void Vf180();
    virtual void Vf181();
    virtual void Vf182();
    virtual void Vf183();
    virtual void Vf184();
    virtual void Vf185();
    virtual void Vf186();
    virtual void Vf187();
    virtual void Vf188();
    virtual void Vf189();
    virtual void Vf190();
    virtual void Vf191();
    virtual void Vf192();
    virtual void Vf193();
    virtual void Vf194();
    virtual void Vf195();
    virtual void Vf196();
    virtual void Vf197();
    virtual void Vf198();
    virtual void Vf199();
    virtual void Vf200();
    virtual void Vf201();
    virtual void Vf202();
    virtual void Vf203();
    virtual void Vf204();

    unsigned long m_004;    // +0x04
    unsigned long m_008;    // +0x08
    unsigned long m_00c;    // +0x0c
};

extern HANDLE g_hHeap;
extern PDCS_driver *g_driver;
extern unsigned long g_initValue;

#endif
