/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <algorithm>

#include "tlg_game_cell.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_node0139c910.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016af2d8.h"
#include "tlg_game_object016b4ce0.h"
#include "tlg_game_object016b6b30.h"
#include "tlg_game_object016ce3e8.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"
#include "tlg_libc.h"

/* derived names: FUN_00b654e0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h and the pairs of
 * tlg_game_float2.h and tlg_game_cell.h into the file's own copies
 * (config/header_statics.base.txt), then, in this order, 7 names from
 * strings, each registered with Name's destructor (0x1331800); a pair of
 * floats, 380 and 170 (0xa5e3a0 reads it and this unit's 960 by 540 pair);
 * an empty counted reference that other functions replace by
 * compare-and-swap (0x1db8b0, 0xa5ede0, 0xb611a0), registered with its
 * destructor (0x1346b00). */

extern const char D_15ae0f9[19];
extern const char D_15ae10c[19];
extern const char D_15ae11f[19];
extern const char D_15ae132[21];
extern const char D_15ae147[17];
extern const char D_15ae158[26];
extern const char D_15ae172[24];

Name D_5834474(D_15ae0f9, false);
Name D_5834478(D_15ae10c, false);
Name D_583447c(D_15ae11f, false);
Name D_5834480(D_15ae132, false);
Name D_5834484(D_15ae147, false);
Name D_5834488(D_15ae158, false);
Name D_583448c(D_15ae172, false);
Float2 D_58344b4(380.0f, 170.0f);
AtomicRef0045c470<Object016b9108> D_5834440;

extern AtomicRef0045c470<Object016b9108> D_5827ee8; /* derived name: the parameters' table */
extern Type00503fb0 *D_57d35a8; /* derived name: the player's component's type */

/* derived names: the effect the held object at +0x48de0 keeps at +0x2b0: a
 * time and the parameters' dizziness */
struct Dizziness00a5e3a0 { /* derived name */
    u8 unknown0[0x250];
    float unknown250; /* +0x250 */
    float bloom;      /* +0x254 */
    float exp;        /* +0x258 */
    float abbr;       /* +0x25c */
    float blurScale;  /* +0x260 */
    float blurBias;   /* +0x264 */
};

struct Object00a5e3a0_48de0 : Object016b9108 { /* derived name */
    u8 unknown24[0x28c];
    Dizziness00a5e3a0 *dizziness; /* +0x2b0 */
};

struct Object00a5e3a0_48df0 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    float unknown28; /* +0x28 */
};

/* derived name: the first of the world's list at +0x858 when it is of the
 * player's component's type */
static inline Object016b9108 *firstPlayer(Object016a78c8 *world)
{
    if (world->pointers858.size() == 0)
        return 0;
    Object016b9108 *first = static_cast<Object016b9108 *>(world->pointers858[0]);
    return first->isKindOf(D_57d35a8) ? first : 0;
}

/* derived names: the spells started: the menu held back, everything reset,
 * the parameters of the name taken from the table; the counts and the times
 * from them, the nodes' groups numbered again; a spell of type 2 or 3 stops the game's time behind a black
 * screen; the guide faded out; the grid's sixteen cells placed, 480 by 270
 * apart. False while the spells run already. In this file for its
 * extent and its pair of 380 by 170 (0xa5e984, 0xa5e9d3). */
