/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00ace100.h"
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

extern const Type00503fb0 *D_5948b00; /* derived name: the light set's type */
extern int D_5945a14;                 /* derived name: a counter of the objects made */

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */
Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived name: a copy of an object, none for no object or a type with flag
 * 2 (as leaf_00811730.cpp's) */
static inline Object016b9108 *copyOf(Object016b9108 *source)
{
    if (source && !(source->type->flags & 2))
        return FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return 0;
}

/* derived names: the script C function "MoveSunLight" (FUN_001db8b0
 * registers it, lea at 0x1ddd79): the sun light blended from the light of
 * the first name to that of the second over the seconds the third argument
 * gives: both kept, every light of the global set switched off, the light in
 * use taken out and a copy of the first put in the set in its place, on.
 * Pushes whether there is a set. The C function's own name is unknown. */
int FUN_008d3880(lua_State *state) /* derived name */
{
    Name from(nameArgument(state, 1));
    Name to(nameArgument(state, 2));
    const float time = toNumber(state, 3);
    Object016b02e0 *self = D_581f4b8;
    Object016b85e0 *set =
        findNamed<Object016b85e0>(Name("game/objects/landscape/global_sunlight_set"), D_5948b00);
    bool moved = false;
    if (set) {
        self->reference150.set(findNamed<Object00ace100>(from, D_593a6c0));
        self->reference158.set(findNamed<Object00ace100>(to, D_593a6c0));
        self->blendTime = time;
        self->blendElapsed = 0;
        const Type00503fb0 *type = D_593a6c0;
        for (unsigned i = 0; i < set->children.size(); ++i) {
            Object016b85e0 *child = set->children.at(i);
            static_cast<Object00ace100 *>(child->isKindOf(type) ? child : 0)->switchOn(0);
        }
        if (Object016b9108 *light = self->reference148.get()) {
            FUN_00c57220(static_cast<Object016b85e0 *>(light));
            self->reference148.clear();
        }
        self->reference148.set(copyOf(self->reference150.get()));
        FUN_00c55dd0(static_cast<Object016b85e0 *>(self->reference148.get()), set, 0);
        static_cast<Object00ace100 *>(self->reference148.get())->switchOn(1);
        moved = true;
    }
    pushBoolean(state, moved);
    return 1;
}
