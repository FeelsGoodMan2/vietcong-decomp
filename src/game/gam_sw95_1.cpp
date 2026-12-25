// Scoreboard / list hit test: index of the player row under the mouse.

struct s_GAM_sbGrp { int _00[4]; int m_10; };
struct s_GAM_sbRow { int _00[2]; unsigned int m_grp; int _0c[9]; };
struct s_GAM_sb {
    unsigned long m_0;
    int m_4;
    unsigned int m_8;
    s_GAM_sbRow *m_c;
    unsigned int m_10;
    s_GAM_sbGrp *m_14;
};
extern s_GAM_sb *g_10770d24;
extern float g_102096ec, g_102096f0, g_102096f4, g_102096f8;
extern float g_10209700, g_10209704, g_10209710, g_10209714, g_10209718, g_1020971c;
extern int g_10209728;
extern float g_10723310, g_107414c0, g_10762b00, g_107632d8;

// STUB: GAME 0x10125140 x87 order and stack slots of the hit tests
int GAM_ListHit(float x, float y, void *list)
{
    int res;
    unsigned int i, c, k, row, n, cols, total;
    float w, top, bottom;

    if (!list)
        return -1;
    res = -1;
    g_10770d24 = (s_GAM_sb *)list;
    float sx = g_10723310 / (g_102096ec * 2.0f + g_102096f4);
    float sy = g_107414c0 / (g_102096f0 * 2.0f + g_102096f8);
    x = (x - (g_102096ec * sx + g_10762b00)) / sx;
    y = (y - (g_102096f0 * sy + g_107632d8)) / sy;
    if (x < 1.0f)
        return res;
    if (x <= g_10209718 && g_10209714 + 1.0f <= y && y <= g_1020971c + g_10209714 - 1.0f)
        return g_10770d24->m_8;
    if (x <= g_10209718 && g_1020971c + g_10209714 + 1.0f <= y && y <= g_1020971c * 2.0f + g_10209714 - 1.0f)
        return g_10770d24->m_8 + 1;
    if (x > g_102096f4 - 1.0f)
        return res;
    top = g_10209704 + g_10209700 + 1.0f;
    if (y < top)
        return res;
    bottom = (unsigned int)g_10209728 * g_10209710 + g_10209704 + g_10209700 - 1.0f;
    if (y > bottom)
        return res;

    int extra = 0;
    n = g_10770d24->m_8;
    for (i = 0; i < n; i++) {
        if (g_10770d24->m_c[i].m_grp >= g_10770d24->m_10)
            extra = 1;
    }
    cols = g_10770d24->m_10;
    total = extra + cols;
    if (total > 1)
        w = (float)(int)(g_102096f4 / total);
    else
        w = g_102096f4;

    for (c = 0; c < cols; c++) {
        if (c * w + 1.0f <= x && x <= (c + 1) * w - 1.0f && y >= top && y <= bottom) {
            row = 0;
            for (k = 0; k < n; k++) {
                if (((s_GAM_sb *)list)->m_c[k].m_grp != c)
                    continue;
                if (((s_GAM_sb *)list)->m_14[c].m_10 > g_10209728) {
                    if (row >= (unsigned int)g_10209728) {
                        if ((c + 0.5f) * w + 1.0f <= x && x <= (c + 1) * w - 1.0f
                            && (row - g_10209728) * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                            && y <= (row - g_10209728 + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                            goto hit;
                    } else {
                        if (c * w + 1.0f <= x && x <= (c + 0.5f) * w - 1.0f
                            && row * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                            && y <= (row + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                            goto hit;
                    }
                } else {
                    if (c * w + 1.0f <= x && x <= (c + 1) * w - 1.0f
                        && row * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                        && y <= (row + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                        goto hit;
                }
                row++;
                continue;
            hit:
                res = k;
                if (res >= 0)
                    return res;
                break;
            }
            break;
        }
    }

    for (c = cols; c < total; c++) {
        float fc = (float)c;
        float left = fc * w + 1.0f;
        if (x < left)
            continue;
        float right = (c + 1) * w - 1.0f;
        if (x > right || y < top || y > bottom)
            continue;
        row = 0;
        for (k = 0; k < n; k++) {
            if (((s_GAM_sb *)list)->m_c[k].m_grp < cols)
                continue;
            if (((s_GAM_sb *)list)->m_14[c].m_10 > g_10209728) {
                if (row >= (unsigned int)g_10209728) {
                    if ((fc + 0.5f) * w + 1.0f <= x && x <= right
                        && (row - g_10209728) * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                        && y <= (row - g_10209728 + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                        goto hit2;
                } else {
                    if (x >= left && x <= (fc + 0.5f) * w - 1.0f
                        && row * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                        && y <= (row + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                        goto hit2;
                }
            } else {
                if (x >= left && x <= right
                    && row * g_10209710 + g_10209704 + g_10209700 + 1.0f <= y
                    && y <= (row + 1) * g_10209710 + g_10209704 + g_10209700 - 1.0f)
                    goto hit2;
            }
            row++;
            continue;
        hit2:
            res = k;
            break;
        }
        if (res >= 0)
            break;
    }
    return res;
}
