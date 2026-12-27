// Definitions of the globals that the other files declare extern, with the initial values of the original.
// Written by tools/globals.py; do not edit. Structs held by value are opaque blocks of the right size here.
#include <stdio.h>
#include <winsock2.h>
#include <windows.h>

struct I3D_CameraProp { public: int m[16]; };
struct _TREEITEM;
struct _parsed_buffer_t { public: int m[134]; };
class c_ED_ent_list { public: int m[13]; };
class c_ED_faceSets;
class c_ED_lib { public: int m[2267]; };
class c_ED_oneSet { public: int m[1]; };
class c_ED_pairSet { public: int m[1]; };
class c_GAM_102adac { public: int m[1]; };
class c_GAM_1071bbe8;
class c_GAM_1080c540 { public: int m[132]; };
class c_GAM_1080c910 { public: int m[356]; };
class c_GAM_224320 { public: int m[150]; };
class c_GAM_797de0 { public: int m[3]; };
class c_GAM_AEG { public: int m[132]; };
class c_GAM_LevelScript { public: int m[132]; };
class c_GAM_PL_LIST { public: int m[2]; };
class c_GAM_addons { public: int m[3]; };
class c_GAM_ae320 { public: int m[413]; };
class c_GAM_binds12 { public: int m[1794]; };
class c_GAM_bitmap;
class c_GAM_blips { public: int m[65]; };
class c_GAM_bombing { public: int m[171]; };
class c_GAM_cb { public: int m[4]; };
class c_GAM_cells8 { public: int m[28]; };
class c_GAM_chatIn { public: int m[36]; };
class c_GAM_chk { public: int m[98]; };
class c_GAM_drv7;
class c_GAM_eqpSet { public: int m[6]; };
class c_GAM_fpv_map { public: int m[38]; };
class c_GAM_geff { public: int m[7]; };
class c_GAM_hgrps { public: int m[12]; };
class c_GAM_joinMenu { public: int m[139]; };
class c_GAM_kickDlg { public: int m[788]; };
class c_GAM_kicks { public: int m[1026]; };
class c_GAM_levInfo { public: int m[14]; };
class c_GAM_loader12 { public: int m[285]; };
class c_GAM_mapDraw { public: int m[199]; };
class c_GAM_menuFade { public: int m[15]; };
class c_GAM_music;
class c_GAM_mwp;
class c_GAM_nameSets;
class c_GAM_node;
class c_GAM_pk5 { public: int m[2]; };
class c_GAM_plScr;
class c_GAM_player;
class c_GAM_progress { public: int m[4937]; };
class c_GAM_queue { public: int m[3]; };
class c_GAM_ref8;
class c_GAM_replayShot { public: int m[36]; };
class c_GAM_resNode;
class c_GAM_ruleD { public: int m[558]; };
class c_GAM_shake { public: int m[12]; };
class c_GAM_skeScene { public: int m[22]; };
class c_GAM_smoothAng { public: int m[5]; };
class c_GAM_sndQ { public: int m[319]; };
class c_GAM_speechS { public: int m[19]; };
class c_GAM_sprite;
class c_GAM_spwiz { public: int m[11]; };
class c_GAM_styleR;
class c_GAM_threatList { public: int m[641]; };
class c_GAM_timer { public: int m[2]; };
class c_GAM_uniPage;
class c_GAM_updChk { public: int m[7]; };
class c_GAM_viewCfg;
class c_GAM_voting { public: int m[12]; };
class c_GAM_w80ac;
class c_GAM_w81f8;
class c_GAM_w8360;
class c_GAM_w8804;
class c_GAM_w9800;
class c_GAM_wmenu91 { public: int m[7]; };
class c_GAM_wmodel { public: int m[11]; };
class c_GAM_wpnInst;
class c_GNET_script { public: int m[1]; };
class c_GUI_styleP;
class c_GUI_wnd14;
class c_HUD_MenuS { public: int m[46]; };
class c_OctTree;
class c_SC_lightState { public: int m[69]; };
class c_Vector2 { public: int m[2]; };
class c_Vector3 { public: int m[3]; };
struct s_COL_obj;
struct s_ED_animWin { public: int m[88146]; };
struct s_ED_boneName { public: int m[9]; };
struct s_ED_ddsItem19;
struct s_ED_dlgRow { public: int m[6]; };
struct s_ED_eyedrop18 { public: int m[27]; };
struct s_ED_gizmoVtx { public: int m[24]; };
struct s_ED_itemGrp15;
struct s_ED_lastSel { public: int m[2]; };
struct s_ED_libNames { public: int m[4098]; };
struct s_ED_measShown { public: int m[9]; };
struct s_ED_msnd28;
struct s_ED_nod;
struct s_ED_nod27;
struct s_ED_nod30;
struct s_ED_nod32;
struct s_ED_para13;
struct s_ED_ren { public: int m[2]; };
struct s_ED_sceneInfo { public: int m[327680]; };
struct s_ED_snap;
struct s_ED_snd28;
struct s_ED_sndIt;
struct s_ED_sndSel;
struct s_ED_texLst32;
struct s_ED_textCur { public: int m[4]; };
struct s_ED_tree;
struct s_ED_tvIns { public: int m[12]; };
struct s_ED_v3 { public: int m[3]; };
struct s_ED_v4;
struct s_ED_viewMode { public: int m[10]; };
struct s_ED_win { public: int m[88]; };
struct s_ED_wiz15;
struct s_GAM_16;
struct s_GAM_1c7 { public: int m[7]; };
struct s_GAM_5dw { public: int m[5]; };
struct s_GAM_Controls { public: int m[105]; };
struct s_GAM_Init { public: int m[9]; };
struct s_GAM_Properties { public: int m[92]; };
struct s_GAM_actDef { public: int m[2]; };
struct s_GAM_ammoMax { public: int m[1]; };
struct s_GAM_animFl { public: int m[2]; };
struct s_GAM_animRef { public: int m[2]; };
struct s_GAM_animW;
struct s_GAM_area { public: int m[7]; };
struct s_GAM_b5List;
struct s_GAM_b5List19;
struct s_GAM_barSet { public: int m[4]; };
struct s_GAM_bone96 { public: int m[2]; };
struct s_GAM_c120;
struct s_GAM_capTxt { public: int m[195]; };
struct s_GAM_clayEnt;
struct s_GAM_conCmd { public: int m[2]; };
struct s_GAM_dbgLine { public: int m[3]; };
struct s_GAM_debrief { public: int m[203]; };
struct s_GAM_debris { public: int m[19]; };
struct s_GAM_dirPt { public: int m[3]; };
struct s_GAM_edCfg { public: int m[21]; };
struct s_GAM_effOwner;
class s_GAM_ent40c { public: int m[16]; };
struct s_GAM_exVal { public: int m[24]; };
struct s_GAM_fxGrpE { public: int m[24]; };
struct s_GAM_fxView { public: int m[24]; };
struct s_GAM_genDef { public: int m[6]; };
struct s_GAM_genOpt { public: int m[11]; };
struct s_GAM_gfxCfg { public: int m[5]; };
struct s_GAM_glowEnt;
struct s_GAM_glowT;
struct s_GAM_grs { public: int m[4]; };
struct s_GAM_hang { public: int m[49]; };
struct s_GAM_host86 { public: int m[16]; };
struct s_GAM_hscrScene;
struct s_GAM_hudTxt { public: int m[6]; };
struct s_GAM_hurt { public: int m[7]; };
struct s_GAM_icon { public: int m[4]; };
struct s_GAM_ignore { public: int m[65]; };
struct s_GAM_keyDef { public: int m[6]; };
struct s_GAM_keyName { public: int m[2]; };
struct s_GAM_keySnd { public: int m[2]; };
struct s_GAM_lfName { public: int m[63]; };
struct s_GAM_lgs { public: int m[19]; };
struct s_GAM_lgsTex { public: int m[2]; };
struct s_GAM_list86 { public: int m[136]; };
struct s_GAM_lnode;
struct s_GAM_loader { public: int m[65]; };
struct s_GAM_mapObj;
struct s_GAM_memList { public: int m[467]; };
struct s_GAM_menuT;
struct s_GAM_mobj;
struct s_GAM_modeName { public: int m[2]; };
struct s_GAM_mp14;
struct s_GAM_mpPl;
struct s_GAM_msg10b { public: int m[3]; };
struct s_GAM_msg17 { public: int m[5]; };
struct s_GAM_msg3 { public: int m[1]; };
struct s_GAM_msg4 { public: int m[1]; };
struct s_GAM_msgClass { public: int m[57]; };
struct s_GAM_msgCreate { public: int m[127]; };
struct s_GAM_msgHealth { public: int m[4]; };
struct s_GAM_msgHit;
struct s_GAM_msgId { public: int m[2]; };
struct s_GAM_msgLine { public: int m[55]; };
struct s_GAM_msgRec { public: int m[7]; };
struct s_GAM_msgRecTime { public: int m[2]; };
struct s_GAM_msgRecover { public: int m[58]; };
struct s_GAM_msgS { public: int m[1]; };
struct s_GAM_msgSnd { public: int m[7]; };
struct s_GAM_msgStats { public: int m[21]; };
struct s_GAM_ndo;
struct s_GAM_netShot { public: int m[16]; };
struct s_GAM_nodT14 { public: int m[3]; };
struct s_GAM_optDef { public: int m[6]; };
struct s_GAM_pe8;
struct s_GAM_plbSlot { public: int m[2]; };
struct s_GAM_quick12 { public: int m[5]; };
struct s_GAM_reload { public: int m[7]; };
struct s_GAM_resB;
struct s_GAM_rowDef { public: int m[3]; };
struct s_GAM_sav50 { public: int m[39]; };
struct s_GAM_sayTab { public: int m[6]; };
struct s_GAM_sb;
struct s_GAM_scCfg { public: int m[4]; };
struct s_GAM_setDef { public: int m[6]; };
struct s_GAM_spawn { public: int m[61]; };
struct s_GAM_sphT { public: int m[6]; };
struct s_GAM_splashTri { public: int m[6]; };
struct s_GAM_srv { public: int m[2452]; };
struct s_GAM_srvCfg { public: int m[114]; };
struct s_GAM_srvInfo { public: int m[21]; };
struct s_GAM_srvOpt { public: int m[96]; };
struct s_GAM_stamp { public: int m[6]; };
struct s_GAM_stats;
struct s_GAM_subt { public: int m[19]; };
struct s_GAM_trk;
struct s_GAM_txt14 { public: int m[5]; };
struct s_GAM_txtBuf14 { public: int m[50]; };
struct s_GAM_uv { public: int m[2]; };
struct s_GAM_v2 { public: int m[2]; };
struct s_GAM_voicePkt { public: int m[3]; };
struct s_GAM_vtx14 { public: int m[5]; };
struct s_GAM_vtx20 { public: int m[5]; };
struct s_GAM_vtxC { public: int m[5]; };
struct s_GUI_OPT_AUDIO_Settings { public: int m[14]; };
struct s_NOD { public: int m[40]; };
struct s_SAV_1011e7b0 { public: int m[10]; };
struct s_SC_save { public: int m[4117]; };
struct s_SC_sph { public: int m[4]; };
struct s_SC_tbl12;
struct s_SW37_inp { public: int m[9]; };
struct s_WEAP_missile { public: int m[30]; };
struct s_W_Init { public: int m[3]; };
struct tagTVITEMA { public: int m[10]; };
extern int F_100018c0; // c_GAM_node::Func_100018c0
extern int F_10001b70; // c_GUI_wndR::OnMsg
extern int F_10001cc0; // c_GAM_node::Nop
extern int F_10001d60; // c_GAM_1d60::Func_10001d60
extern int F_10002d50; // c_GAM_textObj::SetA
extern int F_10002e20; // c_GAM_textObj::SetW
extern int F_10002ef0; // c_GAM_node::SetBuf
extern int F_10003050; // c_GAM_node::SetPos
extern int F_100030a0; // c_GAM_sized::Resize
extern int F_10003180; // GAM_CryptDefinitions
extern int F_10034850; // c_GAM_ptrArr::Count
extern int F_10102d30; // c_GAM_cursor::Get04
extern int F_1010ea10; // c_GAM_voiceWnd::OnMsg
extern int F_10128c80; // c_GAM_cam::SetMode
extern int F_10128ca0; // c_GAM_cam::Toggle08
extern int F_10134300; // c_GAM_34300::Set0c
extern int F_10134310; // c_GAM_34300::Get0c

extern int d_101fa380[1];
extern int d_101fba18[1];
extern int d_101fbd10[1];
extern int d_101fdf28[1];
extern int d_10202054[1];
extern int d_1020698c[4];
extern int d_1020699c[4];
extern int d_102069ac[7];
extern int d_10206a88[8];
extern int d_10206aa8[8];
extern int d_10206ac8[8];
extern int d_10206ae8[14];
extern int d_10206b20[2];
extern int d_10206b28[12];
extern int d_10206b58[12];
extern int d_10206b88[10];
extern int d_10207604[1];
extern int d_1020c3d0[1];
extern int d_1020c45c[1];
extern int d_1020c47c[1];
extern int d_1020c4c8[1];
extern int d_1020c54c[1];
extern int d_1020c550[1];
extern int d_1020c554[1];
extern int d_1020c558[1];
extern int d_1020c55c[1];
extern int d_1020c560[1];
extern int d_1020c564[1];
extern int d_1020c568[1];
extern int d_1020c56c[1];
extern int d_1020c5b4[1];
extern int d_1020c5b8[1];
extern int d_1020c5bc[1];
extern int d_1020c5c0[1];
extern int d_1020c5c4[1];
extern int d_1020c5fc[1];
extern int d_1020c600[1];
extern int d_1020c604[1];
extern int d_1020c608[1];
extern int d_1020c60c[1];
extern int d_1020c610[1];
extern int d_1020c614[1];
extern int d_1020c640[1];
extern int d_1020c644[1];
extern int d_1020c648[1];
extern int d_1020c64c[1];
extern int d_1020c650[1];
extern int d_1020c654[1];
extern int d_1020c658[1];
extern int d_1020c65c[1];
extern int d_1020c660[1];
extern int d_1020c664[1];
extern int d_1020c688[1];
extern int d_1020c68c[1];
extern int d_1020c690[1];
extern int d_1020c694[1];
extern int d_1020c698[1];
extern int d_1020c69c[1];
extern int d_1020c6a0[1];
extern int d_1020c6a4[1];
extern int d_1020c6a8[1];
int d_101fa380[1] = {
    0x41,
};
int d_101fba18[1] = {
    0x42,
};
int d_101fbd10[1] = {
    0x4d,
};
int d_101fdf28[1] = {
    0x47,
};
int d_10202054[1] = {
    0x3f,
};
int d_1020698c[4] = {
    0x1cae, 0, 0x1caf, 1,
};
int d_1020699c[4] = {
    0x1cc1, 0, 0x1cc2, 1,
};
int d_102069ac[7] = {
    0x1cc1, 0, 0x18fb, 1, 0x18fc, 2,
};
int d_10206a88[8] = {
    0x14a, 0, 0x14b, 1, 0x14c, 2, 0x14d, 3,
};
int d_10206aa8[8] = {
    0x1881, 0xffffffff, 0x1882, 0, 0x1884, 0x1e, 0x1886, 0x3c,
};
int d_10206ac8[8] = {
    0x1883, 0xf, 0x1884, 0x1e, 0x1885, 0x2d, 0x1886, 0x3c,
};
int d_10206ae8[14] = {
    0x187f, 0, 0x1888, 1, 0x1889, 2, 0x188a, 3, 0x188b, 5, 0x188c, 0xa,
    0x1880, 0xffffffff,
};
int d_10206b20[2] = {
    0x1880, 0xffffffff,
};
int d_10206b28[12] = {
    0x18f8, 0, 0x1889, 2, 0x188a, 3, 0x188b, 5, 0x18f9, 7, 0x188c, 0xa,
};
int d_10206b58[12] = {
    0x18f8, 0, 0x188a, 3, 0x188b, 5, 0x18f9, 7, 0x188c, 0xa, 0x18fa, 0xf,
};
int d_10206b88[10] = {
    0x18f8, 0, 0x1883, 0xf, 0x1884, 0x1e, 0x1885, 0x2d, 0x1886, 0x3c,
};
int d_10207604[1] = {
    0x30,
};
int d_1020c3d0[1] = {
    0x7055,
};
int d_1020c45c[1] = {
    0x5841,
};
int d_1020c47c[1] = {
    0x7441,
};
int d_1020c4c8[1] = {
    0x7c,
};
int d_1020c54c[1] = {
    0x3946,
};
int d_1020c550[1] = {
    0x3846,
};
int d_1020c554[1] = {
    0x3746,
};
int d_1020c558[1] = {
    0x3646,
};
int d_1020c55c[1] = {
    0x3546,
};
int d_1020c560[1] = {
    0x3446,
};
int d_1020c564[1] = {
    0x3346,
};
int d_1020c568[1] = {
    0x3246,
};
int d_1020c56c[1] = {
    0x3146,
};
int d_1020c5b4[1] = {
    0x4e,
};
int d_1020c5b8[1] = {
    0x56,
};
int d_1020c5bc[1] = {
    0x43,
};
int d_1020c5c0[1] = {
    0x58,
};
int d_1020c5c4[1] = {
    0x5a,
};
int d_1020c5fc[1] = {
    0x4c,
};
int d_1020c600[1] = {
    0x4b,
};
int d_1020c604[1] = {
    0x4a,
};
int d_1020c608[1] = {
    0x48,
};
int d_1020c60c[1] = {
    0x46,
};
int d_1020c610[1] = {
    0x44,
};
int d_1020c614[1] = {
    0x53,
};
int d_1020c640[1] = {
    0x50,
};
int d_1020c644[1] = {
    0x4f,
};
int d_1020c648[1] = {
    0x49,
};
int d_1020c64c[1] = {
    0x55,
};
int d_1020c650[1] = {
    0x59,
};
int d_1020c654[1] = {
    0x54,
};
int d_1020c658[1] = {
    0x52,
};
int d_1020c65c[1] = {
    0x45,
};
int d_1020c660[1] = {
    0x57,
};
int d_1020c664[1] = {
    0x51,
};
int d_1020c688[1] = {
    0x39,
};
int d_1020c68c[1] = {
    0x38,
};
int d_1020c690[1] = {
    0x37,
};
int d_1020c694[1] = {
    0x36,
};
int d_1020c698[1] = {
    0x35,
};
int d_1020c69c[1] = {
    0x34,
};
int d_1020c6a0[1] = {
    0x33,
};
int d_1020c6a4[1] = {
    0x32,
};
int d_1020c6a8[1] = {
    0x31,
};

