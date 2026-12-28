// The mouse and keyboard formats of DirectInput with their object lists (dinput.lib: c_dfDIMouse, c_dfDIKeyboard).
// Written by hand: globals.py would write the addresses of the lists as plain numbers, and no input would arrive.
#include <windows.h>

extern struct _GUID const g_10161070 = { 0x55728220, 0xd33c, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
extern struct _GUID const g_10161080 = { 0xa36d02e2, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
extern struct _GUID const g_10161090 = { 0xa36d02e1, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
extern struct _GUID const g_101610a0 = { 0xa36d02e0, 0xc9f3, 0x11cf, { 0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
// DirectInput: the objects of the mouse and keyboard formats (GUID, offset, type, flags)
struct s_DIobj {
  const struct _GUID *m_guid;
  unsigned long m_ofs, m_type, m_flags;
};
static const s_DIobj d_1014ef60[7] = {
  { &g_101610a0, 0, 0x00ffff03, 0 },
  { &g_10161090, 4, 0x00ffff03, 0 },
  { &g_10161080, 8, 0x80ffff03, 0 },
  { 0, 12, 0x00ffff0c, 0 },
  { 0, 13, 0x00ffff0c, 0 },
  { 0, 14, 0x80ffff0c, 0 },
  { 0, 15, 0x80ffff0c, 0 },
};
#define KEY(n) { &g_10161070, n, 0x8000000c | (n) << 8, 0 }
#define KEY4(n) KEY(n), KEY(n + 1), KEY(n + 2), KEY(n + 3)
#define KEY16(n) KEY4(n), KEY4(n + 4), KEY4(n + 8), KEY4(n + 12)
#define KEY64(n) KEY16(n), KEY16(n + 16), KEY16(n + 32), KEY16(n + 48)
static const s_DIobj d_1014efd0[256] = { KEY64(0), KEY64(64), KEY64(128), KEY64(192) };
extern int const g_10161364[130] = {
  24, 16, 2, 16, 7, (int)d_1014ef60, 0, 22, 0, 0, 22, 0,
  0, 22, 0, 0, 0x1417, 0, 0, 0x1417, 0, 0, 20, 0,
  0, 20, 0, 0, 0x1415, 0, 0, 24, 0, 0, 24, 0,
  0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0,
  0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0,
  0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0,
  0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0,
  0, 0x1415, 0, 0, 0x1514, 0, 0, 0x1514, 0, 0, 0x1415, 0,
  0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0, 0, 0x1415, 0,
  0, 0x1418, 0, 0, 0x1418, 0, 0, 0x1418, 0, 0, 0x1418, 0,
  0, 21, 0, 0, 0x1415, 0, 0, 20,
};
extern int const g_1016156c[7] = { 24, 16, 2, 0x100, 0x100, (int)d_1014efd0 };
