// Speech/subtitle helpers, editor item records, AI memory lists and small lookups.
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <logs.h>

/* --- speech lines with subtitles --- */

class c_GAM_spkPl {
public:
    unsigned short *GetName();                      // 0x101814f0
};

struct s_GAM_spkRef {
    unsigned char _00[0xf4];
    c_GAM_spkPl *m_f4;
};

struct s_GAM_spInfo {
    unsigned long m_len;
    int _04;
};

unsigned int GAM_wcslen(const unsigned short *s);   // 0x101d7632
void GAM_AddSubtitle(unsigned short *txt, unsigned short *who, c_GAM_spkPl *p, unsigned long snd,
    unsigned long speech, float *t, float dur, int c, int d); // 0x10118ee0

#define SPEECH_START \
    if (time) \
        t = *time; \
    else \
        t = 0.0f;
#define SPEECH_END(v) \
    if (time) \
        *time = v * 0.001f + t;

// FUNCTION: GAME 0x101ba340
void SC_P_SpeechSndC(s_GAM_spkRef *pl, unsigned long id, unsigned long snd, float *time, int c)
{
    if (!pl)
        return;
    c_GAM_spkPl *p = pl->m_f4;
    if (!p)
        return;
    float t;
    unsigned long ms;
    SPEECH_START
    if (!snd || !SNDS_GetSoundLength(snd, &ms))
        ms = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), p->GetName(), p, snd, 0, &t, ms * 0.001f, c, 0);
    SPEECH_END(ms)
}

// FUNCTION: GAME 0x101ba430
void SC_P_SpeechSnd(s_GAM_spkRef *pl, unsigned long id, unsigned long snd, float *time)
{
    if (!pl)
        return;
    c_GAM_spkPl *p = pl->m_f4;
    if (!p)
        return;
    float t;
    unsigned long ms;
    SPEECH_START
    if (!snd || !SNDS_GetSoundLength(snd, &ms))
        ms = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), p->GetName(), p, snd, 0, &t, ms * 0.001f, 0, 0);
    SPEECH_END(ms)
}

// FUNCTION: GAME 0x101ba520
void SC_P_SpeechC(s_GAM_spkRef *pl, unsigned long id, float *time, int c)
{
    if (!pl)
        return;
    c_GAM_spkPl *p = pl->m_f4;
    if (!p)
        return;
    float t;
    s_GAM_spInfo info;
    SPEECH_START
    if (!SNDS_GetSpeechInfo(id, (s_SNDS_SpeechInfo *)&info))
        info.m_len = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), p->GetName(), p, 0, id, &t, info.m_len * 0.001f, c, 0);
    SPEECH_END(info.m_len)
}

// FUNCTION: GAME 0x101ba6c0
void SC_P_Speech(s_GAM_spkRef *pl, unsigned long id, float *time)
{
    if (!pl)
        return;
    c_GAM_spkPl *p = pl->m_f4;
    if (!p)
        return;
    float t;
    s_GAM_spInfo info;
    SPEECH_START
    if (!SNDS_GetSpeechInfo(id, (s_SNDS_SpeechInfo *)&info))
        info.m_len = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), p->GetName(), p, 0, id, &t, info.m_len * 0.001f, 0, 0);
    SPEECH_END(info.m_len)
}

// FUNCTION: GAME 0x101ba7b0
void SC_SpeechRadioSndC(unsigned long id, unsigned long snd, float *time, int c)
{
    float t;
    unsigned long ms;
    SPEECH_START
    if (!snd || !SNDS_GetSoundLength(snd, &ms))
        ms = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), WTXT_Get(0x838), NULL, snd, 0, &t, ms * 0.001f, c, 0);
    SPEECH_END(ms)
}

// FUNCTION: GAME 0x101ba890
void SC_SpeechRadioSnd(unsigned long id, unsigned long snd, float *time)
{
    float t;
    unsigned long ms;
    SPEECH_START
    if (!snd || !SNDS_GetSoundLength(snd, &ms))
        ms = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), WTXT_Get(0x838), NULL, snd, 0, &t, ms * 0.001f, 0, 0);
    SPEECH_END(ms)
}

