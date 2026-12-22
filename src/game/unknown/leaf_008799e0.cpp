/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01372e50.h"
#include "tlg_game_object016ae478.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_lua_bindings.h"

struct Member05938c40_38; /* derived name; not traced (leaf_00c24ac0.cpp) */

struct Object05938c40 { /* derived name */
    u8 unknown0[0x38];
    Member05938c40_38 *unknown38; /* +0x38 */
    u8 unknown40[0xc8];
    Object016b85e0 *unknown108; /* +0x108: the node shown entries are put under */
};

extern Object05938c40 *D_5938c40;

extern int D_5945a14; /* derived name: a counter of the objects made (leaf_008a9440.cpp) */

extern const Type00503fb0 *D_57db090; /* derived name: the type "CharacterAnimationExt" */
extern const Type00503fb0 *D_581b040; /* derived name: the type "CloneMaterialExt" */
extern const Type00503fb0 *D_581e430; /* derived name: the layout component's type */

/* derived name: the object an entry names found, or made, in the record
 * (not traced; leaf_00c24ac0.cpp) */
int FUN_00d44120(Member05938c40_38 *record, Object016b9108 **found, const Name &entry, int mode);

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

void FUN_00c55dd0(Object016b85e0 *node, Object016b85e0 *parent, int flags); /* derived name */

void FUN_0087a660(Object016cc378 *entry,
                  const Vec2 *position); /* derived name; leaf_0087aab0.cpp */

/* derived name: a copy of the object made with the next value of the
 * counter, none for no object or one whose type may not be copied (as
 * leaf_00811730.cpp makes its own) */
static inline Object016b85e0 *copyOf(Object016b85e0 *source) /* derived name */
{
    Object016b9108 *copy = 0;
    if (source && !(source->type->flags & 2))
        copy = FUN_00cb8ac0(source->type, 1, source, __sync_add_and_fetch(&D_5945a14, 1));
    return static_cast<Object016b85e0 *>(copy);
}

/* derived name: the depth of a node on the screen set when it differs, the
 * node marked changed (Object016b85e0::setPosition's form, 0x87a518 to
 * 0x87a52a) */
static inline void setDepth(Object016b85e0 *node, float z)
{
    if (z != node->position.z) {
        node->position.z = z;
        node->flags |= 1;
    }
}

/* 0x8799e0: an entry given its item and the nodes that show it: the nodes it
 * had let go, then copies of the item's layout entity (when its resFlag has
 * bit 0) and of its entity, the panel, taken; the child of the layout entity with a
 * layout component is the layout, which the panel is put under. Shown, the
 * entry's top node is put under the game's; the entry is placed at the item's
 * position and depth, its colour white. The entry as it is when an entity is
 * not there. Hands the entry back */
// NONMATCHING: 3164 bytes for 3190 in a mini (round 2134S), every block and call the base's but one:
// the colour's store. The base tests the material's released mark again behind it (0x87a5c5), where this
// build's link moves that load behind the raise (GVN's load PRE) and copies the store into both arms: a
// question of the link's settings (8 sites, 0x31a7dd to 0x8e1e43). Then registers: the base keeps the
// addresses of the four references split between rsi, rdx and the frame, the build in the frame alone
Object016cc378 *FUN_008799e0(Object016cc378 *self, Ref00503fb0<Object016cc308> item,
                             bool shown) /* derived name */
{
    self->item = item;
    if (self->root.get())
        FUN_00c57220(self->root.get());
    else if (self->panel.get())
        FUN_00c57220(self->panel.get());
    self->root.clear();
    self->layout.clear();
    self->panel.clear();
    self->offset = Vec2();
    {
        Ref00503fb0<Object016b85e0> layoutEntity;
        Ref00503fb0<Object016b85e0> entity;
        if (self->item.get()->resFlag & 1) {
            Object016b9108 *found = 0;
            FUN_00d44120(D_5938c40->unknown38, &found, self->item.get()->sc2LayoutEntityName, 0);
            layoutEntity.set(static_cast<Object016b85e0 *>(found));
            if (!layoutEntity.get())
                return self;
        }
        Object016b9108 *found = 0;
        FUN_00d44120(D_5938c40->unknown38, &found, self->item.get()->entityName, 0);
        entity.set(static_cast<Object016b85e0 *>(found));
        if (!entity.get())
            return self;
        self->root.set(copyOf(layoutEntity.get()));
        self->panel.set(copyOf(entity.get()));
    }
    if (self->root.get()) {
        for (Ref00503fb0<Object016b9108> child : self->root.get()->children) {
            Object016b85e0 *node = static_cast<Object016b85e0 *>(child.get());
            if (node->component(D_581e430))
                self->layout.set(node);
        }
        if (self->layout.get()) {
            FUN_00c55dd0(self->panel.get(), self->layout.get(), 0);
            if (shown)
                FUN_00c55dd0(self->root.get(), D_5938c40->unknown108, 0);
        } else {
            self->root.clear();
            if (shown)
                FUN_00c55dd0(self->panel.get(), D_5938c40->unknown108, 0);
        }
    } else if (shown) {
        FUN_00c55dd0(self->panel.get(), D_5938c40->unknown108, 0);
    }
    self->offset = Vec2();
    self->panel.get()->component(D_57db090);
    Vec2 position = self->item.get()->initPos;
    FUN_0087a660(self, &position);
    if (self->panel.get())
        setDepth(self->panel.get(), self->item.get()->initPrioZ);
    if (Object016ae478 *cloned =
            static_cast<Object016ae478 *>(self->panel.get()->component(D_581b040))) {
        Ref00503fb0<MaterialDefinition> material = cloned->held58;
        if (material.get())
            material.get()->color = Color00c8abb0{0xff, 0xff, 0xff, 0, 1.0f};
    }
    if (self->panel.get())
        self->panel.get()->unknown24 |= 0x1000;
    return self;
}