inline bool Object016b6b30::start(const Name &name)
{
    if (unknown8)
        return false;
    if (Object016af2d8 *menu = static_cast<Object016af2d8 *>(D_57c9390->menu()))
        menu->holdBack(1);
    reset();
    unknown8 = true;
    unknown9 = true;
    unknowna = false;
    held48e10.set(static_cast<Object016ce3e8 *>(D_5827ee8.get())->parameterNamed(name));
    unknown18 = held48e10.get()->spell_type;
    restartGroups();
    unknown44 = 0;
    const unsigned most = held48e10.get()->object_max;
    unknown48 = most > 0 ? std::min(most, 200u) : 0;
    unknown4c = 0.0f;
    unknown1c = held48e10.get()->tatoo_rate;
    unknown24 = held48e10.get()->initial_num;
    unknown28 = 0.0f;
    unknown2c = 0.0f;
    unknown50 = 0.0f;
    unknown20 = 0.0f;
    unknown2c = held48e10.get()->create_time_to_max;
    unknown30 = held48e10.get()->create_min;
    unknown34 = held48e10.get()->create_max;
    unknown38 = held48e10.get()->radius_min;
    unknown3c = std::max(1, held48e10.get()->radius_range);
    const float inner = held48e10.get()->radius_max - unknown3c;
    unknown40 = inner > unknown38 ? inner : unknown38;
    unknown54 = held48e10.get()->fade_value_min;
    unknown58 = held48e10.get()->fade_value_max;
    unknown60 = unknown58 - unknown54;
    unknown5c = 1.0f;
    unknown10 = held48e10.get()->fade_start_time;
    Dizziness00a5e3a0 *dizziness = static_cast<Object00a5e3a0_48de0 *>(held48de0.get())->dizziness;
    dizziness->unknown250 = 0.0f;
    dizziness->bloom = held48e10.get()->dizziness_bloom;
    dizziness->exp = held48e10.get()->dizziness_exp;
    dizziness->abbr = held48e10.get()->dizziness_abbr;
    dizziness->blurScale = held48e10.get()->dizziness_blur_scale;
    dizziness->blurBias = held48e10.get()->dizziness_blur_bias;
    if (unknown18 == 2 || unknown18 == 3) {
        unknown64 = 0.0f;
        unknown68 = 0.0f;
        unknown6c = 10.0f;
        static_cast<Object00a5e3a0_48df0 *>(held48df0.get())->unknown28 = 0.0f;
        colour48df8 = Color00c8abb0(0, 0, 0, 0xff, 1.0f);
        unknownb = unknown18 == 2;
        unknownc = 2;
    } else {
        unknownc = 1;
    }
    Object016a7650 *record = D_57c9390;
    if (unknownc == 2)
        record->setSpeed(1, 0.0f);
    unknown14 = 0;
    held48e18.set(firstPlayer(record->game()));
    D_581e3a8->fadeOut(Name("SpellSystem"), 0.5f);
    unknown48e04 = held48e10.get()->enable_guide_wait_time;
    centre5c0.set(LAYOUT_EXTENT, held48e10.get()->CenterForce, held48e10.get()->unknown60);
    const Point0139c660 size(D_58344b4.x, D_58344b4.y);
    Point0139c660 centre(240.0f, 135.0f);
    for (int i = 0; i < 16; ++i) {
        Cell00a5e3a0 &cell = cells340[i];
        cell.centre = centre;
        cell.size = size;
        const float width = cell.size.x;
        const float height = cell.size.y;
        cell.left = cell.centre.x - width * 0.5f;
        cell.right = cell.centre.x + width * 0.5f;
        cell.top = cell.centre.y - height * 0.5f;
        cell.bottom = cell.centre.y + height * 0.5f;
        cell.offset20 = Point0139c660::zero();
        if ((i + 1) % 4 == 0) {
            centre.x = 240.0f;
            centre.y += 270.0f;
        } else {
            centre.x += 480.0f;
        }
    }
    count48d38 = 0;
    count48ddc = 0;
    return true;
}

extern Object016b6b30 *D_5827ee0; /* derived name: the spells (leaf_00a5e250.cpp) */

/* derived name: the script C function "Spell_Start" (the spells' task
 * registers it, lea at 0xa5e0f8): the spells started with the parameters the
 * first argument's string names, the answer pushed as a boolean. In this
 * file for start(), which it holds in line and has the one call of */
int FUN_00a5e3a0(lua_State *state)
{
    const Name name(
        Name::intern(state->base < state->top ? FUN_00db6b20(state, state->base, 0) : 0));
    pushBoolean(state, D_5827ee0->start(name));
    return 1;
}