// FUNCTION: GAME 0x101ba970
void SC_SpeechRadioSndEx(int a, unsigned long id, unsigned long snd, float *time)
{
    float t;
    unsigned long ms;
    SPEECH_START
    if (!snd || !SNDS_GetSoundLength(snd, &ms))
        ms = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), WTXT_Get(0x838), NULL, snd, 0, &t, ms * 0.001f, 0, 0);
    SPEECH_END(ms)
}

// FUNCTION: GAME 0x101baa50
void SC_SpeechRadioC(unsigned long id, float *time, int c)
{
    float t;
    s_GAM_spInfo info;
    SPEECH_START
    if (!SNDS_GetSpeechInfo(id, (s_SNDS_SpeechInfo *)&info))
        info.m_len = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), WTXT_Get(0x838), NULL, 0, id, &t, info.m_len * 0.001f, c, 0);
    SPEECH_END(info.m_len)
}

// FUNCTION: GAME 0x101bab20
void SC_SpeechRadio(unsigned long id, float *time)
{
    float t;
    s_GAM_spInfo info;
    SPEECH_START
    if (!SNDS_GetSpeechInfo(id, (s_SNDS_SpeechInfo *)&info))
        info.m_len = GAM_wcslen(WTXT_Get(id)) * 60 + 1000;
    GAM_AddSubtitle(WTXT_Get(id), WTXT_Get(0x838), NULL, 0, id, &t, info.m_len * 0.001f, 0, 0);
    SPEECH_END(info.m_len)
}

/* --- editor item records --- */

struct s_GAM_edPos {
    unsigned char _00[0x5c];
    void *m_5c;
};

struct s_GAM_edItem {
    int _00;
    s_GAM_edPos *m_04;
    char m_08[0x54];
    int m_5c;
    unsigned char _60[0x20];
    void *m_80;
};

// STUB: GAME 0x1008ee20 scratch register rotation (eax vs ecx) on the last two writes
int ED_SaveItem12(FILE *f, s_GAM_edItem *e)
{
    if (!e->m_80)
        return 0;
    int ver = 1;
    if (fwrite(&ver, 1, 2, f) < 2)
        return 0;
    unsigned int n = strlen(e->m_08) + 1;
    if (fwrite(&n, 1, 4, f) < 4)
        goto fail;
    if (n > fwrite(e->m_08, 1, n, f))
        goto fail;
    if (e->m_04 && fwrite(e->m_04->m_5c, 1, 0x24, f) < 0x24)
        goto fail;
    if (fwrite(&e->m_5c, 1, 4, f) < 4) {
    fail:
        return 0;
    }
    if (fwrite(e->m_80, 1, 0xc, f) < 0xc)
        return 0;
    return 1;
}

// STUB: GAME 0x1008ef00 scratch register rotation (eax vs ecx) on the last two writes
int ED_SaveItemVal(FILE *f, s_GAM_edItem *e)
{
    int ver = 1;
    if (fwrite(&ver, 1, 2, f) < 2)
        return 0;
    unsigned int n = strlen(e->m_08) + 1;
    if (fwrite(&n, 1, 4, f) < 4)
        goto fail;
    if (n > fwrite(e->m_08, 1, n, f))
        goto fail;
    if (e->m_04 && fwrite(e->m_04->m_5c, 1, 0x24, f) < 0x24)
        goto fail;
    if (fwrite(&e->m_5c, 1, 4, f) < 4) {
    fail:
        return 0;
    }
    return fwrite(&e->m_80, 1, 4, f) >= 4;
}

