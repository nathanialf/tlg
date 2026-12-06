/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_array.h"

/* derived names: what the first entry of a holder's list is doing (the int
 * at +0x28; 0x24 to 0x26 a demo, as leaf_00a8fd10.cpp's Entry00a8fd10) */
struct Entry013e5710 { /* derived name */
    u8 unknown0[0x28];
    int state28; /* +0x28 */
};

struct Holder013e5710 { /* derived name */
    u8 unknown0[0xa8];
    Array05943280<Entry013e5710 *> entries; /* +0xa8 */
};

struct Owner013e5710 { /* derived name */
    u8 unknown0[0x380];
    Holder013e5710 *holder; /* +0x380 */
};

/* derived names: a record of the list at +0x28: its id at +0x1c and its
 * scale at +0x18 */
struct Record013e5710 { /* derived name */
    u8 unknown0[0x18];
    float scale; /* +0x18 */
    int id;      /* +0x1c */
};

struct Records013e5710 { /* derived name */
    u8 unknown0[0x148];
    Record013e5710 fallback; /* +0x148: when no record has the id */
    u8 unknown168[0x8];
    Record013e5710 **records; /* +0x170 */
    int count;                /* +0x178 */

    const Record013e5710 *find(const int &id) const /* derived name */
    {
        for (int i = 0; i < count; ++i)
            if (records[i]->id == id)
                return records[i];
        return 0;
    }

    /* the scale of a record found, else the fallback's */
    float scaleOf(const Record013e5710 *record) const /* derived name */
    {
        return (record ? record : &fallback)->scale;
    }
};

/* derived names: the demo's settings: whether it sets the value and the
 * value, scaled but for w */
struct Demo013e5710 { /* derived name */
    u8 unknown0[0x1798];
    int enabled; /* +0x1798 */
    u8 unknown179c[0x284];
    Float4 value; /* +0x1a20 */
};

/* derived names: the game's own settings: whether it sets the value and
 * the value */
struct Settings013e5710 { /* derived name */
    u8 unknown0[0xfb0];
    Float4A value; /* +0xfb0 */
    u8 unknownfc0[0x90];
    int enabled; /* +0x1050 */
};

/* derived names: the context FUN_013e5710 reads (eleven callers) */
struct Context013e5710 { /* derived name */
    u8 unknown0[0x20];
    Owner013e5710 *owner;     /* +0x20 */
    Records013e5710 *records; /* +0x28 */
    int id;                   /* +0x30 */
    u8 unknown34[0x94];
    Settings013e5710 *settings; /* +0xc8 */
    Demo013e5710 *demo;         /* +0xd0 */

    bool isDemoPlaying() const /* derived name */
    {
        const Holder013e5710 *holder = owner->holder;
        if (holder == 0 || holder->entries.size() == 0)
            return false;
        const Entry013e5710 *entry = holder->entries.at(0);
        return entry && entry->state28 >= 0x24 && entry->state28 <= 0x26;
    }

    bool demoEnabled() const /* derived name */
    {
        return demo && demo->enabled;
    }

    int enabled() const /* derived name */
    {
        if (isDemoPlaying())
            return demo ? demo->enabled != 0 : 0;
        return settings->enabled;
    }

    /* the demo's value scaled by the record of the context's id while a
     * demo sets it, else the game's own while it is set, else zero */
    void value(Float4A &out) const /* derived name */
    {
        if (isDemoPlaying()) {
            if (demoEnabled()) {
                const float scale = records->scaleOf(records->find(id));
                out.set(scale * demo->value.x, scale * demo->value.y, scale * demo->value.z,
                        demo->value.w);
            } else {
                out.set(0.0f, 0.0f, 0.0f, 0.0f);
            }
        } else if (enabled()) {
            out = settings->value;
        } else {
            out.set(0.0f, 0.0f, 0.0f, 0.0f);
        }
    }
};

/* FUN_013e5710: the context's value when it is enabled, else zero */
void FUN_013e5710(Float4A &out, const Context013e5710 *context) /* derived name */
{
    if (!context->enabled()) {
        out.set(0.0f, 0.0f, 0.0f, 0.0f);
        return;
    }
    context->value(out);
}
