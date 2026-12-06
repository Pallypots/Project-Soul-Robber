/* Area m1, file 583: poll the four pads (0x001A8B60). Names inferred. */
#include <math.h>
#include <stddef.h>
#include "r4e.h"

typedef struct M1XState583 { uint32_t packet00; R4ePadState pad04; uint8_t unk1A[2]; } M1XState583;

int  OOG_STDCALL sub_00259454(void *type, uint32_t *ins, uint32_t *rem);   /* XGetDeviceChanges */
void OOG_STDCALL sub_00259181(void *h);                                      /* XInputClose */
int  OOG_STDCALL sub_00259365(void *h, M1XState583 *st);                     /* XInputGetState */

/* close a pad's device and clear its record; a selected pad becomes the old selection */
static __forceinline void m1_PadDrop583(R4ePad *p, unsigned port)
{
    if (p->hD0)
        sub_00259181(p->hD0);
    p->hD0 = 0;
    p->wB2 = 0;
    p->wB4 = 0;
    p->f70 = 0;
    if (port == (unsigned)r4d_padSel3650C8) {
        aac_g3650CC = r4d_padSel3650C8;
        r4d_padSel3650C8 = -1;
    }
}

/* stick value to -1..1 with a 0.24 dead zone */
static __forceinline float m1_PadAxis583(int16_t s)
{
    float v = ((float)s + 0.5f) * 3.0518044e-05f;
    float sign = v >= 0.0f ? 1.0f : -1.0f;
    float t = (fabsf(v) - 0.24f) * 1.3157895f;
    return (0.0f > t ? 0.0f : t) * sign;
}

/* 0x001A8B60 (regargs pads=EAX, 0 = the global records): for each port handle
   unplug/plug (closing, reopening and reading capabilities), then read the
   state: sticks with dead zone, newly pressed buttons, and analog buttons held
   past 0x20 (0x60 for the last two) with their new presses. */
void m1_PadPoll1A8B60(R4ePad *pads)
{
    uint32_t ins, rem, bit;
    M1XState583 st;
    R4ePad *p;
    void **volatile hp;          /* walks &pads[port].hD0 */
    R4ePad *q;
    unsigned port;
    unsigned i;
    uint16_t cur;
    int on;

    if (!pads)
        pads = r4e_pads40B9A8;
    if (!sub_00259454(r4e_padType257FEC, &ins, &rem)) {
        ins = 0;
        rem = 0;
    }
    hp = &pads->hD0;
    for (port = 0; port < 4; port++, hp = (void **)((uint8_t *)hp + sizeof(R4ePad))) {
        p = (R4ePad *)((uint8_t *)hp - offsetof(R4ePad, hD0));
        bit = 1 << port;
        if ((p->removedD8 = (rem & bit) != 0) != 0)
            m1_PadDrop583(p, port);
        if ((p->insertedD4 = (ins & bit) != 0) != 0) {
            if (p->hD0)
                m1_PadDrop583(p, port);
            p->hD0 = sub_0025912B(r4e_padType257FEC, port, 0, 0);
            if (p->hD0)
                sub_0025918D(p->hD0, p->capsB6);
        }
        if (!p->hD0)
            continue;
        sub_00259365(p->hD0, &st);
        q = (R4ePad *)((uint8_t *)hp - offsetof(R4ePad, hD0));
        q->raw00 = st.pad04;
        p->axis14[0] = m1_PadAxis583(p->raw00.thumb0A[0]);
        p->axis14[1] = m1_PadAxis583(p->raw00.thumb0A[1]);
        p->axis14[2] = m1_PadAxis583(p->raw00.thumb0A[2]);
        p->axis14[3] = m1_PadAxis583(p->raw00.thumb0A[3]);
        cur = q->raw00.buttons00;
        p->edge48 = (p->prev24 ^ cur) & cur;
        p->prev24 = cur;
        for (i = 0; i < 8; i++) {
            on = i < 6 ? 0x20 < p->raw00.analog02[i] : 0x60 < p->raw00.analog02[i];
            if (on)
                p->hit4C[i] = p->on28[i] == 0;
            else
                p->hit4C[i] = 0;
            p->on28[i] = on;
        }
    }
}
