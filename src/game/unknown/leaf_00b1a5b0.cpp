/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_fade013e7030.h"
#include "tlg_types.h"

/* derived names: a marker of the blink, shown while its byte at +0x2a is
 * set */
struct Marker00b1a5b0 { /* derived name */
    u8 unknown0[0x2a];
    bool shown; /* +0x2a */
};

/* derived names: a point of the motions, assigned a coordinate at a time (two dword moves,
 * 0xb1a788 and 0xb1a78c) */
struct Point00b1a5b0 { /* derived name */
    float x;
    float y;

    Point00b1a5b0 &operator=(const Point00b1a5b0 &other)
    {
        x = other.x;
        y = other.y;
        return *this;
    }
};

/* derived names: a move from one point to another: it waits out its
 * delay (state 0), eases there over its length (state 1, smoothstep; the
 * byte at +0x10 set while it runs, the move kept going while it is), then
 * holds (state 2) until the hold time, back to the wait */
struct Motion00b1a5b0 { /* derived name */
    int state;          /* +0x0 */
    float time;         /* +0x4 */
    float delay;        /* +0x8 */
    float hold;         /* +0xc */
    bool running;       /* +0x10 */
    float elapsed;      /* +0x14 */
    float length;       /* +0x18 */
    Point00b1a5b0 from; /* +0x1c */
    Point00b1a5b0 to;   /* +0x24 */
};

/* derived names: what the motion moves: its position at +0x10 */
struct Mover00b1a5b0 { /* derived name */
    u8 unknown0[0x10];
    float x; /* +0x10 */
    float y; /* +0x14 */
    u8 unknown18[0x18];
    Motion00b1a5b0 *motion; /* +0x30 */
};

/* derived names: the colour record (four bytes and a scale of 1.0, the
 * layout of func_00b1acf0.cpp's Record05832900), stored as one 8-byte word */
struct Colour00b1a5b0 /* derived name */
{
    Colour00b1a5b0(u8 b0, u8 b1, u8 b2, u8 b3)
    {
        bytes[0] = b0;
        bytes[1] = b1;
        bytes[2] = b2;
        bytes[3] = b3;
        scale = 1.0f;
    }

    u8 bytes[4]; /* +0x0 */
    float scale; /* +0x4 */
};

/* derived names: the effects at +0x248 of FUN_00875ee0's object: a blink
 * that moves the shown marker on every 0.6 (+0x51), a pulse of the colour
 * at +0xc0 between 0 and 1 (+0x52) and the movers' motions (+0x53) */
struct Effects00b1a5b0 { /* derived name */
    u8 unknown0[0x51];
    bool blinking;   /* +0x51 */
    bool pulsing;    /* +0x52 */
    bool moving;     /* +0x53 */
    float blinkTime; /* +0x54 */
    int current;     /* +0x58 */
    float pulse;     /* +0x5c */
    float pulseRate; /* +0x60 */
    u8 unknown64[4];
    Marker00b1a5b0 **markers; /* +0x68 */
    unsigned markerCount;     /* +0x70 */
    u8 unknown74[0xc];
    Mover00b1a5b0 **movers; /* +0x80 */
    unsigned moverCount;    /* +0x88 */
    u8 unknown8c[0x34];
    Colour00b1a5b0 colour; /* +0xc0 */
};

/* derived name: the effects advanced by the step (FUN_00875ee0) */
// NONMATCHING: 598 bytes of 598, 111 of 128 instructions in place (round 2792C, a mini): the
// colour's record is made as one 8-byte word in the base (0xb1a60d, 0xb1a682 to 0xb1a690), chosen
// by the test against 0 behind the shifts and stored whole (0xb1a69b); here the grey is chosen
// ahead of them and the bytes and the scale are stored apart
void FUN_00b1a5b0(Effects00b1a5b0 *self, float step) /* derived name */
{
    if (self->blinking) {
        self->blinkTime += step;
        if (self->blinkTime >= 0.6f) {
            self->blinkTime = 0.0f;
            self->markers[self->current]->shown = false;
            const unsigned next = self->current + 1;
            self->current = next < self->markerCount ? next : 0;
            self->markers[self->current]->shown = true;
        }
    }
    if (self->pulsing) {
        float pulse = self->pulse += step * self->pulseRate;
        if (pulse >= 1.0f) {
            self->pulse = pulse = 1.0f;
            self->pulseRate = -1.0f;
        } else if (!(pulse > 0.0f)) {
            self->pulse = pulse = 0.0f;
            self->pulseRate = 1.0f;
        }
        const float level = pulse * 205.0f + 50.5f;
        const u8 grey = u8(fade013e7030::clamp(level, 0.0f, 255.0f));
        self->colour = Colour00b1a5b0(0, grey, grey, 255);
    }
    if (self->moving) {
        Mover00b1a5b0 **const end = self->movers + self->moverCount;
        for (Mover00b1a5b0 **m = self->movers; m != end; ++m) {
            Mover00b1a5b0 *mover = *m;
            Motion00b1a5b0 *motion = mover->motion;
            Point00b1a5b0 position;
            switch (motion->state) {
            case 0:
                motion->time += step;
                if (motion->time >= motion->delay) {
                    motion->state = 1;
                    motion->time = 0.0f;
                    motion->elapsed = 0.0f;
                    motion->running = true;
                }
                position = motion->from;
                break;
            case 1: {
                motion->elapsed += step;
                float f = motion->elapsed / motion->length;
                if (f > 1.0f)
                    f = 1.0f;
                const float e = f * f * (f * -2.0f + 3.0f);
                if (e >= 1.0f) {
                    motion->running = false;
                    position = motion->to;
                    motion->state = 2;
                    motion->time = 0.0f;
                } else {
                    position.x = (1.0f - e) * motion->from.x + e * motion->to.x;
                    position.y = (1.0f - e) * motion->from.y + e * motion->to.y;
                    if (!motion->running) {
                        motion->state = 2;
                        motion->time = 0.0f;
                    }
                }
                break;
            }
            case 2:
                motion->time += step;
                if (motion->time >= motion->hold) {
                    motion->state = 0;
                    motion->time = 0.0f;
                }
                position = motion->to;
                break;
            default:
                position = motion->from;
                break;
            }
            mover->x = position.x;
            mover->y = position.y;
        }
    }
}