// STUB: GAME 0x1008efd0 scratch register rotation (eax vs ecx) on the last two writes
int ED_SaveItem8(FILE *f, s_GAM_edItem *e)
{
    if (!e->m_80)
        return 0;
    int ver = 1;
    if (fwrite(&ver, 1, 2, f) < 2)
        return 0;
    unsigned int n = strlen(e->m_08) + 1;
    if (fwrite(&n, 1, 4, f) < 4)
        goto fail;
    if (n > fwrite(e->m_08, 1, n, f))
        goto fail;
    if (e->m_04 && fwrite(e->m_04->m_5c, 1, 0x24, f) < 0x24)
        goto fail;
    if (fwrite(&e->m_5c, 1, 4, f) < 4) {
    fail:
        return 0;
    }
    if (fwrite(e->m_80, 1, 8, f) < 8)
        return 0;
    return 1;
}

// STUB: GAME 0x1008f0b0 scratch register rotation (eax vs ecx) on the last two writes
int ED_SaveItem4(FILE *f, s_GAM_edItem *e)
{
    if (!e->m_80)
        return 0;
    int ver = 1;
    if (fwrite(&ver, 1, 2, f) < 2)
        return 0;
    unsigned int n = strlen(e->m_08) + 1;
    if (fwrite(&n, 1, 4, f) < 4)
        goto fail;
    if (n > fwrite(e->m_08, 1, n, f))
        goto fail;
    if (e->m_04 && fwrite(e->m_04->m_5c, 1, 0x24, f) < 0x24)
        goto fail;
    if (fwrite(&e->m_5c, 1, 4, f) < 4) {
    fail:
        return 0;
    }
    if (fwrite(e->m_80, 1, 4, f) < 4)
        return 0;
    return 1;
}

// FUNCTION: GAME 0x1008f190
int ED_SaveItemBase(FILE *f, s_GAM_edItem *e)
{
    int ver = 1;
    if (fwrite(&ver, 1, 2, f) < 2)
        return 0;
    unsigned int n = strlen(e->m_08) + 1;
    if (fwrite(&n, 1, 4, f) < 4)
        goto fail;
    if (n > fwrite(e->m_08, 1, n, f))
        goto fail;
    if (e->m_04 && fwrite(e->m_04->m_5c, 1, 0x24, f) < 0x24)
        goto fail;
    if (fwrite(&e->m_5c, 1, 4, f) < 4) {
    fail:
        return 0;
    }
    return 1;
}

/* --- AI memory lists: drop entries near a point --- */

struct s_GAM_mem0 {
    c_Vector3 m_pos;
    unsigned char _0c[0x5c];
    s_GAM_mem0 *m_next;
};

struct s_GAM_memL0 {
    unsigned char _00[0x10];
    s_GAM_mem0 *m_head;
    int m_num;
};

// FUNCTION: GAME 0x100b00d0
int GAM_Mem0_Forget(s_GAM_memL0 *l, c_Vector3 *p, float r)
{
    if (l->m_head) {
        r *= r;
        while (l->m_head) {
            s_GAM_mem0 *e = l->m_head;
            c_Vector3 d = e->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z > r)
                goto rest;
            l->m_head = e->m_next;
            free(e);
            l->m_num--;
        }
        return 0;
    rest:
        s_GAM_mem0 *h = l->m_head;
        s_GAM_mem0 *c = h->m_next;
        s_GAM_mem0 **pp = &h->m_next;
        while (c) {
            c_Vector3 d = c->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z <= r) {
                *pp = c->m_next;
                free(c);
                l->m_num--;
                c = *pp;
                if (!c)
                    break;
            }
            pp = &c->m_next;
            c = *pp;
        }
    }
    return 0;
}

struct s_GAM_mem1 {
    c_Vector3 m_pos;
    unsigned char _0c[0x5c];
    s_GAM_mem1 *m_next;
};

struct s_GAM_memL1 {
    unsigned char _00[0x18];
    s_GAM_mem1 *m_head;
    int m_num;
};

