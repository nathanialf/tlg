/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_member057c9390_78.h"
#include "tlg_game_object016a7650.h"
#include "tlg_game_object016b1f98.h"
#include "tlg_game_object016b2028.h"
#include "tlg_game_object016b20d0.h"

extern Type00503fb0 *D_5827d00; /* SND_BussParam's type (its registration) */
extern Type00503fb0 *D_5827cf0; /* SND_EnvironmentParam's type (its registration) */

/* derived name: appends a reference to a sound volume to the sound
 * manager's volumes in use (tlg_game_array.h's push; the growth is the
 * header's); the body is FUN_001b59d0's byte for byte. Never inlined
 * (D106): its references are the calls of FUN_00a537e0 (0xa53a05,
 * 0xa53a70), which sees its body: the release after the call reads the
 * counter through the raise's address (`cmp dword ptr [r14], 0xdeadc0de`
 * at 0xa53a12, r14 = the volume + 8 from 0xa539f7), as only a callee known
 * not to keep the reference allows, and FUN_00a53eb0 (0xa54004) */
NOINLINE void FUN_00a51bc0(Array05943280<Ref00503fb0<Object016b20d0>> *array,
                           const Ref00503fb0<Object016b20d0> &value) /* derived name */
{
    array->push(value);
}

/* slot 8 of the sound volume (0x16b2120): the volume's own slot 8 first
 * (0x83de30), then its flags: bit 2 always, bit 1 too for a usage with bit
 * 1; a usage with bit 5 sets its parameter's forced gain back to its initial
 * value (a bus parameter for usage 2 under 0x1a, an environment parameter
 * for 4 under 0x1c); a usage of 2 under 0x1a, once, puts the volume on the
 * sound manager's volumes under their lock and marks the manager */
// NONMATCHING: 105/186 in a mini with func_00503fb0.cpp (728 bytes for 733; round 1972S, 2 compiles). Every block
// the base's in order (the kind walks in line there, the lock's fast path past the null test of this). Left: register
// assignment: the base keeps the manager in r12 across the fast path (spilled to [rbp-0x98] only in the lock's wait
// loop, `mov [rbp-0x98], r12` at 0xa53931, its store `mov dword [r12+0x98], 1` at 0xa53a8c) and the stack guard's
// address in r15; here the guard is in r12 and the manager is spilled at its definition and reloaded for the store.
void Object016b20d0::slot8()
{
    Object016aed28::slot8();
    unknown4f8 |= 4;
    if (usageFlag & 2)
        unknown4f8 |= 2;
    if (usageFlag & 0x20) {
        if ((usageFlag & 0x1a) == 2) {
            Object016b9108 *param = shared588.get();
            if (param && param->isKindOf(D_5827d00))
                static_cast<Object016b2028 *>(param)->resetForceMaxGain();
        } else if ((usageFlag & 0x1c) == 4) {
            Object016b9108 *param = shared588.get();
            if (param && param->isKindOf(D_5827cf0))
                static_cast<Object016b1f98 *>(param)->resetForceMaxGain();
        }
    }
    if ((usageFlag & 0x1a) == 2 && !unknown590) {
        Member057c9390_78 *sounds = D_57c9390->sounds();
        if (sounds) {
            sounds->volumes220.lock.lock();
            FUN_00a51bc0(&sounds->volumes220, Ref00503fb0<Object016b20d0>(this));
            sounds->volumes220.lock.unlock();
            sounds->unknown98 = 1;
            unknown590 = true;
        }
    }
}
