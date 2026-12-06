/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"

/* derived names: a light as its callers (FUN_00d29d50 at 0xd29f98,
 * FUN_00d3b1c0 at 0xd3bd0b) hand it over: its name, its matrix (the rows'
 * third column at +0xb8, +0xc8 and +0xd8), a flag in bit 1 of the word at
 * +0x238, its colour (blue, green, red bytes from +0x248) and intensity,
 * and three words not traced */
struct Light00d2bd60 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
    u8 unknown10[0xa0];
    float matrix[3][4]; /* +0xb0 */
    u8 unknowne0[0x158];
    unsigned flag0 : 1; /* +0x238 */
    unsigned flag1 : 1;
    unsigned unknownFlags : 30;
    u8 unknown23c[0xc];
    u8 blue;  /* +0x248 */
    u8 green; /* +0x249 */
    u8 red;   /* +0x24a */
    u8 unknown24b;
    float intensity; /* +0x24c */
    u8 unknown250[0x14];
    int unknown264; /* +0x264 */
    int unknown268; /* +0x268 */
    u8 unknown26c[0x140];
    int unknown3ac; /* +0x3ac */
};

/* derived names: the light's record: its name, a kind of 1, the flag, the
 * colour scaled by the intensity, the intensity, the direction it shines
 * (the matrix's third axis negated) and the words copied */
struct LightRecord00d2bd60 { /* derived name */
    Name name;               /* +0x0 */
    int kind;                /* +0x4 */
    int flag;                /* +0x8 */
    int unknownc;            /* +0xc */
    float colour[3];         /* +0x10 */
    float intensity;         /* +0x1c */
    float direction[4];      /* +0x20 */
    int unknown30;           /* +0x30 */
    int unknown34;           /* +0x34 */
};

/* derived name: the record filled from a light */
// NONMATCHING: 2 compiles, 35/66, 296/300 bytes: registers and scheduling of the colour: the base holds the intensity in
// xmm1 and the scale in xmm2, converts red into the free xmm0 and multiplies it before green's conversion, a
// dependency-breaking `vxorps xmm0` before blue's, the sign mask loaded after the intensity's store
void FUN_00d2bd60(LightRecord00d2bd60 *record, const Light00d2bd60 *light)
{
    record->name = light->name;
    record->kind = 1;
    record->flag = light->flag1;
    record->unknownc = light->unknown3ac;
    const float intensity = light->intensity;
    const float scale = intensity * (1.0f / 255.0f);
    const float red = scale * light->red;
    const float green = light->green * scale;
    const float blue = light->blue * scale;
    record->colour[0] = red;
    record->colour[1] = green;
    record->colour[2] = blue;
    record->intensity = intensity;
    const float x = -light->matrix[0][2];
    const float y = -light->matrix[1][2];
    const float z = -light->matrix[2][2];
    record->direction[0] = x;
    record->direction[1] = y;
    record->direction[2] = z;
    record->direction[3] = 0.0f;
    record->unknown30 = light->unknown264;
    record->unknown34 = light->unknown268;
}