// FUNCTION: GAME 0x100b01f0
int GAM_Mem1_Forget(s_GAM_memL1 *l, c_Vector3 *p, float r)
{
    if (l->m_head) {
        r *= r;
        while (l->m_head) {
            s_GAM_mem1 *e = l->m_head;
            c_Vector3 d = e->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z > r)
                goto rest;
            l->m_head = e->m_next;
            free(e);
            l->m_num--;
        }
        return 0;
    rest:
        s_GAM_mem1 *h = l->m_head;
        s_GAM_mem1 *c = h->m_next;
        s_GAM_mem1 **pp = &h->m_next;
        while (c) {
            c_Vector3 d = c->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z <= r) {
                *pp = c->m_next;
                free(c);
                l->m_num--;
                c = *pp;
                if (!c)
                    break;
            }
            pp = &c->m_next;
            c = *pp;
        }
    }
    return 0;
}

struct s_GAM_mem2 {
    c_Vector3 m_pos;
    unsigned char _0c[0x58];
    s_GAM_mem2 *m_next;
};

struct s_GAM_memL2 {
    unsigned char _00[0x20];
    s_GAM_mem2 *m_head;
    int m_num;
};

// FUNCTION: GAME 0x100b0310
int GAM_Mem2_Forget(s_GAM_memL2 *l, c_Vector3 *p, float r)
{
    if (l->m_head) {
        r *= r;
        while (l->m_head) {
            s_GAM_mem2 *e = l->m_head;
            c_Vector3 d = e->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z > r)
                goto rest;
            l->m_head = e->m_next;
            free(e);
            l->m_num--;
        }
        return 0;
    rest:
        s_GAM_mem2 *h = l->m_head;
        s_GAM_mem2 *c = h->m_next;
        s_GAM_mem2 **pp = &h->m_next;
        while (c) {
            c_Vector3 d = c->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z <= r) {
                *pp = c->m_next;
                free(c);
                l->m_num--;
                c = *pp;
                if (!c)
                    break;
            }
            pp = &c->m_next;
            c = *pp;
        }
    }
    return 0;
}

struct s_GAM_mem3 {
    c_Vector3 m_pos;
    unsigned char _0c[0x58];
    s_GAM_mem3 *m_next;
};

struct s_GAM_memL3 {
    unsigned char _00[0x28];
    s_GAM_mem3 *m_head;
    int m_num;
};

// FUNCTION: GAME 0x100b0430
int GAM_Mem3_Forget(s_GAM_memL3 *l, c_Vector3 *p, float r)
{
    if (l->m_head) {
        r *= r;
        while (l->m_head) {
            s_GAM_mem3 *e = l->m_head;
            c_Vector3 d = e->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z > r)
                goto rest;
            l->m_head = e->m_next;
            free(e);
            l->m_num--;
        }
        return 0;
    rest:
        s_GAM_mem3 *h = l->m_head;
        s_GAM_mem3 *c = h->m_next;
        s_GAM_mem3 **pp = &h->m_next;
        while (c) {
            c_Vector3 d = c->m_pos - *p;
            if (d.x * d.x + d.y * d.y + d.z * d.z <= r) {
                *pp = c->m_next;
                free(c);
                l->m_num--;
                c = *pp;
                if (!c)
                    break;
            }
            pp = &c->m_next;
            c = *pp;
        }
    }
    return 0;
}

struct s_GAM_dabEnt {
    int m_id;
    int m_name;
    void *m_data;
};

class c_GAM_dabA {
public:
    int Pick(int id, void **name, void **data, int *list, unsigned int n); // 0x100dabb0

    void *m_00[0x80];
    unsigned int m_200;
    unsigned int m_204;
    s_GAM_dabEnt *m_208;
    s_GAM_dabEnt *m_20c;
};

// FUNCTION: GAME 0x100dabb0
int c_GAM_dabA::Pick(int id, void **name, void **data, int *list, unsigned int n)
{
    unsigned int cand[0x400];
    unsigned int cnt = 0;
    for (unsigned int i = 0; i < m_200; i++) {
        s_GAM_dabEnt *e = &m_208[i];
        if (e->m_id != id)
            continue;
        if (list && *list) {
            unsigned int j;
            for (j = 0; j < n; j++) {
                if (!list[j])
                    goto next;
                if (e->m_name == list[j])
                    goto add;
            }
            continue;
        }
    add:
        cand[cnt] = i;
        cnt++;
    next:;
    }
    if (!cnt)
        return 0;
    unsigned int k = (unsigned int)rand() % cnt;
    *name = m_00[m_208[cand[k]].m_name];
    *data = m_208[cand[k]].m_data;
    return 1;
}

