/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: a colour as bytes with a float intensity (eight bytes,
 * returned in rax) */
struct Color013a17f0 { /* derived name */
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    float intensity;
};

/* derived names: a key of a colour curve: how it blends to the next key
 * (2 Hermite, 1 linear, else held), its colour and its two tangents (indices
 * into the curve's tables), its time */
struct ColorKey013a17f0 { /* derived name */
    u16 kind;
    u16 color;      /* +0x2: into colors */
    u16 tangentIn;  /* +0x4: into tangents */
    u16 tangentOut; /* +0x6: into tangents */
    float time;     /* +0x8 */
};

/* derived names: the curve's tables (the rest of the record not traced) */
struct ColorCurve013a17f0 { /* derived name */
    u8 unknown0[0x50];
    Color013a17f0 *colors; /* +0x50 */
    u8 unknown58[0x10];
    Color013a17f0 *tangents; /* +0x68 */
};

/* derived name: a colour's channels scaled by its intensity */
struct ColorValue013a17f0 { /* derived name */
    float r;
    float g;
    float b;
    float a;

    ColorValue013a17f0(const Color013a17f0 &c)
    {
        const float scale = c.intensity * (1.0f / 255.0f);
        r = c.r * scale;
        g = c.g * scale;
        b = c.b * scale;
        a = c.a;
    }
};

/* derived name: the channels back to bytes, the length (at least one) as the
 * intensity */
static inline Color013a17f0 toColor(float r, float g, float b, float a) /* derived name */
{
    float length = sqrtf(r * r + g * g + b * b);
    length = length > 1.0f ? length : 1.0f;
    const float scale = 255.0f / length;
    Color013a17f0 c;
    c.r = (u8)(r * scale + 0.5f);
    c.g = (u8)(g * scale + 0.5f);
    c.b = (u8)(b * scale + 0.5f);
    c.a = (u8)(a + 0.5f);
    c.intensity = length;
    return c;
}

/* derived name: the curve's colour at a time between two keys */
// NONMATCHING: SimplifyCFG makes the two kind tests one switch here and its lowering tests 1 first (Hermite falling through); the base tests 2, then 1, the key's colour index read once at the entry; the arithmetic of each path not yet compared
// Tried (672C): the linear arm written first and the key's colour index a local at the entry: the switch tests 2 then 1 and the index is read first, as the base (single file, 967 bytes); the Hermite arithmetic is not the base's (the base takes one reciprocal of the span).
Color013a17f0 FUN_013a17f0(const ColorCurve013a17f0 *curve, const ColorKey013a17f0 *from,
                           const ColorKey013a17f0 *to, float time)
{
    const int color = from->color;
    if (from->kind == 1) {
        const float s = (time - from->time) / (to->time - from->time);
        const ColorValue013a17f0 p0(curve->colors[color]);
        const ColorValue013a17f0 p1(curve->colors[to->color]);
        return toColor((p1.r - p0.r) * s + p0.r, (p1.g - p0.g) * s + p0.g, (p1.b - p0.b) * s + p0.b,
                       p0.a);
    }
    if (from->kind == 2) {
        const float s = (time - from->time) / (to->time - from->time);
        const float s2 = s * s;
        const float s3 = s2 * s;
        const float h01 = 3.0f * s2 - 2.0f * s3;
        const float h00 = 1.0f - h01;
        const float h10 = s3 - 2.0f * s2 + s;
        const float h11 = s3 - s2;
        const ColorValue013a17f0 p0(curve->colors[color]);
        const ColorValue013a17f0 p1(curve->colors[to->color]);
        const ColorValue013a17f0 m0(curve->tangents[from->tangentOut]);
        const ColorValue013a17f0 m1(curve->tangents[to->tangentIn]);
        return toColor(p0.r * h00 + p1.r * h01 + m0.r * h10 + m1.r * h11,
                       p0.g * h00 + p1.g * h01 + m0.g * h10 + m1.g * h11,
                       p0.b * h00 + p1.b * h01 + m0.b * h10 + m1.b * h11, m1.a);
    }
    return curve->colors[color];
}
