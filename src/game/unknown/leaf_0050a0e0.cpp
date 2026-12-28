/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b2930.h"
#include "tlg_game_links002e1b30.h"
#include "tlg_game_object016aad98.h"
#include "tlg_game_object016ab6b0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object05945a38.h"

/* derived name: the type of the object the constructor makes for +0x128
 * (`mov rsi, [0x57cfa78]` before FUN_00cbc5a0) */
extern Type00503fb0 *D_57cfa78;

/* derived name: the complete destructor: the body is empty; the members
 * are released, last first, then the base's destructor FUN_0042ca10 runs as
 * a tail call. FUN_0050a200, slot 1, is the deleting one. The destructor is
 * the class's key function, so this file emits the vtable. */
Object016aad98::~Object016aad98() {}

/* derived name: the constructor (FUN_00509f80, called by the creator
 * FUN_00509e20): the base's constructor, the fields from the list, the
 * kind of character set (8, as FUN_002359b0 tests it), then the tail
 * light's object made by its type under the empty name and held by
 * exchange */
Object016aad98::Object016aad98(const Name &name)
    : SimpleAi2Ext(name), pulseMode(1), isPulseAimComplete(0), unknown120(0),
      shotWaitElapesedTime(0.0f), param_shotReserveLightTime(1.8f), enableDebugDisp(0)
{
    charaType = 8;
    target128.set(static_cast<Object016a8b90 *>(D_5945a38->object(Name(), D_57cfa78)));
}

/* derived names: the component of the type D_57db090 points to, as far as
 * slot 10 reads it: its array of named parts at +0x47d8 (func_004a0450.cpp's
 * Component0048f8f0), the last of them the one playing */
struct Component0050a300 : public Object016b9108 { /* derived name */
    u8 unknown24[0x47b4];
    Array05943280<Object016b9108 *> parts; /* +0x47d8 */
};

/* derived names: what the first object of the world's list at +0x858 (of
 * the type D_57d35a8 points to) holds at +0x570, +0x368: a flag at +0x24
 * (bit 0: aiming) and the point aimed at, +0x120 */
struct Aim0050a300 { /* derived name */
    u8 unknown0[0x24];
    u8 flags24; /* +0x24 */
    u8 unknown25[0xfb];
    Vec4 point120; /* +0x120 */
};

struct Holder0050a300 { /* derived name */
    u8 unknown0[0x368];
    Aim0050a300 *aim368; /* +0x368 */
};

/* derived names: the first object of the world's list, as far as slot 10
 * reads it */
struct Player0050a300 : public Object016b9108 { /* derived name */
    u8 unknown24[0x540];
    int value564;              /* +0x564 */
    int value568;              /* +0x568 */
    Holder0050a300 *holder570; /* +0x570 */
};

extern Type00503fb0 *D_57db090; /* derived name: the component holding the parts */
extern Type00503fb0 *D_57fb690; /* derived name: Object016ab6b0's type (leaf_0057c110.cpp) */
extern Type00503fb0 *D_57d35a8; /* derived name: the type of the world's list at +0x858 */
extern const Name D_57da5ac;    /* derived name: a pulse state */
extern const Name D_57da5b0;    /* derived name: a pulse state */

/* derived name: the first object of the world's list at +0x858 when the
 * list has one of the type D_57d35a8 points to */
static Player0050a300 *player0050a300() /* derived name */
{
    World057c9390 *world = D_57c9390->world38;
    if (world->entries858.size() == 0)
        return 0;
    return static_cast<Player0050a300 *>(kindOf(world->entries858.at(0), D_57d35a8));
}

/* derived names: slot 10: with a node, the state playing becomes the last
 * one and the name of the last part of the node's component of the type
 * D_57db090 points to the one playing; the node's tail light
 * (Object016ab6b0) gets the player's aim point when the state is one of
 * the two pulse states and the player aims, the player's two words at
 * +0x564 and +0x568, and gives its word at +0x1b0 back as
 * isPulseAimComplete; then slot 16 */
// NONMATCHING: a mini with func_00503fb0.cpp (isKindOf inlined, as the base): 75/206, 868 vs
// 858 bytes. this in r12 and the node in r15 (base: the other way); the pulse-state test is
// inverted, the player chain falls through where the base branches to it below the early
// return (two stores of 0 in the base, one here: the nested else arms fold to the same IR).
void Object016aad98::slot10(float)
{
    Object016b85e0 *node = this->node;
    if (!node)
        return;
    lastPlayingAnimState = playingAnimState;
    playingAnimState = Name();
    if (Object01343880 *found = node->findComponent(D_57db090)) {
        Component0050a300 *motion =
            static_cast<Component0050a300 *>(static_cast<Object016b9108 *>(found));
        if (motion->parts.size())
            playingAnimState = motion->parts.at(motion->parts.size() - 1)->name;
    }
    if (Object01343880 *found = node->findComponent(D_57fb690)) {
        Object016ab6b0 *light = static_cast<Object016ab6b0 *>(static_cast<Object016b9108 *>(found));
        if (playingAnimState == D_57da5ac || playingAnimState == D_57da5b0) {
            Player0050a300 *player = player0050a300();
            Aim0050a300 *aim = player ? player->holder570->aim368 : 0;
            if (aim && (aim->flags24 & 1)) {
                light->hasPoint198 = 1;
                light->aim1a0.point = aim->point120;
            } else {
                light->hasPoint198 = 0;
            }
        } else {
            light->hasPoint198 = 0;
        }
        if (Player0050a300 *player = player0050a300()) {
            light->aim1a0.value1c = player->value564;
            light->value1c0 = player->value568;
        } else {
            light->aim1a0.value1c = 0;
            light->value1c0 = 0;
        }
        isPulseAimComplete = light->aim1a0.complete;
    }
    FUN_0042d660();
}