class c_GAM_dabB {
public:
    int Pick(int id, void **name, void **data, int *list, unsigned int n); // 0x100dacb0

    void *m_00[0x80];
    unsigned int m_200;
    unsigned int m_204;
    s_GAM_dabEnt *m_208;
    s_GAM_dabEnt *m_20c;
};

// FUNCTION: GAME 0x100dacb0
int c_GAM_dabB::Pick(int id, void **name, void **data, int *list, unsigned int n)
{
    unsigned int cand[0x400];
    unsigned int cnt = 0;
    for (unsigned int i = 0; i < m_204; i++) {
        s_GAM_dabEnt *e = &m_20c[i];
        if (e->m_id != id)
            continue;
        if (list && *list) {
            unsigned int j;
            for (j = 0; j < n; j++) {
                if (!list[j])
                    goto next;
                if (e->m_name == list[j])
                    goto add;
            }
            continue;
        }
    add:
        cand[cnt] = i;
        cnt++;
    next:;
    }
    if (!cnt)
        return 0;
    unsigned int k = (unsigned int)rand() % cnt;
    *name = m_00[m_20c[cand[k]].m_name];
    *data = m_20c[cand[k]].m_data;
    return 1;
}

struct s_GAM_wpFire {
    unsigned char _00[8];
    float m_08;
    unsigned char _0c[0xb8];
};

struct s_GAM_wpDef {
    unsigned char _00[0x114];
    s_GAM_wpFire *m_114;
};

struct s_GAM_wpInst {
    s_GAM_wpDef *m_00;
    unsigned char _04[0x28];
    int m_2c;
};

struct s_GAM_wpAi {
    unsigned char _00[0xc04];
    unsigned int m_c04;
};

class c_GAM_wpOwner {
public:
    void SelectWeapon(unsigned int slot);           // 0x1018e4d0
    int GetLookPoints(c_Vector3 *out, unsigned char flags); // 0x1018dcf0

    int _00;
    int m_04;
    unsigned char _08[0x440];
    s_GAM_wpInst *m_448;
    unsigned char _44c[0x22c];
    s_GAM_wpAi *m_678;
};

class c_GAM_aimSt {
public:
    float GetDelay(s_GAM_wpInst *w);                // 0x101aa100

    c_GAM_wpOwner *m_00;
    unsigned char _04[0x1b8];
    int m_1bc;
    float m_1c0;
    int _1c4;
    float m_1c8;
    unsigned char _1cc[0x114];
    int m_2e0;
};

// FUNCTION: GAME 0x101aa100
float c_GAM_aimSt::GetDelay(s_GAM_wpInst *w)
{
    float k;
    if (m_1bc == 2)
        return m_1c8 - m_1c0;
    if (!w) {
        c_GAM_wpOwner *o = m_00;
        if (!o->m_448 && o->m_04 == 3 && o->m_678->m_c04 < 2) {
            o->SelectWeapon(2);
            if (!o->m_448) {
                o->SelectWeapon(1);
                if (!o->m_448)
                    o->SelectWeapon(0);
            }
        }
        w = o->m_448;
        if (!w)
            return 0.0f;
    }
    if (m_2e0) {
        k = 1.0f;
        m_2e0 = 0;
    } else
        k = 3.0f;
    return k / w->m_00->m_114[w->m_2c].m_08;
}

struct s_GAM_blk20 {
    c_Vector3 m_00;
    int _0c;
    float m_10;
    int _14[3];
};

struct s_GAM_visRes {
    int m_00;
    int m_04;
    int m_08;
};

class c_GAM_visSt {
public:
    int IsHidden(c_Vector3 *from, s_GAM_visRes *res); // 0x10195f30

