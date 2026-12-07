/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_attachingprojectileext.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the script C function "PhysicsDetachProjectile"
 * (registered at 0x1d2f67): the first argument an object whose type is the
 * one the pointer at 0x5823930 holds, or a node (D_5939080's type) that has
 * a component of it; when that component is attached (its byte at +0x7c,
 * leaf_00a148f0.cpp), the projectile list's entry that holds it is detached
 * (FUN_009f9c50 with mode 1, as leaf_00a14650.cpp's). Returns 0. */
struct Projectile00a144c0 { /* derived name */
    u8 unknown0[0xd0];
    Component00503fb0 *component; /* +0xd0 */
    u8 unknownd8[0x18];
};

struct Projectiles00a14650 { /* derived name */
    u8 unknown0[0x10];
    Projectile00a144c0 *entries; /* +0x10 */
    int count;                   /* +0x18 */
};

struct Member057c9390_58 { /* derived name */
    u8 unknown0[0x18];
    Projectiles00a14650 *projectiles; /* +0x18 */
};

struct Object057c9390 { /* derived name */
    u8 unknown0[0x58];
    Member057c9390_58 *unknown58; /* +0x58 */
};

extern Object057c9390 *D_57c9390;
extern const Type00503fb0 *D_5823930; /* derived name: the component's type */
extern Type00503fb0 *D_5939080;       /* derived name: the node's type */

void FUN_009f9c50(Projectiles00a14650 *projectiles, int index, int mode); /* derived name */

/* the script's object is read into a pointer of the component's own type (the slot the
 * reader fills), so the object and the component found are one variable with no conversion
 * between them: the link, with the walk in line, then knows the object is not null where its
 * own type is the hit (the block read the type from it) and goes past the null test (`je
 * 0xa14b84` in FUN_00a14a60); a parent's hit comes out of the walk's loop and meets it
 * (0xa14b7f). A component converted from an Object016b9108 slot meets the test on both. */
int FUN_00a144c0(lua_State *state) /* derived name */
{
    Component00503fb0 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, reinterpret_cast<Object016b9108 **>(&object));
    if (object) {
        Component00503fb0 *component;
        if (object->isKindOf(D_5823930)) {
            component = object;
        } else {
            if (!object->isKindOf(D_5939080))
                return 0;
            component = static_cast<Object016b85e0 *>(static_cast<Object016b9108 *>(object))
                            ->findComponent(D_5823930);
        }
        if (component && static_cast<AttachingProjectileExt *>(component)->attached7c) {
            Projectiles00a14650 *projectiles = D_57c9390->unknown58->projectiles;
            for (unsigned i = 0; i < projectiles->count; ++i) {
                if (projectiles->entries[(int)i].component == component) {
                    FUN_009f9c50(projectiles, i, 1);
                    break;
                }
            }
        }
    }
    return 0;
}
