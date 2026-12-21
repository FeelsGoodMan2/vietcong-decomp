// pdcs.dll - PDCS_driver slots whose body the original linker folded (/OPT:ICF)
// into an identical function. Argument counts and return values come from the
// body each slot of the original vtable (0x10009118) points to. Unannotated on
// purpose: the shared body is annotated once, in driver.cpp.

#include "driver.h"

int PDCS_driver::Vf007() { return 1; }
int PDCS_driver::Vf008() { return 1; }
int PDCS_driver::Vf014() { return 1; }
int PDCS_driver::Vf017(int a, int b) { return 0; }
int PDCS_driver::Vf018() { return 0; }
int PDCS_driver::Vf022() { return 1; }
void PDCS_driver::Vf023() {}
int PDCS_driver::Vf024() { return 0; }
int PDCS_driver::Vf029(int a) { return 0; }
int PDCS_driver::Vf032() { return 1; }
int PDCS_driver::Vf035() { return 0; }
void PDCS_driver::Vf036(int a) {}
int PDCS_driver::Vf037() { return 0; }
int PDCS_driver::Vf038() { return 1; }
void PDCS_driver::Vf039(int a) {}
int PDCS_driver::Vf040() { return 1; }
void PDCS_driver::Vf042() {}
void PDCS_driver::Vf045() {}
void PDCS_driver::Vf046() {}
int PDCS_driver::Vf051() { return 1; }
void PDCS_driver::Vf052() {}
void PDCS_driver::Vf053() {}
void PDCS_driver::Vf054(int a) {}
void PDCS_driver::Vf055(int a) {}
void PDCS_driver::Vf056(int a) {}
void PDCS_driver::Vf057() {}
void PDCS_driver::Vf058(int a) {}
void PDCS_driver::Vf063() {}
int PDCS_driver::Vf065(int a, int b, int c, int d) { return 0; }
void PDCS_driver::Vf066(int a, int b, int c, int d, int e, int f, int g) {}
int PDCS_driver::Vf067(int a) { return 1; }
int PDCS_driver::Vf068(int a) { return 1; }
void PDCS_driver::Vf069(int a) {}
void PDCS_driver::Vf070(int a) {}
void PDCS_driver::Vf071(int a) {}
void PDCS_driver::Vf074(int a) {}
void PDCS_driver::Vf075(int a, int b) {}
void PDCS_driver::Vf076(int a) {}
void PDCS_driver::Vf077(int a, int b) {}
void PDCS_driver::Vf078(int a) {}
void PDCS_driver::Vf080(int a) {}
void PDCS_driver::Vf081(int a) {}
void PDCS_driver::Vf082(int a) {}
int PDCS_driver::Vf083() { return 0; }
void PDCS_driver::Vf084(int a) {}
int PDCS_driver::Vf085() { return 0; }
void PDCS_driver::Vf086(int a) {}
int PDCS_driver::Vf087() { return 1; }
void PDCS_driver::Vf088(int a) {}
int PDCS_driver::Vf089() { return 0; }
void PDCS_driver::Vf094(int a) {}
int PDCS_driver::Vf095(int a) { return 1; }
void PDCS_driver::Vf096() {}
void PDCS_driver::Vf098(int a) {}
void PDCS_driver::Vf103(int a) {}
void PDCS_driver::Vf104(int a) {}
int PDCS_driver::Vf105(int a, int b, int c) { return 0; }
int PDCS_driver::Vf106(int a, int b) { return 0; }
void PDCS_driver::Vf107(int a) {}
int PDCS_driver::Vf108(int a) { return 0; }
int PDCS_driver::Vf109() { return 0; }
int PDCS_driver::Vf110() { return 0; }
void PDCS_driver::Vf111() {}
void PDCS_driver::Vf112(int a, int b, int c, int d) {}
void PDCS_driver::Vf113() {}
int PDCS_driver::Vf116(int a) { return 0; }
void PDCS_driver::Vf117(int a) {}
void PDCS_driver::Vf118(int a) {}
void PDCS_driver::Vf119() {}
void PDCS_driver::Vf120() {}
void PDCS_driver::Vf121() {}
int PDCS_driver::Vf122() { return 0; }
void PDCS_driver::Vf123(int a) {}
int PDCS_driver::Vf124() { return 0; }
void PDCS_driver::Vf125(int a, int b) {}
void PDCS_driver::Vf126(int a, int b, int c) {}
void PDCS_driver::Vf130(int a, int b) {}
int PDCS_driver::Vf131() { return 0; }
int PDCS_driver::Vf132(int a) { return 0; }
int PDCS_driver::Vf133(int a) { return 0; }
int PDCS_driver::Vf134() { return 0; }
void PDCS_driver::Vf135() {}
void PDCS_driver::Vf136() {}
int PDCS_driver::Vf137() { return 0; }
void PDCS_driver::Vf142() {}
void PDCS_driver::Vf143() {}
void PDCS_driver::Vf144() {}
void PDCS_driver::Vf145() {}
int PDCS_driver::Vf147(int a) { return 0; }
void PDCS_driver::Vf148(int a) {}
void PDCS_driver::Vf151(int a, int b, int c, int d, int e) {}
void PDCS_driver::Vf154(int a) {}
void PDCS_driver::Vf155(int a) {}
unsigned long PDCS_driver::Vf157(int a, int b, int c, int d) { return 0x12345678; }
void PDCS_driver::Vf158(int a) {}
void PDCS_driver::Vf159(int a) {}
unsigned long PDCS_driver::Vf160(int a, int b) { return 0x12345678; }
void PDCS_driver::Vf161(int a) {}
void PDCS_driver::Vf162(int a) {}
unsigned long PDCS_driver::Vf163(int a, int b) { return 0x12345678; }
void PDCS_driver::Vf164(int a) {}
void PDCS_driver::Vf165(int a) {}
void PDCS_driver::Vf167(int a, int b) {}
void PDCS_driver::Vf168(int a, int b) {}
void PDCS_driver::Vf169(int a) {}
void PDCS_driver::Vf170(int a, int b) {}
void PDCS_driver::Vf171(int a) {}
void PDCS_driver::Vf172() {}
void PDCS_driver::Vf173() {}
void PDCS_driver::Vf174() {}
unsigned long PDCS_driver::Vf175(int a) { return 0x12345678; }
int PDCS_driver::Vf177(int a, int b, int c, int d) { return 1; }
int PDCS_driver::Vf178(int a, int b, int c) { return 1; }
int PDCS_driver::Vf179(int a, int b, int c) { return 1; }
int PDCS_driver::Vf180(int a, int b, int c, int d) { return 1; }
int PDCS_driver::Vf181(int a, int b) { return 1; }
int PDCS_driver::Vf182(int a, int b, int c, int d) { return 1; }
int PDCS_driver::Vf183(int a) { return 1; }
int PDCS_driver::Vf184(int a, int b, int c) { return 0; }
int PDCS_driver::Vf185(int a) { return 0; }
int PDCS_driver::Vf186(int a, int b, int c) { return 0; }
void PDCS_driver::Vf187(int a, int b) {}
void PDCS_driver::Vf188(int a, int b) {}
void PDCS_driver::Vf189(int a, int b) {}
int PDCS_driver::Vf190(int a) { return 0; }
int PDCS_driver::Vf191(int a) { return 0; }
void PDCS_driver::Vf192(int a, int b) {}
void PDCS_driver::Vf193(int a, int b) {}
int PDCS_driver::Vf194(int a) { return 0; }
void PDCS_driver::Vf195(int a, int b) {}
void PDCS_driver::Vf196(int a, int b) {}
void PDCS_driver::Vf197(int a, int b, int c) {}
void PDCS_driver::Vf198(int a, int b, int c) {}
int PDCS_driver::Vf199(int a, int b, int c) { return 0; }
int PDCS_driver::Vf200(int a, int b) { return 0; }
int PDCS_driver::Vf201() { return 0; }
int PDCS_driver::Vf202(int a) { return 0; }
int PDCS_driver::Vf203(int a, int b, int c) { return 0; }
int PDCS_driver::Vf204(int a, int b, int c) { return 0; }