    c_GAM_wpOwner *m_00;
    unsigned char _04[0x320];
    unsigned int m_324;
    int _328[2];
    s_GAM_blk20 m_330[1];
};

// FUNCTION: GAME 0x10195f30
int c_GAM_visSt::IsHidden(c_Vector3 *from, s_GAM_visRes *res)
{
    c_Vector3 pts[6];
    unsigned int n = m_00->GetLookPoints(pts, 2);
    for (unsigned int i = 0; i < m_324; i++) {
        s_GAM_blk20 *b = &m_330[i];
        if (b->m_10 < 0.0f) {
            float f = 1.0f;
            if (n > COM_COL_IsVisible2(&b->m_00, from, pts, n, &f))
                return 0;
        }
    }
    if (res) {
        res->m_08 = 0;
        res->m_00 = 0;
        res->m_04 = 1;
    }
    return 1;
}

struct s_GAM_hpSt {
    int _00[2];
    float m_08;
};

class c_GAM_mpBody {
public:
    c_Vector3 Get_d0();                             // 0x1018b9a0

    unsigned char _00[0x2d0];
    s_GAM_hpSt *m_2d0;
};

struct s_GAM_mpP {
    unsigned char _00[0x20];
    int m_20;
    unsigned char _24[0xd0];
    c_GAM_mpBody *m_f4;
};
extern s_GAM_mpP *g_107ae9c8[64];

// FUNCTION: GAME 0x101b9c60
s_GAM_mpP *GAM_MP_GetNearest(c_Vector3 *p, float *dist)
{
    s_GAM_mpP *r = NULL;
    float best = 3.402823466e+38f;
    for (unsigned int i = 0; i < 64; i++) {
        if (g_107ae9c8[i] && g_107ae9c8[i]->m_20 == 5 && g_107ae9c8[i]->m_f4
            && g_107ae9c8[i]->m_f4->m_2d0->m_08 > 0.0f) {
            c_Vector3 d = *p - g_107ae9c8[i]->m_f4->Get_d0();
            float l = d.x * d.x + d.y * d.y + d.z * d.z;
            if (l < best) {
                best = l;
                r = g_107ae9c8[i];
            }
        }
    }
    *dist = best;
    return r;
}

// GLOBAL: GAME 0x1082caac
char *g_1082caac;
// GLOBAL: GAME 0x1082f9d8
int g_1082f9d8;
// GLOBAL: GAME 0x1082cab4
int g_1082cab4;
// GLOBAL: GAME 0x1082caa8
int g_1082caa8;
// GLOBAL: GAME 0x1082f16c
int g_1082f16c;
extern int g_1082cab0;

// STUB: GAME 0x101c2990 comment-skip loop is not rotated in the original
void GAM_Parse_GetWord(char *out)
{
    char c;
restart:
    for (;;) {
        c = g_1082caac[g_1082f9d8];
        if (c >= 0x21 && c <= 0x8a)
            break;
        if (g_1082f9d8 >= g_1082cab4)
            break;
        if (c == 0xd)
            g_1082caa8++;
        g_1082f9d8++;
    }
    if (g_1082f9d8 == g_1082cab4) {
        *out = 0;
        return;
    }
    if (c == '/' && g_1082caac[g_1082f9d8 + 1] == '/') {
    skip:
        if (g_1082f9d8 >= g_1082cab4)
            goto restart;
        g_1082f9d8++;
        if (g_1082caac[g_1082f9d8] != 0xd)
            goto skip;
        goto restart;
    }
    if ((g_1082caac[g_1082f9d8] == '`') ^ g_1082f16c) {
        if (g_1082f16c)
            LG(1, "keyword expected, line %d", g_1082caa8);
        else
            LG(1, "keyword don't expected, line %d", g_1082caa8);
        g_1082cab0++;
    }
    while (g_1082caac[g_1082f9d8] > 0x20 && g_1082caac[g_1082f9d8] <= 0x8a) {
        *out++ = g_1082caac[g_1082f9d8];
        g_1082f9d8++;
    }
    *out = 0;
}
