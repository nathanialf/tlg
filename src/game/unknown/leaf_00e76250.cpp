/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_hks.h"

/* derived names: a reader of the frame's argument for FUN_00c8c290 (as
 * leaf_00e75d30.cpp's) */
struct ArgumentReader00c8c290 { /* derived name */

    explicit ArgumentReader00c8c290(lua_State *state_)
        : state(state_), unknown8(0), unknown14(0), unknown18(0)
    {
        index =
            -(int)((unsigned long)((char *)state_->top - (char *)state_->base) / sizeof(HksObject));
    }

    lua_State *state; /* +0x0 */
    void *unknown8;   /* +0x8 */
    int index;        /* +0x10 */
    int unknown14;    /* +0x14 */
    int unknown18;    /* +0x18 */
};

extern Type00503fb0 *D_5939080; /* derived name: the node's type (leaf_00e75d30.cpp) */
extern Type00503fb0 *D_59391e0; /* derived name: a type of node that stands for another */

/* derived names: an object of the type D_59391e0 points to, as far as its
 * parent at +0x28 (the node whose slot 6 takes it out) */
class Proxy00e76250 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x4];
    Object016b85e0 *parent28; /* +0x28 */
};

/* the object FUN_00c8c290 finds put into the reference (leaf_00c91670.cpp) */
void FUN_00c91670(ArgumentReader00c8c290 *reader, AtomicRef0045c470<Object016b9108> *reference);

/* derived name: a node of the type D_5939080 points to taken out of the
 * world (not written) */
void FUN_00c57220(Object016b9108 *node); /* derived name */

/* derived name: a script C function: with exactly one argument, the object
 * it names is taken out of the world: a node through FUN_00c57220, a proxy
 * by its parent's slot 6 under the world's write lock. Returns no result. */
int FUN_00e76250(lua_State *state) /* derived name */
{
    if (argumentCount(state) == 1) {
        AtomicRef0045c470<Object016b9108> object;
        ArgumentReader00c8c290 reader(state);
        FUN_00c91670(&reader, &object);
        if (Object016b9108 *found = object.get()) {
            if (found->isKindOf(D_5939080)) {
                FUN_00c57220(found);
            } else if (found->isKindOf(D_59391e0)) {
                if (Object016b85e0 *parent = static_cast<Proxy00e76250 *>(found)->parent28) {
                    D_5938c40->world->lockWrite();
                    parent->removeChild(found);
                    D_5938c40->world->unlockWrite();
                }
            }
        }
    }
    return 0;
}
