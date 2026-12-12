/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00a167f0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a16960: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a16ad0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b1c18.h"
#include "tlg_game_object016ce150.h"
#include "tlg_hks.h"

/* derived names: the condor's state (tlg_game_object016ce150.h, registered
 * as "CondorState"): its spear infos at +0x150 and its table of values at
 * +0x28 under the spin lock at +0x1b8; a spear info is found by its word
 * at +0xc from the last one down. FUN_00a16960 (called at 0xa15fd2) gives
 * the one found a new word; FUN_00a167f0 (0x9f9cdb, 0x9fb14b) removes it,
 * the last one moved into its place. FUN_00a16ad0 (0xa16d6d, 0xa16ef0)
 * hands its arguments to FUN_00a162b0 under the lock (a key, a Name whose
 * index picks one of 32 lists, a name whose record's count it raises, a
 * float added to the value it finds or makes) and answers its value (a
 * Name at both: FUN_00a16e20 passes two read by FUN_00c91140). Every site
 * passes the state of the game progress ([0x57c9390]->+0x108->+0x38->+0x68). */

typedef NameTable<InnerEntry01388db0, 32> ValueTable00a162b0; /* derived name */

/* derived names: the value of a name under a key, made 0 when there is none
 * and the float is not 0 (a key's table made too), then the float added;
 * answers the value before the addition (0xa1666b: `vxorps xmm0` for a new
 * one; `vaddss xmm1, xmm0, xmm2` stored and xmm0 returned) and 0 when there
 * is none and the float is 0 */
// NONMATCHING: 956 bytes against 1020 (round 606D): NameTable's allocate, FUN_0057fa50's residual: the base keeps
// each new entry's `next` address as a phi of the two paths (`lea rsi, [rbx+0x10]` on the free list's, `rax+0x20`
// on the new block's) and counts the block's chain down in 64 bits; the build stores through the entry. The value's
// address a phi of both ways (`add rax, 8`, `lea rax, [r14+8]`) is the source's (the slot)
float Object016ce150::FUN_00a162b0(const Name *key, const Name *name,
                                   float value) /* derived name */
{
    ValueTable00a162b0 *values;
    if (Entry01388db0 *entry = table28.find(key->index)) {
        values = entry->table;
    } else {
        if (value == 0)
            return 0;
        entry = table28.add(*key, key->index);
        values = new ValueTable00a162b0;
        entry->table = values;
    }
    float *slot;
    if (InnerEntry01388db0 *entry = values->find(name->index)) {
        slot = &entry->value;
    } else {
        if (value == 0)
            return 0;
        entry = values->add(*name, name->index);
        entry->value = 0;
        slot = &entry->value;
    }
    float old = *slot;
    if (value != 0)
        *slot = old + value;
    return old;
}

void Object016ce150::FUN_00a16960(int id, int newId) /* derived name */
{
    lock1b8.lock();
    for (int i = spearInfo.size() - 1; i >= 0; --i) {
        if (spearInfo.at(i).id == id) {
            spearInfo.at(i).id = newId;
            break;
        }
    }
    lock1b8.unlock();
}

void Object016ce150::FUN_00a167f0(int id) /* derived name */
{
    lock1b8.lock();
    for (int i = spearInfo.size() - 1; i >= 0; --i) {
        if (spearInfo.at(i).id == id) {
            spearInfo.removeSwap(i);
            break;
        }
    }
    lock1b8.unlock();
}

float Object016ce150::FUN_00a16ad0(const Name *key, const Name *name,
                                   float value) /* derived name */
{
    lock1b8.lock();
    float result = FUN_00a162b0(key, name, value);
    lock1b8.unlock();
    return result;
}

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the object the pointer at 0x57c9390 holds: the save
 * record at +0x108 (tlg_game_object016b1c18.h), whose game progress holds
 * the condor's state */
struct Object057c9390 { /* derived name */
    u8 unknown0[0x108];
    Object016b1c18 *unknown108; /* +0x108: the save record */
};

extern Object057c9390 *D_57c9390;

/* derived names: a script C function: reads its first two arguments as
 * Names (FUN_00c91140) and its third as a number (FUN_00c8d380) and, both
 * names not empty, pushes the value FUN_00a16ad0 gives for them with the
 * number added; returns 1, else 0 */
// NONMATCHING: 97/106 (round 622D), FUN_00a16e20's residual: the post-RA scheduler lifts `mov rsi, r15; shl rsi, 5`
// above the push's stores where the base keeps `mov rax, r15; shl rax, 5` before the `lock xadd`
int FUN_00a16c30(lua_State *state) /* derived name */
{
    Name key;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &key);
    if (!key.index)
        return 0;
    Name name;
    ArgumentReader00c8c290 nameReader(state, 1);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    float value = 0.0f;
    ArgumentReader00c8c290 valueReader(state, 2);
    FUN_00c8d380(&valueReader, &value);
    pushNumber(state, D_57c9390->unknown108->GameProgress.get()->CondorState.get()->FUN_00a16ad0(
                          &key, &name, value));
    return 1;
}

/* derived names: a script C function: reads its first two arguments as
 * Names (FUN_00c91140) and, both not empty, pushes the value FUN_00a16ad0
 * gives for them with nothing added; returns 1, else 0 */
// NONMATCHING: 84/93, 370 bytes as the base (round 606D: FUN_00a162b0 defined, both indexes kept across
// FUN_00a16ad0). Left: the post-RA scheduler: the base keeps `mov rax, r15; shl rax, 5` after the push's stores,
// before the `lock xadd`, where the build renames it to rsi and lifts it above them (with -post-RA-scheduler=false
// the build has the base's order: scratch d606/e20n.o)
int FUN_00a16e20(lua_State *state) /* derived name */
{
    Name key;
    ArgumentReader00c8c290 reader(state);
    FUN_00c91140(&reader, &key);
    if (!key.index)
        return 0;
    Name name;
    ArgumentReader00c8c290 nameReader(state, 1);
    FUN_00c91140(&nameReader, &name);
    if (!name.index)
        return 0;
    pushNumber(state, D_57c9390->unknown108->GameProgress.get()->CondorState.get()->FUN_00a16ad0(
                          &key, &name, 0));
    return 1;
}
