/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_cache0138e140.h"
#include "tlg_game_object00c19c80.h"
#include "tlg_game_object016b7f00.h"

/* derived names: slot 0 of the vtable at 0x16b7f00; the class at 0x16b7860
 * (leaf_00bdbf50.cpp) tail-calls it */
Object016b7f00::~Object016b7f00()
{
    held38.clear();
}

/* derived name: the type of the state the cache makes for this class's
 * nodes (`mov rsi, [0x5937b98]` at 0xc19481) */
extern Type00503fb0 *D_5937b98;

/* derived names: the state of one of these nodes in the holder's cache: the
 * cache's item, then a name wanted at +0x38 and the one loaded at +0x3c, the
 * reference filled from it at +0x40 and the one beside it at +0x48, as the
 * node's own at +0x2c to +0x48 */
struct Item00c193c0 : Item0138e140 { /* derived name */

    static Type00503fb0 *type() /* derived name */
    {
        return D_5937b98;
    }

    Name wanted;                            /* +0x38 (derived name) */
    Name loaded;                            /* +0x3c (derived name) */
    AtomicRef0045c470<Object016b9108> held; /* +0x40 (derived name) */
    Ref00503fb0<Object016b9108> unknown48;  /* +0x48 */
};

/* derived names: slot 5: the node's state found in the holder's cache under
 * its name (made when there is none); from 0 it is 2, or 1 with a held node
 * (each held node's state put back to 0); 1 and 2 go on, any other state
 * ends it. The node's references and then the state's are filled again when
 * their names changed; the state's held node runs, else the node's, and the
 * state takes the one that ran's state (2 when neither is there) */
// NONMATCHING: in a mini with the get's units (scratch c1400/p93c0.sh) 1191 bytes for 1175, every
// instruction the base's but the heap's default in the get's scope: the base takes it in r15 and loads
// the stack guard's address again after (`mov r15, [0x16d80c0]`, 0xc19435), the build moves r12 to the
// stack and r13 and r15 aside around it (7 instructions, the split of the guard's interval; 3 compiles)
void Object016b7f00::slot5(Holder00c19e60 *holder)
{
    Cache0138e140 *cache = holder->cache;
    if (!cache)
        return;
    Item00c193c0 *state = cache->get<Item00c193c0>(holder->heap, name);
    if (!state)
        return;
    if (state->state == 0) {
        state->state = 2;
        if (held38.get()) {
            state->state = 1;
            if (Item0138e140 *child = cache->find(held38.get()->name.index))
                child->state = 0;
        }
        if (state->held.get()) {
            state->state = 1;
            if (Item0138e140 *child = cache->find(state->held.get()->name.index))
                child->state = 0;
        }
    } else if (state->state != 1 && state->state != 2) {
        return;
    }
    if (!(unknown30 == unknown2c)) {
        FUN_00c1d590(&unknown2c, &held38, &unknown40);
        unknown30 = unknown2c;
    }
    if (!(state->loaded == state->wanted)) {
        FUN_00c1d590(&state->wanted, &state->held, &state->unknown48);
        state->loaded = state->wanted;
    }
    if (Object016b9108 *child = state->held.get()) {
        static_cast<Object016b7f00 *>(child)->slot5(holder);
        state->state = cache->known(state->held.get()->name.index)->state;
        return;
    }
    if (Object016b9108 *child = held38.get()) {
        static_cast<Object016b7f00 *>(child)->slot5(holder);
        state->state = cache->known(held38.get()->name.index)->state;
        return;
    }
    state->state = 2;
}
