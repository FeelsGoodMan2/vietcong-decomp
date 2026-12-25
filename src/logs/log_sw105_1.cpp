// logs.dll: physics engine, polygon clip used by the triangle collisions (log_sw102_6.cpp).
#include <math.h>
#include "log_phs.h"

// cuts the polygon in at the plane (p, pn) and keeps the side pn points away from; ids: edges a corner lies on, new corners get
// those of both ends in common and id. Returns the number of corners, also in nOut.
// STUB: LOGS 0x100d9480 complete; loop head: p is loaded ahead of the loop, registers
int LOG_100d9480(c_Vector3 *in, int n, char *ids, c_Vector3 *p, c_Vector3 *pn, char id, c_Vector3 *out, int *nOut, char *outIds)
{
    int i = 0;
    int j = n - 1;
    int count = 0;
    for (; i < n; j = i++) {
        float d = V_DotR(V_Sub(in[j], *p), *pn);
        if (d <= 0.00001f) {
            outIds[count] = ids[j];
            out[count] = in[j];
            count++;
        }
        float e = V_DotR(V_Sub(in[i], in[j]), *pn);
        if (e != 0.0f) {
            float t = -(d / e);
            if (t > 0.0f && t < 1.0f) {
                outIds[count] = (ids[j] & ids[i]) | id;
                out[count] = V_Add(in[j], V_Mul(V_Sub(in[i], in[j]), t));
                count++;
            }
        }
    }
    if (nOut)
        *nOut = count;
    return count;
}