extern char g_1021e8fc[];
extern float const g_101e8600[3] = { 15.0f, 9.0f, 10.0f };
extern struct s_GAM_conCmd const g_101e8838 = { 0 };
extern struct _GUID const g_101e8858 = { 0xbfa3edaa, 0x8e95, 0x4b0c, { 0x82, 0xa9, 0x62, 0xf4, 0xd1, 0x35, 0x3c, 0x2c } };
struct s_GAM_actDef g_101e8a00[6] = {
  { { 2, 0x2009 } },
  { { 4, 0x200a } },
  { { 8, 0x200b } },
  { { 0x20, 0x200d } },
  { { 0x80, 0x200f } },
  { { 0x1000, 0x2012 } },
};
struct s_GAM_keyDef g_101e8a30[59] = {
  { { 1, 3, 0x201c, 0x2058, 2, 3 } },
  { { 0x201d, 0x2059, 3, 3, 0x201e, 0x205a } },
  { { 4, 3, 0x201f, 0x205b, 0xd, 3 } },
  { { 0x2020, 0x2063, 0xe, 3, 0x2021, 0x2064 } },
  { { 0xa, 3, 0x2023, 0x2061, 0xb, 3 } },
  { { 0x2022, 0x2062, 0xc, 3, 0x2024, 0x2092 } },
  { { 0xf, 3, 0x2025, 0x2065, 5, 2 } },
  { { 0x2026, 0x205c, 6, 2, 0x2027, 0x205d } },
  { { 7, 2, 0x2028, 0x205e, 8, 2 } },
  { { 0x2029, 0x205f, 9, 2, 0x202a, 0x2060 } },
  { { 0x10, 5, 0x202b, 0x2066, 0x11, 5 } },
  { { 0x202c, 0x2067, 0x12, 5, 0x202d, 0x2068 } },
  { { 0x3b, 4, 0x2010, 0x2011, 0x13, 4 } },
  { { 0x202e, 0x2069, 0x14, 5, 0x202f, 0x206b } },
  { { 0x15, 4, 0x2030, 0x2093, 0x33, 5 } },
  { { 0x2048, 0x208a, 0x34, 5, 0x2049, 0x208b } },
  { { 0x17, 0x81, 0x2031, 0x206f, 0x18, 0x80 } },
  { { 0x2032, 0x2070, 0x37, 0x80, 0x204c, 0x208e } },
  { { 0x2c, 0x80, 0x2046, 0x2083, 0x38, 0x80 } },
  { { 0x204d, 0x208f, 0x39, 0x80, 0x204e, 0x2090 } },
  { { 0x2f, 9, 0x2043, 0x2086, 0x30, 9 } },
  { { 0x2044, 0x2087, 0x19, 8, 0x2033, 0x2071 } },
  { { 0x1a, 8, 0x2034, 0x2072, 0x1b, 8 } },
  { { 0x2035, 0x2073, 0x1c, 8, 0x2036, 0x2074 } },
  { { 0x1d, 8, 0xef, 0xec, 0x1e, 8 } },
  { { 0xf0, 0xed, 0x1f, 8, 0x2039, 0x2077 } },
  { { 0x20, 8, 0x203a, 0x2078, 0x2d, 8 } },
  { { 0x2038, 0x2076, 0x2e, 8, 0x2042, 0x2085 } },
  { { 0x3a, 8, 0x204f, 0x2091, 0x31, 8 } },
  { { 0x2045, 0x2088, 0x32, 8, 0x2047, 0x2089 } },
  { { 0x35, 8, 0x204a, 0x208c, 0x16, 0x21 } },
  { { 0x203b, 0x206e, 0x21, 0x20, 0x203c, 0x2079 } },
  { { 0x22, 0x20, 0x203d, 0x207a, 0x23, 0x20 } },
  { { 0x203e, 0x207b, 0x24, 0x20, 0x203f, 0x207c } },
  { { 0x25, 0x20, 0x2040, 0x207d, 0x26, 0x1000 } },
  { { 0x206c, 0, 0x27, 0x1000, 0x206d, 0 } },
  { { 0x28, 0, 0, 0x207e, 0x29, 0 } },
  { { 0, 0x207f, 0x2a, 0, 0, 0x2081 } },
  { { 0x2b, 0, 0, 0x2082, 0, 0 } },
  { { 0, 0, 0, (int)&F_10002e20, (int)&F_10002d50, (int)&F_10002ef0 } },
  { { (int)&F_10003050, (int)&F_100030a0, (int)&F_100018c0, (int)&F_10001cc0, (int)&F_10003180, (int)&F_10001b70 } },
  { { (int)&F_10001d60, 0x3f59999a, 0x3f5eb852, 0, (int)&F_10002e20, (int)&F_10002d50 } },
  { { (int)&F_10002ef0, (int)&F_10003050, (int)&F_100030a0, (int)&F_100018c0, (int)&F_10001cc0, (int)&F_10003180 } },
  { { (int)&F_10001b70, (int)&F_10001d60, 0x432a0000, 0, (int)&F_10002e20, (int)&F_10002d50 } },
  { { (int)&F_10002ef0, (int)&F_10003050, (int)&F_100030a0, (int)&F_100018c0, (int)&F_10001cc0, (int)&F_10003180 } },
  { { (int)&F_1010ea10, (int)&F_10001d60, 0x3ebda12f, 0, (int)&F_10002e20, (int)&F_10002d50 } },
  { { (int)&F_10002ef0, (int)&F_10003050, (int)&F_100030a0, (int)&F_100018c0, (int)&F_10001cc0, (int)&F_10003180 } },
  { { (int)&F_10001b70, (int)&F_10001d60, 0, (int)&F_10002e20, (int)&F_10002d50, (int)&F_10002ef0 } },
  { { (int)&F_10003050, (int)&F_100030a0, (int)&F_100018c0, (int)&F_10001cc0, (int)&F_10003180, (int)&F_10001b70 } },
  { { (int)&F_10001d60, 0x3d80adfd, 0x412fede0, 0x3da2f983, 0x41490fdb, 0x41200000 } },
  { { 0x41700000, 0x3f333333, 0x3cf5c28f, 0x41800000, 0x41300000, 0x41980000 } },
  { { 0x41f80000, 0x42040000, 0xc3160000, 0xc3520000, 0x3f19999a, 0x43c80000 } },
  { { 0xffffffff, 0, 0, 0x42100000, 0x42800000, 0x42880000 } },
  { { 0x428c0000, 0x3eb33333, 0, 0xc0590000, 0xc1200000, 0x43f00000 } },
  { { 0x43700000, 0x3b800000, 0x41b80000, 0x41a80000, 0x40a00000, 0xbd2aaaab } },
  { { 0x43870000, 0x3fbae148, 0xc61c3c00, 0x42f00000, 0x44160000, 0x430c0000 } },
  { { 0x3d9d9ec7, 0x3d9d7668, 0x3e1d948e, 0, 0xa0000000, 0x3fd99999 } },
  { { 0x42d80000, 0x40200000, 0x42860000, 0xc2ff0000, 0x40000000, 0x3fb47ae1 } },
  { { 0x40000000, 0x3fc33333, 0x3eaaaaab, 0x428e0000, 0x42e80000, 0x42f40000 } },
};
int g_101e8fbc[59] = {
  (int)&F_10128c80, (int)&F_10102d30, (int)&F_10128ca0, (int)&F_10034850, (int)&F_10134300, (int)&F_10134310, 0, 0, 0x41f00000, 0x409bd70a, 0, 0,
  0x3fd00000, 0x3f36db6e, 0x461ab000, 0x358637be, 0x3df5c28f, 0x3f490fdb, 0, 0x40000000, 0x3fd33333, 0x47afc800, 0, 0x55555555,
  0x3fe55555, 0, 0x3ff80000, 0x3f22f983, 0x3d088889, 0x3f733333, 0x3efae148, 0x3f555555, 0x3f7ae148, 0, 0x404e0000, 0,
  0x40000000, 0x449a4000, 0x3f7d70a4, 0x11111111, 0x3f911111, 0, 0x40ac2000, 0x45610000, 0, -1610612736, 0x3fb99999, 0x40000000,
  0x3f847ae1, 0x469fff60, 0x3fcccccd, 0x404ccccd, 0x477fff00, 0x39a000a0, -1090519040, 0x3fa66666, -1077936128, -1138501878,
};
extern struct _GUID const g_101e90a8 = { 0xbfa3edaa, 0x8e95, 0x4b0c, { 0x82, 0xa9, 0x62, 0xf4, 0xd1, 0x35, 0x3c, 0x2c } };
extern struct _GUID const g_101e90b8 = { 0xbfa3edaa, 0x8e95, 0x4b0c, { 0x82, 0xa9, 0x62, 0xf4, 0xd1, 0x35, 0x3c, 0x2c } };
unsigned short g_101fa248[286] = {
  37, 100, 0, 0, 0x5547, 0x4249, 0, 0, 0x5f63, 0x5547, 0x4249, 0x425f,
  0x7361, 0x6369, 0x624f, 0x656a, 0x7463, 0x6520, 0x7272, 0x726f, 0x203a, 0x6552, 0x6566, 0x6572,
  0x636e, 0x2065, 0x6f63, 0x6e75, 0x2074, 0x7369, 0x6e20, 0x746f, 0x3020, 33, 0x6942, 0x6d74,
  0x7061, 0x6420, 0x7461, 97, 0x7453, 0x6572, 0x6374, 0x3a68, 0x7420, 0x706d, 0x6220, 0x7469,
  0x616d, 112, 0x6554, 0x706d, 0x726f, 0x7261, 0x2079, 0x6962, 0x6d74, 0x7061, 0, 0,
  0x7325, 0x742e, 0x6167, 0, 0x6863, 0x7261, 0x6361, 0x6574, 114, 0, 0x5f63, 0x5547,
  0x4249, 0x465f, 0x6e6f, 0x3a74, 0x433a, 0x6572, 0x7461, 0x4665, 0x6e6f, 0x4674, 0x6f72, 0x576d,
  0x6e69, 0x6f64, 0x7377, 0, 0x2e2e, 46, 0x4f69, 0x7475, 0x6554, 0x7478, 0x6552, 0x7463,
  0x7420, 0x706d, 0, 0, 0x5f63, 0x5547, 0x4249, 0x465f, 0x6e6f, 0x3a74, 0x4c3a, 0x616f,
  0x4664, 0x6f72, 0x536d, 0x6f74, 0x6572, 0x2d20, 0x6320, 0x726f, 0x7572, 0x7470, 0x6465, 0x6620,
  0x6c69, 0x2065, 0x726f, 0x7720, 0x6f72, 0x676e, 0x7620, 0x7265, 0x6973, 0x6e6f, 0, 0,
  0x6863, 0x7261, 0x6361, 0x6574, 0x2072, 0x6568, 0x6461, 0x7265, 0, 0, 0x6d74, 0x2070,
  0x6552, 0x6f63, 0x6472, 0x6548, 0x6461, 0x7265, 0, 0, 0x6425, 0, 0x6625, 0,
  65, 0, 0x654e, 0x696e, 0x6b20, 0x6d6f, 0x2075, 0x6f76, 0x616c, 0x2074, 0x626f, 0x6c73,
  0x6875, 0x2075, 0x6977, 0x646e, 0x776f, 0x7020, 0x6f72, 0x6563, 0x7564, 0x7972, 0, 0,
  0x7346, 0x6365, 0x6f6b, 0x6620, 0x6970, 0x6963, 0, 0, 0x694e, 0x2063, 0x7574, 0x6e20,
  0x6565, 0x6e65, 0x6969, 0x2169, 0, 0, 0x425a, 0x274c, 0x2073, 0x5547, 0x2049, 0x6564,
  0x6b73, 0x6f74, 112, 0, 90, 66, 76, 39, 115, 32, 71, 85,
  73, 32, 100, 101, 115, 107, 116, 111, 112, 0, 0x6c43, 0x7361,
  0x5f73, 0x7825, 0, 0, 0x5547, 0x5f49, 0x5f4d, 0x4f4d, 0x5355, 0x5f45, 0x454c, 0x5641,
  0x2045, 0x7265, 0x6f72, 0x3a72, 0x6f20, 0x6874, 0x7265, 0x6320, 0x6d6f, 0x6f70, 0x6e6e, 0x6e65,
  0x2074, 0x6168, 0x2073, 0x4f4d, 0x5355, 0x4f45, 0x4556, 82, 0x5547, 0x5f49, 0x5f4d, 0x4552,
  0x454c, 0x5341, 0x4d45, 0x554f, 0x4553, 0x4143, 0x5450, 0x5255, 0x3a45, 0x6d20, 0x756f, 0x6573,
  0x7720, 0x7361, 0x6e20, 0x746f, 0x6320, 0x7061, 0x7574, 0x6572, 100,
};
class c_GAM_node *g_101fa484[4] = { (class c_GAM_node *)1, (class c_GAM_node *)2, (class c_GAM_node *)4, (class c_GAM_node *)8 };
unsigned int g_101fa494[4] = { 1, 4, 5, 2 };
char g_101fbd7c[124] = {
  115, 0, 0, 0, 97, 100, 100, 111, 110, 115, 92, 42,
  46, 105, 110, 105, 0, 0, 0, 0, 86, 105, 101, 116,
  99, 111, 110, 103, 0, 0, 0, 0, 103, 92, 116, 101,
  120, 116, 117, 114, 101, 115, 92, 84, 72, 85, 77, 66,
  95, 86, 67, 46, 98, 109, 112, 0, 97, 100, 100, 111,
  110, 115, 92, 0, 100, 101, 118, 92, 116, 101, 120, 100,
  98, 95, 42, 46, 100, 97, 116, 0, 100, 101, 118, 92,
  84, 101, 120, 68, 66, 46, 100, 97, 116, 0, 0, 0,
  100, 101, 118, 92, 98, 117, 105, 108, 100, 46, 100, 97,
  116, 0, 0, 0, 109, 97, 112, 115, 92, 37, 115,
};
int g_101fbdf8;
int g_101fbffc = 9;
float g_101fc004 = 300.0f;
struct s_ED_boneName g_101fc010[1] = {
  { { 1, 0x7466654c, 0x70696820, 0, 0, 0, 0, 0, 0 } },
};
int g_101fc370[21] = {
  0x9d9b, 0x9c49, 0x9c46, 0x9d70, 0x9d73, 0x9d74, 0x9d80, 0x9df9, 0x9dfa, 0x9d84, 0x9df7, 0x9df8,
  0x9d98, 0x9de3, 0x9d93, 0x9d6c, 0x9d6d, 0x9d6e, 0x9d8d, 0x9d92, 0x9dba,
};
int g_101fc3c4 = 1;
unsigned int g_101fc3c8 = 0xffffffff;
unsigned int g_101fc3cc = 2;
int g_101fc3d4 = 1;
int g_101fc3fc = 1;
int g_101fc400 = 1;
int g_101fc404 = 1;
struct s_ED_dlgRow g_101fc408[239] = {
  { { 1, 0x441, 0, 0, 0, 0 } },
  { { 1, 0x440, 0x441, 0, 0, 0 } },
  { { 0x200, 0x454, 0, 0, 0, 0 } },
  { { 0x200, 0x453, 0x454, 0, 0, 0 } },
  { { 0x200, 0x40d, 0x454, 0, 0, 0 } },
  { { 0x200, 0x42f, 0x454, 0, 0, 0 } },
  { { 0x40, 0x455, 0, 0, 0, 0 } },
  { { 0x40, 0x463, 0x455, 0, 0, 0 } },
  { { 0x40, 0x464, 0x455, 0, 0, 0 } },
  { { 0x40, 0x434, 0x455, 0, 0, 0 } },
  { { 0x40, 0x45c, 0x455, 0, 0, 0 } },
  { { 0x40, 0x432, 0x455, 0, 0, 0 } },
  { { 0x40, 0x431, 0x455, 0, 0, 0 } },
  { { 0x40, 0x42e, 0x455, 0, 0, 0 } },
  { { 0x40, 0x446, 0x455, 0, 0, 0 } },
  { { 0x40, 0x467, 0x455, 0, 0, 0 } },
  { { 0x40, 0x428, 0x455, 0, 0, 0 } },
  { { 0x40, 0x466, 0x455, 0, 0, 0 } },
  { { 0x40, 0x470, 0x455, 0, 0, 0 } },
  { { 0x40, 0x430, 0x455, 0, 0, 0 } },
  { { 0x40, 0x459, 0x455, 0, 0, 0 } },
  { { 0x40, 0x425, 0x455, 0, 0, 0 } },
  { { 0x40, 0x45b, 0x455, 0, 0, 0 } },
  { { 0x40, 0x424, 0x455, 0, 0, 0 } },
  { { 0x40, 0x51e, 0x455, 0, 0, 0 } },
  { { 0x40, 0x45d, 0, 0, 0, 0 } },
  { { 0x40, 0x45f, 0x45d, 0, 0, 0 } },
  { { 0x40, 0x45e, 0x45d, 0, 0, 0 } },
  { { 0x40, 0x460, 0, 0, 0, 0 } },
  { { 0x40, 0x461, 0x460, 0, 0, 0 } },
  { { 0x40, 0x4bf, 0, 0, 0, 0 } },
  { { 0x40, 0x4c0, 0x4bf, 0, 0, 0 } },
  { { 0x40, 0x4c1, 0x4bf, 0, 0, 0 } },
  { { 0x40, 0x4c2, 0x4bf, 0, 0, 0 } },
  { { 2, 0x1f73, 0, 0, 0, 0 } },
  { { 2, 0x438, 0, 0, 0, 0 } },
  { { 2, 0x41e, 0x438, 0, 0, 0 } },
  { { 2, 0x41d, 0x438, 0, 0, 0 } },
  { { 2, 0x41c, 0x438, 0, 0, 0 } },
  { { 2, 0x40c, 0x438, 0, 0, 0 } },
  { { 2, 0x435, 0x438, 0, 0, 0 } },
  { { 2, 0x436, 0x438, 0, 0, 0 } },
  { { 2, 0x437, 0x438, 0, 0, 0 } },
  { { 2, 0x43c, 0, 0, 0, 0 } },
  { { 2, 0x421, 0x43c, 0, 0, 0 } },
  { { 2, 0x43b, 0x43c, 0, 0, 0 } },
  { { 2, 0x420, 0x43c, 0, 0, 0 } },
  { { 2, 0x43a, 0x43c, 0, 0, 0 } },
  { { 2, 0x41f, 0x43c, 0, 0, 0 } },
  { { 2, 0x439, 0x43c, 0, 0, 0 } },
  { { 4, 0x43d, 0, 0, 0, 0 } },
  { { 4, 0x43f, 0x43d, 0, 0, 0 } },
  { { 4, 0x423, 0x43d, 0, 0, 0 } },
  { { 4, 0x43e, 0x43d, 0, 0, 0 } },
  { { 4, 0x422, 0x43d, 0, 0, 0 } },
  { { 2, 0x456, 0, 0, 0, 0 } },
  { { 2, 0x427, 0x456, 0, 0, 0 } },
  { { 2, 0x426, 0x456, 0, 0, 0 } },
  { { 2, 0x465, 0x456, 0, 0, 0 } },
  { { 2, 0x1f72, 0, 0, 0, 0 } },
  { { 2, 0x4bf, 0, 0, 0, 0 } },
  { { 2, 0x4c0, 0x4bf, 0, 0, 0 } },
  { { 2, 0x4c1, 0x4bf, 0, 0, 0 } },
  { { 2, 0x4c2, 0x4bf, 0, 0, 0 } },
  { { 0x4000, 0x444, 0, 0, 0, 0 } },
  { { 0x4000, 0x1f74, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x416, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x47b, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x479, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x477, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x445, 0x444, 0, 0, 0 } },
  { { 0x4000, 0x478, 0, 0, 0, 0 } },
  { { 0x4000, 0x1f75, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x4f8, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x4f9, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x481, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x480, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x47f, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x417, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x47e, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x47d, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x47c, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x47a, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x482, 0x478, 0, 0, 0 } },
  { { 0x4000, 0x483, 0, 0, 0, 0 } },
  { { 0x4000, 0x1f76, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x488, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x489, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x418, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x487, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x486, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x485, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x484, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x48a, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x48b, 0x483, 0, 0, 0 } },
  { { 0x4000, 0x49c, 0, 0, 0, 0 } },
  { { 0x4000, 0x49d, 0, 0, 0, 0 } },
  { { 8, 0x443, 0, 0, 0, 0 } },
  { { 8, 0x442, 0x443, 0, 0, 0 } },
  { { 8, 0x419, 0x443, 0, 0, 0 } },
  { { 8, 0x162e, 0x443, 0, 0, 0 } },
  { { 0x10000, 0x48e, 0, 0, 0, 0 } },
  { { 0x10000, 0x492, 0x48e, 0, 0, 0 } },
  { { 0x10000, 0x491, 0x48e, 0, 0, 0 } },
  { { 0x10000, 0x490, 0x48e, 0, 0, 0 } },
  { { 0x10000, 0x7a7, 0x48e, 0, 0, 0 } },
  { { 0x10000, 0x48f, 0x48e, 0, 0, 0 } },
  { { 0x10000, 0x493, 0, 0, 0, 0 } },
  { { 0x10000, 0x1f78, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x498, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x499, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x497, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x496, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x495, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x41b, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x494, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x49a, 0x493, 0, 0, 0 } },
  { { 0x10000, 0x49b, 0x493, 0, 0, 0 } },
  { { 0x8000, 0x48d, 0, 0, 0, 0 } },
  { { 0x8000, 0x48c, 0x48d, 0, 0, 0 } },
  { { 0x8000, 0x4fa, 0x48d, 0, 0, 0 } },
  { { 0x8000, 0x543, 0x48d, 0, 0, 0 } },
  { { 0x8000, 0x544, 0x48d, 0, 0, 0 } },
  { { 0x20, 0x447, 0, 0, 0, 0 } },
  { { 0x20, 0x44c, 0x447, 0, 0, 0 } },
  { { 0x20, 0x44d, 0x447, 0, 0, 0 } },
  { { 0x20, 0x4e9, 0x447, 0, 0, 0 } },
  { { 0x20, 0x4e5, 0x447, 0, 0, 0 } },
  { { 0x20, 0x44a, 0x447, 0, 0, 0 } },
  { { 0x20, 0x44b, 0x447, 0, 0, 0 } },
  { { 0x20, 0x448, 0x447, 0, 0, 0 } },
  { { 0x20, 0x449, 0x447, 0, 0, 0 } },
  { { 0x20, 0x44e, 0, 0, 0, 0 } },
  { { 0x20, 0x451, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x452, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x450, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x44f, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x42d, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x42c, 0x44e, 0, 0, 0 } },
  { { 0x20, 0x42b, 0x44e, 0, 0, 0 } },
  { { 0x80, 0x457, 0, 0, 0, 0 } },
  { { 0x80, 0x462, 0x457, 0, 0, 0 } },
  { { 0x80, 0x429, 0x457, 0, 0, 0 } },
  { { 0x100, 0x458, 0, 0, 0, 0 } },
  { { 0x100, 0x476, 0x458, 0, 0, 0 } },
  { { 0x100, 0x46f, 0x458, 0, 0, 0 } },
  { { 0x100, 0x433, 0x458, 0, 0, 0 } },
  { { 0x100, 0x42a, 0x458, 0, 0, 0 } },
  { { 0x100, 0x471, 0x458, 0, 0, 0 } },
  { { 0x100, 0x4bf, 0, 0, 0, 0 } },
  { { 0x100, 0x4c0, 0x4bf, 0, 0, 0 } },
  { { 0x100, 0x4c1, 0x4bf, 0, 0, 0 } },
  { { 0x100, 0x4c2, 0x4bf, 0, 0, 0 } },
  { { 0x400, 0x45a, 0, 0, 0, 0 } },
  { { 0x400, 0x40f, 0x45a, 0, 0, 0 } },
  { { 0x400, 0x40e, 0x45a, 0, 0, 0 } },
  { { 0x800, 0x468, 0, 0, 0, 0 } },
  { { 0x800, 0x475, 0x468, 0, 0, 0 } },
  { { 0x800, 0x46e, 0x468, 0, 0, 0 } },
  { { 0x800, 0x46d, 0x468, 0, 0, 0 } },
  { { 0x800, 0x46b, 0x468, 0, 0, 0 } },
  { { 0x800, 0x46c, 0x468, 0, 0, 0 } },
  { { 0x800, 0x469, 0x468, 0, 0, 0 } },
  { { 0x800, 0x46a, 0x468, 0, 0, 0 } },
  { { 0x1000, 0x4aa, 0, 0, 0, 0 } },
  { { 0x1000, 0x4d1, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4b2, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4c4, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4c6, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4ce, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4ae, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4af, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4ab, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4cd, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4cc, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4d2, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4d3, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4cf, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4c7, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4c5, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4c3, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4b1, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4d0, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4b0, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x235a, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4ad, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x4ac, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x411, 0x4aa, 0, 0, 0 } },
  { { 0x1000, 0x410, 0x4aa, 0, 0, 0 } },
  { { 0x2000, 0x4b3, 0, 0, 0, 0 } },
  { { 0x2000, 0x4e8, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4e7, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4e6, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4bd, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4bc, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4bb, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4d5, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x5e5, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4be, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x415, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4b6, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4b5, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4b4, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x414, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4ba, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x413, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4b9, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x412, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4b8, 0x4b3, 0, 0, 0 } },
  { { 0x2000, 0x4c8, 0, 0, 0, 0 } },
  { { 0x2000, 0x4c9, 0x4c8, 0, 0, 0 } },
  { { 0x2000, 0x4ca, 0x4c8, 0, 0, 0 } },
  { { 0x2000, 0x4cb, 0x4c8, 0, 0, 0 } },
  { { 0x20000, 0x52a, 0, 0, 0, 0 } },
  { { 0x20000, 0x525, 0x52a, 0, 0, 0 } },
  { { 0x20000, 0x522, 0x525, 0, 0, 0 } },
  { { 0x20000, 0x526, 0x52a, 0, 0, 0 } },
  { { 0x20000, 0x523, 0x526, 0, 0, 0 } },
  { { 0x40000, 0x52b, 0, 0, 0, 0 } },
  { { 0x40000, 0x524, 0x52b, 0, 0, 0 } },
  { { 0x40000, 0x52c, 0x52b, 0, 0, 0 } },
  { { 0x40000, 0x52e, 0x52b, 0, 0, 0 } },
  { { 0x40000, 0x4d4, 0x52b, 0, 0, 0 } },
  { { 0x40000, 0x4d6, 0x52b, 0, 0, 0 } },
  { { 0x80000, 0x530, 0, 0, 0, 0 } },
  { { 0x80000, 0x52f, 0x530, 0, 0, 0 } },
  { { 0x80000, 0x533, 0x530, 0, 0, 0 } },
  { { 0x80000, 0x531, 0x530, 0, 0, 0 } },
  { { 0x80000, 0x4d7, 0x530, 0, 0, 0 } },
  { { 0x80000, 0x4d8, 0x530, 0, 0, 0 } },
  { { 0x100000, 0x443, 0, 0, 0, 0 } },
  { { 0x100000, 0x442, 0x443, 0, 0, 0 } },
  { { 0x100000, 0x419, 0x443, 0, 0, 0 } },
  { { 0x100000, 0x162e, 0x443, 0, 0, 0 } },
  { { 0x200000, 0x539, 0, 0, 0, 0 } },
  { { 0x200000, 0x53b, 0x539, 0, 0, 0 } },
  { { 0x200000, 0x53d, 0x539, 0, 0, 0 } },
  { { 0x200000, 0x53a, 0x539, 0, 0, 0 } },
  { { 0x200000, 0x53c, 0x539, 0, 0, 0 } },
};
struct s_ED_gizmoVtx g_101fda70[6] = {
  { { 0xbf800000, 0, 0, 0xffffffff, 0x3f800000, 0, 0, 0xffffffff, 0x3f800000, 0, 0, 0xffffffff, 0x3f666666, 0x3dcccccd, 0, 0xffffffff, 0x3f800000, 0, 0, 0xffffffff, 0x3f666666, 0xbdcccccd, 0, 0xffffffff } },
  { { 0x393702d3, 0xffffffff, 1, 0x1f4, 7, (int)d_101fdf28, (int)"CFG\\ed_besdb_osf.tmp", (int)"CFG\\ed_besdb_ff.tmp", (int)"CFG\\ed_besdb_lsi.tmp", 1, (int)d_101fdf28, (int)"CFG\\ed_libadd_osf.tmp", (int)"CFG\\ed_libadd_ff.tmp", 1, 0x74736944, 0x65636e61, 0x6f726620, 0x6970206d, 0x3a6e, 0, 0, 0, 0x3a7844, 0 } },
  { { 0, 0, 0, 0, 0, 0, 0x3a7944, 0, 0, 0, 0, 0, 0, 0, 0x3a7a44, 0, 0, 0, 0, 0, 0, 0, 0x3a58, 0 } },
  { { 0, 0, 0, 0, 0, 0, 0x3a59, 0, 0, 0, 0, 0, 0, 0, 0x3a5a, 0, 0, 0, 0, 0, 0, 0, 0x446d7553, 0x61747369 } },
  { { 0x3a65636e, 0, 0, 0, 0, 0, 0x484, 0x485, 0x486, 0x487, 0x488, 0x489, 0x48a, 0x48b, 0x423, 0, 0x42b, 7, 0x434, 0x10, 0x424, 1, 0x429, 5 } },
  { { 0x4b2, 0x12, 0x4b3, 0x13, 0x54a, 0x15, 0x426, 3, 0x431, 0xd, 0xffffffff, 0xffffffff, 0x430, 0xc, 0x435, 0x11, 0x442, 0x18, 0x42c, 8, 0x441, 0x16, 0x448, 0x17 } },
};
unsigned int g_101fdd64 = 0xffffffff;
int g_101fddf0 = 1;
float g_101fddf4 = 5.0f;
char *g_101fddf8 = (char *)"TRUE";
char *g_101fddfc = (char *)"FALSE";
int g_101fde00 = 1;
unsigned int g_101fde04 = 1;
unsigned long g_101fde08 = 0xffffffff;
char *g_101fde0c[10] = { (char *)"--Custom--", (char *)"atg_killall_u.c", (char *)"atg_pilot_u.c", (char *)"atg_usbomb_u.c", (char *)"atg_vcbomb_u.c", (char *)"ctf_u.c", (char *)"dm_u.c", (char *)"rw_u.c", (char *)"tdm_u.c", (char *)&g_1021e8fc };
int g_101fde34 = -1;
char g_10202e38[32] = "dev\\editor\\chkbx_face_off.bmp";
char g_10202e58[32] = "dev\\editor\\chkbx_face_on.bmp";
char g_10202e78[32] = "dev\\editor\\chkbx_edge_off.bmp";
char g_10202e98[32] = "dev\\editor\\chkbx_edge_on.bmp";
char g_10202eb8[32] = "dev\\editor\\chkbx_vertex_off.bmp";
char g_10202ed8[32] = "dev\\editor\\chkbx_vertex_on.bmp";
char g_10202ef8[32] = "dev\\editor\\chkbx_grid_off.bmp";
char g_10202f18[60] = {
  100, 101, 118, 92, 101, 100, 105, 116, 111, 114, 92, 99,
  104, 107, 98, 120, 95, 103, 114, 105, 100, 95, 111, 110,
  46, 98, 109, 112, 0, 0, 0, 0, 77, 111, 100, 101,
  108, 115, 0, 0, 71, 108, 111, 98, 97, 108, 32, 70,
  99, 101, 0, 0, 92, 103, 114, 97, 115, 115,
};
float g_10202f54 = 40.0f;
float g_10202f58 = 3.0f;
float g_10202f5c = 0.200000003f;
float g_10202f60 = 0.5f;
float g_10202f64 = 0.100000001f;
float g_10202f68 = 0.0500000007f;
float g_10202f6c = 6.0f;
float g_10202f70 = 7.0f;
float g_10202f74 = 0.200000003f;
float g_10202f78 = 1.5f;
float g_10202f7c = 1.41371667f;
float g_10202f80 = 10.0f;
float g_10202f84 = 10.0f;
float g_10202f88 = 25.0f;
int g_10202f8c = 20;
float g_10202f90 = 0.200000003f;
float g_10202f94 = 0.800000012f;
float g_10202f98 = 3.0f;
float g_10202f9c = 0.100000001f;
float g_10202fa0 = 0.100000001f;
float g_10202fa4 = 0.800000012f;
float g_10202fa8 = -0.200000003f;
float g_10202fac = 0.100000001f;
float g_10202fb0 = 0.0500000007f;
float g_10202fb4 = 2.0f;
float g_10202fb8 = 4.0f;
float g_10202fbc = 3.0f;
float g_10202fc0 = 4.0f;
float g_10202fc4 = 1.41371667f;
float g_10202fc8 = 0.5f;
float g_10202fcc = 10.0f;
float g_10202fd0 = 20.0f;
int g_10202fd4 = 10;
float g_10202fd8 = 0.5f;
float g_10202fdc = 2.0f;
float g_10202fe0 = 2.0f;
float g_10202fe4 = 5.0f;
float g_10202fe8 = 0.100000001f;
float g_10202fec = 3.0f;
float g_10202ff0 = 0.100000001f;
float g_10202ff4 = 0.100000001f;
float g_10202ff8 = 2.0f;
float g_10202ffc = 0.200000003f;
float g_10203000 = 0.200000003f;
float g_10203004 = 3.0f;
float g_10203008 = 5.0f;
float g_1020300c = 25.0f;
float g_10203010 = 1.41371667f;
float g_10203014 = 10.0f;
float g_10203018 = 20.0f;
int g_1020301c = 10;
float g_10203020 = 0.5f;
float g_10203024 = 2.0f;
float g_10203028 = 2.0f;
float g_1020302c = 5.0f;
float g_10203030 = 0.5f;
float g_10203034 = 3.0f;
float g_10203038 = 0.100000001f;
float g_1020303c = 0.100000001f;
float g_10203040 = 2.0f;
float g_10203044 = 0.200000003f;
float g_10203048 = 1.0f;
float g_1020304c = 3.0f;
float g_10203050 = 5.0f;
float g_10203054 = 25.0f;
float g_10203058 = 1.41371667f;
float g_1020305c = 5.0f;
float g_10203060 = 10.0f;
char *g_10203064 = (char *)"G\\Animals\\butterfly";
unsigned int g_10203068 = 12;
float g_1020306c = 0.899999976f;
int g_10203070 = 10;
float g_10203074 = 0.0500000007f;
float g_10203078 = 0.899999976f;
float g_1020307c = 0.00999999978f;
float g_10203080 = 2.0f;
float g_10203088 = -0.314159274f;
float g_1020308c = 0.314159274f;
float g_10203090 = 0.5f;
float g_10203094 = 3.0f;
float g_10203098 = 0.5f;
float g_1020309c = 2.0f;
float g_102030a0 = 3.0f;
float g_102030a4 = 10.0f;
float g_102030a8 = 0.300000012f;
float g_102030ac = 1.5f;
float g_102030b0 = 1.20000005f;
float g_102030b4 = 0.699999988f;
float g_102030b8 = 0.150000006f;
float g_102030bc = 8.0f;
float g_102030c0 = 6.0f;
unsigned long g_102030c4 = 0x2af7;
unsigned long g_102030c8 = 0x2af7;
unsigned int g_102030cc = 1;
char *g_102030d0 = (char *)"G\\Animals\\Zaba\\AWQ_zaba.BES";
char *g_102030d4 = (char *)"G\\Animals\\Zaba\\zaba skok.stg";
char *g_102030d8 = (char *)"G\\Animals\\Zaba\\zaba smrt.stg";
float g_102030dc = 1.0f;
int g_102030e0 = 10;
int g_102030e4 = 3;
int g_102030e8 = 5;
float g_102030ec = 1.0f;
float g_102030f0 = 3.0f;
float g_102030f4 = 0.100000001f;
float g_102030f8 = 0.899999976f;
float g_102030fc = 0.5f;
float g_10203100 = 1.5f;
float g_10203104 = 2.5f;
float g_10203108 = 0.5f;
float g_1020310c = 1.5f;
float g_10203110 = 1.0f;
float g_10203114 = 3.0f;
float g_10203118 = 0.300000012f;
float g_1020311c = 0.75f;
float g_10203120 = 2.0f;
float g_10203124 = 4.0f;
float g_10203128 = 0.865999997f;
float g_1020312c = 0.400000006f;
float g_10203130 = 0.699999988f;
float g_10203134 = 0.800000012f;
float g_10203138 = 4.0f;
float g_1020313c = 3.0f;
char *g_10203140 = (char *)"G\\Animals\\Krysa\\AGQ_krysa.bes";
char *g_10203144[5] = { (char *)"G\\Animals\\Krysa\\cmuchani.stg", (char *)"G\\Animals\\Krysa\\panackovani.stg", (char *)"G\\Animals\\Krysa\\chuze.stg", (char *)"G\\Animals\\Krysa\\hopkani.stg", (char *)"G\\Animals\\Krysa\\smrt1.stg" };
float g_10203158 = 3.0f;
int g_1020315c = 10;
int g_10203160 = 3;
int g_10203164 = 5;
float g_10203168 = 0.899999976f;
float g_1020316c = 2.0f;
float g_10203170 = 5.0f;
float g_10203174 = 0.200000003f;
float g_10203178 = 0.899999976f;
float g_1020317c = 0.5f;
float g_10203180 = 0.800000012f;
float g_10203184 = 3.0f;
float g_10203188 = 1.0f;
float g_1020318c = 3.0f;
float g_10203190 = 0.300000012f;
float g_10203194 = 0.75f;
float g_10203198 = 0.865999997f;
float g_1020319c = 1.0f;
float g_102031a0 = 2.0f;
float g_102031a4[5] = { 0.200000003f, 0.300000012f, 0.400000006f, 1.0f, 1.0f };
float g_102031b8 = 2.0f;
float g_102031bc = 5.0f;
float g_102031c0 = 0.200000003f;
float g_102031c4 = 0.699999988f;
float g_102031c8 = 1.5f;
float g_102031cc = 4.0f;
float g_102031d0 = 3.0f;
float g_102031d4 = 1.70000005f;
char *g_102031d8 = (char *)"G\\Animals\\Kachna\\AGQ_kachna.bes";
char *g_102031dc[6] = { (char *)"G\\Animals\\Kachna\\cisteni peri.stg", (char *)"G\\Animals\\Kachna\\vrteni ocaskem.stg", (char *)"G\\Animals\\Kachna\\chuze kachna.stg", (char *)"G\\Animals\\Kachna\\smrt1.stg", (char *)"G\\Animals\\Kachna\\smrt2.stg", (char *)"G\\Animals\\Kachna\\smrt 3 plny zasah zprava.stg" };
float g_102031f4 = 3.0f;
int g_102031f8 = 10;
int g_102031fc = 3;
int g_10203200 = 5;
float g_10203204 = 0.5f;
float g_10203208 = 2.0999999f;
float g_1020320c = 1.29999995f;
float g_10203210 = 0.150000006f;
float g_10203214 = 0.899999976f;
float g_10203218 = 0.200000003f;
float g_1020321c = 0.800000012f;
float g_10203220 = 3.0f;
float g_10203224 = 1.0f;
float g_10203228 = 3.0f;
float g_1020322c = 0.300000012f;
float g_10203230 = 0.75f;
float g_10203234 = 0.865999997f;
float g_10203238 = 1.0f;
float g_1020323c = 2.0f;
float g_10203240[5] = { 0.0500000007f, 0.200000003f, 0.400000006f, 1.0f, 1.0f };
float g_10203254 = 1.0f;
float g_10203258 = 4.0f;
float g_1020325c = 0.100000001f;
float g_10203260 = 0.699999988f;
float g_10203264 = 1.5f;
float g_10203268 = 4.0f;
float g_1020326c = 3.0f;
char *g_10203270 = (char *)"G\\Animals\\Slepice\\AGP_Slepice.bes";
char *g_10203274[7] = { (char *)"G\\Animals\\Slepice\\rozhlizeni.stg", (char *)"G\\Animals\\Slepice\\zobani.stg", (char *)"G\\Animals\\Slepice\\chuze.stg", (char *)"G\\Animals\\Slepice\\beh.stg", (char *)"G\\Animals\\Slepice\\smrt.stg", (char *)"G\\Animals\\Slepice\\smrt zleva.stg", (char *)"G\\Animals\\Slepice\\smrt zprava2.stg" };
float g_10203290 = 3.0f;
float g_10203294[2] = { 10.0f, 7.0f };
float g_1020329c[2] = { 3.20000005f, 2.0f };
float g_102032a4[2] = { 4.5f, 2.20000005f };
float g_102032ac[2] = { 0.5f, 0.5f };
float g_102032b4[2] = { 1.5f, 1.0f };
float g_102032bc[2] = { 1.5f, 2.0f };
float g_102032c4[2] = { 2.5f, 3.0f };
float g_102032cc[2] = { 2.0f, 1.5f };
float g_102032d4[2] = { 5.0f, 4.0f };
float g_102032dc[2] = { 0.5f, 0.300000012f };
float g_102032e4[5] = { 0.100000001f, 0.0500000007f, 1.40129846e-44f, 0.100000001f, 0.00999999978f };
float g_102032f8[2] = { 15.0f, 10.0f };
float g_10203300[2] = { 30.0f, 20.0f };
float g_10203308[2] = { 8.0f, 3.0f };
float g_10203310[2] = { 10.0f, 5.0f };
float g_10203318[2] = { 0.414200008f, 0.414200008f };
float g_10203320[2] = { 2.41420007f, 2.41420007f };
float g_10203328[2] = { 0.392699987f, 0.333299994f };
float g_10203330[2] = { 0.5f, 0.300000012f };
float g_10203338[2] = { 2.0f, 2.0f };
float g_10203340 = 3.0f;
unsigned int g_1020334c[2] = { 3, 3 };
unsigned long g_10203354[2] = { 0x2b5e, 0x2b5e };
char *g_1020335c = (char *)"G\\Animals\\Papouch\\AAQ_papouch.BES";
char *g_10203360[1] = { (char *)"G\\Animals\\Papouch\\papouch vzletani.stg" };
char *g_10203364 = (char *)"G\\Animals\\Holub\\AAQ_holub.bes";
char *g_10203368[1] = { (char *)"G\\Animals\\Holub\\papouch vzletani.stg" };
int g_1020336c = 1;
int g_10203370 = 10;
int g_10203374 = 3;
int g_1020337c = 3;
int g_10203380 = 4;
float g_10203384 = 1.0f;
float g_10203388 = 1.0f;
float g_1020338c = 1.20000005f;
float g_10203390 = 0.899999976f;
float g_10203394 = 0.600000024f;
float g_10203398 = 0.600000024f;
float g_1020339c = 3.5999999f;
float g_102033a0 = 0.314150006f;
float g_102033a8 = 0.75f;
float g_102033ac = 1.0f;
float g_102033b0 = 5.0f;
float g_102033b4[8] = { 0.100000001f, 0.200000003f, 0.300000012f, 0.5f, 0.899999976f, 0.899999976f, 0.899999976f, 1.0f };
float g_102033d4 = 150.0f;
float g_102033d8 = 8.0f;
float g_102033dc = 1.0f;
float g_102033e0 = 0.899999976f;
float g_102033e4 = 0.899999976f;
float g_102033e8 = 1.0f;
float g_102033ec = 800.0f;
float g_102033f0 = 3.0f;
float g_102033f4 = 5.0f;
float g_102033f8 = 3.0f;
float g_102033fc = 7.0f;
float g_10203400 = 0.100000001f;
float g_10203404 = 0.800000012f;
char *g_10203408 = (char *)"G\\Animals\\Buffalo\\buffalo.bes";
char *g_1020340c[13] = {
  (char *)"G\\Animals\\Buffalo\\dychani.stg", (char *)"G\\Animals\\Buffalo\\ocaseni.stg", (char *)"G\\Animals\\Buffalo\\frkani.stg", (char *)"G\\Animals\\Buffalo\\paseni.stg", (char *)"G\\Animals\\Buffalo\\chuze1.stg", (char *)"G\\Animals\\Buffalo\\chuze2.stg", (char *)"G\\Animals\\Buffalo\\chuze3.stg", (char *)"G\\Animals\\Buffalo\\tocvpravo.stg", (char *)"G\\Animals\\Buffalo\\smrt.stg", (char *)"G\\Animals\\Buffalo\\rozbeh.stg", (char *)"G\\Animals\\Buffalo\\cval.stg", (char *)"G\\Animals\\Buffalo\\dobeh.stg",
  (char *)"G\\Animals\\Buffalo\\smrt2.stg",
};
unsigned int g_102039a0 = 1;
int g_102039a4 = -1431655766;
unsigned int g_102039a8 = 64;
float g_10204bac = 5.0f;
struct s_GAM_v2 g_10204bb0[9] = {
  { { 0, 0 } },
  { { 0xbf800000, 0xbf800000 } },
  { { 0xbf800000, 0 } },
  { { 0xbf800000, 0x3f800000 } },
  { { 0, 0xbf800000 } },
  { { 0, 0x3f800000 } },
  { { 0x3f800000, 0xbf800000 } },
  { { 0x3f800000, 0 } },
  { { 0x3f800000, 0x3f800000 } },
};
float g_10204bf8[8][2] = {
  { -1.0f, -1.0f },
  { -1.0f },
  { -1.0f, 1.0f },
  { 0.0f, -1.0f },
  { 0.0f, 1.0f },
  { 1.0f, -1.0f },
  { 1.0f },
  { 1.0f, 1.0f },
};
float g_10204c38[8] = { -0.875f, -0.625f, -0.375f, -0.125f, 0.125f, 0.375f, 0.625f, 0.875f };
struct s_GAM_splashTri g_10204c58[4] = {
  { { 0xbfdd70a4, 0xbf800000, 0x3fdd70a4, 0xbf800000, 0, 0x40000000 } },
  { { 0x3f800000, 0xbfdd70a4, 0x3f800000, 0x3fdd70a4, 0xc0000000, 0 } },
  { { 0x3fdd70a4, 0x3f800000, 0xbfdd70a4, 0x3f800000, 0, 0xc0000000 } },
  { { 0xbf800000, 0x3fdd70a4, 0xbf800000, 0xbfdd70a4, 0x40000000, 0 } },
};
char *g_102054b0[5] = { (char *)"TeamID", (char *)"QuantityID", (char *)"EnemiesID", (char *)"Weapon1ID", (char *)"Weapon2ID" };
struct s_GAM_rowDef g_102054c8[10] = {
  { { 0x1fe0, 2, 0 } },
  { { 0x1fe1, 2, 0 } },
  { { 0x1fe2, 2, 0 } },
  { { 0x1fe3, 1, 0 } },
  { { 0x1fe4, 1, 1 } },
  { { 0x1fe5, 1, 1 } },
  { { 0x1fe6, 1, 1 } },
  { { 0x1fe7, 1, 0 } },
  { { 0x1fe8, 1, 0 } },
  { { 0x1fe9, 3, 0 } },
};
struct s_GAM_rowDef g_10205540[7] = {
  { { 0x1ff4, 1, 0 } },
  { { 0x1ff5, 1, 0 } },
  { { 0x1ff6, 1, 0 } },
  { { 0x1ff7, 1, 0 } },
  { { 0x1ff8, 1, 0 } },
  { { 0x1ff9, 1, 0 } },
  { { 0x1ffa, 1, 0 } },
};
char *g_10205594[4] = { (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_us_easy.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_us_medium.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_us_hard.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_us_vietnam.tga" };
char *g_102055a4[4] = { (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_vc_easy.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_vc_medium.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_vc_hard.tga", (char *)"G\\TEXTURES\\GUI\\QUICKFIGHT\\m_vc_vietnam.tga" };
unsigned short g_10205964[26] = {
  37, 48, 52, 100, 46, 37, 48, 50, 100, 46, 37, 48,
  50, 100, 0, 0, 0x6341, 0x6974, 0x6176, 0x6574, 0, 0, 0x6441, 0x2d64,
  0x6e6f, 115,
};
char *g_10205998[12] = { (char *)"dev\\version\\pterodon", (char *)"dev\\version\\god", (char *)"dev\\version\\illusion", (char *)"dev\\version\\nvidia", (char *)"dev\\version\\ordernow", (char *)"dev\\version\\www", (char *)"http://www.pterodon.cz", (char *)"http://www.gatheringofdevelopers.com", (char *)"http://www.illusionsoftworks.com", (char *)"http://www.nvidia.com", (char *)"http://www.vietcong-game.com/us/shop.html", (char *)"http://www.vietcong-game.com" };
int g_102059c8[6] = { 36, 146, 0x100, 0x186, 0x2d8, 0x248 };
int g_102059e0[343] = {
  0x2a4, 0x2a4, 0x2a4, 0x2a4, 0x1f2, 0x2be, 0x70747468, 0x772f2f3a, 0x762e7777, 0x63746569, 0x2d676e6f, 0x656d6167,
  0x6d6f632e, 0, 0x70747468, 0x772f2f3a, 0x762e7777, 0x63746569, 0x2d676e6f, 0x656d6167, 0x6d6f632e, 0x2f73752f, 0x706f6873, 0x6d74682e,
  108, 0x70747468, 0x772f2f3a, 0x6e2e7777, 0x69646976, 0x6f632e61, 109, 0x70747468, 0x772f2f3a, 0x692e7777, 0x73756c6c, 0x736e6f69,
  0x7774666f, 0x736b726f, 0x6d6f632e, 0, 0x70747468, 0x772f2f3a, 0x672e7777, 0x65687461, 0x676e6972, 0x6564666f, 0x6f6c6576, 0x73726570,
  0x6d6f632e, 0, 0x70747468, 0x772f2f3a, 0x702e7777, 0x6f726574, 0x2e6e6f64, 0x7a63, 0x5c766564, 0x73726576, 0x5c6e6f69, 0x777777,
  0x5c766564, 0x73726576, 0x5c6e6f69, 0x6564726f, 0x776f6e72, 0, 0x5c766564, 0x73726576, 0x5c6e6f69, 0x6469766e, 0x6169, 0x5c766564,
  0x73726576, 0x5c6e6f69, 0x756c6c69, 0x6e6f6973, 0, 0x5c766564, 0x73726576, 0x5c6e6f69, 0x646f67, 0x5c766564, 0x73726576, 0x5c6e6f69,
  0x72657470, 0x6e6f646f, 0, 0x2a5c7325, 0x73252e, 0x5c646e53, 0x435353, 0x637373, 0x656d6147, 0x495547, 0x65545c47, 0x72757478,
  0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373, 0x75626c6c, 0x6e6f7474, 0x7263735f, 0x2e6c6c6f, 0x616774, 0x65545c47, 0x72757478, 0x475c7365,
  0x495c4955, 0x5f6e6f63, 0x6f726373, 0x75626c6c, 0x6e6f7474, 0x2e70755f, 0x616774, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63,
  0x6f726373, 0x75626c6c, 0x6e6f7474, 0x776f645f, 0x67742e6e, 97, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373,
  0x75626c6c, 0x6e6f7474, 0x6167742e, 0, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x64696c73, 0x6f6d5f65, 0x6167742e,
  0, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x64696c73, 0x67742e65, 97, 0x65545c47, 0x72757478, 0x475c7365,
  0x495c4955, 0x5f6e6f63, 0x6f726373, 0x725f6c6c, 0x6f6d5f67, 0x6167742e, 0, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63,
  0x6f726373, 0x725f6c6c, 0x67742e67, 97, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373, 0x6c5f6c6c, 0x6f6d5f66,
  0x6167742e, 0, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373, 0x6c5f6c6c, 0x67742e66, 97, 0x65545c47,
  0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373, 0x645f6c6c, 0x6f6d5f6e, 0x6167742e, 0, 0x65545c47, 0x72757478, 0x475c7365,
  0x495c4955, 0x5f6e6f63, 0x6f726373, 0x645f6c6c, 0x67742e6e, 97, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373,
  0x755f6c6c, 0x6f6d5f70, 0x6167742e, 0, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x6f726373, 0x755f6c6c, 0x67742e70,
  97, 0x65545c47, 0x72757478, 0x475c7365, 0x495c4955, 0x5f6e6f63, 0x626d6f63, 0x6f6d5f6f, 0x6167742e, 0, 0x65545c47, 0x72757478,
  0x475c7365, 0x495c4955, 0x5f6e6f63, 0x626d6f63, 0x67742e6f, 97, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861,
  0x2e373261, 0x746e66, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e373161, 0x746e66, 0x45545c47, 0x52555458,
  0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e313161, 0x746e66, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861,
  0x2e333261, 0x746e66, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e353161, 0x746e66, 0x45545c47, 0x52555458,
  0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e393061, 0x746e66, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861,
  0x2e313261, 0x746e66, 0x45545c47, 0x52555458, 0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e343161, 0x746e66, 0x45545c47, 0x52555458,
  0x675c5345, 0x465c6975, 0x745c746e, 0x6d6f6861, 0x2e383061, 0x746e66, 0x65545c47, 0x72757478, 0x475c7365, 0x6d5c4955, 0x5f756e65, 0x74746f62,
  0x6d6f, 0x65545c47, 0x72757478, 0x475c7365, 0x6d5c4955, 0x5f756e65, 0x706f74, 0x625f7325, 0x73252e, 0x252e7325, 115, 0x616774,
  0x5c564544, 0x53524556, 0x5c4e4f49, 0x706d6166, 0x6f6d6564, 0x67706a2e,
};
unsigned short g_10205f3c[50] = {
  32, 32, 37, 115, 32, 40, 118, 101, 114, 46, 32, 37,
  100, 46, 37, 48, 50, 100, 41, 0, 0x7245, 0x6f72, 0x2072, 0x6f6c,
  0x6461, 0x6e69, 0x2067, 0x6564, 0x6966, 0x696e, 0x6974, 0x6e6f, 0x6620, 0x6c69, 101, 0,
  0x5c47, 0x6554, 0x7478, 0x7275, 0x7365, 0x475c, 0x4955, 0x6d5c, 0x6e65, 0x5f75, 0x696d, 0x6464,
  0x656c,
};
struct s_GAM_conCmd g_10205fa0[188] = {
  { { (int)"[FONT]", 0x10000 } },
  { { (int)"FontTitle", 0x1000a } },
  { { (int)"FontHelp", 0x1000b } },
  { { (int)"FontItem", 0x1000c } },
  { { (int)"[MENU]", 0x20000 } },
  { { (int)"ID_Root", 0x20001 } },
  { { (int)"ID_SinglePlayer", 0x20002 } },
  { { (int)"ID_ReturnToGame", 0x21f00 } },
  { { (int)"ID_Continue", 0x20030 } },
  { { (int)"ID_NewCampaign", 0x20003 } },
  { { (int)"ID_Diff_Easy", 0x2ff00 } },
  { { (int)"ID_Diff_Normal", 0x2ff01 } },
  { { (int)"ID_Diff_Hard", 0x2ff02 } },
  { { (int)"ID_Diff_Hell", 0x2ff03 } },
  { { (int)"ID_Tutorial", 0x20004 } },
  { { (int)"ID_PlaySingle", 0x20005 } },
  { { (int)"ID_PlayQuick", 0x2000b } },
  { { (int)"ID_Load", 0x20006 } },
  { { (int)"ID_Multiplayer", 0x20007 } },
  { { (int)"ID_CustomGame", 0x20008 } },
  { { (int)"ID_Editor", 0x20009 } },
  { { (int)"ID_Encyclopedia", 0x2000a } },
  { { (int)"ID_Credits", 0x20031 } },
  { { (int)"ID_Quit", 0x2000d } },
  { { (int)"ID_QuitYes", 0x2000e } },
  { { (int)"ID_QuitNo", 0x2000f } },
  { { (int)"ID_Back", 0x20010 } },
  { { (int)"ID_Lan", 0x20020 } },
  { { (int)"ID_Internet", 0x20021 } },
  { { (int)"ID_DirectIP", 0x20022 } },
  { { (int)"ID_Player", 0x20023 } },
  { { (int)"ID_Options", 0x20025 } },
  { { (int)"ID_Options_General", 0x20026 } },
  { { (int)"ID_Options_Video", 0x20027 } },
  { { (int)"ID_Options_Audio", 0x20028 } },
  { { (int)"ID_Options_Controls", 0x20029 } },
  { { (int)"ID_Level1", 0x2f001 } },
  { { (int)"ID_Level2", 0x2f002 } },
  { { (int)"ID_Level3", 0x2f003 } },
  { { (int)"ID_Level4", 0x2f004 } },
  { { (int)"ID_Level5", 0x2f005 } },
  { { (int)"ID_Level6", 0x2f006 } },
  { { (int)"ID_Level7", 0x2f007 } },
  { { (int)"ID_Level8", 0x2f008 } },
  { { (int)"ID_Level9", 0x2f009 } },
  { { (int)"ID_Level10", 0x2f00a } },
  { { (int)"ID_Test1", 0x2fff1 } },
  { { (int)"ID_Test2", 0x2fff2 } },
  { { (int)"ID_Test3", 0x2fff3 } },
  { { (int)"ID_Test4", 0x2fff4 } },
  { { (int)"ID_Test5", 0x2fff5 } },
  { { (int)"ID_Test6", 0x2fff6 } },
  { { (int)"ID_Test7", 0x2fff7 } },
  { { (int)"ID_Test8", 0x2fff8 } },
  { { (int)"ID_Test9", 0x2fff9 } },
  { { (int)"ID_UnknownItem", 0x20fff } },
  { { (int)"Pos_X_Menu", 0x21000 } },
  { { (int)"Pos_Y_Menu", 0x22000 } },
  { { (int)"Pos_X_Item", 0x23000 } },
  { { (int)"Pos_Y_Item", 0x24000 } },
  { { (int)"Pos_X_Help", 0x25000 } },
  { { (int)"Pos_Y_Help", 0x26000 } },
  { { (int)"Dist_Y_Item", 0x27000 } },
  { { (int)"BackButtonPosY", 0x28000 } },
  { { (int)"Menu_speed", 0x29000 } },
  { { (int)"[SOUND]", 0x30000 } },
  { { (int)"Sound", 0x30001 } },
  { { 0, 0 } },
  { { 0x6e756f53, 0x64 } },
  { { 0x554f535b, 0x5d444e } },
  { { 0x756e654d, 0x6570735f } },
  { { 0x6465, 0x6b636142 } },
  { { 0x74747542, 0x6f506e6f } },
  { { 0x5973, 0x74736944 } },
  { { 0x495f595f, 0x6d6574 } },
  { { 0x5f736f50, 0x65485f59 } },
  { { 0x706c, 0x5f736f50 } },
  { { 0x65485f58, 0x706c } },
  { { 0x5f736f50, 0x74495f59 } },
  { { 0x6d65, 0x5f736f50 } },
  { { 0x74495f58, 0x6d65 } },
  { { 0x5f736f50, 0x654d5f59 } },
  { { 0x756e, 0x5f736f50 } },
  { { 0x654d5f58, 0x756e } },
  { { 0x555f4449, 0x6f6e6b6e } },
  { { 0x74496e77, 0x6d65 } },
  { { 0x545f4449, 0x39747365 } },
  { { 0, 0x545f4449 } },
  { { 0x38747365, 0 } },
  { { 0x545f4449, 0x37747365 } },
  { { 0, 0x545f4449 } },
  { { 0x36747365, 0 } },
  { { 0x545f4449, 0x35747365 } },
  { { 0, 0x545f4449 } },
  { { 0x34747365, 0 } },
  { { 0x545f4449, 0x33747365 } },
  { { 0, 0x545f4449 } },
  { { 0x32747365, 0 } },
  { { 0x545f4449, 0x31747365 } },
  { { 0, 0x4c5f4449 } },
  { { 0x6c657665, 0x3031 } },
  { { 0x4c5f4449, 0x6c657665 } },
  { { 0x39, 0x4c5f4449 } },
  { { 0x6c657665, 0x38 } },
  { { 0x4c5f4449, 0x6c657665 } },
  { { 0x37, 0x4c5f4449 } },
  { { 0x6c657665, 0x36 } },
  { { 0x4c5f4449, 0x6c657665 } },
  { { 0x35, 0x4c5f4449 } },
  { { 0x6c657665, 0x34 } },
  { { 0x4c5f4449, 0x6c657665 } },
  { { 0x33, 0x4c5f4449 } },
  { { 0x6c657665, 0x32 } },
  { { 0x4c5f4449, 0x6c657665 } },
  { { 0x31, 0x4f5f4449 } },
  { { 0x6f697470, 0x435f736e } },
  { { 0x72746e6f, 0x736c6f } },
  { { 0x4f5f4449, 0x6f697470 } },
  { { 0x415f736e, 0x6f696475 } },
  { { 0, 0x4f5f4449 } },
  { { 0x6f697470, 0x565f736e } },
  { { 0x6f656469, 0 } },
  { { 0x4f5f4449, 0x6f697470 } },
  { { 0x475f736e, 0x72656e65 } },
  { { 0x6c61, 0x4f5f4449 } },
  { { 0x6f697470, 0x736e } },
  { { 0x505f4449, 0x6579616c } },
  { { 0x72, 0x445f4449 } },
  { { 0x63657269, 0x504974 } },
  { { 0x495f4449, 0x7265746e } },
  { { 0x74656e, 0x4c5f4449 } },
  { { 0x6e61, 0x425f4449 } },
  { { 0x6b6361, 0x515f4449 } },
  { { 0x4e746975, 0x6f } },
  { { 0x515f4449, 0x59746975 } },
  { { 0x7365, 0x515f4449 } },
  { { 0x746975, 0x435f4449 } },
  { { 0x69646572, 0x7374 } },
  { { 0x455f4449, 0x6379636e } },
  { { 0x65706f6c, 0x616964 } },
  { { 0x455f4449, 0x6f746964 } },
  { { 0x72, 0x435f4449 } },
  { { 0x6f747375, 0x6d61476d } },
  { { 0x65, 0x4d5f4449 } },
  { { 0x69746c75, 0x79616c70 } },
  { { 0x7265, 0x4c5f4449 } },
  { { 0x64616f, 0x505f4449 } },
  { { 0x5179616c, 0x6b636975 } },
  { { 0, 0x505f4449 } },
  { { 0x5379616c, 0x6c676e69 } },
  { { 0x65, 0x545f4449 } },
  { { 0x726f7475, 0x6c6169 } },
  { { 0x445f4449, 0x5f666669 } },
  { { 0x6c6c6548, 0 } },
  { { 0x445f4449, 0x5f666669 } },
  { { 0x64726148, 0 } },
  { { 0x445f4449, 0x5f666669 } },
  { { 0x6d726f4e, 0x6c61 } },
  { { 0x445f4449, 0x5f666669 } },
  { { 0x79736145, 0 } },
  { { 0x4e5f4449, 0x61437765 } },
  { { 0x6961706d, 0x6e67 } },
  { { 0x435f4449, 0x69746e6f } },
  { { 0x65756e, 0x525f4449 } },
  { { 0x72757465, 0x476f546e } },
  { { 0x656d61, 0x535f4449 } },
  { { 0x6c676e69, 0x616c5065 } },
  { { 0x726579, 0x525f4449 } },
  { { 0x746f6f, 0x4e454d5b } },
  { { 0x5d55, 0x746e6f46 } },
  { { 0x6d657449, 0 } },
  { { 0x746e6f46, 0x706c6548 } },
  { { 0, 0x746e6f46 } },
  { { 0x6c746954, 0x65 } },
  { { 0x4e4f465b, 0x5d54 } },
  { { 0x5c494e49, 0x756e654d } },
  { { 0x6e656d5c, 0x78742e75 } },
  { { 0x74, 0x5c494e49 } },
  { { 0x756e654d, 0x6e656d5c } },
  { { 0x742e6775, 0x7478 } },
  { { 0x5f4d4f43, 0x5f495547 } },
  { { 0x74696e49, 0x203a2928 } },
  { { 0x6e6b6e75, 0x206e776f } },
  { { 0x69746361, 0x216e6f } },
  { { 0x65545c47, 0x72757478 } },
  { { 0x475c7365, 0x6d5c4955 } },
  { { 0x5f756e65, 0x6464696d } },
  { { 0x742e656c, 0x6167 } },
};
int g_10206580 = 3;
int g_10206584[4] = { 0x177a, 0x177b, 0x177c, 0x177e };
int g_10206594[5] = { (int)"@70", (int)"@30", (int)"COOP", (int)"00/00", 0x177a };
int g_102065b8[6] = { (int)"@70", (int)"@30", (int)"COOP", (int)"0000", (int)"00/00" };
struct s_GAM_optDef g_102065d0[38] = {
  { { (int)"Friendly fire", 0, 0, 1, 1, 0 } },
};
int g_10206960[11] = { 0x1838, 0, 0, 0, 0x18d8, 0, 0, 0, 0x18d9 };
struct s_GAM_setDef g_102069c8[8] = {
  { { 0x18f2, 0x18f3, 1, 0x24, 2, (int)d_1020699c } },
  { { 0x18f4, 0x18f5, 1, 0x25, 2, (int)d_1020699c } },
  { { 0x18e9, 0x18ea, 1, 0x23, 3, (int)d_102069ac } },
  { { 0x18da, 0x18db, 1, 0x1e, 2, (int)d_1020698c } },
  { { 0x18dc, 0x18dd, 1, 0x1f, 2, (int)d_1020698c } },
  { { 0x18de, 0x18df, 2, 0x20, 0, 0 } },
  { { 0x18e0, 0x18e1, 1, 0x21, 2, (int)d_1020698c } },
  { { 0x18e2, 0x18e3, 2, 0x22, 0, 0 } },
};
int g_10206bb0[20] = {
  0x183d, 0, 0, 0x183e, 0, 0x183f, 0, 0, 0, 0, 0, 0,
  0x1864, 0, 0x18e4, 0, 0, 0x18eb,
};
struct s_GAM_optDef g_10206c00[96] = {
  { { 0x1867, 0x187b, 1, 8, 4, (int)d_10206a88 } },
  { { 0x1857, 0x186b, 1, 9, 4, (int)d_10206aa8 } },
  { { 0x1858, 0x186c, 1, 0xa, 4, (int)d_10206ac8 } },
  { { 0x1859, 0x186d, 1, 0xb, 1, (int)d_10206b20 } },
  { { 0x185a, 0x186e, 1, 0xc, 7, (int)d_10206ae8 } },
  { { 0x185b, 0x186f, 1, 0xd, 7, (int)d_10206ae8 } },
  { { 0x185c, 0x1870, 1, 0xe, 7, (int)d_10206ae8 } },
  { { 0x185d, 0x1871, 1, 0xf, 7, (int)d_10206ae8 } },
  { { 0x185e, 0x1872, 1, 0x10, 7, (int)d_10206ae8 } },
  { { 0x1866, 0x187a, 1, 0x11, 6, (int)d_10206b28 } },
  { { 0x18e5, 0x18e6, 1, 0x12, 6, (int)d_10206b58 } },
  { { 0x18e7, 0x18e8, 1, 0x13, 5, (int)d_10206b88 } },
  { { 0x18e7, 0x18e8, 1, 0x14, 5, (int)d_10206b88 } },
  { { 0x65697246, 0x796c646e, 0x72696620, 0x65, 0x30303030, 0 } },
  { { 0x302f3030, 0x30, 0x504f4f43, 0, 0x303340, 0x303740 } },
  { { 0x25206425, 0x3a643230, 0x64323025, 0x3230253a, 0x30253a64, 0x20206433 } },
  { { 0xa7325, 0x746c754d, 0x616c7069, 0x726579, 0x2e, 0x53524556 } },
  { { 0x4e4f49, 0x3d, 0x65726854, 0x65206461, 0x6465646e, 0 } },
  { { 0x61647055, 0x6c206574, 0x20747361, 0x63656863, 0x6b, 0x61647055 } },
  { { 0x64206574, 0x72637365, 0x69747069, 0x6e6f, 0x61647055, 0x76206574 } },
  { { 0x69737265, 0x64206e6f, 0x6c6e776f, 0x6564616f, 0x64, 0x5c676643 } },
  { { 0x63736564, 0x74706972, 0x2e6e6f69, 0x706d74, 0x5c676643, 0x73726576 } },
  { { 0x2e6e6f69, 0x706d74, 0x2e777777, 0x72657470, 0x6e6f646f, 0x7a632e } },
  { { 0x6c6e4f2f, 0x55656e69, 0x74616470, 0x562f7365, 0x63746569, 0x2f676e6f } },
  { { 0x6c6c7546, 0x2e73252f, 0x747874, 0x6c6e4f2f, 0x55656e69, 0x74616470 } },
  { { 0x562f7365, 0x63746569, 0x2f676e6f, 0x6c6c7546, 0x7265762f, 0x6e6f6973 } },
  { { 0x7478742e, 0, 0x6c6e4f2f, 0x55656e69, 0x74616470, 0x562f7365 } },
  { { 0x63746569, 0x2f676e6f, 0x6544504d, 0x252f6f6d, 0x78742e73, 0x74 } },
  { { 0x6c6e4f2f, 0x55656e69, 0x74616470, 0x562f7365, 0x63746569, 0x2f676e6f } },
  { { 0x6544504d, 0x762f6f6d, 0x69737265, 0x742e6e6f, 0x7478, 0x2c09200d } },
  { { 0, 0x4c5f4d4d, 0x4d64616f, 0x69467061, 0x6c20656c, 0x20656e69 } },
  { { 0x203a6425, 0x7325, 0x6d206f4e, 0x69737369, 0x64206e6f, 0x6e696665 } },
  { { 0x6465, 0x65746e49, 0x6c616e72, 0x72726520, 0x202c726f, 0x746e6f63 } },
  { { 0x20746361, 0x7664654d, 0x6465, 0x75736e75, 0x726f7070, 0x20646574 } },
  { { 0x6d6d6f63, 0x20646e61, 0x22732522, 0, 0x22732522, 0x20736920 } },
  { { 0x20746f6e, 0x6e61656d, 0x66676e69, 0x6e206c75, 0x65626d75, 0x666f2072 } },
  { { 0x616c7020, 0x73726579, 0, 0x22732522, 0x20736920, 0x20746f6e } },
  { { 0x696c6176, 0x6e692064, 0x65676574, 0x756e2072, 0x7265626d, 0 } },
  { { 0x78656e55, 0x74636570, 0x63206465, 0x746e756f, 0x20666f20, 0x61726170 } },
  { { 0x6574656d, 0x7372, 0x22732522, 0x20736920, 0x20746f6e, 0x696c6176 } },
  { { 0x69742064, 0x7620656d, 0x65756c61, 0, 0x61666544, 0x54746c75 } },
  { { 0x20656d69, 0x6e207369, 0x6920746f, 0x6172206e, 0x2065676e, 0x4d20666f } },
  { { 0x69546e69, 0x6120656d, 0x4d20646e, 0x69547861, 0x656d, 0x6c697542 } },
  { { 0x20444964, 0x65726c61, 0x20796461, 0x69666564, 0x64656e, 0x46464243 } },
  { { 0x4e656c69, 0x20656d61, 0x65726c61, 0x20796461, 0x69666564, 0x64656e } },
  { { 0x69726353, 0x66207470, 0x20656c69, 0x73656f64, 0x2074276e, 0x73697865 } },
  { { 0x25282074, 0x2973, 0x656c6946, 0x20666f20, 0x74696e69, 0x696c6169 } },
  { { 0x6974617a, 0x73206e6f, 0x70697263, 0x6c612074, 0x64616572, 0x65642079 } },
  { { 0x656e6966, 0x64, 0x6e656353, 0x69662065, 0x6420656c, 0x6e73656f } },
  { { 0x65207427, 0x74736978, 0x73252820, 0x29, 0x6e656353, 0x69662065 } },
  { { 0x6120656c, 0x6165726c, 0x64207964, 0x6e696665, 0x6465, 0x22732522 } },
  { { 0x20736920, 0x20746f6e, 0x72726f63, 0x20746365, 0x69727473, 0x6920676e } },
  { { 0x7865646e, 0, 0x6e6e6143, 0x7420746f, 0x736e6172, 0x6574616c } },
  { { 0x78657420, 0x6e692074, 0x20786564, 0x746f6e28, 0x206e6120, 0x65746e69 } },
  { { 0x20726567, 0x626d756e, 0x20297265, 0x22732522, 0, 0x65726f4d } },
  { { 0x72617020, 0x74656d61, 0x20737265, 0x65707865, 0x64657463, 0 } },
  { { 0x63736544, 0x74706972, 0x206e6f69, 0x74786574, 0x726c6120, 0x79646165 } },
  { { 0x66656420, 0x64656e69, 0, 0x6e6f7257, 0x6f632067, 0x6e616d6d } },
  { { 0x726f2064, 0x6d6f6320, 0x646e616d, 0x6e616320, 0x20656220, 0x63616c70 } },
  { { 0x61206465, 0x72657466, 0x494d2220, 0x4f495353, 0x6320224e, 0x616d6d6f } },
  { { 0x6f20646e, 0x796c6e, 0x65726353, 0x68736e65, 0x6620746f, 0x20656c69 } },
  { { 0x73656f64, 0x2074276e, 0x73697865, 0x25282074, 0x2973, 0x65726353 } },
  { { 0x68736e65, 0x6620746f, 0x20656c69, 0x65726c61, 0x20796461, 0x69666564 } },
  { { 0x64656e, 0x2070614d, 0x656d616e, 0x726c6120, 0x79646165, 0x66656420 } },
  { { 0x64656e69, 0, 0x20746f6e, 0x756f6e65, 0x70206867, 0x6d617261 } },
  { { 0x72657465, 0x73, 0x22732522, 0x746f6e20, 0x63206120, 0x616d6d6f } },
  { { 0x646e, 0x59414c50, 0x535245, 0x4e494f50, 0x5354, 0x47415246 } },
  { { 0x53, 0x454d4954, 0, 0x4c495542, 0x444944, 0x4e464243 } },
  { { 0x454d41, 0x49524353, 0x5450, 0x4e454353, 0x45, 0x43534544 } },
  { { 0, 0x5353494d, 0x4e4f49, 0x45524353, 0x48534e45, 0x544f } },
  { { 0x50414d, 0x2222, 0x746d6556, 0x69732065, 0x766f6e20, 0x61642079 } },
  { { 0x28206174, 0x5c696e69, 0x746c756d, 0x616c7069, 0x5c726579, 0x7370616d } },
  { { 0x29, 0x78742e2a, 0x33, 0x6f73624f, 0x6574656c, 0x726f6620 } },
  { { 0x2074616d, 0x7020666f, 0x6579616c, 0x63612072, 0x73736563, 0x6569726f } },
  { { 0x69662073, 0x202e656c, 0x20746547, 0x2077656e, 0x61746164, 0x21 } },
  { { 0x5f57454e, 0x434341, 0x20505145, 0x656c6966, 0x656d616e, 0x726c6120 } },
  { { 0x79646165, 0x66656420, 0x64656e69, 0, 0x22732522, 0x20736920 } },
  { { 0x20746f6e, 0x69206e61, 0x6765746e, 0x6e207265, 0x65626d75, 0x72 } },
  { { 0x20534542, 0x656c6966, 0x656d616e, 0x726c6120, 0x79646165, 0x66656420 } },
  { { 0x64656e69, 0, 0x69206f4e, 0x206d6574, 0x61657263, 0x646574 } },
  { { 0x6e6b6e75, 0x206e776f, 0x61726170, 0x6574656d, 0x25222072, 0x2273 } },
  { { 0x20746f4e, 0x756f6e65, 0x70206867, 0x6d617261, 0x72657465, 0x202f2073 } },
  { { 0x6e6f7277, 0x6f632067, 0x6e616d6d, 0x64, 0x4c5f4d4d, 0x4164616f } },
  { { 0x73656363, 0x69726f73, 0x6c207365, 0x20656e69, 0x203a6425, 0x7325 } },
  { { 0x65746e49, 0x6c616e72, 0x72726520, 0x202e726f, 0x6c6c6143, 0x64654d20 } },
  { { 0x646576, 0x5f57454e, 0x504143, 0x5f57454e, 0x59444f42, 0 } },
  { { 0x505145, 0x4356, 0x5355, 0x45444953, 0, 0x5c696e49 } },
  { { 0x746c754d, 0x616c7069, 0x5c726579, 0x79616c50, 0x415c7265, 0x73656363 } },
  { { 0x69726f73, 0x645c7365, 0x75616665, 0x742e746c, 0x7478, 0x61726150 } },
  { { 0x6574656d, 0x696d2072, 0x6e697373, 0x67, 0x656d6147, 0x656d614e } },
  { { 0, 0x4d5f6321, 0x614d5f4d, 0x3a3a6e69, 0x69746341, 0x69576576 } },
  { { 0x776f646e, 0x6e55203a, 0x776f6e6b, 0x4449206e, 0x20666f20, 0x646e6977 } },
  { { 0x776f, 0x4d4d5f63, 0x69614d5f, 0x413a3a6e, 0x76697463, 0x6e695765 } },
  { { 0x3a776f64, 0x6d614720, 0x79705365, 0, 0x4d4d5f63, 0x69614d5f } },
  { { 0x413a3a6e, 0x76697463, 0x6e695765, 0x3a776f64, 0x6c504420, 0x387961 } },
  { { 0x4d4d5f63, 0x7265535f, 0x4c726576, 0x32747369, 0x5f633a3a, 0x535f4d4d } },
};
unsigned short g_10207510[8] = { 37, 115, 58, 32, 37, 100 };
extern unsigned short const g_10207520[1378] = {
  37, 115, 58, 32, 37, 100, 46, 37, 48, 50, 100, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5f63, 0x4d4d, 0x535f,
  0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x2928, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x637e, 0x4d5f, 0x5f4d, 0x6553, 0x7672, 0x7265, 0x694c,
  0x7473, 0x2832, 0x2029, 0x2323, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x637e, 0x4d5f, 0x5f4d, 0x6553, 0x7672, 0x7265, 0x694c, 0x7473, 0x2832,
  41, 0, 0x6167, 0x656d, 0x7974, 0x6570, 0, 0, 0x616d, 0x6e70, 0x6d61, 101,
  0x616d, 0x7078, 0x616c, 0x6579, 0x7372, 0, 0x756e, 0x706d, 0x616c, 0x6579, 0x7372, 0,
  0x6976, 0x7465, 0x616e, 109, 0x6564, 0x6964, 99, 0, 0x6170, 0x7373, 0x6f77, 0x6472,
  0, 0, 0x6968, 0x6564, 0x7069, 0, 48, 0, 0x6f76, 0x6369, 101, 0,
  0x6268, 0x6576, 114, 0, 0x7675, 0x7265, 0, 0, 0x6167, 0x656d, 0x6576, 114,
  0x6f68, 0x7473, 0x6f70, 0x7472, 0, 0, 0x6f68, 0x7473, 0x616e, 0x656d, 0, 0,
  0x3f3f, 0, 0x5547, 0x5f49, 0x6154, 0x6c62, 0x2065, 0x202d, 0x6553, 0x656c, 0x7463, 0x6f69,
  0x206e, 0x7265, 0x6f72, 114, 0x6e49, 0x6564, 0x3a78, 0x2520, 0x2c64, 0x2020, 0x654c, 0x7466,
  0x203a, 0x6425, 0x202c, 0x5420, 0x706f, 0x203a, 0x6425, 0x202c, 0x5720, 0x6469, 0x6874, 0x203a,
  0x6425, 0x202c, 0x4820, 0x6965, 0x6867, 0x2074, 0x6425, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x697e, 0x6552, 0x6163, 0x636c, 0x6f43, 0x726f, 0x6964,
  0x616e, 0x6574, 0x2873, 0x2029, 0x2323, 0, 0x5c47, 0x4554, 0x5458, 0x5255, 0x5345, 0x675c,
  0x6975, 0x535c, 0x7265, 0x6576, 0x4c72, 0x7369, 0x5c74, 0x7268, 0x6461, 0x6162, 0x3831, 0x742e,
  0x6167, 0, 0x5c47, 0x4554, 0x5458, 0x5255, 0x5345, 0x675c, 0x6975, 0x535c, 0x7265, 0x6576,
  0x4c72, 0x7369, 0x5c74, 0x6e6f, 0x696c, 0x656e, 0x3831, 0x742e, 0x6167, 0, 0x5c47, 0x4554,
  0x5458, 0x5255, 0x5345, 0x675c, 0x6975, 0x535c, 0x7265, 0x6576, 0x4c72, 0x7369, 0x5c74, 0x6170,
  0x7373, 0x3831, 0x742e, 0x6167, 0, 0, 0x5c47, 0x4554, 0x5458, 0x5255, 0x5345, 0x675c,
  0x6975, 0x535c, 0x7265, 0x6576, 0x4c72, 0x7369, 0x5c74, 0x6564, 0x3164, 0x2e38, 0x6774, 97,
  0x5c47, 0x4554, 0x5458, 0x5255, 0x5345, 0x675c, 0x6975, 0x535c, 0x7265, 0x6576, 0x4c72, 0x7369,
  0x5c74, 0x6976, 0x7465, 0x3831, 0x742e, 0x6167, 0, 0, 0x5c47, 0x6554, 0x7478, 0x7275,
  0x7365, 0x475c, 0x4955, 0x675c, 0x6d61, 0x7365, 0x7970, 0x6c5f, 0x676f, 0x2e6f, 0x6774, 97,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x697e, 0x6552, 0x6163,
  0x636c, 0x6f43, 0x726f, 0x6964, 0x616e, 0x6574, 0x2873, 41, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029,
  0x2323, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369,
  0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x342a, 0x3130, 0, 0, 0x5f63, 0x4d4d,
  0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761,
  0x2865, 0x2029, 0x342a, 0x3030, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x332a, 0x3130,
  0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369,
  0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x332a, 0x3030, 0, 0, 0x5f63, 0x4d4d,
  0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761,
  0x2865, 0x2029, 0x322a, 0x3230, 0, 0, 0x3030, 0x3a30, 0x3030, 0, 0x3030, 0x303a,
  0x3a30, 0x3030, 0x3030, 0, 0x3030, 0x2e30, 0x3030, 0x2e30, 0x3030, 0x2e30, 0x3030, 0x3a30,
  0x3030, 0x3030, 48, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274,
  0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x322a, 0x3130, 0, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374,
  0x5068, 0x6761, 0x2865, 0x2029, 0x322a, 0x3030, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029,
  0x312a, 0x3230, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274,
  0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x312a, 0x3130, 0, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374,
  0x5068, 0x6761, 0x2865, 0x2029, 0x312a, 0x3030, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029,
  0x352a, 0, 0x6874, 0x7369, 0x3e2d, 0x6370, 0x3150, 0x6843, 0x6365, 0x466b, 0x6c69, 0x6574,
  0x2072, 0x203d, 0x7830, 0x3025, 0x7838, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x342a, 0,
  0x614d, 0x6279, 0x2065, 0x6e69, 0x6f20, 0x6874, 0x7265, 0x7620, 0x7265, 0x6973, 0x6e6f, 0x202c,
  0x6f73, 0x7272, 0x2079, 0x2d3a, 41, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x332a, 0,
  0x6321, 0x4d5f, 0x5f4d, 0x6553, 0x7672, 0x7265, 0x694c, 0x7473, 0x3a32, 0x693a, 0x7753, 0x7469,
  0x6863, 0x6150, 0x6567, 0x2d20, 0x4920, 0x696e, 0x4374, 0x6e6f, 0x656e, 0x7463, 0x6f69, 0x286e,
  0x2029, 0x6166, 0x6c69, 0x6465, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2065, 0x202d, 0x6e55, 0x6e6b,
  0x776f, 0x206e, 0x654e, 0x7774, 0x726f, 0x546b, 0x7079, 101, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029,
  0x322a, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369,
  0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 0x2029, 0x312a, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5369, 0x6977, 0x6374, 0x5068, 0x6761, 0x2865, 41,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f,
  0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x2323, 0, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f,
  0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6843, 0x6365,
  0x426b, 0x786f, 0x7365, 0x6320, 0x6d6f, 0x6c70, 0x7465, 0x6465, 0, 0, 0x5f63, 0x4d4d,
  0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69,
  0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6f4e, 0x6150, 0x7373, 0x6f77,
  0x6472, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069,
  0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d,
  0x6946, 0x746c, 0x7265, 0x6556, 0x7372, 0x6f69, 110, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372,
  0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6946, 0x746c, 0x7265, 0x6956, 0x7465, 0x616e,
  0x4d6d, 0x646f, 101, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274,
  0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873,
  0x2029, 0x202d, 0x6946, 0x746c, 0x7265, 0x6146, 0x6f76, 0x7275, 0x7469, 0x7365, 0, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f,
  0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6946, 0x746c,
  0x7265, 0x6553, 0x7672, 0x7265, 0x7546, 0x6c6c, 0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265,
  0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372,
  0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6946, 0x746c, 0x7265, 0x6544, 0x6964, 0x6163,
  0x6574, 100, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069,
  0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d,
  0x5069, 0x5331, 0x6f68, 0x4677, 0x6c69, 0x6574, 0x7372, 0x6944, 0x6c61, 0x676f, 0x2928, 0,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f,
  0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6946, 0x746c,
  0x7265, 0x6e45, 0x6261, 0x656c, 100, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72,
  0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974,
  0x676e, 0x2873, 0x2029, 0x202d, 0x6e69, 0x6176, 0x696c, 0x2064, 0x6572, 0x6967, 0x7473, 0x7972,
  0, 0, 0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069,
  0x4c31, 0x616f, 0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d,
  0x4d4d, 0x535f, 0x324c, 0x525f, 0x4745, 0x465f, 0x4147, 0x454d, 0x4f4d, 0x4544, 0x2820, 0x6425,
  41, 0, 0x6946, 0x746c, 0x7265, 0x4720, 0x6d61, 0x4d65, 0x646f, 101, 0x6f53, 0x7472,
  0x6420, 0x7269, 0x6365, 0x6974, 0x6e6f, 0x4c20, 0x4e41, 0, 0x6f53, 0x7472, 0x6320, 0x6c6f,
  0x6d75, 0x206e, 0x414c, 78, 0x6f53, 0x7472, 0x6420, 0x7269, 0x6365, 0x6974, 0x6e6f, 0x4920,
  0x454e, 84, 0x6f53, 0x7472, 0x6320, 0x6c6f, 0x6d75, 0x206e, 0x4e49, 0x5445, 0, 0,
  0x6946, 0x746c, 0x7265, 0x5620, 0x696f, 0x6563, 0x6320, 0x6168, 116, 0, 0x6946, 0x746c,
  0x7265, 0x4820, 0x6172, 0x6264, 97, 0, 0x6946, 0x746c, 0x7265, 0x4e20, 0x506f, 0x7361,
  0x7773, 0x726f, 100, 0, 0x6946, 0x746c, 0x7265, 0x5620, 0x7265, 0x6973, 0x6e6f, 0,
  0x6946, 0x746c, 0x7265, 0x5620, 0x6569, 0x6e74, 0x6d61, 0x6f4d, 0x6564, 0, 0x6946, 0x746c,
  0x7265, 0x4620, 0x7661, 0x756f, 0x6972, 0x6574, 115, 0, 0x6946, 0x746c, 0x7265, 0x5320,
  0x7265, 0x6576, 0x4672, 0x6c75, 108, 0, 0x6946, 0x746c, 0x7265, 0x4420, 0x6465, 0x6369,
  0x7461, 0x6465, 0, 0, 0x6946, 0x746c, 0x7265, 0x5020, 0x6e69, 103, 0x6946, 0x746c,
  0x7265, 0x5020, 0x616c, 0x6579, 0x7372, 0, 0x7355, 0x2065, 0x6966, 0x746c, 0x7265, 115,
  0x5f63, 0x4d4d, 0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f,
  0x4664, 0x6c69, 0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 0x2029, 0x202d, 0x6f6c, 0x6461,
  0x6e69, 0x2067, 0x7266, 0x6d6f, 0x7220, 0x6765, 0x7369, 0x7274, 121, 0, 0x5f63, 0x4d4d,
  0x535f, 0x7265, 0x6576, 0x4c72, 0x7369, 0x3274, 0x3a3a, 0x5069, 0x4c31, 0x616f, 0x4664, 0x6c69,
  0x6574, 0x5372, 0x7465, 0x6974, 0x676e, 0x2873, 41, 0, 0x6425, 0x252e, 0x2e64, 0x6425,
  0x252e, 100, 0x6643, 0x5c67, 0x7470, 0x2e66, 0x6663, 103, 0x6643, 0x5c67, 0x6166, 0x6f76,
  0x7275, 0x7469, 0x7365, 0x632e, 0x6766, 0, 0x2d2d, 0x2d3a, 45,
};
unsigned short g_10207fe4[16] = {
  37, 48, 50, 100, 58, 37, 48, 50, 100, 0, 0x2d2d, 0x2d2d,
  0x2d2e, 0x2e2d, 0x2d2d,
};
unsigned short g_10208004[6] = { 37, 115, 58, 37, 100 };
extern unsigned short const g_10208010[1016] = {
  37, 115, 58, 32, 37, 100, 46, 37, 48, 50, 100, 32,
  47, 32, 72, 66, 37, 100, 0, 0, 0x6425, 0x252f, 100, 0,
  0x6321, 0x4d5f, 0x5f4d, 0x6553, 0x7672, 0x7265, 0x694c, 0x7473, 0x3a3a, 0x7041, 0x4d70, 0x7365,
  0x6173, 0x6567, 0x7250, 0x636f, 0x203a, 0x6143, 0x276e, 0x2074, 0x6f6a, 0x6e69, 0x7320, 0x6c65,
  0x6365, 0x6574, 0x2064, 0x6167, 0x656d, 33, 0x5c47, 0x6554, 0x7478, 0x7275, 0x7365, 0x475c,
  0x4955, 0x565c, 0x5f43, 0x6c46, 0x6761, 0x742e, 0x6167, 0, 0x5c47, 0x6554, 0x7478, 0x7275,
  0x7365, 0x475c, 0x4955, 0x555c, 0x5f53, 0x6c46, 0x6761, 0x742e, 0x6167, 0, 0x614e, 0x656d,
  0, 0, 0x7325, 0x565c, 67, 0, 0x7325, 0x555c, 83, 0, 0x6143, 0x2070,
  0x5145, 80, 0x6143, 0x2070, 0x4542, 83, 0x6f42, 0x7964, 0x4220, 0x5345, 0, 0,
  0x6552, 0x7473, 0x7261, 0x2074, 0x616d, 0x2070, 0x6f76, 0x6974, 0x676e, 0, 0x6843, 0x6e61,
  0x6567, 0x6d20, 0x7061, 0x7620, 0x746f, 0x6e69, 103, 0, 0x6f56, 0x6369, 0x2065, 0x6863,
  0x7461, 0, 0x7355, 0x7265, 0x6d2d, 0x7061, 0x7520, 0x6c70, 0x616f, 0x2064, 0x696c, 0x696d,
  116, 0, 0x7355, 0x7265, 0x6d2d, 0x7061, 0x6520, 0x616e, 0x6c62, 101, 0x7248, 0x6461,
  0x6162, 0x7520, 0x6c70, 0x616f, 0x2064, 0x696c, 0x696d, 116, 0x7248, 0x6461, 0x6162, 0x6120,
  0x7475, 0x206f, 0x7075, 0x6164, 0x6574, 0, 0x7248, 0x6461, 0x6162, 0x6520, 0x616e, 0x6c62,
  101, 0, 0x6554, 0x6d61, 0x6220, 0x6f6f, 0x7962, 0x7420, 0x6172, 112, 0x6449, 0x656c,
  0x7020, 0x616c, 0x6579, 0x2072, 0x696b, 0x6b63, 0, 0, 0x6950, 0x676e, 0x6b20, 0x6369,
  107, 0, 0x6554, 0x6d61, 0x6b20, 0x6c69, 0x206c, 0x6162, 110, 0, 0x6554, 0x6d61,
  0x6b20, 0x6c69, 108, 0, 0x6d41, 0x6f6d, 0x6220, 0x786f, 0x7365, 0, 0x6956, 0x7465,
  0x616e, 0x206d, 0x6863, 0x7461, 0x6d20, 0x646f, 101, 0, 0x6956, 0x7465, 0x616e, 0x206d,
  0x6f6d, 0x6564, 0, 0, 0x6d49, 0x6f6d, 0x7472, 0x6c61, 0x7469, 0x2079, 0x6661, 0x6574,
  0x2072, 0x6572, 0x7073, 0x7761, 110, 0, 0x5443, 0x2046, 0x6572, 0x7073, 0x7761, 0x206e,
  0x6974, 0x656d, 0, 0, 0x5454, 0x7220, 0x7365, 0x6170, 0x6e77, 0x7420, 0x6d69, 101,
  0x5454, 0x6d20, 0x7369, 0x6973, 0x6e6f, 0x7420, 0x6d69, 101, 0x5441, 0x2047, 0x696d, 0x7373,
  0x6f69, 0x206e, 0x6974, 0x656d, 0, 0, 0x614d, 0x6863, 0x6e69, 0x4765, 0x6e75, 0x656e,
  0x7372, 0, 0x6152, 0x6964, 0x6d6f, 0x6e61, 115, 0, 0x6e53, 0x7069, 0x7265, 115,
  0x654d, 0x6964, 0x7363, 0, 0x6e45, 0x6967, 0x656e, 0x7265, 115, 0, 0x6f53, 0x646c,
  0x6569, 0x7372, 0, 0, 0x6557, 0x7061, 0x6e6f, 0x7220, 0x7365, 0x6170, 0x6e77, 0x6c20,
  0x6d69, 0x7469, 0, 0, 0x6c50, 0x7961, 0x7265, 0x7220, 0x7365, 0x6170, 0x6e77, 0x6d20,
  0x7465, 0x6f68, 100, 0, 0x6f43, 0x706f, 0x7265, 0x7461, 0x7669, 0x2065, 0x6964, 0x6666,
  0x6369, 0x6c75, 0x7974, 0, 0x6f50, 0x7472, 0x6e20, 0x6d75, 0x6562, 114, 0x6948, 0x6564,
  0x7320, 0x7265, 0x6576, 0x2072, 0x5049, 0, 0x6e49, 0x6574, 0x6e72, 0x7465, 0x6720, 0x6d61,
  101, 0, 0x6544, 0x6964, 0x6163, 0x6574, 0x2064, 0x6573, 0x7672, 0x7265, 0, 0,
  0x6e45, 0x6d65, 0x2079, 0x6163, 0x656d, 0x6172, 0, 0, 0x614d, 0x6978, 0x756d, 0x206d,
  0x6c70, 0x7961, 0x7265, 115, 0x7541, 0x6f74, 0x6220, 0x6c61, 0x6e61, 0x6563, 0x2064, 0x6574,
  0x6d61, 115, 0x6553, 0x7672, 0x7265, 0x6a20, 0x696f, 0x206e, 0x656d, 0x7373, 0x6761, 101,
  0x6441, 0x696d, 0x206e, 0x6170, 0x7373, 0x6f77, 0x6472, 0, 0x6150, 0x7373, 0x6f77, 0x6472,
  0, 0, 0x6120, 0x2074, 0x696c, 0x656e, 0x2520, 100, 0x6e55, 0x6e6b, 0x776f, 0x206e,
  0x656b, 0x7779, 0x726f, 100, 0x6150, 0x6172, 0x656d, 0x6574, 0x2072, 0x6f6e, 0x2074, 0x2061,
  0x6e69, 0x6574, 0x6567, 0x2072, 0x756e, 0x626d, 0x7265, 0, 0x6e49, 0x6574, 0x6e72, 0x6c61,
  0x6520, 0x7272, 0x726f, 0x2d20, 0x6c20, 0x7369, 0x2074, 0x666f, 0x6d20, 0x7061, 0x2073, 0x7369,
  0x6520, 0x706d, 0x7974, 0, 0x6e49, 0x6574, 0x6e72, 0x6c61, 0x6520, 0x7272, 0x726f, 0x2d20,
  0x6c20, 0x7369, 0x2074, 0x666f, 0x6d20, 0x7369, 0x6973, 0x6e6f, 0x2073, 0x7369, 0x6520, 0x706d,
  0x7974, 0, 0x6e55, 0x6e6b, 0x776f, 0x206e, 0x7572, 0x656c, 0x7020, 0x7261, 0x6d61, 0x7465,
  0x7265, 0, 0x6f46, 0x7275, 0x6874, 0x7020, 0x7261, 0x6d61, 0x7465, 0x7265, 0x6920, 0x2073,
  0x6f6e, 0x2074, 0x6e61, 0x6920, 0x746e, 0x6765, 0x7265, 0x6e20, 0x6d75, 0x6562, 114, 0,
  0x7552, 0x656c, 0x6e20, 0x746f, 0x6420, 0x6665, 0x6e69, 0x6465, 0x6620, 0x726f, 0x7420, 0x6568,
  0x6d20, 0x7369, 0x6973, 0x6e6f, 0, 0, 0x7257, 0x6e6f, 0x2067, 0x6974, 0x656d, 0x6620,
  0x726f, 0x616d, 116, 0, 0x6143, 0x276e, 0x2074, 0x6966, 0x646e, 0x6d20, 0x7369, 0x6973,
  0x6e6f, 0x2220, 0x7325, 34, 0x6143, 0x276e, 0x2074, 0x6966, 0x646e, 0x6d20, 0x7061, 0x2220,
  0x7325, 34, 0x6f4e, 0x2074, 0x6e65, 0x756f, 0x6867, 0x7020, 0x7261, 0x6d61, 0x7465, 0x7265,
  115, 0, 0x6441, 0x696d, 0x206e, 0x6170, 0x7373, 0x6f77, 0x6472, 0x7420, 0x6f6f, 0x6c20,
  0x6e6f, 0x2067, 0x6d28, 0x7861, 0x6d69, 0x6d75, 0x6920, 0x2073, 0x6425, 0x6320, 0x6168, 0x6172,
  0x7463, 0x7265, 0x2973, 0, 0x6150, 0x7373, 0x6f77, 0x6472, 0x7420, 0x6f6f, 0x6c20, 0x6e6f,
  0x2067, 0x6d28, 0x7861, 0x6d69, 0x6d75, 0x6920, 0x2073, 0x6425, 0x6320, 0x6168, 0x6172, 0x7463,
  0x7265, 0x2973, 0, 0, 0x6156, 0x756c, 0x2065, 0x696d, 0x7373, 0x6e69, 103, 0,
  0x6f4e, 0x6d20, 0x7369, 0x6973, 0x6e6f, 0x6420, 0x6665, 0x6e69, 0x6465, 46, 0x6f70, 0x6e69,
  0x7374, 0, 0x7266, 0x6761, 115, 0, 58, 0, 0x6974, 0x656d, 0, 0,
  0x694d, 0x7373, 0x6f69, 110, 0x6553, 0x7672, 0x7265, 0x6e20, 0x6d61, 101, 0x2c0d, 61,
  0x4d21, 0x5f4d, 0x4544, 0x5f44, 0x6f4c, 0x6461, 0x6544, 0x6966, 0x696e, 0x6974, 0x6e6f, 0x203a,
  0x6143, 0x276e, 0x2074, 0x706f, 0x6e65, 0x6420, 0x6665, 0x6e69, 0x7469, 0x6f69, 0x206e, 0x6966,
  0x656c, 0, 0x6143, 0x6e6e, 0x746f, 0x6f20, 0x6570, 0x206e, 0x6966, 0x656c, 0x203a, 0x2522,
  0x2273, 0, 0x4d21, 0x5f4d, 0x4544, 0x5f44, 0x6f4c, 0x6461, 0x6544, 0x6966, 0x696e, 0x6974,
  0x6e6f, 0x203a, 0x6143, 0x276e, 0x2074, 0x6966, 0x646e, 0x6420, 0x6665, 0x6e69, 0x7469, 0x6f69,
  0x206e, 0x6966, 0x656c, 0, 0x6544, 0x6964, 0x6163, 0x6574, 100, 0, 0x7325, 0x3d20,
  0x2520, 0xa64, 0, 0, 0x6e49, 0x5c69, 0x754d, 0x746c, 0x7069, 0x616c, 0x6579, 0x5c72,
  0x614d, 0x7370, 0, 0, 0x3025, 0x6432, 0x253a, 0x3230, 100, 0, 0x6643, 0x5c67,
  0x6553, 0x7672, 0x7265, 0x694c, 0x7473, 0x632e, 0x6766, 0, 0x7325, 0x3d20, 0x2520, 0x2c73,
  0x2520, 0x2c73, 0x2520, 0x2c73, 0x2520, 0xa73, 0, 0, 0x6425, 0x253a, 0x3230, 100,
  0x7265, 0x6f72, 114, 0, 37, 115, 32, 37, 100, 10, 37, 115,
  0, 0, 0x7325, 0x3d20, 0x2520, 0xa73, 0, 0, 0xa0d, 0xa0d, 0x2f2f, 0x694c,
  0x7473, 0x6f20, 0x2066, 0x696d, 0x7373, 0x6f69, 0x736e, 0xa0d, 0, 0, 0xa0d, 0xa0d,
  0x2f2f, 0x6553, 0x7672, 0x7265, 0x7320, 0x7465, 0x6974, 0x676e, 0xd73, 10, 0x7325, 0x3d20,
  32, 0, 37, 115, 32, 40, 37, 115, 41, 0, 0x7325, 0x7325,
  0x255c, 0x2e73, 0x7325, 0, 0x6564, 100, 0x4d4d, 0x6d20, 0x646f, 0x6c75, 0x2065, 0x7473,
  0x7261, 0x6574, 100, 0, 0x754d, 0x746c, 0x7069, 0x616c, 0x6579, 0x4d72, 0x6e65, 0x2e75,
  0x6f6c, 103, 0x4d4d, 0x6d20, 0x646f, 0x6c75, 0x2065, 0x6574, 0x6d72, 0x6e69, 0x7461, 0x6465,
  0, 0, 0x4d4d, 0x455f, 0x6978, 0x2874, 0x3a29, 0x4c20, 0x7369, 0x2074, 0x666f, 0x6520,
  0x756e, 0x656d, 0x6172, 0x6574, 0x2064, 0x6573, 0x7672, 0x7265, 0x2073, 0x6e75, 0x6f6c, 0x6461,
  0x6465, 32, 0x4d4d, 0x455f, 0x6978, 0x2874, 0x3a29, 0x4120, 0x6363, 0x7365, 0x6f73, 0x7972,
  0x6420, 0x7461, 0x6261, 0x7361, 0x2065, 0x6e75, 0x6f6c, 0x6461, 0x6465, 32, 0x4d4d, 0x455f,
  0x6978, 0x2874, 0x3a29, 0x4d20, 0x7369, 0x6973, 0x6e6f, 0x6420, 0x7461, 0x6261, 0x7361, 0x2065,
  0x6e75, 0x6f6c, 0x6461, 0x6465, 32, 0, 0x7325, 0x253a, 100, 0, 0x6944, 0x6572,
  0x7463, 0x7020, 0x7361, 0x7773, 0x726f, 100, 0x6944, 0x6572, 0x7463, 0x4920, 80, 0,
  0x6944, 0x6572, 0x7463, 0x7020, 0x726f, 116, 0x3a2e,
};
unsigned short g_10208800[74] = {
  37, 115, 58, 32, 37, 115, 58, 37, 100, 0, 37, 115,
  10, 37, 115, 58, 32, 37, 100, 46, 37, 48, 50, 100,
  10, 32, 37, 115, 58, 32, 37, 100, 46, 37, 48, 50,
  100, 0, 0x614c, 0x6e75, 0x6863, 0x6465, 0x6620, 0x6f72, 0x206d, 0x6147, 0x656d, 0x7053,
  0x2079, 0x7241, 0x6163, 0x6564, 0, 0, 37, 115, 58, 32, 37, 115,
  0, 0, 0x7069, 0, 0x6e67, 0, 0x6e70, 0, 0x1faa, 0, 0x1fab, 0,
  0x1fac,
};
int g_10208894[3] = { 0x1fa4, 0x1fa5, 0x1fa6 };
unsigned int g_102088a0[60] = {
  1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
  13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
  25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36,
  37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48,
  49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
};
float g_10208990 = 0.5f;
int g_10208994 = 1;
unsigned int g_10208998[6] = { 15, 20, 24, 28, 30 };
int g_102089b0[5] = { 0x1c34, 0x1c35, 0x1c36, 0x1c3d, 0x1c37 };
int g_10208a20[1] = { 0x1cae };
int g_10208a24[31] = {
  0x1caf, 0x1cb0, 0x1cb1, 0x1cb2, 0x1cb3, 0x1cb4, 0x1cb5, 0x1c99, 0x1cb6, 0x1cb7, 0x1cb8, 0x1cb9,
  0x1cba, 0x1cbb, 0x1cbc, 0x1cbd, 0x1cbe, 0x1cbf, 0x1cc0, 0x1cc1, 0x1cc2, 0x1cae, 0x1caf, 0x1cc3,
  0x1cc4, 0x1cc5, 0x1cc1, 0x1cc2, 0x1cc6, 0x1cc7,
};
struct s_GAM_genDef g_10208aa0[11] = {
  { { (int)"Show subtitles", 0x1c9a, 2, 0, 0, 0 } },
};
int g_10208ba8[4] = { 0x1cf2, 0x1cf4, 0x1cf8, 0x1cf6 };
unsigned int g_102095fc[10] = { 0, 1, 2, 3, 4, 9, 7, 6, 8, 5 };
float g_10209624 = -1.0f;
float g_10209628 = 0.600000024f;
float g_1020962c = 0.300000012f;
float g_1020963c[2] = { 2.0f, 1.5f };
float g_10209644 = 1.0f;
float g_10209648 = 1.5f;
unsigned int g_1020964c[5] = { 0xffffff, 0xffff00, 0xff00, 0xff0000, 255 };
float g_10209660 = 15.0f;
float g_10209664 = 30.0f;
float g_10209668 = 80.0f;
float g_1020966c = 625.0f;
float g_10209670 = 451.0f;
float g_10209674 = 61.0f;
float g_10209678 = 15.0f;
float g_1020967c = 210.0f;
float g_10209680 = 31.0f;
float g_10209684 = 31.0f;
float g_10209688 = 3.0f;
float g_1020968c = 15.0f;
float g_10209690 = 190.0f;
float g_10209694 = 120.0f;
float g_10209698 = 60.0f;
float g_1020969c = 60.0f;
float g_102096a0 = 60.0f;
float g_102096a4 = 60.0f;
float g_102096a8 = 60.0f;
float g_102096ac = 15.0f;
float g_102096b0 = 61.0f;
float g_102096b4 = 15.0f;
float g_102096b8 = 31.0f;
float g_102096bc = 15.0f;
int g_102096c0 = 5;
float g_102096c4 = 30.0f;
float g_102096c8 = 4.0f;
float g_102096cc = 15.0f;
int g_102096d0 = 5;
float g_102096d4 = 50.0f;
float g_102096d8 = 0.699999988f;
int g_102096dc = -1;
char *g_102096e0 = (char *)"Kick off";
char *g_102096e4 = (char *)"Cancel";
char *g_102096e8 = (char *)d_10207604;
float g_102096ec = 15.0f;
float g_102096f0 = 15.0f;
float g_102096f4 = 610.0f;
float g_102096f8 = 450.0f;
float g_102096fc = 60.0f;
float g_10209700 = 92.0f;
float g_10209704 = 30.0f;
float g_1020970c = 5.0f;
float g_10209710 = 13.0f;
float g_10209714 = 390.0f;
float g_10209718 = 120.0f;
float g_1020971c = 30.0f;
float g_10209720 = 30.0f;
float g_10209724 = 5.0f;
int g_10209728 = 16;
int g_1020972c = 4;
int g_10209734 = 5;
int g_10209738 = 1;
int g_1020973c = 1;
float g_10209740 = 0.800000012f;
int g_10209744 = 3;
int g_10209748 = 7;
int g_1020974c = 7;
int g_10209750 = 7;
float g_10209754 = 3.0f;
float g_10209758 = 3.0f;
float g_1020975c = 3.0f;
float g_10209760 = 3.0f;
float g_10209764 = 30.0f;
float g_10209768 = 30.0f;
float g_1020976c = 256.0f;
float g_10209770 = 256.0f;
float g_10209774 = 15.0f;
float g_10209778 = 15.0f;
float g_1020977c = 10.0f;
float g_10209780 = 10.0f;
struct s_GAM_lgsTex g_10209c78[5] = {
  { { (int)"G\\TEXTURES\\Logos\\god", 0 } },
  { { (int)"G\\TEXTURES\\Logos\\is", 0 } },
  { { (int)"G\\TEXTURES\\Logos\\pterodon", 0 } },
  { { (int)"G\\TEXTURES\\Logos\\present", 0 } },
  { { (int)"G\\TEXTURES\\Logos\\vc", 0 } },
};
struct s_GAM_lgs g_10209ca0[8] = {
  { { 0, 0x3f000000, 0x3efae148, 0x3f800000, 0x3f000000, 0x3f2b851f, 0, 0x40333333, 0x3f066666, 0x3f333333, 0x3f800000, 0x40333333, 0x40666666, 0x3f0ccccd, 0x3f3ae148, 0, 0, 0, 0 } },
  { { 0, 0x3e4ccccd, 0x3f6147ae, 0x4039999a, 0x3e2e147b, 0x3e6147ae, 0, 0x40833333, 0x3e2e147b, 0x3e6147ae, 0x3f800000, 0x41333333, 0x414b3333, 0x3e2e147b, 0x3e6147ae, 0, 0, 0, 0 } },
  { { 1, 0x3f000000, 0x3efae148, 0x406ccccd, 0x3f000000, 0x3f2b851f, 0, 0x40a00000, 0x3f066666, 0x3f333333, 0x3f800000, 0x40a00000, 0x40b9999a, 0x3f0ccccd, 0x3f3ae148, 0, 0, 0, 0 } },
  { { 1, 0x3f4ccccd, 0x3f6147ae, 0x40a33333, 0x3e2e147b, 0x3e6147ae, 0, 0x40c9999a, 0x3e2e147b, 0x3e6147ae, 0x3f800000, 0x41333333, 0x414b3333, 0x3e2e147b, 0x3e6147ae, 0, 0, 0, 0 } },
  { { 2, 0x3f000000, 0x3efae148, 0x40bccccd, 0x3f000000, 0x3f2b851f, 0, 0x40e66666, 0x3f066666, 0x3f333333, 0x3f800000, 0x40e66666, 0x41000000, 0x3f0ccccd, 0x3f3ae148, 0, 0, 0, 0 } },
  { { 2, 0x3f000000, 0x3f6147ae, 0x40e9999a, 0x3e2e147b, 0x3e6147ae, 0, 0x41080000, 0x3e2e147b, 0x3e6147ae, 0x3f800000, 0x41333333, 0x414b3333, 0x3e2e147b, 0x3e6147ae, 0, 0, 0, 0 } },
  { { 3, 0x3f000000, 0x3ef33333, 0x410b3333, 0x3e4ccccd, 0x3e072b02, 0, 0x41233333, 0x3e666666, 0x3e181062, 0x3f800000, 0x41233333, 0x41333333, 0x3e800000, 0x3e28f5c3, 0, 0, 0, 0 } },
  { { 4, 0x3f03126f, 0x3ee66666, 0x4139999a, 0x3f266666, 0x3edf212d, 0, 0x4169999a, 0x3f400000, 0x3f008312, 0x3f800000, 0x419ccccd, 0x41a4cccd, 0x3f400000, 0x3f008312, 0, 0, 0, 0 } },
};
float g_10209f78 = 0.100000001f;
class c_Vector2 g_10209f80 = { { 0x3ed70a3d, 0x401b851f } };
int g_10209fb8 = -1;
char g_10209fbc[18][32] = {
  { 110, 111, 32, 100, 97, 110, 103, 101, 114 },
  { 99, 97, 110, 110, 111, 116, 32, 104, 105, 100, 101 },
  {
  99, 97, 110, 110, 111, 116, 32, 104, 105, 100, 101, 32,
  115, 104, 111, 111, 116, 105, 110, 103,
},
  { 103, 111, 116, 111, 32, 104, 105, 100, 101 },
  { 98, 97, 116, 116, 108, 101, 32, 109, 111, 118, 101 },
  {
  102, 111, 114, 99, 101, 32, 97, 116, 116, 97, 99, 107,
  32, 109, 111, 118, 101,
},
  { 0 },
  { 0 },
  { 0 },
  { 0 },
  { 72, 105, 100, 100, 101, 110 },
  { 72, 105, 100, 100, 101, 110, 115, 104, 111, 111, 116 },
  {
  102, 111, 114, 99, 101, 32, 97, 116, 116, 97, 99, 107,
  32, 115, 104, 111, 111, 116,
},
  { 0 },
  { 98, 101, 103, 105, 110 },
  { 115, 104, 111, 111, 116, 105, 110, 103 },
  { 119, 97, 105, 116, 105, 110, 103 },
  { 101, 110, 100, 101, 100 },
};
float g_1020a1fc = 0.100000001f;
float g_1020a200 = 0.75f;
float g_1020a204 = 9.0f;
float g_1020a208 = 0.342000008f;
float g_1020a210 = 0.0199999996f;
struct s_GAM_keySnd g_1020a21c[36] = {
  { { 0x1e, 0x42 } },
  { { 0x30, 0x43 } },
  { { 0x2e, 0x44 } },
  { { 0x20, 0x45 } },
  { { 0x12, 0x46 } },
  { { 0x21, 0x47 } },
  { { 0x22, 0x48 } },
  { { 0x23, 0x49 } },
  { { 0x17, 0x4a } },
  { { 0x24, 0x4b } },
  { { 0x25, 0x4c } },
  { { 0x26, 0x4d } },
  { { 0x32, 0x4e } },
  { { 0x31, 0x4f } },
  { { 0x18, 0x50 } },
  { { 0x19, 0x51 } },
  { { 0x10, 0x52 } },
  { { 0x13, 0x53 } },
  { { 0x1f, 0x54 } },
  { { 0x14, 0x55 } },
  { { 0x16, 0x56 } },
  { { 0x2f, 0x57 } },
  { { 0x11, 0x58 } },
  { { 0x2d, 0x59 } },
  { { 0x15, 0x5a } },
  { { 0x2c, 0x30 } },
  { { 0xb, 0x31 } },
  { { 2, 0x32 } },
  { { 3, 0x33 } },
  { { 4, 0x34 } },
  { { 5, 0x35 } },
  { { 6, 0x36 } },
  { { 7, 0x37 } },
  { { 8, 0x38 } },
  { { 9, 0x39 } },
  { { 0xa, 2 } },
};
char g_1020a368[3][5] = {
  { 98, 109, 112 },
  { 116, 103, 97 },
  { 106, 112, 103 },
};
char *g_1020a378[32] = {
  (char *)&g_1021e8fc, (char *)"Scene prep:", (char *)"Scene:", (char *)"Players:", (char *)"AI:", (char *)"Weaps & missiles:", (char *)"Sound system:", (char *)"Physical system:", (char *)"Characters:", (char *)"Page flipping:", (char *)"Scene begin/end:", (char *)"Fpv:",
  (char *)"Other:", (char *)"Char. shadows:", (char *)"Grow:", (char *)"Rain:", (char *)"Ptc:", (char *)"Developer:", (char *)"HUD:", (char *)"Char. prep.:", (char *)"Look at:", (char *)"Developer:", (char *)"Textures:", (char *)"GamePlay:",
  (char *)"Grow:", (char *)"Rain:", (char *)"Burn:", (char *)"Ptc:", (char *)"Events:", (char *)"Lights:", (char *)"Cars shadows:", (char *)"Fauna:",
};
int g_1020a3f8[34] = {
  -572662307, 1, 2, 8, 19, 13, 11, 9, 10, 14, 15, 16,
  17, 18, 12, 30, 31, -286331154, 3, 4, 5, 6, 7, 20,
  21, 22, 23, 24, 25, 26, 27, 28, 29, -1,
};
int g_1020a480[14] = {
  1, 2, 13, 11, 9, 10, 14, 15, 16, 17, 18, 19,
  30,
};
int g_1020a4b8[1590] = {
  3, 6, 7, 20, 21, 22, 23, 24, 25, 26, 27, 28,
  29, 0, 0x6e756146, 0x3a61, 0x73726143, 0x61687320, 0x73776f64, 58, 0x6867694c, 0x3a7374, 0x6e657645, 0x3a7374,
  0x6e727542, 58, 0x656d6147, 0x79616c50, 58, 0x74786554, 0x73657275, 58, 0x6b6f6f4c, 0x3a746120, 0, 0x72616843,
  0x7270202e, 0x3a2e7065, 0, 0x3a445548, 0, 0x65766544, 0x65706f6c, 0x3a72, 0x3a637450, 0, 0x6e696152, 58,
  0x776f7247, 58, 0x72616843, 0x6873202e, 0x776f6461, 0x3a73, 0x6568744f, 0x3a72, 0x3a767046, 0, 0x6e656353, 0x65622065,
  0x2f6e6967, 0x3a646e65, 0, 0x65676150, 0x696c6620, 0x6e697070, 0x3a67, 0x72616843, 0x65746361, 0x3a7372, 0x73796850, 0x6c616369,
  0x73797320, 0x3a6d6574, 0, 0x6e756f53, 0x79732064, 0x6d657473, 58, 0x70616557, 0x20262073, 0x7373696d, 0x73656c69, 58,
  0x3a4941, 0x79616c50, 0x3a737265, 0, 0x6e656353, 0x3a65, 0x6e656353, 0x72702065, 0x3a7065, 0x656d6147, 0x6c6c642e, 0x654c203a,
  0x20736b61, 0x63656863, 0xa6b, 0x5f4d4147, 0x53444e53, 0x6c61435f, 0x6361626c, 0x77202c6b, 0x676e6f72, 0x70797420, 0x205b2065, 0x5d206425,
  0x726f6620, 0x65724620, 113, 0x5f4d4147, 0x53444e53, 0x6c61435f, 0x6361626c, 0x77202c6b, 0x676e6f72, 0x70797420, 0x205b2065, 0x5d206425,
  0x726f6620, 0x6c6f5620, 0x656d75, 0x5f4d4147, 0x53444e53, 0x6c61435f, 0x6361626c, 0x75202c6b, 0x6f6e6b6e, 0x74206e77, 0x20657079, 0x6425203a,
  0, 0x5f4d4147, 0x53444e53, 0x6c61435f, 0x6361626c, 0x77202c6b, 0x676e6f72, 0x70797420, 0x205b2065, 0x5d206425, 0x726f6620, 0x73624f20,
  0x63757274, 0x6e6f6974, 0x69746152, 111, 0x3a207325, 0x65695620, 0x6e6f6374, 103, 0x72657450, 0x6e452d6f, 0x656e6967, 0x49492d,
  0x5f4d4147, 0x68676948, 0x656d6954, 0x66252072, 0, 0x72657551, 0x72655079, 0x6d726f66, 0x65636e61, 0x71657246, 0x636e6575, 121,
  0x61675f77, 0x6f6c2e6d, 103, 0x64616f4c, 0x43444920, 0x5252415f, 0x6620574f, 0x656c6961, 100, 0x65745c47, 0x72757478, 0x635c7365,
  0x6f737275, 0x67742e72, 97, 0x5f4d4147, 0x656c6552, 0x28657361, 0x6e652029, 100, 0x78455f57, 0x29287469, 0, 0x455f4747,
  0x28746978, 41, 0x656c6552, 0x20657361, 0x6e656373, 0x6e652065, 100, 0x656c6552, 0x20657361, 0x6e656373, 101, 0x5f435450,
  0x656c6552, 0x28657361, 41, 0x5f534542, 0x5f4e4552, 0x656c6552, 0x28657361, 41, 0x5f534542, 0x5f4d4143, 0x656c6552, 0x28657361,
  41, 0x5f4d4f43, 0x4d6c6f43, 0x525f7461, 0x61656c65, 0x29286573, 0, 0x5f4d4147, 0x706f7244, 0x5f786554, 0x656c6552, 0x28657361,
  41, 0x5f4c4f43, 0x656c6552, 0x28657361, 41, 0x5f454b53, 0x656c6552, 0x28657361, 41, 0x5f4d4147, 0x59414c50, 0x6c65525f,
  0x65736165, 0x2928, 0x5f4d4147, 0x50414557, 0x6c65525f, 0x65736165, 0x2928, 0x5f4d4147, 0x5f534c50, 0x656c6552, 0x28657361, 41,
  0x5f4d4147, 0x435f4c50, 0x525f4d41, 0x61656c65, 0x29286573, 0, 0x5f4d4147, 0x5f445548, 0x656c6552, 0x28657361, 41, 0x5f4d4147,
  0x5f584647, 0x734c4d49, 0x6c65525f, 0x65736165, 0x2928, 0x5f4d4147, 0x4e414c50, 0x65525f4d, 0x7361656c, 0x292865, 0x5f4d4147, 0x525f4355,
  0x61656c65, 0x29286573, 0, 0x5f4d4147, 0x5f565046, 0x656c6552, 0x28657361, 41, 0x54454e47, 0x6c65525f, 0x65736165, 0x2928,
  0x525f4445, 0x61656c65, 0x29286573, 0, 0x5f4d4147, 0x74617453, 0x522e7375, 0x61656c65, 0x29286573, 0, 0x425f4445, 0x505f5345,
  0x625f5348, 0x756b6361, 0x65525f70, 0x7361656c, 0x292865, 0x5f4d4f43, 0x4e525542, 0x6c65525f, 0x65736165, 0x2928, 0x5f4d4147, 0x41524142,
  0x5f4d494e, 0x656c6552, 0x28657361, 41, 0x5f4d4147, 0x48435053, 0x6c65525f, 0x65736165, 0x2928, 0x5f4d4147, 0x656c6552, 0x41657361,
  0x72657466, 0x6576654c, 0x29286c, 0x435f4747, 0x65736f6c, 0x756e654d, 0x2928, 0x5f4d4147, 0x656c6552, 0x28657361, 41, 0x65646f6e,
  0x25203a73, 0x62202064, 0x3a687073, 0x20206425, 0x736a626f, 0x6425203a, 0x70732020, 0x25203a6f, 0x202c2064, 0x6425, 0x3a737066, 0x2e332520,
  0x20206631, 0x63616620, 0x203a7365, 0x20206425, 0x6f6c6220, 0x3a736b63, 0x20642520, 0x6f632020, 0x3a64726f, 0x2e322520, 0x2f206631, 0x2e322520,
  0x6631, 0x2e766e45, 0x656d616e, 0x2527203a, 0x20202773, 0x3a584145, 0x20642520, 0x61722020, 0x203a6e69, 0x322e3225, 0x20202066, 0x3a746577,
  0x20642520, 0x6e692020, 0x69726574, 0x203a726f, 0x20206425, 0x6e6e6920, 0x6f207265, 0x72747362, 0x25203a2e, 0x66322e32, 0, 0x6e756f53,
  0x73797364, 0x3a6d6574, 0x2e322520, 0x25256632, 0, 0x7473614c, 0x73696d20, 0x656c6973, 0x74616d20, 0x7325203a, 0x20202020, 0x7473614c,
  0x616c7020, 0x20726579, 0x3a74616d, 0x732520, 0x203a4449, 0x6425, 0x79616c50, 0x203a7265, 0x72616c41, 0x25203a6d, 0x53202064, 0x6e656c69,
  0x203d2074, 0x6425, 0x79616c50, 0x76207265, 0x6d756c6f, 0x47203a65, 0x2064252d, 0x252d4e20, 0x48202064, 0x2064252d, 0x252d5320, 100,
  0x61746144, 0x65736162, 0x6425203a, 0x2064252f, 0x6b642520, 98, 0x6e756f53, 0x72616364, 0x68632064, 0x656e6e61, 0x203a736c, 0x252f6425,
  0x25202064, 0x64252f64, 0x64252020, 0, 0x656d6147, 0x61686320, 0x6c656e6e, 0x25203a73, 0x64252f64, 0, 0x50646e53, 0x203a7368,
  0x5b786469, 0x252c6425, 0x692c5d64, 0x255b3d64, 0x64252c64, 0x5d64252c, 0x736f702c, 0x312e255b, 0x2e252c66, 0x252c6631, 0x5d66312e, 0x6c6f762c,
  0x312e253d, 0x72662c66, 0x2e253d65, 0x6c2c6631, 0x253d6f6f, 0x2c66312e, 0x3d697266, 0x66312e25, 0x676f6c2c, 0x73253d, 0x206425, 0x7379656b,
  0x203a, 0x253a4162, 0x62202064, 0x64253a42, 0x43622020, 0x2064253a, 0x3a446220, 0x6425, 0x32253a58, 0x2066322e, 0x253a5920, 0x66322e32,
  0x3a5a2020, 0x322e3225, 0x72202066, 0x32253a58, 0x2066322e, 0x3a597220, 0x322e3225, 0x72202066, 0x32253a5a, 0x66322e, 0x206d6143, 0x3a736f70,
  0x2e332520, 0x252c6632, 0x66322e33, 0x2e33252c, 0x20206632, 0x203a7872, 0x322e3225, 0x72202066, 0x25203a7a, 0x66322e32, 0, 0x20767066,
  0x6d696e61, 0x6d697420, 0x25203a65, 0x66322e32, 0, 0x20727563, 0x6d696e61, 0x6f726720, 0x61207075, 0x6920646e, 0x25203a64, 0x25202063,
  100, 0x6576654c, 0x6942206c, 0x70616d74, 0x41203a20, 0x64253a69, 0x61522020, 0x253a6e69, 0x56202064, 0x754d7369, 0x203a746c, 0x342e3225,
  102, 0x20687073, 0x74736574, 0x25203a73, 100, 0x656d6147, 0x75617020, 0x646573, 0x6867694c, 0x70616d74, 0x25203a73, 0x4d202064,
  0x3a786950, 0x2e322520, 0x20206632, 0x3a424d20, 0x2e322520, 0x6632, 0x74786554, 0x73657275, 0x6425203a, 0x504d2020, 0x203a7869, 0x322e3225,
  0x20202066, 0x203a424d, 0x322e3225, 102, 0x20212121, 0x656d6143, 0x6c206172, 0x656b636f, 0x21212064, 0x4e282021, 0x45204d55, 0x7265746e,
  0x206f7420, 0x6e616863, 0x296567, 0x7473614c, 0x73657220, 0x646e6f70, 0x25203a20, 115, 0x65736f50, 0x25203a20, 115, 0x3a20324c,
  0x732520, 0x3a20304c, 0x732520, 0x75746973, 0x6f697461, 0x61202c6e, 0x203a6c6c, 0x65206425, 0x203a736e, 0x20206425, 0x676e6164, 0x203a7265,
  0x322e3225, 102, 0x745f324c, 0x3a6b7361, 0x642520, 0x745f314c, 0x3a6b7361, 0x642520, 0x745f304c, 0x3a6b7361, 0x20642520, 0x64786520,
  0x3a747369, 0x2e322520, 0x6632, 0x5f746547, 0x5f544146, 0x67726174, 0x203a7465, 0x5b207325, 0x2c642520, 0x2c642520, 0x20642520, 93,
  0x63616570, 0x646f6d65, 0x25203a65, 0x20202064, 0x63616570, 0x6d697465, 0x203a7265, 0x322e3225, 102, 0x74746162, 0x6f6d656c, 0x203a6564,
  0x20206425, 0x74616220, 0x74656c74, 0x72656d69, 0x3225203a, 0x2066322e, 0x73657220, 0x646e6f70, 0x656d6974, 0x25203a72, 0x66322e32, 0x41462020,
  0x656e5f54, 0x65747478, 0x745f7473, 0x3a656d69, 0x2e322520, 0x6632, 0x5f444948, 0x74617473, 0x203a7375, 0x20207325, 0x5f444948, 0x656d6974,
  0x25203a72, 0x66322e32, 0x634f2020, 0x3a444863, 0x20642520, 0x766f4320, 0x69547265, 0x3a72656d, 0x2e322520, 0x6632, 0x6675626d, 0x25203a73,
  0x20202064, 0x252f6425, 0x66322e32, 0x64252020, 0x2e32252f, 0x20206632, 0x252f6425, 0x66322e32, 0x64252020, 0x2e32252f, 0x6632, 0x32253a78,
  0x2066322e, 0x32253a79, 0x2066322e, 0x32253a7a, 0x2066322e, 0x736f6e20, 0x6f646870, 0x3225203a, 0x66322e, 0x203a7a72, 0x322e3225, 0x32252066,
  0x2066322e, 0x322e3225, 0x72202066, 0x25203a78, 0x66322e32, 0x2e322520, 0x64206632, 0x253a6874, 0x783830, 0x65646973, 0x6f72672f, 0x6d2f7075,
  0x64696d65, 0x25203a20, 0x64252f64, 0x2064252f, 0x205b2020, 0x5d207325, 0x70682020, 0x3225203a, 0x2f66322e, 0x322e3225, 0x68702066, 0x3225203a,
  0x66322e, 0x2054454e, 0x204e4c43, 0x65636552, 0x64657669, 0x6425203a, 0x2064252f, 0x2f64255b, 0x5d6425, 0x2054454e, 0x204e4c43, 0x646e6553,
  0x6425203a, 0x2064252f, 0x2f64255b, 0x5d6425, 0x2054454e, 0x20565253, 0x65636552, 0x64657669, 0x6425203a, 0x2064252f, 0x2f64255b, 0x5d6425,
  0x2054454e, 0x20565253, 0x646e6553, 0x6425203a, 0x2064252f, 0x2f64255b, 0x5d6425, 0x76206941, 0x62697369, 0x74696c69, 0x25203a79, 0x66322e32,
  0x48532020, 0x6964204d, 0x25203a72, 0x66322e32, 0, 0x49444544, 0x45544143, 0x45532044, 0x52455652, 0x4e555220, 0x474e494e, 0,
  0x656d6974, 0x3225203a, 0x2066322e, 0x6f72657a, 0x3225203a, 0x2066332e, 0x332e3225, 0x6d202066, 0x72657465, 0x65702073, 0x69702072, 0x3a6c6578,
  0x2e322520, 0x6634, 0x20767033, 0x656d6163, 0x6172, 0x25207325, 115, 0x4942524f, 0x202d2054, 0x322e2528, 0x25202c66, 0x2c66322e,
  0x322e2520, 0x2966, 0x656d6143, 0x73206172, 0x3a207465, 0x732520, 0x5f4d4147, 0x55746553, 0x43726573, 0x72656d61, 0x20292861, 0x6c696166,
  0x25206465, 0x202f2064, 0x6425, 0x666f7270, 0x2e656c69, 0x747874, 0x2e642576, 0x64323025, 0, 0x746c754d, 0x616c7069, 0x20726579,
  0x6f6d6564, 0x2e317620, 0x3036, 0x41475f73, 0x74535f4d, 0x73757461, 0x65533a3a, 0x69755174, 0x61536b63, 0x4e736576, 0x20292872, 0x6c696166,
  0x6465, 0x656d6143, 0x73206172, 0x64656570, 0x3425203a, 0x2066322e, 0x732f6d, 0x79616c50, 0x756f7320, 0x203a646e, 0x6425, 0x3a746547,
  0, 0x6576656c, 0x435c736c, 0x6e75625f, 0x325f726b, 0x6e75625c, 0x2e32726b, 0x6f6373, 0x706d6143, 0x47203332, 0x20656d61, 0x656c6572,
  0x20657361, 0x6e656877, 0x746f6e20, 0x206e6920, 0x656d6167, 0x6425203a, 0, 0x706d6143, 0x61472031, 0x7220656d, 0x61656c65, 0x77206573,
  0x206e6568, 0x20746f6e, 0x67206e69, 0x3a656d61, 0x642520, 0x54454e47, 0x4d41475f, 0x6572435f, 0x45657461, 0x20292878, 0x6c696166, 0x6465,
  0x73696874, 0x756d3e2d, 0x5f69746c, 0x74736572, 0x747261, 0x736f6c43, 0x20676e69, 0x7774656e, 0x206b726f, 0x6e6e6f63, 0x69746365, 0x6e6f,
  0x54454e47, 0x4d41475f, 0x696f4a5f, 0x2878456e, 0x61662029, 0x64656c69, 0, 0x65646e55, 0x656e6966, 0x75742064, 0x69726f74, 0x6c61,
  0x6576654c, 0x545c736c, 0x6e696172, 0x6172745c, 0x745f6e69, 0x61746369, 0x63732e63, 111, 0x6576654c, 0x545c736c, 0x6e696172, 0x6172545c,
  0x685f6e69, 0x79766165, 0x6f63732e, 0, 0x6576654c, 0x545c736c, 0x6e696172, 0x6172545c, 0x665f6e69, 0x2e657269, 0x6f6373, 0x6576654c,
  0x545c736c, 0x6e696172, 0x6172545c, 0x732e6e69, 0x6f63, 0x6576656c, 0x705c736c, 0x6b6f746f, 0x7274735c, 0x5f6d6165, 0x64657263, 0x2e737469,
  0x6f6373, 0x41475f73, 0x74535f4d, 0x73757461, 0x6f4c3a3a, 0x654e6461, 0x614d7478, 0x6e692070, 0x6e697320, 0x656c67, 0x5c696e69, 0x5c747874,
  0x635c7325, 0x69646572, 0x692e7374, 0x696e, 0x43746547, 0x65727275, 0x694d746e, 0x6f697373, 0x6166206e, 0x64656c69, 0, 0x475f4d4d,
  0x65537465, 0x72657672, 0x6974704f, 0x28736e6f, 0x61662029, 0x64656c69, 0, 0x5f4d4147, 0x5f534e43, 0x636f7250, 0x28737365, 0x203a2029,
  0x72706e75, 0x7365636f, 0x20646573, 0x6d6d6f63, 0x3a646e61, 0x642520, 0x72617453, 0x676e6974, 0x6d616720, 0x2e2e2065, 46, 0x3a737066,
  0x2e332520, 0x20206631, 0x6f6f6320, 0x203a6472, 0x312e3225, 0x202f2066, 0x312e3225, 102, 0x69646564, 0x65746163, 100, 0x6f646461,
  110, 0x5f455450, 0x545f4445, 0x43495f42, 0x49534e4f, 0x455a, 0x5f455450, 0x545f4445, 0x524f5f42, 0x544e4549, 0x4f495441, 78,
  0x20732526, 0x7325, 0x5f4d4147, 0x54797254, 0x616f4c6f, 0x65635364, 0x2928656e, 0x69616620, 0x2064656c, 0x313030, 0x5c676663, 0x656c6966,
  0x66632e73, 103, 0x5f444449, 0x50414557, 0x534e4f, 0x20296425, 0x7325, 0x5c676663, 0x5f766564, 0x6f6c6572, 0x632e6461, 0x6766,
  0x5f4d4147, 0x65766153, 0x4d41475f, 0x6c65525f, 0x5064616f, 0x73706f72, 0, 0x6d5c7325, 0x70667061, 0x616d5c76, 0x61642e70, 116,
  0x645c7325, 0x5c617461, 0x7325, 0x5c766564, 0x5c786574, 0x5f70616d, 0x7265766f, 0x79616c, 0x76656c5c, 0x622e6c65, 0x706d, 0x255f7325,
  115, 0x72657551, 0x72655079, 0x6d726f66, 0x65636e61, 0x6e756f43, 0x726574, 0x6f6c6552, 0x6f206461, 0x63656a62, 0x73207374, 0x70697263,
  0x2d207374, 0x6c617620, 0x69206469, 0x6465206e, 0x726f7469, 0x6c6e6f20, 121, 0x5f444449, 0x4f4c4552, 0x575f4441, 0x52415a49, 68,
  0x676e6973, 0x656c, 0x64732e2a, 98, 0x6d632e2a, 112, 0x6e692e2a, 99, 0x73702e2a, 100, 0x616d2e2a, 120,
  0x636c2e2a, 112, 0x63732e2a, 99, 0x6e756f63, 0x676e6974, 0x6425203a, 0, 0x706d6f63, 0x6e696c69, 0x25203a67, 0x202f2064,
  0x20206425, 0x3025205b, 0x253a6432, 0x20643230, 0x20202d20, 0x64323025, 0x3230253a, 0x5d2064, 0x706d6f43, 0x6e696c69, 0x61662067, 0x64656c69,
  0, 0x5c766564, 0x706d6f63, 0x72656c69, 0, 0x706d6f43, 0x6e696c69, 0x73252067, 0x203e3d20, 0x7325, 0x726373, 0x5c696e69,
  0x632e2a, 0x5c766564, 0x50696e55, 0x5f656761, 0x69726353, 0x5c737470, 0x632e2a, 0x2e2a5c67, 99, 0x6576656c, 0x2a5c736c, 0x632e,
  0x5f4d4147, 0x6c6c6f43, 0x6f697369, 0x6143736e, 0x6c75636c, 0x726f7461, 0x646e4520, 0, 0x436c6f43, 0x20636c61, 0x656e6f64, 0x25205b20,
  0x5d2064, 0x436c6f43, 0x20636c61, 0x656c6572, 0x3a657361, 0x6425205b, 0x25202f20, 0x205d2064, 0x7325, 0x436c6f43, 0x20636c61, 0x6425205b,
  0x25202f20, 0x205d2064, 0x7325, 0x203b4343, 0x706d6f63, 0x6e697475, 0x25203a67, 115, 0x203b4343, 0x656c6966, 0x746f6e20, 0x756f6620,
  0x203a646e, 0x7325, 0x206e7552, 0x6c6c6f43, 0x6f697369, 0x4320736e, 0x75636c61, 0x6f74616c, 0x6f662072, 0x64252072, 0x65637320, 0x3f73656e,
  0, 0x5f4d4147, 0x6c6c6f43, 0x6f697369, 0x6143736e, 0x6c75636c, 0x726f7461, 0x61745320, 0x7472, 0x74786554, 0x20657275, 0x6974706f,
  0x696c616d, 0x6974617a, 0x65206e6f, 0xa646e, 0x5c67, 0x63656843, 0x676e696b, 0x732520, 0x2e2a5c67, 0x7325, 0x20736464, 0x20746f6e,
  0x6e756f66, 0x25203a64, 0xa73, 0x20207325, 0x20732528, 0x6e756f66, 0xa2964, 0x454c4544, 0x3a444554, 0x20732520, 0x73252820, 0x756f6620,
  0xa29646e, 0, 0x736464, 0x74786574, 0x20657275, 0x77206e69, 0x676e6f72, 0x72696420, 0x6f746365, 0x203a7972, 0xa7325, 0x454c4544,
  0x3a444554, 0x78657420, 0x65727574, 0x206e6920, 0x6e6f7277, 0x69642067, 0x74636572, 0x3a79726f, 0xa732520, 0, 0x6576656c, 0x67742e6c,
  97, 0x6576656c, 0x255c736c, 0x61645c73, 0x255c6174, 0x65745c73, 0x5c78, 0x6576656c, 0x255c736c, 0x2e2a5c73, 0x7325, 0x6576656c,
  0x255c736c, 0x61645c73, 0x2a5c6174, 0x2a2e, 0x6576656c, 0x255c736c, 0x65745c73, 0x5c78, 0x6576656c, 0x255c736c, 0x626f5c73, 0x7463656a,
  0x5c73, 0x6576656c, 0x255c736c, 0x5c73, 0x63656843, 0x676e696b, 0x76656c20, 0x203a6c65, 0x7325, 0x6576656c, 0x255c736c, 115,
  0x6576656c, 0x2a5c736c, 0x2a2e, 0x74786554, 0x20657275, 0x6974706f, 0x696c616d, 0x6974617a, 0x3a206e6f, 0x72724520, 0xa73726f, 10,
  0x4f786554, 0x6d697470, 0x7272655f, 0x2e73726f, 0x747874, 0x74786554, 0x20657275, 0x6974706f, 0x696c616d, 0x6974617a, 0x3a206e6f, 0x666e4920,
  0xa0a6f, 0x4f786554, 0x6d697470, 0x666e695f, 0x78742e6f, 116, 0x5f444449, 0x5f4d4147, 0x4f584554, 0x4d495450, 0, 0x25207325,
  0x66312e32, 0x32255b20, 0x5d66322e, 0, 0x312e3225, 0x255b2066, 0x66322e32, 0x2509095d, 0x66312e32, 0x32255b20, 0x5d66322e, 0xa732509,
  0, 0x646e6552, 0x6e697265, 0x3a67, 0x656d6147, 0x63697420, 0x3a736b, 0x3a73424d, 0x2e322520, 0x6631, 0x656c6966, 0x203a2073,
  0x6425, 0x69706f63, 0x2f206465, 0x65686320, 0x64656b63, 0x74202f20, 0x6c61746f, 0x3a424d20, 0x25202020, 0x66312e32, 0x25202f20, 0x66312e32,
  0x25202f20, 0x66312e32, 0, 0x69706f63, 0x2f206465, 0x65686320, 0x64656b63, 0x74202f20, 0x6c61746f, 0x6c696620, 0x3a207365, 0x25202020,
  0x202f2064, 0x2f206425, 0x642520, 0x72616553, 0x6e696863, 0x69662067, 0x2e73656c, 0x2e2e, 0x636f7250, 0x20737365, 0x706d6f63, 0x6574656c,
  100, 0x5c7325, 0x705c2e2e, 0x68637461, 0, 0x6e5c2e2e, 0x76207765, 0x69737265, 0x6e6f, 0x5f444449, 0x43544150, 0x524548,
  0x5f4d4147, 0x53444e53, 0x6c61435f, 0x6361626c, 0x73754d6b, 0x29286369, 0x6b6e7520, 0x6e776f6e, 0x67734d20, 0x203a4449, 0x6425, 0x736e7572,
  0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x31322029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x30322029, 0, 0x5f4d4147,
  0x656c6552, 0x28657361, 0x39312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x38312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361,
  0x37312029, 0x352c, 0x5f4d4147, 0x656c6552, 0x28657361, 0x37312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x36312029, 0,
  0x5f4d4147, 0x656c6552, 0x28657361, 0x35312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x34312029, 0, 0x5f4d4147, 0x656c6552,
  0x28657361, 0x33312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x32312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x31312029,
  0x312e, 0x5f4d4147, 0x656c6552, 0x28657361, 0x31312029, 0, 0x5f4d4147, 0x656c6552, 0x28657361, 0x30312029, 0, 0x5f4d4147,
  0x656c6552, 0x28657361, 0x392029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x382029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x372029, 0x5f4d4147,
  0x656c6552, 0x28657361, 0x362029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x352029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x342029, 0x5f4d4147,
  0x656c6552, 0x28657361, 0x332029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x322029, 0x5f4d4147, 0x656c6552, 0x28657361, 0x312029, 0x74696e49,
  0x64614c20, 0x73726564, 0, 0x74696e49, 0x69617220, 110, 0x74696e49, 0x61726720, 0x7373, 0x74696e49, 0x6f726720, 119,
  0x74696e49, 0x616c7020, 0x73726579, 0, 0x74696e49, 0x6d616720, 0x616c7065, 121, 0x74696e49, 0x646e7320, 0x7773, 0x74696e49,
  0x66666520, 0x687073, 0x61657243, 0x63206574, 0x696c6c6f, 0x6e6f6973, 115, 0x74696e49, 0x74656e20, 0x6b726f77, 0x79687020, 0x73636973,
  0, 0x74696e49, 0x79687020, 0x20636973, 0x656a626f, 0x737463, 0x676e6953, 0x7020656c, 0x6579616c, 0x65442072, 0x61636964, 0x20646574,
  0x76726573, 0x66207265, 0x656c6961, 100, 0x74696e49, 0x79687020, 0x73636973, 0, 0x74696e49, 0x65766520, 0x7420746e, 0x656572,
  0x74696e49, 0x72616220, 0x72656972, 0x696e6120, 0x736d, 0x6974704f, 0x657a696d, 0x65696820, 0x68637261, 121, 0x74696e49, 0x61657320,
  0x77686372, 0x7961, 0x64616f4c, 0x76656c20, 0x62206c65, 0x616d7469, 112, 0x69576941, 0x6e69207a, 0x7469, 0x676e6953, 0x6720656c,
  0x20656d61, 0x76726573, 0x7265, 0x69577053, 0x6e69207a, 0x7469,
};
char *g_1020bd90[4] = { (char *)"Disabled", (char *)"Enabled, Low quality", (char *)"Enabled, High quality", (char *)"Internal Error" };
int g_1020bda0[2][32] = {
  {
  1, 2, 4, 6, 7, 8, 9, 10, 11, 12, 14, 15,
  17, 18, 19, 21, 22, 23, 25, 26, 27, 28, 29, 30,
},
  {
  1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12,
  13, 14, 15, 16, 17, 18, 19, 21, 22, 23, 24, 25,
  26, 27, 28, 29, 30, 31, 32,
},
};
struct s_GAM_keyName g_1020bea0[887] = {
  { { 1, (int)"Esc" } },
  { { 2, (int)d_1020c6a8 } },
  { { 3, (int)d_1020c6a4 } },
  { { 4, (int)d_1020c6a0 } },
  { { 5, (int)d_1020c69c } },
  { { 6, (int)d_1020c698 } },
  { { 7, (int)d_1020c694 } },
  { { 8, (int)d_1020c690 } },
  { { 9, (int)d_1020c68c } },
  { { 0xa, (int)d_1020c688 } },
  { { 0xb, (int)d_10207604 } },
  { { 0xc, (int)"Minus" } },
  { { 0xd, (int)"Equals" } },
  { { 0xe, (int)"Backspace" } },
  { { 0xf, (int)"Tab" } },
  { { 0x10, (int)d_1020c664 } },
  { { 0x11, (int)d_1020c660 } },
  { { 0x12, (int)d_1020c65c } },
  { { 0x13, (int)d_1020c658 } },
  { { 0x14, (int)d_1020c654 } },
  { { 0x15, (int)d_1020c650 } },
  { { 0x16, (int)d_1020c64c } },
  { { 0x17, (int)d_1020c648 } },
  { { 0x18, (int)d_1020c644 } },
  { { 0x19, (int)d_1020c640 } },
  { { 0x1a, (int)"LBracket" } },
  { { 0x1b, (int)"RBracket" } },
  { { 0x1c, (int)"Enter" } },
  { { 0x1d, (int)"LCtrl" } },
  { { 0x1e, (int)d_101fa380 } },
  { { 0x1f, (int)d_1020c614 } },
  { { 0x20, (int)d_1020c610 } },
  { { 0x21, (int)d_1020c60c } },
  { { 0x22, (int)d_101fdf28 } },
  { { 0x23, (int)d_1020c608 } },
  { { 0x24, (int)d_1020c604 } },
  { { 0x25, (int)d_1020c600 } },
  { { 0x26, (int)d_1020c5fc } },
  { { 0x27, (int)"Semicolon" } },
  { { 0x28, (int)"apostrophe" } },
  { { 0x29, (int)"grave" } },
  { { 0x2a, (int)"LShift" } },
  { { 0x2b, (int)"Backslash" } },
  { { 0x2c, (int)d_1020c5c4 } },
  { { 0x2d, (int)d_1020c5c0 } },
  { { 0x2e, (int)d_1020c5bc } },
  { { 0x2f, (int)d_1020c5b8 } },
  { { 0x30, (int)d_101fba18 } },
  { { 0x31, (int)d_1020c5b4 } },
  { { 0x32, (int)d_101fbd10 } },
  { { 0x33, (int)"Comma" } },
  { { 0x34, (int)"Period" } },
  { { 0x35, (int)"Slash" } },
  { { 0x36, (int)"RShift" } },
  { { 0x37, (int)"Num*" } },
  { { 0x38, (int)"LAlt" } },
  { { 0x39, (int)"Space" } },
  { { 0x3a, (int)"Capslock" } },
  { { 0x3b, (int)d_1020c56c } },
  { { 0x3c, (int)d_1020c568 } },
  { { 0x3d, (int)d_1020c564 } },
  { { 0x3e, (int)d_1020c560 } },
  { { 0x3f, (int)d_1020c55c } },
  { { 0x40, (int)d_1020c558 } },
  { { 0x41, (int)d_1020c554 } },
  { { 0x42, (int)d_1020c550 } },
  { { 0x43, (int)d_1020c54c } },
  { { 0x44, (int)"F10" } },
  { { 0x45, (int)"Numlock" } },
  { { 0x46, (int)"Scrolllock" } },
  { { 0x47, (int)"Num7" } },
  { { 0x48, (int)"Num8" } },
  { { 0x49, (int)"Num9" } },
  { { 0x4a, (int)"Num-" } },
  { { 0x4b, (int)"Num4" } },
  { { 0x4c, (int)"Num5" } },
  { { 0x4d, (int)"Num6" } },
  { { 0x4e, (int)"Num+" } },
  { { 0x4f, (int)"Num1" } },
  { { 0x50, (int)"Num2" } },
  { { 0x51, (int)"Num3" } },
  { { 0x52, (int)"Num0" } },
  { { 0x53, (int)"Num." } },
  { { 0x56, (int)d_1020c4c8 } },
  { { 0x57, (int)"F11" } },
  { { 0x58, (int)"F12" } },
  { { 0x64, (int)"F13" } },
  { { 0x65, (int)"F14" } },
  { { 0x66, (int)"F15" } },
  { { 0x70, (int)"Kana" } },
  { { 0x73, (int)d_10202054 } },
  { { 0x79, (int)"Con" } },
  { { 0x7b, (int)"NoCon" } },
  { { 0x7d, (int)"Yen" } },
  { { 0x7e, (int)"Num ." } },
  { { 0x8d, (int)"Num =" } },
  { { 0x90, (int)"PrevTrack" } },
  { { 0x91, (int)d_1020c47c } },
  { { 0x92, (int)"Colon" } },
  { { 0x93, (int)"Underline" } },
  { { 0x94, (int)"Kanji" } },
  { { 0x95, (int)"Stop" } },
  { { 0x96, (int)d_1020c45c } },
  { { 0x97, (int)"UnLab" } },
  { { 0x99, (int)"NextTrack" } },
  { { 0x9c, (int)"NumReturn" } },
  { { 0x9d, (int)"RCtrl" } },
  { { 0xa0, (int)"Mute" } },
  { { 0xa1, (int)"Calc" } },
  { { 0xa2, (int)"Play" } },
  { { 0xa4, (int)"Mstop" } },
  { { 0xae, (int)"Vol-" } },
  { { 0xb0, (int)"Vol+" } },
  { { 0xb2, (int)"WebHome" } },
  { { 0xb3, (int)"Num," } },
  { { 0xb5, (int)"Num/" } },
  { { 0xb7, (int)"Sysrq" } },
  { { 0xb8, (int)"RAlt" } },
  { { 0xc5, (int)"Pause" } },
  { { 0xc7, (int)"Home" } },
  { { 0xc8, (int)d_1020c3d0 } },
  { { 0xc9, (int)"PgUp" } },
  { { 0xcb, (int)"Left" } },
  { { 0xcd, (int)"Right" } },
  { { 0xcf, (int)"End" } },
  { { 0xd0, (int)"Down" } },
  { { 0xd1, (int)"PgDn" } },
  { { 0xd2, (int)"Insert" } },
  { { 0xd3, (int)"Delete" } },
  { { 0xdb, (int)"LWin" } },
  { { 0xdc, (int)"RWin" } },
  { { 0xdd, (int)"AppMenu" } },
  { { 0xde, (int)"Power" } },
  { { 0xdf, (int)"Sleep" } },
  { { 0xe3, (int)"Wake" } },
  { { 0xe5, (int)"WebSearch" } },
  { { 0xe6, (int)"WebFav" } },
  { { 0xe7, (int)"WebRef" } },
  { { 0xe8, (int)"WebStop" } },
  { { 0xe9, (int)"WebForw" } },
  { { 0xea, (int)"WebBack" } },
  { { 0xeb, (int)"MyComp" } },
  { { 0xec, (int)"Mail" } },
  { { 0xed, (int)"MedSel" } },
  { { 0, 0 } },
  { { 0x5364654d, 0x6c65 } },
  { { 0x6c69614d, 0 } },
  { { 0x6f43794d, 0x706d } },
  { { 0x42626557, 0x6b6361 } },
  { { 0x46626557, 0x77726f } },
  { { 0x53626557, 0x706f74 } },
  { { 0x52626557, 0x6665 } },
  { { 0x46626557, 0x7661 } },
  { { 0x53626557, 0x63726165 } },
  { { 0x68, 0x656b6157 } },
  { { 0, 0x65656c53 } },
  { { 0x70, 0x65776f50 } },
  { { 0x72, 0x4d707041 } },
  { { 0x756e65, 0x6e695752 } },
  { { 0, 0x6e69574c } },
  { { 0, 0x6e446750 } },
  { { 0, 0x6e776f44 } },
  { { 0, 0x646e45 } },
  { { 0x68676952, 0x74 } },
  { { 0x7466654c, 0 } },
  { { 0x70556750, 0 } },
  { { 0x7055, 0x656d6f48 } },
  { { 0, 0x73756150 } },
  { { 0x65, 0x746c4152 } },
  { { 0, 0x72737953 } },
  { { 0x71, 0x2f6d754e } },
  { { 0, 0x2c6d754e } },
  { { 0, 0x48626557 } },
  { { 0x656d6f, 0x2b6c6f56 } },
  { { 0, 0x2d6c6f56 } },
  { { 0, 0x6f74734d } },
  { { 0x70, 0x636c6143 } },
  { { 0, 0x6574754d } },
  { { 0, 0x72744352 } },
  { { 0x6c, 0x526d754e } },
  { { 0x72757465, 0x6e } },
  { { 0x7478654e, 0x63617254 } },
  { { 0x6b, 0x614c6e55 } },
  { { 0x62, 0x5841 } },
  { { 0x6a6e614b, 0x69 } },
  { { 0x65646e55, 0x6e696c72 } },
  { { 0x65, 0x6f6c6f43 } },
  { { 0x6e, 0x7441 } },
  { { 0x76657250, 0x63617254 } },
  { { 0x6b, 0x206d754e } },
  { { 0x3d, 0x206d754e } },
  { { 0x2e, 0x6e6559 } },
  { { 0x6f436f4e, 0x6e } },
  { { 0x6e6f43, 0x616e614b } },
  { { 0, 0x353146 } },
  { { 0x343146, 0x333146 } },
  { { 0x323146, 0x313146 } },
  { { 0x7c, 0x2e6d754e } },
  { { 0, 0x306d754e } },
  { { 0, 0x336d754e } },
  { { 0, 0x326d754e } },
  { { 0, 0x316d754e } },
  { { 0, 0x2b6d754e } },
  { { 0, 0x366d754e } },
  { { 0, 0x356d754e } },
  { { 0, 0x346d754e } },
  { { 0, 0x2d6d754e } },
  { { 0, 0x396d754e } },
  { { 0, 0x386d754e } },
  { { 0, 0x376d754e } },
  { { 0, 0x6f726353 } },
  { { 0x6f6c6c6c, 0x6b63 } },
  { { 0x6c6d754e, 0x6b636f } },
  { { 0x303146, 0x3946 } },
  { { 0x3846, 0x3746 } },
  { { 0x3646, 0x3546 } },
  { { 0x3446, 0x3346 } },
  { { 0x3246, 0x3146 } },
  { { 0x73706143, 0x6b636f6c } },
  { { 0, 0x63617053 } },
  { { 0x65, 0x746c414c } },
  { { 0, 0x2a6d754e } },
  { { 0, 0x69685352 } },
  { { 0x7466, 0x73616c53 } },
  { { 0x68, 0x69726550 } },
  { { 0x646f, 0x6d6d6f43 } },
  { { 0x61, 0x4e } },
  { { 0x56, 0x43 } },
  { { 0x58, 0x5a } },
  { { 0x6b636142, 0x73616c73 } },
  { { 0x68, 0x6968534c } },
  { { 0x7466, 0x76617267 } },
  { { 0x65, 0x736f7061 } },
  { { 0x706f7274, 0x6568 } },
  { { 0x696d6553, 0x6f6c6f63 } },
  { { 0x6e, 0x4c } },
  { { 0x4b, 0x4a } },
  { { 0x48, 0x46 } },
  { { 0x44, 0x53 } },
  { { 0x7274434c, 0x6c } },
  { { 0x65746e45, 0x72 } },
  { { 0x61724252, 0x74656b63 } },
  { { 0, 0x6172424c } },
  { { 0x74656b63, 0 } },
  { { 0x50, 0x4f } },
  { { 0x49, 0x55 } },
  { { 0x59, 0x54 } },
  { { 0x52, 0x45 } },
  { { 0x57, 0x51 } },
  { { 0x626154, 0x6b636142 } },
  { { 0x63617073, 0x65 } },
  { { 0x61757145, 0x736c } },
  { { 0x756e694d, 0x73 } },
  { { 0x39, 0x38 } },
  { { 0x37, 0x36 } },
  { { 0x35, 0x34 } },
  { { 0x33, 0x32 } },
  { { 0x31, 0x637345 } },
  { { 0x65746e49, 0x6c616e72 } },
  { { 0x72724520, 0x726f } },
  { { 0x62616e45, 0x2c64656c } },
  { { 0x67694820, 0x75712068 } },
  { { 0x74696c61, 0x79 } },
  { { 0x62616e45, 0x2c64656c } },
  { { 0x776f4c20, 0x61757120 } },
  { { 0x7974696c, 0 } },
  { { 0x5c696e69, 0x6166706d } },
  { { 0x7478742e, 0 } },
  { { 0x5c696e69, 0x742e706d } },
  { { 0x7478, 0x57746547 } },
  { { 0x28706165, 0x61662029 } },
  { { 0x64656c69, 0 } },
  { { 0x5f4d4147, 0x535f504d } },
  { { 0x535f5652, 0x6c437465 } },
  { { 0x4c737361, 0x74696d69 } },
  { { 0x64252873, 0x756f2029 } },
  { { 0x666f2074, 0x6e617220 } },
  { { 0x6567, 0x25207325 } },
  { { 0x53, 0x5c766564 } },
  { { 0x74616863, 0x2e676f6c } },
  { { 0x747874, 0x5d64255b } },
  { { 0x20732520, 0x7325203a } },
  { { 0, 0x28205325 } },
  { { 0x20297325, 0 } },
  { { 0x434d4f43, 0x4e415f4f } },
  { { 0x202d204d, 0x6e6f7277 } },
  { { 0x6e692067, 0x65786564 } },
  { { 0x25203a73, 0x202f2064 } },
  { { 0x6425, 0x434d4f43 } },
  { { 0x4e415f4f, 0x4d } },
  { { 0x69696969, 0x696969 } },
  { { 0x434d4f43, 0x202d204f } },
  { { 0x6e6f7277, 0x6e692067 } },
  { { 0x65786564, 0x25203a73 } },
  { { 0x202f2064, 0x6425 } },
  { { 0x434d4f43, 0x4f } },
  { { 0x69696969, 0x69 } },
  { { 0x554f5247, 0x202d2050 } },
  { { 0x6e6f7277, 0x6e692067 } },
  { { 0x3a786564, 0x642520 } },
  { { 0x554f5247, 0x50 } },
  { { 0x5c696e69, 0x636d6f63 } },
  { { 0x73755f6f, 0x7478742e } },
  { { 0, 0x5c696e69 } },
  { { 0x636d6f63, 0x63765f6f } },
  { { 0x7478742e, 0 } },
  { { 0x71655c67, 0x6d706975 } },
  { { 0x5c746e65, 0x625c7325 } },
  { { 0x255c7365, 0x65622e73 } },
  { { 0x73, 0x71655c67 } },
  { { 0x6d706975, 0x5c746e65 } },
  { { 0x655c7325, 0x255c7071 } },
  { { 0x73255c73, 0x652e2a5c } },
  { { 0x7071, 0x4d5f4c50 } },
  { { 0x4c45444f, 0 } },
  { { 0x7373, 0x6376 } },
  { { 0x7375, 0x69746f56 } },
  { { 0x2320676e, 0x73206425 } },
  { { 0x74726174, 0x62206465 } },
  { { 0x255b2079, 0x5d64 } },
  { { 0x69746f56, 0x2320676e } },
  { { 0x73206425, 0x74726174 } },
  { { 0x62206465, 0x73252079 } },
  { { 0x64255b20, 0x5d } },
  { { 0x69746f56, 0x2320676e } },
  { { 0x73206425, 0x74726174 } },
  { { 0x62206465, 0x64412079 } },
  { { 0x696e696d, 0x61727473 } },
  { { 0x726f74, 0x203a7325 } },
  { { 0x20206425, 0x203a7325 } },
  { { 0x20206425, 0x203a7325 } },
  { { 0x20206425, 0x64252028 } },
  { { 0x2920, 0x25207325 } },
  { { 0x202d2053, 0x2d207325 } },
  { { 0x642520, 0x25207325 } },
  { { 0x73252053, 0 } },
  { { 0x74656956, 0x676e6f63 } },
  { { 0x64257620, 0x3230252e } },
  { { 0x203a2064, 0x3a207325 } },
  { { 0x642520, 0x500a7325 } },
  { { 0x6579616c, 0x203a7372 } },
  { { 0x2f206425, 0x642520 } },
  { { 0x5f444449, 0x5f4d4147 } },
  { { 0x49444544, 0x45544143 } },
  { { 0x44, 0x79616c50 } },
  { { 0x3a737265, 0x20642520 } },
  { { 0x6425202f, 0 } },
  { { 0x20202020, 0x202020 } },
  { { 0x746164, 0x7470 } },
  { { 0x676663, 0x746553 } },
  { { 0x78316f73, 0x656c7977 } },
  { { 0x7975705c, 0x71207769 } },
  { { 0x6e66, 0x5c676663 } },
  { { 0x326e6162, 0x7461642e } },
  { { 0, 0x63696f76 } },
  { { 0x61686365, 0x61747374 } },
  { { 0x737574, 0x736d656d } },
  { { 0x746174, 0x6f6e6769 } },
  { { 0x696c6572, 0x7473 } },
  { { 0x6f6e6769, 0x6572 } },
  { { 0x646e6962, 0x6f6c6572 } },
  { { 0x6461, 0x70756268 } },
  { { 0x65746164, 0 } },
  { { 0x757371, 0x73256967 } },
  { { 0x6573256f, 0x6f732572 } },
  { { 0x6e, 0x72667466 } },
  { { 0, 0x74706d } },
  { { 0x646f, 0x776f6873 } },
  { { 0x666f7270, 0 } },
  { { 0x776f6873, 0x737066 } },
  { { 0x65737072, 0x706d6274 } },
  { { 0, 0x6f6c7072 } },
  { { 0x6461, 0x6e657072 } },
  { { 0x64, 0x74737072 } },
  { { 0x747261, 0x64616c6d } },
  { { 0x70616d64, 0 } },
  { { 0x65726c6d, 0x65766f6d } },
  { { 0x70616d, 0x68636c6d } },
  { { 0x65676e61, 0x72646e65 } },
  { { 0x656c75, 0x68636c6d } },
  { { 0x65676e61, 0x6d727563 } },
  { { 0x7061, 0x68636c6d } },
  { { 0x65676e61, 0x70616d } },
  { { 0x6c636c6d, 0x726165 } },
  { { 0x696c6c6d, 0x7473 } },
  { { 0x73766564, 0x6e697672 } },
  { { 0x6f66, 0x74766564 } },
  { { 0x73666172, 0x7672 } },
  { { 0x74766564, 0x666172 } },
  { { 0x65766564, 0x706378 } },
  { { 0x61656863, 0x74656474 } },
  { { 0, 0x70617773 } },
  { { 0x79616c70, 0x7265 } },
  { { 0x6572706d, 0x746c7573 } },
  { { 0x73, 0x74736572 } },
  { { 0x6d747261, 0x7061 } },
  { { 0x7478656e, 0x70616d } },
  { { 0x696d6461, 0x7961736e } },
  { { 0, 0x74796173 } },
  { { 0x6d6165, 0x796173 } },
  { { 0x74616863, 0x6f636f74 } },
  { { 0x6c6f736e, 0x65 } },
  { { 0x736e6f63, 0x74656c6f } },
  { { 0x656d69, 0x6e776f64 } },
  { { 0x7473696c, 0 } },
  { { 0x79616c70, 0x70697265 } },
  { { 0, 0x7473696c } },
  { { 0x696d6461, 0x736e } },
  { { 0x61656c63, 0x6e616272 } },
  { { 0, 0x72617473 } },
  { { 0x6d646174, 0x6e69 } },
  { { 0x696c6c63, 0x7473 } },
  { { 0x7473696c, 0 } },
  { { 0x696e6162, 0x726f706d } },
  { { 0x74, 0x726e6162 } },
  { { 0x766f6d65, 0x65 } },
  { { 0x6c6e6162, 0x747369 } },
  { { 0x696e6162, 0x70 } },
  { { 0x6e6162, 0x6b63696b } },
  { { 0, 0x6a767273 } },
  { { 0x6d6e696f, 0x6773 } },
  { { 0x70767273, 0x77737361 } },
  { { 0x64726f, 0x61767273 } },
  { { 0x6e696d64, 0 } },
  { { 0x74767273, 0x74 } },
  { { 0x73767273, 0x74636570 } },
  { { 0x726f7461, 0x73 } },
  { { 0x61767273, 0x6b746b } },
  { { 0x766e6c63, 0x6563696f } },
  { { 0x74616863, 0 } },
  { { 0x76767273, 0x6563696f } },
  { { 0x74616863, 0 } },
  { { 0x63767273, 0x6674 } },
  { { 0x63767273, 0x64706f6f } },
  { { 0x6669, 0x62767273 } },
  { { 0x6265756c, 0x74 } },
  { { 0x76767273, 0x6168636d } },
  { { 0x74, 0x74767273 } },
  { { 0x6c6d6165, 0x6b636f } },
  { { 0x65746f76, 0x74736572 } },
  { { 0x747261, 0x65746f76 } },
  { { 0x6e616863, 0x616d6567 } },
  { { 0x70, 0x61767273 } },
  { { 0x6e69706b, 0x67 } },
  { { 0x61767273, 0x6c64696b } },
  { { 0x65, 0x63767273 } },
  { { 0x74656d70, 0x68 } },
  { { 0x63767273, 0x6d696c70 } },
  { { 0, 0x63767273 } },
  { { 0x63616d6c, 0 } },
  { { 0x63767273, 0x6461726c } },
  { { 0, 0x63767273 } },
  { { 0x696e736c, 0 } },
  { { 0x63767273, 0x64656d6c } },
  { { 0, 0x63767273 } },
  { { 0x676e656c, 0 } },
  { { 0x62767273, 0x64 } },
  { { 0x65767273, 0x63 } },
  { { 0x66767273, 0x66 } },
  { { 0x61767273, 0x62 } },
  { { 0x76767273, 0x6d } },
  { { 0x746573, 0x61746f54 } },
  { { 0x6c70206c, 0x72657961 } },
  { { 0x25203a73, 0x64 } },
  { { 0x5d64255b, 0x20732520 } },
  { { 0x6c6c696b, 0x25203a73 } },
  { { 0x20202064, 0x74616564 } },
  { { 0x203a7368, 0x20206425 } },
  { { 0x6e697020, 0x25203a67 } },
  { { 0x64, 0x696c6176 } },
  { { 0x6e6f2064, 0x72657320 } },
  { { 0x20726576, 0x796c6e6f } },
  { { 0, 0x63696f56 } },
  { { 0x68632065, 0x69207461 } },
  { { 0x69642073, 0x6c626173 } },
  { { 0x6465, 0x63696f56 } },
  { { 0x68632065, 0x69207461 } },
  { { 0x6e652073, 0x656c6261 } },
  { { 0x64, 0x63696f56 } },
  { { 0x68632065, 0x69207461 } },
  { { 0x6f6e2073, 0x76612074 } },
  { { 0x616c6961, 0x20656c62 } },
  { { 0x68746977, 0x73696420 } },
  { { 0x656c6261, 0x6f732064 } },
  { { 0x73646e75, 0 } },
  { { 0x63696f56, 0x68632065 } },
  { { 0x69207461, 0x6f6e2073 } },
  { { 0x76612074, 0x616c6961 } },
  { { 0x20656c62, 0x73206e69 } },
  { { 0x6c676e69, 0x6c702065 } },
  { { 0x72657961, 0 } },
  { { 0x76726553, 0x56207265 } },
  { { 0x6563696f, 0x61686320 } },
  { { 0x68632074, 0x65676e61 } },
  { { 0x203a2064, 0x7325 } },
  { { 0x73736170, 0x64726f77 } },
  { { 0x20736920, 0x206f6f74 } },
  { { 0x676e6f6c, 0 } },
  { { 0x2077654e, 0x696d6461 } },
  { { 0x6170206e, 0x6f777373 } },
  { { 0x69206472, 0x65732073 } },
  { { 0x2e74, 0x76726553 } },
  { { 0x6a207265, 0x206e696f } },
  { { 0x7373656d, 0x20656761 } },
  { { 0x61736964, 0x64656c62 } },
  { { 0, 0x76726553 } },
  { { 0x6a207265, 0x206e696f } },
  { { 0x7373656d, 0x20656761 } },
  { { 0x3a746573, 0x732520 } },
  { { 0x696d6461, 0x6170206e } },
  { { 0x6f777373, 0x69206472 } },
  { { 0x69642073, 0x6c626173 } },
  { { 0x6465, 0x79616c50 } },
  { { 0x69207265, 0x64252064 } },
  { { 0x746f6e20, 0x756f6620 } },
  { { 0x646e, 0x6e207325 } },
  { { 0x6620746f, 0x646e756f } },
  { { 0x7355202e, 0x696c2065 } },
  { { 0x63207473, 0x616d6d6f } },
  { { 0x6120646e, 0x7020646e } },
  { { 0x6579616c, 0x64692072 } },
  { { 0x656c7020, 0x2e657361 } },
  { { 0, 0x65726f4d } },
  { { 0x20732520, 0x79616c70 } },
  { { 0x20737265, 0x6e756f66 } },
  { { 0x55202e64, 0x6c206573 } },
  { { 0x20747369, 0x6d6d6f63 } },
  { { 0x20646e61, 0x20646e61 } },
  { { 0x79616c70, 0x69207265 } },
  { { 0x6c702064, 0x65736165 } },
  { { 0x2e, 0x7373654d } },
  { { 0x73656761, 0x6f726620 } },
  { { 0x6c70206d, 0x72657961 } },
  { { 0x20646920, 0x28206425 } },
  { { 0x20297325, 0x20657261 } },
  { { 0x20746f6e, 0x6f6e6769 } },
  { { 0x20646572, 0x776f6e } },
  { { 0x7373654d, 0x73656761 } },
  { { 0x6f726620, 0x6c70206d } },
  { { 0x72657961, 0x20646920 } },
  { { 0x28206425, 0x20297325 } },
  { { 0x20657261, 0x6f6e6769 } },
  { { 0x20646572, 0x776f6e } },
  { { 0x6e776f44, 0x64616f6c } },
  { { 0x73617420, 0x203a736b } },
  { { 0x6425, 0x79616c70 } },
  { { 0x23207265, 0x69206425 } },
  { { 0x25203a70, 0x73 } },
  { { 0x79616c70, 0x70697265 } },
  { { 0x69616620, 0x64656c } },
  { { 0x206e6162, 0x7473696c } },
  { { 0x20736920, 0x74706d65 } },
  { { 0x79, 0x20296425 } },
  { { 0x25207325, 0x73 } },
  { { 0x20296425, 0x25207325 } },
  { { 0x50492073, 0x7325203a } },
  { { 0, 0x656d6974 } },
  { { 0x7466656c, 0x3025203a } },
  { { 0x253a6432, 0x643230 } },
  { { 0x6d726570, 0x6e656e61 } },
  { { 0x61622074, 0x6e } },
  { { 0x696e6162, 0x61662070 } },
  { { 0x64656c69, 0 } },
  { { 0x4c6e6142, 0x20747369 } },
  { { 0x65646461, 0x75203a64 } },
  { { 0x3a726573, 0x20732520 } },
  { { 0x203a7069, 0x68207325 } },
  { { 0x7372756f, 0x6425203a } },
  { { 0, 0x6f727245 } },
  { { 0x6e203a72, 0x6176206f } },
  { { 0x2064696c, 0x61205049 } },
  { { 0x73657264, 0x73 } },
  { { 0x6f727245, 0x75203a72 } },
  { { 0x6e726573, 0x20656d61 } },
  { { 0x206f6f74, 0x676e6f6c } },
  { { 0, 0x726e6162 } },
  { { 0x766f6d65, 0x61662065 } },
  { { 0x64656c69, 0 } },
  { { 0x206e6162, 0x6f6d6572 } },
  { { 0x646576, 0x4c6e6142 } },
  { { 0x20747369, 0x27732527 } },
  { { 0x706d6920, 0x6574726f } },
  { { 0x69202c64, 0x736d6574 } },
  { { 0x64646120, 0x203a6465 } },
  { { 0x2f206425, 0x642520 } },
  { { 0x61656843, 0x676e6974 } },
  { { 0x74656420, 0x69746365 } },
  { { 0x25206e6f, 0x73692064 } },
  { { 0x776f6e20, 0x46464f20 } },
  { { 0, 0x61656843 } },
  { { 0x676e6974, 0x74656420 } },
  { { 0x69746365, 0x25206e6f } },
  { { 0x73692064, 0x776f6e20 } },
  { { 0x4e4f20, 0x20296425 } },
  { { 0x5d73255b, 0x64696120 } },
  { { 0x6425203a, 0x6d646120 } },
  { { 0x5b64253a, 0x205d6425 } },
  { { 0x253a6b74, 0x66312e32 } },
  { { 0x3a746920, 0x312e3225 } },
  { { 0x746c2066, 0x2e32253a } },
  { { 0x6631, 0x696f5620 } },
  { { 0x63206563, 0x20746168 } },
  { { 0x79616c70, 0x3a737265 } },
  { { 0x642520, 0x20202020 } },
  { { 0x5d64255b, 0x732520 } },
  { { 0x76726553, 0x56207265 } },
  { { 0x6563696f, 0x61686320 } },
  { { 0x203a2074, 0x7325 } },
  { { 0x79616c50, 0x6e207265 } },
  { { 0x6620746f, 0x646e756f } },
  { { 0, 0x64257325 } },
  { { 0x73252029, 0x73252020 } },
  { { 0, 0x656d6974 } },
  { { 0x642520, 0x67617266 } },
  { { 0x64252073, 0 } },
  { { 0x6e696f70, 0x25207374 } },
  { { 0x64, 0x54454e47 } },
  { { 0x5f4c4d5f, 0x6e616843 } },
  { { 0x6e456567, 0x6c755264 } },
  { { 0x20292865, 0x6c696166 } },
  { { 0x6465, 0x25746863 } },
  { { 0x25626973, 0x7373 } },
  { { 0x6e6e6163, 0 } },
  { { 0x6c61, 0x25746863 } },
  { { 0x73, 0x767033 } },
  { { 0x65732563, 0x7061 } },
  { { 0x777468, 0x25687325 } },
  { { 0x6a657473, 0 } },
  { { 0x736f6b74, 0 } },
  { { 0x61747325, 0x73256c } },
  { { 0x6863, 0x66716c } },
  { { 0x73256863, 0x25616e65 } },
  { { 0x73, 0x726774 } },
  { { 0x736564, 0x61732563 } },
  { { 0x7325746c, 0 } },
  { { 0x6d6165, 0x61732563 } },
  { { 0x6c, 0x65687468 } },
  { { 0, 0x73256863 } },
  { { 0x6f6d, 0x6d6174 } },
  { { 0x73256843, 0x73252073 } },
  { { 0x73256261, 0 } },
  { { 0x746165, 0x6e65 } },
  { { 0x64656c, 0x65646e55 } },
  { { 0x656e6966, 0x73252064 } },
  { { 0x73257061, 0 } },
  { { 0x6577, 0x6e6f } },
  { { 0x696c6156, 0x6e692064 } },
  { { 0x70657220, 0x2079616c } },
  { { 0x65646f6d, 0x6c6e6f20 } },
  { { 0x79, 0x6c706552 } },
  { { 0x42207961, 0x6153706d } },
  { { 0x73206576, 0x74207465 } },
  { { 0x6425206f, 0x73706620 } },
  { { 0x6966202c, 0x616e656c } },
  { { 0x203a656d, 0x7325 } },
  { { 0x63657053, 0x6f746174 } },
  { { 0x6e6f2072, 0x6320796c } },
  { { 0x73206e61, 0x20657661 } },
  { { 0x6c706572, 0x7961 } },
  { { 0x20657355, 0x74737072 } },
  { { 0x20747261, 0x73206f74 } },
  { { 0x74726174, 0x70657220 } },
  { { 0x2079616c, 0x73726966 } },
  { { 0x2e74, 0x6c706552 } },
  { { 0x73207961, 0x64657661 } },
  { { 0, 0x6c706552 } },
  { { 0x73207961, 0x20657661 } },
  { { 0x72617473, 0x646574 } },
  { { 0x6f6c6552, 0x73206461 } },
  { { 0x65636375, 0x75667373 } },
  { { 0x6c, 0x6f6c6552 } },
  { { 0x6e696461, 0x704d2067 } },
  { { 0x646e6942, 0x6c696620 } },
  { { 0x25203a65, 0x73 } },
  { { 0x72657375, 0x5f706d5c } },
  { { 0x646e6962, 0x7379656b } },
  { { 0x7478742e, 0 } },
  { { 0x6d6d6f43, 0x20646e61 } },
  { { 0x6e207369, 0x6120746f } },
  { { 0x6c696176, 0x656c6261 } },
  { { 0x726f6620, 0x696c6320 } },
  { { 0x73746e65, 0 } },
  { { 0x61647055, 0x676e6974 } },
  { { 0x206e6920, 0x636f7270 } },
  { { 0x737365, 0x696c6e55 } },
  { { 0x6574696d, 0x75712064 } },
  { { 0x736b6369, 0x20657661 } },
  { { 0x61656863, 0x74 } },
  { { 0x5c766564, 0x6f6d656d } },
  { { 0x695f7972, 0x6d61676e } },
  { { 0x5f625f65, 0x252d6425 } },
  { { 0x2d643230, 0x64323025 } },
  { { 0x30252d2d, 0x252d6432 } },
  { { 0x2d643230, 0x64323025 } },
  { { 0x7478742e, 0 } },
  { { 0x5c766564, 0x6f6d656d } },
  { { 0x695f7972, 0x6d61676e } },
  { { 0x5f615f65, 0x252d6425 } },
  { { 0x2d643230, 0x64323025 } },
  { { 0x30252d2d, 0x252d6432 } },
  { { 0x2d643230, 0x64323025 } },
  { { 0x7478742e, 0 } },
  { { 0x6f6e6749, 0x20646572 } },
  { { 0x79616c70, 0x3a737265 } },
  { { 0x642520, 0x79616c70 } },
  { { 0x69207265, 0x64252064 } },
  { { 0, 0x79616c70 } },
  { { 0x69207265, 0x64252064 } },
  { { 0x7325202c, 0 } },
  { { 0x65726320, 0x64657461 } },
  { { 0, 0x75736e75 } },
  { { 0x726f7070, 0x20646574 } },
  { { 0x73206e6f, 0x65767265 } },
  { { 0x72, 0x63736964 } },
  { { 0x656e6e6f, 0x64657463 } },
  { { 0, 0x4e475f63 } },
  { { 0x535f5445, 0x74636570 } },
  { { 0x726f7461, 0x6c727443 } },
  { { 0x73493a3a, 0x65646f4d } },
  { { 0x696c6156, 0x20292864 } },
  { { 0x6c696166, 0x6465 } },
  { { 0x25207325, 0x70662064 } },
  { { 0x73, 0x25207325 } },
  { { 0x66322e31, 0x78 } },
  { { 0x203a7325, 0x312e3125 } },
  { { 0x7866, 0x203a7325 } },
  { { 0x302e3125, 0x7866 } },
  { { 0x203a7325, 0x64323025 } },
  { { 0x3230253a, 0x64252e64 } },
  { { 0x25202f20, 0x3a643230 } },
  { { 0x64323025, 0x64252e } },
  { { 0x4e475f63, 0x535f5445 } },
  { { 0x74636570, 0x726f7461 } },
  { { 0x6c727443, 0x69463a3a } },
  { { 0x61436c6c, 0x6172656d } },
  { { 0x66202928, 0x656c6961 } },
  { { 0x64, 0x4e475f63 } },
  { { 0x535f5445, 0x74636570 } },
  { { 0x726f7461, 0x6c727443 } },
  { { 0x69463a3a, 0x61536c6c } },
  { { 0x61436576, 0x6172656d } },
  { { 0x66202928, 0x656c6961 } },
  { { 0x64, 0x4e475f63 } },
  { { 0x535f5445, 0x74636570 } },
  { { 0x726f7461, 0x6c727443 } },
  { { 0x70553a3a, 0x65746164 } },
  { { 0x646e6552, 0x61447265 } },
  { { 0x29286174, 0x69616620 } },
  { { 0x64656c, 0x6c727443 } },
  { { 0x61746f52, 0x28586574 } },
  { { 0x61662029, 0x64656c69 } },
  { { 0, 0x6c727443 } },
  { { 0x61746f52, 0x285a6574 } },
  { { 0x61662029, 0x64656c69 } },
  { { 0, 0x6c727443 } },
  { { 0x6d6f6f5a, 0x66202928 } },
  { { 0x656c6961, 0x64 } },
  { { 0x6c706572, 0x625c7961 } },
  { { 0x255c706d, 0x30255f73 } },
  { { 0x305f6432, 0x2e313030 } },
  { { 0x706d62, 0x65766153 } },
  { { 0x64252064, 0x504d4220 } },
  { { 0x6c696620, 0x28207365 } },
  { { 0x255f7325, 0x5f643230 } },
  { { 0x3f3f3f3f, 0x706d622e } },
  { { 0x6f742029, 0x70657220 } },
  { { 0x5c79616c, 0x20706d62 } },
  { { 0x646c6f66, 0x7265 } },
  { { 0x256d6143, 0x63 } },
  { { 0x61706d5c, 0x736d696e } },
  { { 0x612e2a5c, 0x6d6e } },
  { { 0x65726376, 0x79616c70 } },
  { { 0, 0x6c706572 } },
  { { 0x625c7961, 0x255c706d } },
  { { 0x30255f73, 0x255f6432 } },
  { { 0x2e643430, 0x706d62 } },
  { { 0x3a737046, 0x2d642520 } },
  { { 0x252d6425, 0x64252d64 } },
  { { 0x2d64252d, 0x252d6425 } },
  { { 0x64252d64, 0x2d64252d } },
  { { 0xa6425, 0x253a7364 } },
  { { 0xa64, 0x3a736572 } },
  { { 0x78642520, 0x25786425 } },
  { { 0x3a462064, 0x74206425 } },
  { { 0x64253a62, 0x62363120 } },
  { { 0x2064253a, 0x253a6d74 } },
  { { 0x78642064, 0x253a6e74 } },
  { { 0x64252f64, 0x706d6420 } },
  { { 0xa64253a, 0 } },
  { { 0x3a4d4152, 0xa642520 } },
  { { 0, 0x636f7270 } },
  { { 0x71657266, 0x6425203a } },
  { { 0xa, 0x3a786667 } },
  { { 0x25205b20, 0x205d2064 } },
  { { 0xa7325, 0x7373694d } },
  { { 0x3a6e6f69, 0xa732520 } },
  { { 0, 0x656d6954 } },
  { { 0x3025203a, 0x253a6432 } },
  { { 0x3a643230, 0x64323025 } },
  { { 0xa, 0x65746144 } },
  { { 0x3025203a, 0x252d6432 } },
  { { 0x2d643230, 0xa6425 } },
  { { 0x79616c50, 0x203a7265 } },
  { { 0xa7325, 0x626f6c67 } },
  { { 0x745f6c61, 0x69747365 } },
  { { 0x25203a6b, 0x64 } },
  { { 0x6c6c6120, 0x64252029 } },
  { { 0x25202f20, 0xa64 } },
  { { 0x29642520, 0x20642520 } },
  { { 0x6425202f, 0xa } },
  { { 0x7461440a, 0x25203a65 } },
  { { 0x30252d64, 0x252d6432 } },
  { { 0x20643230, 0x69542020 } },
  { { 0x203a656d, 0x64323025 } },
  { { 0x3230253a, 0x30253a64 } },
  { { 0xa6432, 0x742b61 } },
  { { 0x74656e69, 0x74617473 } },
  { { 0x7478742e, 0 } },
  { { 0x45444e55, 0x35353246 } },
  { { 0, 0x4e475f63 } },
  { { 0x535f5445, 0x74537672 } },
  { { 0x3a737461, 0x496c503a } },
  { { 0x734d766e, 0x2029286c } },
  { { 0x6f727265, 0x72 } },
  { { 0x6c632020, 0x2064253a } },
  { { 0x253a6c73, 0x776f2064 } },
  { { 0x2064253a, 0x253a776e } },
  { { 0x64, 0x38772020 } },
  { { 0x6425203a, 0 } },
  { { 0x35772020, 0x6425203a } },
  { { 0, 0x34772020 } },
  { { 0x6425203a, 0 } },
  { { 0x6e692020, 0x3a786564 } },
  { { 0x20642520, 0x203a7774 } },
  { { 0x20206425, 0x7367616d } },
  { { 0x3a657a69, 0x642520 } },
  { { 0x642520, 0x6d742020 } },
  { { 0x203a7369, 0x77206425 } },
  { { 0x73706165, 0x3a } },
  { { 0x70732020, 0x3225203a } },
  { { 0x2066322e, 0x3a746d20 } },
  { { 0x2e322520, 0x6634 } },
  { { 0x20296425, 0x6425 } },
  { { 0x65686320, 0x73657461 } },
  { { 0x6425203a, 0xa } },
  { { 0x202c, 0x766e6920 } },
  { { 0x3a6c736d, 0x20 } },
  { { 0x2964250a, 0xa732520 } },
  { { 0, 0x79616c70 } },
  { { 0x3a737265, 0xa642520 } },
  { { 0, 0x76726553 } },
  { { 0x69207265, 0x206f666e } },
  { { 0x65766173, 0x203a2064 } },
  { { 0x7325, 0x5c766564 } },
  { { 0x69767273, 0x5c6f666e } },
  { { 0x252d7325, 0x30252d64 } },
  { { 0x252d6432, 0x5f643230 } },
  { { 0x64323025, 0x3230252d } },
  { { 0x30252d64, 0x742e6432 } },
  { { 0x7478, 0x6f727245 } },
  { { 0x65722072, 0x6e696461 } },
  { { 0x25272067, 0x550a2773 } },
  { { 0x6665646e, 0x64656e69 } },
  { { 0x72726520, 0x726f } },
  { { 0x6f727245, 0x65722072 } },
  { { 0x6e696461, 0x25272067 } },
  { { 0x4c202773, 0x3a656e69 } },
  { { 0x20642520, 0x6c6f4320 } },
  { { 0x3a6e6d75, 0x20642520 } },
  { { 0x7325203e, 0 } },
  { { 0x61666544, 0x20746c75 } },
  { { 0x6942704d, 0x654b646e } },
  { { 0x66207379, 0x20656c69 } },
  { { 0x61657263, 0x3a646574 } },
  { { 0x732520, 0x6e6e6143 } },
  { { 0x6320746f, 0x74616572 } },
  { { 0x65642065, 0x6c756166 } },
  { { 0x704d2074, 0x646e6942 } },
  { { 0x7379654b, 0x25203a20 } },
  { { 0x73, 0x5c696e69 } },
  { { 0x625f706d, 0x5f646e69 } },
  { { 0x61666564, 0x2e746c75 } },
  { { 0x747874, 0x756e656d } },
  { { 0x6f6f6863, 0x6573 } },
  { { 0x756e656d, 0x6e756f73 } },
  { { 0x64, 0x5f796173 } },
  { { 0x6d616574, 0 } },
};
int g_1020da58 = 198;
int g_1020da5c = 160;
struct s_GAM_modeName g_1020da60[3] = {
  { { 1, 0x3e8 } },
  { { 2, 0x3e9 } },
  { { 3, 0x3ea } },
};
int g_1020da78[71] = { 0, 2 };
unsigned int g_1020db94[31] = {
  1, 2, 4, 6, 7, 8, 9, 11, 12, 14, 15, 17,
  18, 19, 21, 22, 23, 25, 26, 27, 28, 59, 3, 5,
  13, 16, 24, 31, 32, 49,
};
struct s_GAM_srvOpt g_1020dc10 = { { 3, 0x40400000, (int)"Easy", (int)"Normal", (int)"Hard", (int)"Vietnam", 0x340074, 0x6800a8, 0x280118, 0x1c0240, 0x74656956, 0x6d616e, 0x64726148, 0, 0x6d726f4e, 0x6c61, 0x79736145, 0, 0x54454e47, 0x6e69465f, 0x696c4364, 0x28746e65, 0x20296425, 0x6c696166, 0x6465, 0x54454e47, 0x6e65535f, 0x73654d64, 0x65676173, 0x65536f54, 0x72657672, 0x31303020, 0, 0x54454e47, 0x5652535f, 0x67734d5f, 0x74736554, 0x756f203a, 0x666f2074, 0x6e617220, 0x6567, 0x54454e47, 0x6e65535f, 0x73654d64, 0x65676173, 0x6c436f54, 0x746e6569, 0x64255b20, 0x3030205d, 0x31, 0x5f4d544e, 0x5f565253, 0x41455243, 0x4c504554, 0x52455941, 0x65732032, 0x6f74646e, 0x72696420, 0x20746365, 0x20206425, 0x616c6620, 0x203a7367, 0x6425, 0x64323025, 0x3230253a, 0x30253a64, 0x252e6432, 0x3a643330, 0x20, 0x5f4d544e, 0x5f565253, 0x41455243, 0x4c504554, 0x52455941, 0x65732032, 0x6f74646e, 0x61727420, 0x64252066, 0x66202020, 0x7367616c, 0x6425203a, 0, 0x54454e47, 0x4e4c435f, 0x67734d5f, 0x74736554, 0x756f203a, 0x666f2074, 0x6e617220, 0x6567, 0x646e6573, 0x20642520, 0x41206f74, 0x6c436c6c, 0x746e6569, 0x73 } };
float g_10210c40[3] = { 0.0f, 0.0f, 0.600000024f };
char g_10210c60[128] = {
  6, 32, 32, 32, 104, 101, 97, 100, 0, 0, 0, 0,
  0, 0, 0, 0, 6, 32, 32, 32, 101, 121, 101, 115,
  0, 0, 0, 0, 0, 0, 0, 0, 4, 32, 32, 32,
  108, 101, 102, 116, 108, 101, 103, 0, 0, 0, 0, 0,
  5, 32, 32, 32, 114, 105, 103, 104, 116, 108, 101, 103,
  0, 0, 0, 0, 2, 32, 32, 32, 108, 101, 102, 116,
  97, 114, 109, 0, 0, 0, 0, 0, 3, 32, 32, 32,
  114, 105, 103, 104, 116, 97, 114, 109, 0, 0, 0, 0,
  0, 32, 32, 32, 98, 111, 100, 121, 102, 114, 111, 110,
  116, 0, 0, 0, 1, 32, 32, 32, 98, 111, 100, 121,
  98, 97, 99, 107,
};
class c_Vector3 g_10210ce0[12] = {
  { { 0x3fc00000, 0, 0x40000000 } },
  { { 0xbfc00000, 0, 0x40000000 } },
  { { 0, 0x3fc00000, 0x40000000 } },
  { { 0, 0xbfc00000, 0x40000000 } },
  { { 0x40800000, 0, 0x40400000 } },
  { { 0xc0800000, 0, 0x40400000 } },
  { { 0, 0x40800000, 0x40400000 } },
  { { 0, 0xc0800000, 0x40400000 } },
  { { 0x40800000, 0, 0x40a00000 } },
  { { 0xc0800000, 0, 0x40a00000 } },
  { { 0, 0x40800000, 0x40a00000 } },
  { { 0, 0xc0800000, 0x40a00000 } },
};
unsigned int g_10210d70[3] = { 12, 5, 1 };
int g_10210d7c[3][15] = {
  { 0x321, 0x37a, 0x37d, 0x380, 0x37c, 0x37f, 0x382, 0x370, 0x371, 0x372, 0x373, 0x374 },
  { 0x322, 0x370, 0x374, 0x37f, 0x382 },
  { 0x323 },
};
int g_10210e30[72] = {
  0, 0, 0, 0x2ae2, 0x2ae3, 0x28a4, 0x2adc, 0x2add, 0x28a1, 0x2ada, 0x2adb, 0x28a0,
  0x2ade, 0x2adf, 0x28a2, 0x2ae0, 0x2ae1, 0x28a3, 82, 79, 80, 81, 75, 76,
  77, 71, 72, 73, 1, 2, 3, 4, 5, 6, 7, 8,
  9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 21,
  22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 49,
  50, 51, 52, 53, 54, 55, 56, 58, 59, 60, 61, 62,
};
unsigned int g_10210f58[3][2] = {
  { 70, 100 },
  { 60, 90 },
  { 120, 120 },
};
int g_10210fa4[8] = { 27, 11, 14, 17, 14, 17, 14, 17 };
int g_10210fc4[4][8] = {
  { 0, 2, 5, 7, 3, 1, 6, 4 },
  { 3, 1, 4, 6, 5, 0, 7, 2 },
  { 6, 0, 3, 2, 5, 1, 7, 4 },
  { 4, 7, 2, 1, 6, 5, 3 },
};
char *g_10211044[6] = { (char *)"torso fire", (char *)"torso fire", (char *)"lhand fire", (char *)"rhand fire", (char *)"lleg fire", (char *)"rleg fire" };
int g_1021105c[12] = { 5, 10, 16, 21, 24, 11, 0, 2, 7, 14, 19, -1 };
unsigned char g_1021108c[7][7][2] = {
  {
  { 255, 255 },
  { 255, 255 },
  { 30, 30 },
  { 31 },
  { 1, 1 },
  { 255, 255 },
  { 255, 255 },
},
  {
  { 255, 255 },
  { 27, 28 },
  { 29, 30 },
  { 31 },
  { 1, 2 },
  { 3, 4 },
  { 255, 255 },
},
  {
  { 25, 25 },
  { 25, 26 },
  { 26, 29 },
  { 29, 2 },
  { 2, 5 },
  { 5, 6 },
  { 6, 6 },
},
  {
  { 23, 24 },
  { 23, 24 },
  { 21, 26 },
  { 255, 255 },
  { 5, 10 },
  { 7, 8 },
  { 7, 8 },
},
  {
  { 22, 22 },
  { 21, 22 },
  { 18, 21 },
  { 13, 18 },
  { 10, 13 },
  { 9, 10 },
  { 9, 9 },
},
  {
  { 255, 255 },
  { 19, 20 },
  { 17, 18 },
  { 15, 16 },
  { 13, 14 },
  { 11, 12 },
  { 255, 255 },
},
  {
  { 255, 255 },
  { 255, 255 },
  { 17, 17 },
  { 15, 16 },
  { 14, 14 },
  { 255, 255 },
  { 255, 255 },
},
};
struct s_GAM_bone96 g_102110f0[6] = {
  { { 0x17, 6 } },
  { { 0xb, 0 } },
  { { 0xe, 2 } },
  { { 0x13, 3 } },
  { { 2, 4 } },
  { { 7, 5 } },
};
class c_Vector3 g_10211120[10] = {
  { { 0, 0, 0 } },
  { { 0, 0, 0x3f800000 } },
  { { 0x3f800000, 0, 0 } },
  { { 0, 0x3f800000, 0 } },
  { { 0xbf800000, 0, 0 } },
  { { 0, 0xbf800000, 0 } },
  { { 0x3f800000, 0, 0x3f800000 } },
  { { 0, 0x3f800000, 0x3f800000 } },
  { { 0xbf800000, 0, 0x3f800000 } },
  { { 0, 0xbf800000, 0x3f800000 } },
};
float g_102195bc[26] = {
  20.0f, 45.0f, 20.0f, 30.0f, 10.0f, 60.0f, 20.0f, 70.0f, 1.0f, 1.0f, 10.0f, 10.0f,
  10.0f, 15.0f, 20.0f, 5.0f, 10.0f, 20.0f, 3.0f, 5.0f, 5.0f, 5.0f, 5.0f, 5.0f,
  5.0f, 5.0f,
};
float g_10219624[26] = {
  0.5f, 1.0f, 1.0f, 1.0f, 1.0f, 0.300000012f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f,
  1.0f, 1.0f, 0.300000012f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.5f, 0.5f, 0.5f, 0.5f,
  0.5f, 0.5f,
};
int g_1021968c[26] = {
  1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 0,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1,
};
int g_102196f4[26] = {
  1, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1,
};
int g_1021975c[94] = {
  0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 1,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0x5c696e69, 0x65657073, 0x742e6863, 0x203a7478, 0x756f7267, 0x64252070, 0x7665202c, 0x20746e65, 0x2d206425, 0x6f6f7420,
  0x6e616d20, 0x61762079, 0x74616972, 0x736e6f69, 0x616d2820, 0x73692078, 0x29642520, 0, 0x5c696e69, 0x65657073, 0x742e6863, 0x203a7478,
  0x6e657665, 0x756f2074, 0x666f2074, 0x6e617220, 0x203a6567, 0x28206425, 0x2078616d, 0x25207369, 0x2964, 0x5c696e69, 0x65657073, 0x742e6863,
  0x203a7478, 0x756f7267, 0x756f2070, 0x666f2074, 0x6e617220, 0x203a6567, 0x28206425, 0x2078616d, 0x25207369, 0x2964, 0x5c696e69, 0x65657073,
  0x742e6863, 0x7478, 0x5053, 0x696969, 0x5f4d4147, 0x76727543, 0x646e5365, 0x6572435f, 0x28657461, 0x61662029, 0x64656c69, 0,
  0x5f4d4147, 0x76727543, 0x646e5365, 0x63465f73, 0x20292865, 0x65646e75, 0x656e6966, 0x79742064, 0x203a6570, 0x6425,
};
float g_102198d4 = 1.0f;
int g_102198d8 = 1;
int g_102198dc = 1;
int g_102198e0 = 1;
int g_102198e4 = 1;
char g_102198e8[90][30] = {
  { 119, 95, 110, 101, 119 },
  { 119, 95, 109, 111, 100, 101, 108 },
  { 119, 95, 117, 115, 101 },
  { 119, 95, 109, 97, 103, 97, 122, 105, 110, 101 },
  { 119, 95, 101, 120, 116 },
  { 97, 95, 97, 109, 109, 111, 116, 121, 112, 101 },
  { 119, 95, 105, 116, 101, 109 },
  { 119, 95, 115, 108, 111, 116 },
  { 119, 95, 101, 113, 112 },
  { 119, 95, 97, 110, 105, 109, 103, 114, 111, 117, 112 },
  { 119, 95, 98, 95, 110, 101, 119 },
  { 119, 95, 98, 95, 114, 101, 112, 101, 97, 116 },
  { 119, 95, 98, 95, 109, 97, 103, 97, 122, 105, 110, 101 },
  { 119, 95, 98, 95, 115, 110, 100 },
  { 119, 95, 98, 95, 104, 101, 97, 114, 100, 105, 115, 116 },
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 114, 117,
  110,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 119, 97,
  108, 107,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 115, 116,
  97, 110, 100,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 99, 114,
  111, 117, 99, 104,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 108, 105,
  101,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 102, 105,
  114, 101, 99, 104, 110, 103,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 116, 105,
  109, 101, 99, 104, 110, 103,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 97, 105,
  109, 109, 111, 118, 101,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 97, 105,
  109, 115, 116, 97, 110, 100,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 97, 105,
  109, 99, 114, 111, 117, 99, 104,
},
  {
  119, 95, 98, 95, 97, 99, 99, 117, 114, 95, 97, 105,
  109, 108, 105, 101,
},
  { 119, 95, 98, 95, 97, 105, 95, 117, 115, 101 },
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 115, 110, 100,
  95, 114, 101, 118,
},
  { 119, 95, 98, 95, 115, 104, 111, 116 },
  { 119, 95, 98, 95, 115, 104, 111, 116, 95, 115, 110, 100 },
  { 109, 95, 110, 101, 119 },
  { 109, 95, 100, 97, 109, 97, 103, 101 },
  { 109, 95, 102, 108, 121 },
  { 109, 95, 115, 112, 101, 99, 116, 121, 112, 101 },
  { 109, 95, 100, 114, 111, 112, 101, 120, 116 },
  { 109, 95, 108, 105, 110, 101 },
  { 109, 95, 109, 111, 100, 101, 108 },
  { 109, 95, 101, 120, 112, 108, 111, 100, 101 },
  { 109, 95, 116, 105, 109, 101, 108, 105, 109, 105, 116 },
  { 109, 95, 103, 114, 111, 117, 112 },
  { 109, 95, 112, 105, 101, 114, 99, 105, 110, 103 },
  { 109, 95, 119, 101, 105, 103, 104, 116 },
  { 120, 120, 120, 120 },
  {
  119, 95, 98, 95, 110, 101, 119, 95, 98, 97, 121, 111,
  110, 101, 116,
},
  { 119, 95, 98, 97, 121, 111, 110, 101, 116 },
  { 119, 95, 109, 97, 103, 95, 114, 101, 108, 111, 97, 100 },
  { 119, 95, 109, 112 },
  { 119, 95, 112, 105, 99, 107, 105, 110, 102, 111 },
  { 119, 95, 116, 114, 97, 99, 101, 114 },
  { 119, 95, 102, 108, 97, 115, 104, 114, 111, 116 },
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 102, 108, 97,
  115, 104,
},
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 102, 111, 114,
  99, 101, 95, 109, 111, 118, 101,
},
  { 119, 95, 97, 105, 109, 115, 119, 105, 110, 103 },
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 108, 105, 103,
  104, 116,
},
  { 119, 95, 104, 117, 100 },
  { 119, 95, 111, 98, 115, 116, 97, 99, 108, 101 },
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 102, 111, 114,
  99, 101, 95, 115, 116, 97, 110, 100,
},
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 102, 111, 114,
  99, 101, 95, 99, 114, 111, 117, 99, 104,
},
  {
  119, 95, 98, 95, 115, 104, 111, 116, 95, 102, 111, 114,
  99, 101, 95, 108, 105, 101,
},
  {
  119, 95, 114, 101, 108, 111, 97, 100, 95, 115, 105, 103,
  110, 97, 108,
},
  { 109, 112, 95, 99, 108, 97, 115, 115 },
  { 109, 112, 95, 99, 108, 97, 115, 115, 95, 119 },
  { 109, 112, 95, 99, 108, 97, 115, 115, 95, 105, 110, 105 },
  {
  109, 112, 95, 99, 108, 97, 115, 115, 95, 101, 113, 112,
  110, 97, 109, 101,
},
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 113, 102, 95, 115, 105, 100, 101 },
  { 113, 102, 95, 112, 99, 95, 119, 101, 97, 112 },
  { 113, 102, 95, 97, 108, 108, 121 },
  { 113, 102, 95, 97, 108, 108, 121, 95, 119, 101, 97, 112 },
  { 113, 102, 95, 97, 108, 108, 121, 95, 101, 113, 112 },
  { 120, 120, 120, 120, 120 },
  {
  113, 102, 95, 101, 110, 101, 109, 121, 95, 103, 114, 111,
  117, 112,
},
  {
  113, 102, 95, 101, 110, 101, 109, 121, 95, 105, 110, 105,
  102, 105, 108, 101,
},
  { 113, 102, 95, 101, 110, 101, 109, 121, 95, 101, 113, 112 },
  {
  113, 102, 95, 101, 110, 101, 109, 121, 95, 119, 101, 97,
  112,
},
  { 113, 102, 95, 109, 97, 112 },
  { 113, 102, 95, 109, 97, 112, 95, 116, 101, 97, 109 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
  { 120, 120, 120, 120 },
};
char *g_1021a404[33] = {
  (char *)"stativ", (char *)"shooting", (char *)"reload", (char *)"movement", (char *)"stativ_aim", (char *)"shooting_aim", (char *)"movement_aim", (char *)"grenade1", (char *)"grenade2", (char *)"take", (char *)"hide", (char *)"stativ_wall",
  (char *)"Change_mode", (char *)"shooting_mov", (char *)"movement_lie", (char *)"movement_lie_back", (char *)"reload_wall", (char *)"reload_lie", (char *)"grenade1d", (char *)"grenade2d", (char *)"stativ_lie", (char *)"take_lie", (char *)"hide_lie", (char *)"boring1",
  (char *)"boring2", (char *)"boring3", (char *)"stativ2", (char *)"drop", (char *)"stab", (char *)"take_bayonet", (char *)"take_bayonet_lie", (char *)"hide_bayonet", (char *)"hide_bayonet_lie",
};
char *g_1021a488[16] = {
  (char *)"0_reload", (char *)"1_reload", (char *)"2_reload", (char *)"0_aim_shoot", (char *)"0_noaim_shoot", (char *)"1_aim_shoot", (char *)"1_noaim_shoot", (char *)"2_aim_shoot", (char *)"0_bayonet", (char *)"1_bayonet", (char *)"0_bayonet_tipout", (char *)"0_bayonet_tipback",
  (char *)"1_bayonet_tipout", (char *)"1_bayonet_tipback", (char *)"2_bayonet_tipout", (char *)"2_bayonet_tipback",
};
unsigned long g_1021af04 = 0x2d2d4f59;
class c_GUI_styleP *g_1021e8f0;
int g_1021e8f4;
char g_1021e8fc[4];
class c_GAM_w81f8 *g_1021e900;
int g_102217f4;
char g_102217f8[11032];
struct s_W_Init g_10224310;
int g_1022431c;
class c_GAM_224320 g_10224320;
int g_10224578;
unsigned int g_1022457c;
void *g_10224580;
void *g_10224584;
void *g_10224588;
int g_1022458c;
int g_10224590;
float g_10224594;
float g_10224598;
float g_1022459c;
int g_102245a0;
int g_102245a4;
char g_102245a8[1024];
int g_102249a8;
char g_102249ac[1024];
int g_10224dac;
float g_10224db0;
unsigned int g_10224db4;
int g_10224db8;
void *g_10224dbc;
int g_10224dc0;
float g_10224dc4;
float g_10224dc8;
void *g_10224dcc;
float g_10224dd0;
float g_10224dd4;
int g_10224dd8;
char g_10224ddc[520];
int g_10224fe4;
int g_10224fe8;
int g_10224fec;
float g_10224ff0;
int g_10224ff4;
char g_10224ff8[1024];
int g_102253f8;
int g_102253fc;
float g_10225400;
float g_10225404;
class c_GAM_addons g_10225408;
char g_10225414[260];
char g_10225518[264];
int g_10225620[50];
class c_Vector3 g_102256e8[2264];
float g_1022c110[2264];
int g_1022ead8;
unsigned char g_1022eadc;
class c_Vector3 *g_1022eae0;
class c_ED_oneSet g_1022eae8;
int *g_1022eaec;
unsigned long *g_1022eaf0;
struct s_ED_para13 *g_1022eb04;
char g_1022eb08[1024];
int g_1022ef08;
int g_1022ef0c[500];
unsigned int g_1022f6dc;
char g_1022f6e0[256];
unsigned long g_1022fae0;
int g_1022fae4;
struct s_ED_nod30 *g_1022fae8;
int g_1022fbfc;
struct s_ED_snap *g_1022fc64;
char *g_1022fc68;
class c_Vector3 *g_1022fc6c;
class c_ED_ent_list g_1022fc70;
char g_1022fca4[256];
class c_ED_oneSet g_10230270;
int *g_10230274;
unsigned long *g_10230278;
int g_1023027c;
struct tagTVITEMA g_10230b20;
struct s_ED_msnd28 *g_10250b40;
class c_ED_lib g_10250b48;
char g_10252eb4[256];
char g_10252fb4[512];
char g_102531b4[256];
char g_102535dc[256];
float g_102536dc;
int g_102536e0;
struct _TREEITEM *g_102536e4;
unsigned int g_102536e8;
class c_Vector3 *g_102536ec;
unsigned int g_102536f0;
int g_102536f4;
struct s_ED_wiz15 *g_10253754;
struct s_ED_sceneInfo g_10253758[1];
struct s_NOD * *g_10393758;
struct tagTVITEMA g_10393760;
struct HWND__ *g_10393788;
char g_1039378c[512];
unsigned int g_1039398c;
struct s_ED_sndSel *g_10393990;
char g_10393994[256];
struct s_ED_nod27 *g_10393b4c[1500];
struct s_NOD * *g_103952bc;
int g_103952c0;
int g_103952c4;
void *g_103952c8;
struct s_ED_ddsItem19 *g_103952cc;
struct s_ED_tvIns g_103952d0;
int g_10395304;
char g_10395308[1024];
struct HWND__ *g_10395708;
struct HWND__ *g_1039570c;
unsigned int g_10395710;
unsigned int g_10395714;
int g_10395718;
int g_1039571c;
unsigned int g_10395720;
int g_10395724[1];
int g_10395728;
int g_1039572c;
int g_10395730;
int g_10395734;
struct _IMAGELIST *g_103957ec;
int g_103957f0;
int g_103957f4[16384];
int g_103a57f4;
char *g_104f57a4;
char g_104f57a8[512];
float g_104f59a8;
short g_104f59ac;
struct s_ED_animWin g_104f59b0;
float g_1054bb0c;
struct s_GAM_resB *g_1054bb10;
int g_1054bb14;
char *g_1054bb1c;
int *g_1054bb20;
struct s_ED_ren g_1054bb24[256];
class c_Vector3 *g_1054c324;
int g_1054c328;
int g_1054c32c;
int g_1054c330;
unsigned int g_1054c334;
int g_1054c338;
struct s_ED_viewMode g_1054c340[15];
char g_1054c598[256];
struct _parsed_buffer_t g_1054c8a0;
unsigned int g_1054cab8;
char g_1054cbbc[1028];
struct s_ED_viewMode g_1054cfc0[22];
int g_1054d330;
unsigned int g_1054d334;
unsigned int g_1054d338;
struct s_NOD *g_1054d33c;
float g_1054d340;
float g_1054d344;
float g_1054d348;
float g_1054d34c;
float g_1054d350;
float g_1054d354;
float g_1054d358;
float g_1054d35c;
int g_1054d360;
int g_1054d364;
int g_1054d368;
int g_1054d36c;
int g_1054d370;
int g_1054d374;
float g_1054d378;
float g_1054d37c;
float g_1054d380;
int g_1054d384;
float g_1054d388;
float g_1054d38c;
float g_1054d390;
float g_1054d394;
float g_1054d398;
float g_1054d39c;
int g_1054d3a0;
float g_1054d3a4;
float g_1054d3a8;
float g_1054d3ac;
float g_1054d3b0;
float g_1054d3b4;
float g_1054d3b8;
char g_1054d3bc[1024];
float g_1054d7bc;
float g_1054d7c0;
float g_1054d7c4;
int g_1054d7c8;
float g_1054d7cc;
float g_1054d7d0;
float g_1054d7d4;
float g_1054d7d8;
float g_1054d7dc;
float g_1054d7e0;
float g_1054d7e4;
float g_1054d7e8;
char g_1054d7ec;
char g_1054d7ed;
char g_1054d7ee;
int g_1054d7f0;
int g_1054d7f4;
float g_1054d7f8;
float g_1054d7fc;
float g_1054d800;
float g_1054d804;
float g_1054d808;
unsigned int g_1054d80c;
float g_1054d810;
int g_1054d814;
char g_1054d818;
char g_1054d819;
char g_1054d81a;
char g_1054d81c[64];
float g_1054d85c;
float g_1054d860[32];
int g_1054d8e0;
int g_1054d8e4;
int g_1054d8e8;
int g_1054d8ec;
int g_1054d8f0;
int g_1054d8f4;
float g_1054d8f8;
float g_1054d8fc;
float g_1054d900;
float g_1054d904;
float g_1054d908;
int g_1054d90c;
int g_1054d910;
int g_1054d914;
int g_1054d918;
unsigned long g_1054d91c;
unsigned int g_1054d920;
int g_1054d924;
unsigned int g_1054d928;
unsigned int g_1054d92c;
unsigned int g_1054d930;
char g_1054d938[256];
class c_GAM_pk5 g_1054dab8;
int g_1054dac4;
short g_1054dac8[2502];
class c_Vector3 *g_1054ee54;
char *g_1054ee58;
struct s_ED_sndIt *g_1054ee5c;
char g_1054ee60[256];
struct s_ED_ddsItem19 * *g_1054ef70;
short g_1054ef74;
int g_1054ef78;
int g_1054ef80;
char g_1054ef84[64];
class c_Vector3 g_1054efc4;
class c_Vector3 g_1054efd0;
class c_Vector3 g_1054efdc;
int g_1054efe8;
int g_1054efec;
struct s_ED_nod *g_1054eff0[2501];
class c_GAM_nameSets *g_10551704;
char g_10551708[256];
int g_10551ba0;
unsigned int g_10551ba4;
struct s_ED_textCur g_10551ba8;
float g_10551cb8;
class c_ED_faceSets *g_10551cbc;
struct s_ED_tree *g_10551cc0[101];
struct s_ED_snd28 *g_10551e54;
struct s_ED_measShown g_10551e58;
struct s_GAM_b5List19 *g_10551eb8;
float g_106a1e6c;
int g_106a1e70;
struct s_ED_win g_106a1e78;
int g_106a1fd8;
struct tagRECT g_106a1fdc;
int g_106a1fec;
struct s_ED_nod32 *g_106a1ff0;
int g_106a1ff4;
int g_106a1ff8;
int g_106a1ffc[500];
struct s_ED_v3 g_106a27d0;
char g_106a27dc[256];
char g_106a28dc[612];
struct s_NOD g_106a2b40;
struct _TREEITEM *g_106a2be0;
int g_106a2be4;
unsigned int g_106a2be8;
struct s_ED_msnd28 *g_106a2bec;
struct _TREEITEM *g_106a2bf0;
struct s_GAM_edCfg g_106a2bf8;
char *g_106a2c4c;
class c_Vector3 g_106a2c50[8];
class c_GAM_hgrps g_106a2cb0;
class c_Vector3 *g_106a37b4;
char *g_106a37b8;
struct s_ED_libNames g_106a37c0;
int g_106aa0bc;
int g_106aa0c0;
struct s_ED_eyedrop18 g_106aa0c8;
struct s_GAM_lnode *g_106aa134[100];
char *g_106aa2c8;
char g_106aa2d0[64];
unsigned long g_106aa310;
float g_106aa314;
int g_106aa318;
float g_106aa31c;
int g_106aa320;
void *g_106aa3a4[1024];
short g_106ab3a4;
int g_106ab3a8;
int g_106ab3ac;
int g_106ab3b0;
class c_OctTree *g_106ab3b4;
class c_ED_pairSet g_106ab3b8;
int g_106ab3bc;
int g_106ab3c0;
int g_106ab3c4;
struct s_NOD *g_106ab3cc[230];
struct HWND__ *g_106ab764;
unsigned int g_106ab768;
int g_106ab76c;
int g_106ab770;
int g_106ab774;
unsigned int g_106ab778;
int g_106ab77c;
char g_106ab780[1024];
struct s_GAM_b5List *g_106abb80;
int g_106abb84;
int g_106abb88;
struct s_ED_itemGrp15 *g_106abb8c;
struct s_ED_texLst32 *g_106abba0;
int g_106abba4;
int g_106abbbc;
int g_106abbc0;
int g_106abbc4;
struct s_ED_lastSel g_106abbc8;
int g_106abbd8;
int g_106abbdc;
int g_106abbe0;
struct s_ED_v4 *g_106abbe4;
int g_106abbe8;
int g_106abbec;
int g_106abbf0;
int g_106abbf4;
int g_106abbf8;
struct HWND__ *g_106abbfc;
class c_Vector3 g_106abc00[200];
float g_106ac560;
float g_106ac564;
float g_106ac568;
class c_Vector3 g_106acc50[6];
struct s_GAM_uv g_106acc98[3][6];
class c_Vector3 g_106acd28[6];
struct s_GAM_uv g_106acd70[7][6];
struct s_GAM_grs g_106acec0;
int g_106aced0;
class c_GAM_skeScene g_106aced4;
int g_106acf2c;
struct s_GAM_effOwner *g_106acf30;
class c_GAM_skeScene g_106acf34;
class c_GAM_skeScene g_106acf8c;
int g_106acfe4;
int g_106acfe8;
int g_106acfec;
class c_GAM_skeScene g_106acff0;
int g_106ad048;
int g_106ad04c;
class c_GAM_skeScene g_106ad050;
int g_106ad0a8;
struct s_GAM_fxView g_106ad0ac;
struct s_GAM_fxGrpE g_106ad10c;
class c_Vector3 g_106ad170[6];
float g_106ad1b8;
struct s_GAM_uv g_106ad1c0[6];
float g_106ad1f0;
class c_Vector3 g_106ad1f8[6];
float g_106ad240;
float g_106ad244;
struct s_GAM_uv g_106ad248[6];
float g_106ad278;
float g_106ad27c;
float g_106ad280;
float g_106ad284;
float g_106ad288;
int g_106ad28c;
float g_106ad290;
int g_106ad298;
int g_106ad29c;
int g_106ad2a0;
struct s_GAM_glowEnt * *g_106ad2a8;
struct s_GAM_pe8 *g_106ad2ac[128];
class c_GAM_102adac g_106ad4ac;
class c_GAM_102adac g_106ad4b0;
class c_GAM_LevelScript g_106ad4b8;
int g_106ad6c8;
struct s_GAM_glowT *g_106ad6cc;
int g_106ad6d8;
float g_106ad6dc;
int g_106ad6e0;
int g_106ad6e4;
void *g_106ad6e8;
struct s_GAM_hscrScene *g_106ad6ec[129];
struct s_GAM_dbgLine g_106ad8f0[64];
unsigned int g_106adbf0;
char g_106adbf4[260];
char g_106adcf8[504];
class c_GAM_ruleD g_106adef0;
unsigned int g_106aff10;
struct s_SC_save g_106b0320;
class c_GAM_chk g_106b4378;
float g_106b4500;
class c_GAM_LevelScript g_106b4508;
struct s_GAM_area g_106bf108[5];
class c_GAM_wmodel g_106bf1a8[230];
class c_GAM_bombing g_106c1930;
int g_106c2bdc;
float g_106c2be0;
unsigned int g_106c2be4;
int g_106c2be8;
unsigned int g_106c2bec;
void *g_106c2bf0;
unsigned int g_106c2bf4;
float g_106c2bf8;
float g_106c2bfc;
int g_106c2c00;
char g_106c2c08;
char g_106c2c0c[256];
float g_106c2d0c;
char g_106c2d10[256];
class c_GAM_AEG g_106c2e10;
char g_106c3020[256];
int g_106c3120;
struct s_GAM_nodT14 g_106c3128[200];
char g_106c3a88[50][100];
class c_GAM_levInfo g_106c4e10;
unsigned int g_106c4e48;
char g_106c4e4c[50][100];
struct s_GAM_plbSlot g_106c61dc[64];
char g_106c63e0[50][100];
class c_GAM_cells8 g_106c7768;
char g_106c77d8[256];
struct s_GAM_sphT g_106c78d8[256];
class c_GAM_spwiz g_106c90d8;
char g_106c9154[100];
class s_GAM_ent40c g_106c91e8[1];
struct s_GAM_debris g_106cb1e8[4096];
char g_107171e8[50][100];
class c_GAM_geff g_10718570[32];
char g_107188f4[100];
char g_10718958[256];
int g_10718a58;
class c_SC_lightState g_10718a60;
struct s_WEAP_missile g_10718b78[100];
unsigned int g_1071ba88;
unsigned int g_1071ba8c;
unsigned int g_1071ba90;
void *g_1071ba94;
int g_1071ba98;
int g_1071baa0;
class c_GAM_w8360 *g_1071baa4;
unsigned int g_1071baa8;
class c_GAM_music *g_1071baac;
int g_1071bab0;
class c_GAM_sprite *g_1071bab4;
class c_GAM_w8804 *g_1071bab8;
class c_GAM_styleR *g_1071babc;
unsigned int g_1071bac0;
int g_1071bac4;
class c_GAM_ref8 *g_1071bac8;
float g_1071bacc;
float g_1071bad0;
class c_GAM_w81f8 *g_1071bad4;
int g_1071bad8;
int g_1071badc;
int g_1071bae0;
int g_1071bae4;
int g_1071bae8;
class c_GAM_w80ac *g_1071baec;
int g_1071baf0;
unsigned long g_1071baf4;
unsigned long g_1071baf8;
unsigned int g_1071bafc;
void *g_1071bb00;
class c_GAM_w80ac *g_1071bb04;
char *g_1071bb08;
int g_1071bb0c[6];
int g_1071bb24;
class c_GUI_wnd14 *g_1071bb28;
class c_GAM_w9800 *g_1071bb2c;
int g_1071bb30;
int g_1071bb34;
class c_GAM_bitmap *g_1071bb38[6];
int g_1071bb50;
int g_1071bb54;
int g_1071bb58;
class c_GAM_ref8 *g_1071bb5c;
class c_GAM_w8360 *g_1071bb60;
unsigned long g_1071bb64;
int g_1071bb68;
class c_GAM_music *g_1071bb6c;
class c_GAM_resNode *g_1071bb70[6];
unsigned int g_1071bb88;
int *g_1071bb8c;
int g_1071bb90;
int g_1071bb94[6];
unsigned long g_1071bbac;
float g_1071bbb0;
int *g_1071bbb4;
int g_1071bbb8;
class c_GAM_uniPage *g_1071bbc0;
class c_GAM_uniPage *g_1071bbc4;
int g_1071bbc8;
unsigned short *g_1071bbcc;
int g_1071bbd0;
unsigned int g_1071bbd4;
int g_1071bbd8;
char *g_1071bbdc;
int g_1071bbe0;
int g_1071bbe4;
class c_GAM_1071bbe8 *g_1071bbe8;
int g_1071bbf0;
int g_1071bbf4;
int g_1071bbf8;
int g_1071bbfc;
int g_1071bc00;
char g_1071bc04[260];
struct s_GAM_srvCfg g_1071bd08;
char g_1071bed0[512];
int g_1071c0d0;
char g_1071c0d4[24];
struct _iobuf *g_1071c0ec;
unsigned short g_1071c0f0[22];
int g_1071c11c;
struct s_GAM_c120 *g_1071c120;
char g_1071c124[260];
char g_1071c228[24];
unsigned short g_1071c240[24];
struct s_GAM_capTxt g_1071c270;
char g_1071c57c[260];
char g_1071c680[260];
unsigned int g_1071c784;
char g_1071c788[260];
int g_1071c88c;
struct s_GAM_capTxt g_1071c890;
char *g_1071cb9c;
char *g_1071cba0;
void *g_1071cba4;
void *g_1071cba8;
int g_1071cbac;
int g_1071cbb0;
int g_1071cbb4;
char g_1071cbb8[16];
int g_1071cbc8;
void *g_1071cbcc;
int g_1071cbd0;
float g_1071cbd4;
int g_1071cbd8;
int g_1071cbe0[2];
struct s_GUI_OPT_AUDIO_Settings g_1071cbe8;
struct s_GAM_genOpt g_1071cc20;
char g_1071cc4c[260];
struct s_GAM_dirPt g_1071cd50[7];
int g_1071cda4;
int g_1071cda8;
int g_1071cdac;
float g_1071cdb0;
float g_1071cdb4;
int g_1071cdb8;
float g_1071cdbc;
float g_1071cdc0;
int g_1071cdc4;
struct s_GAM_gfxCfg g_1071cdc8;
char g_1071cddc[260];
struct s_GAM_voicePkt g_1071cee0[3];
char g_1071cf04[260];
int g_1071d008;
int g_1071d00c;
int g_1071d010;
int g_1071d014;
int g_1071d018;
int g_1071d01c;
int g_1071d020;
int g_1071d024;
int g_1071d028;
class c_GAM_updChk g_1071d030;
class c_GAM_cb g_1071d050;
int g_1071d060;
float g_1071d068;
unsigned int g_1071d06c;
float g_1071d070;
class c_GAM_speechS g_1071d078[25];
class c_GAM_fpv_map g_1071d7e8;
int g_1071d880[16];
float g_1071d8c0[2];
float g_1071d8c8;
float g_1071d8cc;
class c_HUD_MenuS g_1071dad0;
struct s_GAM_hudTxt g_1071db90[100];
struct s_GAM_vtx20 g_1071e4f0[1000];
float g_10723310;
class c_GAM_blips g_10723318;
int g_1072341c;
class c_GAM_player *g_10723420;
struct s_GAM_vtx20 g_10723428[1000];
struct s_GAM_txtBuf14 g_10728248[500];
int g_107408e8[400];
class c_GAM_1080c910 g_10740f28;
float g_107414b8;
float g_107414bc;
float g_107414c0;
struct s_GAM_msgLine g_107414c8[500];
float g_1075c278;
unsigned short g_1075c280[1000];
int g_1075ca50;
float g_1075ca54;
int g_1075ca58[200];
int g_1075cd78[9];
class c_GAM_wmenu91 g_1075cda0;
int g_1075cde0;
int g_1075cde4;
int g_1075cde8;
int g_1075cdec;
struct s_GAM_scCfg g_1075cdf0;
int g_1075ce00;
int g_1075ce04;
struct s_GAM_5dw g_1075ce08;
int g_1075ce1c;
struct s_GAM_vtxC g_1075ce20[1000];
int g_10761c40[100];
int g_10761dd0[200];
struct s_GAM_menuT *g_107620f0;
class c_GAM_threatList g_107620f8;
int g_10762afc;
float g_10762b00;
unsigned short g_10762b04[1000];
struct s_GAM_stats *g_107632d4;
float g_107632d8;
float g_107632dc;
class c_Vector3 g_107632e0;
int g_107632ec;
char g_107632f0[120];
int g_10763368;
unsigned short g_1076336c[64];
float g_107633ec;
float g_107633f0;
float g_107633f4;
struct s_GAM_vtxC g_107633f8[1000];
float g_10768218;
float g_1076821c;
int g_10768220[200];
float g_10768540;
int g_10768544;
unsigned short g_10768548[256];
unsigned int g_10768748;
int g_1076874c;
int g_10768750;
int g_10768754;
int g_10768758;
int g_1076875c;
int g_10768760;
int g_10768764;
float g_10768768;
int g_1076876c;
int g_10768770;
int g_10768778;
int g_1076877c;
int g_10768780;
int g_10768784;
int g_10768788;
class c_HUD_MenuS g_10768790;
float g_1076884c;
int g_10768850[400];
struct s_GAM_txt14 g_10768e90[500];
struct s_GAM_vtxC g_1076b5a0[1000];
unsigned long g_107703c0;
int g_107703c4[400];
int g_10770a04[200];
struct s_GAM_sb *g_10770d24;
float g_10770d28;
float g_10770d2c;
float g_10770d30;
unsigned int g_10770d54;
int g_10770d58[64];
struct s_SAV_1011e7b0 g_10770e58;
float g_10770e80;
float g_10770e84;
int g_10770e88;
int g_10770e8c;
int g_10770e90;
int g_10770e94;
unsigned int g_10770e98;
int g_10770e9c[5];
int g_10770eb0[5];
float g_10770ec4;
class c_GAM_smoothAng g_10770ec8;
float g_10770edc;
struct s_GAM_vtx14 g_10770ee0[1000];
struct s_GAM_subt g_10775d00[25];
float g_1077646c;
struct s_GAM_icon g_10776470;
float g_10776510;
unsigned short g_10776514[512];
struct s_GAM_mp14 *g_10776914;
unsigned short g_10776918[512];
unsigned long g_10776d18;
struct s_GAM_mapObj *g_10776d1c;
class c_GAM_mapDraw g_10776d20;
int g_10777324;
int g_10777328;
int g_1077732c;
int g_10777330;
float g_10777334;
int g_10777338;
int g_1077733c;
int g_10777340;
int g_10777344;
float g_10777348;
float g_1077734c;
int g_10777350;
int g_10777354;
int g_10777358;
float g_1077735c[6];
float g_10777374;
class c_GAM_viewCfg *g_10777378;
float g_1077737c;
float g_10777380;
int g_10777384;
int g_10777388;
int g_1077738c;
int g_10777390;
int g_10777394;
float g_10777398;
unsigned int g_1077739c;
int g_107773a0;
int g_107773a4;
int g_107773a8;
int g_107773ac;
int g_107773b0;
int g_107773b4;
int g_107773b8;
int g_107773bc;
int g_107773c0;
int g_107773c4;
int g_107773c8;
int g_107773cc;
int g_107773d0;
int g_107773d4;
int g_107773d8;
int g_107773dc;
int g_107773e0;
int g_107773e4;
int g_107773e8;
int g_107773ec;
int g_107773f0;
int g_107773f4;
int g_107773f8;
int g_107773fc;
int g_10777400;
int g_10777404;
int g_10777408;
int g_1077740c;
int g_10777410;
int g_10777414;
int g_10777418;
float g_1077741c;
float g_10777420;
int g_10777424;
int g_10777428;
int g_1077742c;
float g_10777430;
float g_10777434;
float g_10777438;
int g_1077743c;
int g_10777440;
int g_10777444;
int g_10777448;
int g_1077744c;
int g_10777450;
int g_10777454;
unsigned int g_10777458;
unsigned int g_1077745c;
unsigned int g_10777460;
int g_10777464;
unsigned int g_10777468;
int g_1077746c;
int g_10777470;
int g_10777474;
class c_GAM_drv7 * (__cdecl *g_10777478)(void);
float g_10777484;
float g_10777488;
class c_GAM_drv7 *g_1077748c;
struct HINSTANCE__ *g_10777490;
float g_10777494;
int g_10777498;
float g_1077749c;
float g_107774a0;
float g_107774a4;
float g_107774a8;
float g_107774ac;
float g_107774b0;
float g_107774b8;
int g_107774bc;
struct s_GAM_exVal g_107774c0;
int g_10777640;
float g_10777644;
float g_10777648;
struct s_GAM_sav50 g_10777650;
int g_107776ec;
struct s_GAM_Init g_107776f0;
float g_10777714;
struct s_GAM_reload g_10777718;
int g_10777738;
struct HWND__ *g_1077773c;
struct HWND__ *g_10777740;
struct HWND__ *g_10777744;
float g_10777748;
void *g_1077774c;
char g_10777750[260];
unsigned int g_10777854;
int g_10777858;
struct s_GAM_hang g_10777860;
char g_10777928[4];
float g_1077792c;
float g_10777930;
float g_10777934;
float g_10777938;
float g_1077793c;
float g_10777940[10];
int g_10777968;
float g_1077796c;
float g_10777970;
char g_10777974[256];
char g_10777a74[256];
char *g_10777b74;
float g_10777b78;
struct s_GAM_Controls g_10777b80;
unsigned int g_10777d24;
class c_GAM_loader12 g_10777d28;
struct s_COL_obj *g_107781a0;
int g_107781a8;
float g_107781ac;
float g_107781bc;
char g_107781c0[256];
class c_Vector3 g_107782c0;
int g_10778318;
float g_1077831c;
int g_10778320;
unsigned int g_10778324;
int g_10778328;
float g_1077832c;
char g_10778330;
float g_10778334;
unsigned int g_1077833c;
char g_10778340[256];
float g_10778440;
float g_10778448;
int g_1077844c;
int g_10778450;
float g_10778458;
float g_1077845c;
double g_10778460;
void *g_10778468;
int g_1077846c;
char g_10778474[512];
unsigned int g_10778674;
struct s_GAM_lfName g_10778678[9];
struct s_GAM_Properties g_10778f48;
int g_107790b8;
int g_107790bc;
int g_107790c0;
float g_107790c4;
float g_107790c8;
unsigned long g_107790cc;
unsigned long g_107790d0;
float g_107790d4;
unsigned int g_107790d8;
int g_107790e0;
int g_107790e4;
int g_107790e8;
int g_107790ec;
int g_107790f0;
class c_GAM_menuFade g_107790f8;
float g_10779138;
float g_1077913c;
float g_10779140;
__int64 g_10779148;
int g_10779150;
char g_10779154[256];
int g_10779254;
int g_10779258;
int g_1077925c;
int g_10779260;
int g_10779264;
float g_10779268;
int g_1077926c;
int g_10779274;
int g_10779278;
float g_1077927c;
int g_10779280;
int g_10779284;
int g_10779288;
struct HICON__ *g_1077928c;
int g_10779290;
int g_10779294;
int g_10779298;
float g_1077929c;
int g_107792a0;
int g_107792a4;
unsigned int g_107792a8[40];
int g_10779348;
struct s_GAM_memList g_10779350;
int g_107942f8[2][7];
class c_GAM_chatIn g_10794330;
int g_107943c0;
class c_GAM_binds12 g_107943c8;
unsigned short g_10795fd0[256];
unsigned short g_107961d0[256];
unsigned short g_107963d0[256];
int g_107965d0;
class c_GAM_joinMenu g_107965d8;
struct s_GAM_ignore g_10796808;
char g_1079690c[204];
struct s_GAM_quick12 g_107969d8[7][7];
class c_GAM_kickDlg g_10797180;
struct HWND__ *g_10797dd0;
class c_GAM_timer g_10797dd8;
class c_GAM_797de0 g_10797de0;
struct s_GAM_spawn g_10797df0[2][40];
class c_GAM_voting g_1079ca30;
struct s_GAM_stamp g_1079ca60;
int g_1079ca78;
struct s_GAM_msg3 g_1079ca84;
struct s_GAM_msgSnd g_1079ca90;
void *g_1079caac[1001];
char g_1079da50[1088];
char g_1079de90[100];
int g_1079defc;
int g_1079df00;
int g_1079df14;
int g_1079df28;
int g_1079df2c;
int g_1079df30;
class c_GAM_replayShot g_1079dfc8;
struct s_GAM_host86 g_1079e068;
struct s_GAM_msg4 g_1079e0a8;
unsigned int g_1079e0ac;
struct s_GAM_srvInfo g_1079e0b0;
unsigned int g_1079e13c;
int g_1079e140;
int g_1079e154;
int g_1079e168;
int g_1079e16c;
int g_1079e170;
int g_1079e17c;
int g_1079e180;
int g_1079e194;
int g_1079e1a8;
int g_1079e1ac;
int g_1079e1b0;
unsigned int g_1079e1bc;
unsigned int g_1079e1c0;
int g_1079e1d4;
int g_1079e1e8;
int g_1079e1ec;
int g_1079e1f0;
int g_1079e1f4[256];
struct s_GAM_netShot g_1079e5f4;
struct s_GAM_msgRecover g_107ad058;
struct s_GAM_list86 g_107ad2a0;
struct s_GAM_list86 g_107ad4c0;
char g_107ad6e0[256];
struct s_GAM_msg10b g_107ad7e0;
int g_107ad7ec[256];
struct s_SW37_inp g_107adbf8;
struct s_GAM_hurt g_107adc20[64];
class c_GAM_ae320 g_107ae320;
unsigned int g_107ae998;
unsigned char g_107ae99c;
struct s_GAM_msgHealth g_107ae9b8;
struct s_GAM_mpPl *g_107ae9c8[64];
struct s_GAM_msgCreate g_107aeac8;
int g_107aecc4;
struct s_GAM_16 *g_107aeccc;
int g_107aecd8;
int g_107aecdc;
int g_107aece0;
int g_107aece4;
int g_107aece8;
float g_107aed24;
int g_107aed28;
int g_107aed2c;
int g_107aed30;
struct s_GAM_msgRecTime g_107aed38;
struct s_GAM_msgS g_107aedbd;
struct s_GAM_msg10b g_107aedc0;
unsigned char g_107af228[60000];
struct s_GAM_msgId g_107bdc88;
class c_GAM_queue g_107bdcc8;
class c_GNET_script g_107bdcd4;
struct s_GAM_srv g_107bdcd8;
struct s_GAM_msgHit *g_107c0328;
struct s_GAM_msgStats g_107c0330;
struct s_GAM_msgId g_107c0388;
class c_GAM_kicks g_107c03b0;
struct s_GAM_msgClass g_107cfab0;
struct s_GAM_msg17 g_107cfba0;
struct s_GAM_msgRec g_107cfc08;
float g_107cfc24;
float g_107cfc28;
unsigned int g_107cfc2c;
unsigned int g_107cfc30;
struct s_GAM_ndo * *g_107cfc34;
char *g_107cfc38;
int g_107cfc3c;
unsigned int g_107cfc40;
float g_107cfc44;
float g_107cfc48;
int g_107cfc4c;
int g_107cfc50;
int g_107cfc54;
int g_107cfc58;
char g_107cfc5c[200064];
struct I3D_CameraProp g_10800a38;
struct s_GAM_animFl g_10800a78[1005];
void *g_108029e0;
struct s_GAM_1c7 g_108029e8;
unsigned int g_10802a08;
float g_10802a0c;
int g_10802a10;
struct s_GAM_barSet g_10802a18[1];
class c_GAM_plScr *g_10802e18[512];
class c_GAM_sndQ g_10803618;
int g_10803b1c;
class c_Vector3 g_10803b28[4];
int g_10803b58;
unsigned long g_10803b5c;
int g_10803b60;
struct s_GAM_loader g_10803b68;
unsigned short g_10803f6c[66];
float g_10803ff0[3][3];
struct s_GAM_animW *g_10804014[1][1005];
float g_1080bdb4;
int g_1080bdb8;
int g_1080bdbc;
class c_Vector3 g_1080bdc0[8];
unsigned int g_1080be20[7][7];
class c_Vector3 g_1080bee8[9];
struct s_GAM_animRef g_1080bf58[2][32];
char g_1080c158[400];
char g_1080c2e8[200];
char g_1080c3b0[200];
char g_1080c478[200];
class c_GAM_1080c540 g_1080c540;
class c_GAM_eqpSet g_1080c758;
class c_GAM_PL_LIST g_1080c770;
unsigned int g_1080c874[2];
class c_Vector3 g_1080d430[3];
unsigned int g_1080d454;
class c_GAM_player *g_1080d458;
class c_GAM_player *g_1080d45c;
int g_1080d460;
void *g_1080d464;
int g_1080d468;
int g_1080d46c;
float g_1080d474;
int g_1080d478[2];
int g_1080d480;
float g_1080d484;
char g_1080d488[256];
int g_1080d588;
char *g_1080d5dc;
int g_1080d5e0[4096];
char g_108115e0[4096];
unsigned int g_108125e0;
unsigned int g_108125e4;
struct s_SC_tbl12 *g_108125e8;
class c_GAM_shake g_108125f0;
struct s_GAM_sayTab g_10812678[3488];
unsigned int g_10826d78;
class c_GAM_progress g_10826d80;
unsigned int g_1082baa4;
unsigned short g_1082baa8[2048];
unsigned long g_1082caa8;
char *g_1082caac;
int g_1082cab0;
int g_1082cab4;
struct s_GAM_mobj *g_1082cab8[1];
int g_1082ceb8;
float g_1082cebc;
float g_1082cec0;
struct s_WEAP_missile *g_1082cec4[32];
char g_1082df44[32];
struct s_GAM_debrief g_1082df68;
class c_GAM_wpnInst *g_1082e294[128];
class c_GAM_mwp *g_1082e494[64];
float g_1082e594[500];
unsigned int g_1082ed64;
unsigned int g_1082ed68;
struct s_GAM_clayEnt *g_1082ed6c[1];
int g_1082f16c;
struct s_NOD *g_1082f170[500];
int g_1082f940;
struct s_SC_sph g_1082f944;
int g_1082f954;
struct s_GAM_ammoMax g_1082f958[1];
int g_1082f9d8;
struct s_GAM_trk *g_1082f9dc[400];
int g_1083001c;
struct s_COL_obj *g_10830020;
void *g_10830024[160];
char g_108302a4[160];
struct s_NOD *g_10830344[2];
unsigned int g_1083034c;
