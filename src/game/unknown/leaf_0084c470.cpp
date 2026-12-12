/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_object016aeff0.h"

/* derived names: a value between two, a share of the way from the first to
 * the second, added to what is there: a float, a vector lane by lane, a
 * colour byte by byte (the last first, each kept under 255) with its float */
static inline void blend(const float &from, const float &to, const float &rate, float &out)
{
    out += from + (to - from) * rate;
}

static inline void blend(const Float4A &from, const Float4A &to, const float &rate, Float4A &out)
{
    out.x += from.x + (to.x - from.x) * rate;
    out.y += from.y + (to.y - from.y) * rate;
    out.z += from.z + (to.z - from.z) * rate;
    out.w += from.w + (to.w - from.w) * rate;
}

static inline void blend(const Pair00849160 &from, const Pair00849160 &to, const float &rate,
                         Pair00849160 &out)
{
    for (int i = 3; i >= 0; --i) {
        const u8 between =
            from.colour[i] + (u8)(((float)to.colour[i] - (float)from.colour[i]) * rate);
        const unsigned sum = out.colour[i] + between;
        out.colour[i] = sum < 255 ? sum : 255;
    }
    blend(from.y, to.y, rate, out.y);
}

/* derived name: each parameter the second block sets moved by the share of
 * the way from the first block's to the second's; each it does not set
 * taken from the environment's settings */
void Object016aeff0::blendParameters(Parameters00849160 *out, const Parameters00849160 *from,
                                     const Parameters00849160 *to, const float &rate)
{
    const Settings00b9ccb0 *defaults = heldb0.get()->settings;
    if (to->flags & 0x20)
        blend(from->unknown70, to->unknown70, rate, out->unknown70);
    else
        out->unknown70 = defaults->unknown150;
    if (to->flags & 0x40)
        blend(from->unknown80, to->unknown80, rate, out->unknown80);
    else
        out->unknown80 = defaults->unknown160;
    if (to->flags & 0x80)
        blend(from->unknown90, to->unknown90, rate, out->unknown90);
    else
        out->unknown90 = defaults->unknown170;
    if (to->flags & 0x100)
        blend(from->unknown98, to->unknown98, rate, out->unknown98);
    else
        out->unknown98 = defaults->unknown178;
    if (to->flags & 0x200)
        blend(from->unknowna0, to->unknowna0, rate, out->unknowna0);
    else
        out->unknowna0 = defaults->unknown180;
    if (to->flags & 0x400)
        blend(from->unknowna8, to->unknowna8, rate, out->unknowna8);
    else
        out->unknowna8 = defaults->unknown188;
    if (to->flags & 0x800)
        blend(from->unknownac, to->unknownac, rate, out->unknownac);
    else
        out->unknownac = defaults->unknown18c;
    if (to->flags & 0x1000)
        blend(from->unknownb0, to->unknownb0, rate, out->unknownb0);
    else
        out->unknownb0 = defaults->unknown190;
    if (to->flags & 0x1)
        blend(from->unknown24, to->unknown24, rate, out->unknown24);
    else
        out->unknown24 = defaults->unknown50;
    if (to->flags & 0x2)
        blend(from->unknown28, to->unknown28, rate, out->unknown28);
    else
        out->unknown28 = defaults->unknown54;
    if (to->flags & 0x4)
        blend(from->unknown30, to->unknown30, rate, out->unknown30);
    else
        out->unknown30 = defaults->unknown90;
    if (to->flags & 0x8)
        blend(from->unknown40, to->unknown40, rate, out->unknown40);
    else
        out->unknown40 = defaults->unknownf4;
    if (to->flags & 0x10)
        blend(from->unknown44, to->unknown44, rate, out->unknown44);
    else
        out->unknown44 = defaults->unknownf8;
    if (to->flags & 0x2000)
        blend(from->unknown48, to->unknown48, rate, out->unknown48);
    else
        out->unknown48 = defaults->unknown268;
    if (to->flags & 0x4000)
        blend(from->unknown50, to->unknown50, rate, out->unknown50);
    else
        out->unknown50 = defaults->unknown1a0;
    if (to->flags & 0x8000)
        blend(from->unknown60, to->unknown60, rate, out->unknown60);
    else
        out->unknown60 = defaults->unknown1e0;
}
