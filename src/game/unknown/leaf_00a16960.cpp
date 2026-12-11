/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00a167f0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a16960: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
/* NONMATCHING FUN_00a16ad0: the creation lock's wait loop: the base copies the exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no source form gives it and the barrier that did was removed (docs/DECISIONS.md D88). */
#include "tlg_game_array.h"
#include "tlg_game_command003e4440.h"
#include "tlg_game_creation.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_hks.h"

/* derived names: an object with an array of 16-byte entries at +0x150 and a
 * spin lock at +0x1b8 taken around its use; an entry is found by its word
 * at +0xc from the last one down. FUN_00a16960 (called at 0xa15fd2) gives
 * the entry found a new word; FUN_00a167f0 (0x9f9cdb, 0x9fb14b) removes it,
 * the last entry moved into its place. FUN_00a16ad0 (0xa16d6d, 0xa16ef0)
 * hands its arguments to FUN_00a162b0 under the lock (a key, a Name whose
 * index picks one of 32 lists, a name whose record's count it raises, a
 * float added to the value it finds or makes) and answers its value (a
 * Name at both: FUN_00a16e20 passes two read by FUN_00c91140). The class
 * and the entries' first twelve bytes are not traced. */
struct Entry00a16960 { /* derived name */
    u32 unknown0[3];
    int id; /* +0xc */
};

/* derived names: the values by name of one key, 0x18-byte entries: the hash
 * (the name's index) at +0x0, the name at +0x4, the value at +0x8, the next
 * entry at +0x10 (as leaf_0052c500.cpp's) */
struct ValueEntry00a162b0 { /* derived name */
    u32 hash;               /* +0x0 */
    Name name;              /* +0x4 */
    float value;            /* +0x8 */
    u8 unknownc[0x4];
    ValueEntry00a162b0 *next; /* +0x10 */
};

typedef NameTable<ValueEntry00a162b0, 32> ValueTable00a162b0; /* derived name */

/* derived names: the table of values of each key (0x120 bytes, made with
 * operator new on the key's first value) */
struct KeyEntry00a162b0 {       /* derived name */
    u32 hash;                   /* +0x0 */
    Name name;                  /* +0x4 */
    ValueTable00a162b0 *values; /* +0x8 */
    KeyEntry00a162b0 *next;     /* +0x10 */
};

/* the open second model: this object is the one registered as "CondorState"
 * (the reference at +0x68 of Object016ce240, tlg_game_object016ce240.h), which
 * that header models as Table016ce240; the two are not merged yet */
struct Object00a16960 { /* derived name */
    u8 unknown0[0x28];
    NameTable<KeyEntry00a162b0, 32> keys; /* +0x28 */
    u8 unknown148[0x8];
    Array05943280<Entry00a16960> entries; /* +0x150 */
    u8 unknown168[0x50];
    Lock059458a4 lock; /* +0x1b8 */
};

/* derived names: the value of a name under a key, made 0 when there is none
 * and the float is not 0 (a key's table made too), then the float added;
 * answers the value before the addition (0xa1666b: `vxorps xmm0` for a new
 * one; `vaddss xmm1, xmm0, xmm2` stored and xmm0 returned) and 0 when there
 * is none and the float is 0 */
// NONMATCHING: 956 bytes against 1020 (round 606D): NameTable's allocate, FUN_0057fa50's residual: the base keeps
// each new entry's `next` address as a phi of the two paths (`lea rsi, [rbx+0x10]` on the free list's, `rax+0x20`
// on the new block's) and counts the block's chain down in 64 bits; the build stores through the entry. The value's
// address a phi of both ways (`add rax, 8`, `lea rax, [r14+8]`) is the source's (the slot)
float FUN_00a162b0(Object00a16960 *self, const Name *key, const Name *name,
                   float value) /* derived name */
{
    ValueTable00a162b0 *values;
    if (KeyEntry00a162b0 *entry = self->keys.find(key->index)) {
        values = entry->values;
    } else {
        if (value == 0)
            return 0;
        entry = self->keys.add(*key, key->index);
        values = new ValueTable00a162b0;
        entry->values = values;
    }
    float *slot;
    if (ValueEntry00a162b0 *entry = values->find(name->index)) {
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

void FUN_00a16960(Object00a16960 *self, int id, int newId) /* derived name */
{
    self->lock.lock();
    for (int i = self->entries.size() - 1; i >= 0; --i) {
        if (self->entries.at(i).id == id) {
            self->entries.at(i).id = newId;
            break;
        }
    }
    self->lock.unlock();
}

void FUN_00a167f0(Object00a16960 *self, int id) /* derived name */
{
    self->lock.lock();
    for (int i = self->entries.size() - 1; i >= 0; --i) {
        if (self->entries.at(i).id == id) {
            self->entries.removeSwap(i);
            break;
        }
    }
    self->lock.unlock();
}

float FUN_00a16ad0(Object00a16960 *self, const Name *key, const Name *name,
                   float value) /* derived name */
{
    self->lock.lock();
    float result = FUN_00a162b0(self, key, name, value);
    self->lock.unlock();
    return result;
}

void FUN_00c91140(ArgumentReader00c8c290 *reader, Name *name); /* derived name */

/* derived names: the object FUN_00a16e20 adds to: at +0x68 of the record at
 * +0x38 of the one at +0x108 of the global the pointer at 0x57c9390 holds */
struct Record00a16e20 { /* derived name */
    u8 unknown0[0x68];
    Object00a16960 *unknown68; /* +0x68 */
};

struct Member00a16e20 { /* derived name */
    u8 unknown0[0x38];
    Record00a16e20 *unknown38; /* +0x38 */
};

struct Game00a16e20 { /* derived name */
    u8 unknown0[0x108];
    Member00a16e20 *unknown108; /* +0x108 */
};

extern Game00a16e20 *D_57c9390;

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
    pushNumber(state,
               FUN_00a16ad0(D_57c9390->unknown108->unknown38->unknown68, &key, &name, value));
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
    pushNumber(state, FUN_00a16ad0(D_57c9390->unknown108->unknown38->unknown68, &key, &name, 0));
    return 1;
}
