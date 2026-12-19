/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_load.h"
#include "tlg_hks_memory.h"
#include "tlg_hks_profiler.h"
#include "tlg_hks_table.h"

/* derived name: while the collector marks, a string key stored in a marked
 * table is marked (a fixed string, its length's top bit set, left alone) */
static inline void markKey(lua_State *s, HksTable *table, HksString *key)
{
    if (s->global->collector.gcState == 1 && (table->flags & 1) &&
        static_cast<s64>(key->lengthAndFlags) >= 0) {
        HksGcObject *object = reinterpret_cast<HksGcObject *>(key);
        if (!(object->flags & 1))
            object->flags |= 1;
    }
}

/* derived name: the node of a string key in a table's hash part, null
 * when there is none or no hash part */
static inline HksNode *findString(const HksTable *table, const HksString *key)
{
    if (table->mask != 0xffffffff) {
        const u64 p = reinterpret_cast<u64>(key);
        HksNode *nodes = table->nodes;
        HksNode *node = &nodes[table->mask & (p ^ (p >> 5) ^ (p >> 8))];
        do {
            if (node->key.value.pointer == key && (node->key.type & 0xf) == 4)
                return node;
            node = reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
        } while (node);
    }
    return 0;
}

/* derived name: a value copied, its tag and its word */
static inline void setObject(HksObject *to, const HksObject *from)
{
    to->type = from->type;
    to->value = from->value;
}

/* derived names: Lua's luaH_setstr: a value stored under a string key: in
 * the key's node when the hash part has one (the key marked again when the
 * node's value was nil), the table's cache cleared and its register
 * stepped; else in a new node (FUN_00dbccb0); the value barriered */
// NONMATCHING: 570 bytes for 608, 29/170 (round 1263B, 3 compiles; the copy as tag and word, the
// lookup a helper). Left: (1) the base leaves the lookup through one exit, the node tested again
// after the loop (`test rax, rax; je` at 0xdbcae9, the insert block placed after the found path),
// the build jumps from the loop to each path; (2) the hash's terms in another register order. The
// register step is the base's since round 1384E (the word's form, tlg_hks_table.h).
void FUN_00dbca50(HksTable *table, lua_State *s, HksString *key,
                  const HksObject *value) /* derived name */
{
    if (HksNode *node = findString(table, key)) {
        if (!(node->value.type & 0xf))
            markKey(s, table, key);
        setObject(&node->value, value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
        stepCacheAndSeed(table);
        return;
    }
    HksObject object;
    object.type = 4;
    object.value.pointer = key;
    int unknown;
    HksNode *node = FUN_00dbccb0(table, s, &object, value, &unknown);
    markKey(s, table, key);
    setObject(&node->value, value);
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}

/* derived name: a value copied, taken whole first */
static inline void setValue(HksObject *to, const HksObject from)
{
    *to = from;
}

/* FUN_00dbc790: Lua's luaH_set by its arguments: a value stored under any
 * key, a nil key an error: in the key's node when there is one (the key
 * marked again when the node's value was nil), the table's cache cleared
 * and its register stepped; else in a new node, the key marked; else in
 * the array slot the new key's index names. No barrier for the value (its
 * callers make it). derived name */
// NONMATCHING: 699 bytes for 699, 181/183 single-unit and in a mini (round 1384E, 4 compiles; 1431E): every block is the base's
// but the register step's last `or`: the base keeps the result in the masked half's register (`or ecx, eax;
// mov [r12+0x18], ecx`), this build in the shifted bit's (`or eax, ecx`). The or's operands written in the
// other order (measured) moves the schedule elsewhere (163/183). Next: the two-address pass's commute choice
// against the kill order of the and and the shl.
void FUN_00dbc790(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value)
{
    if (!(key->type & 0xf))
        FUN_00d9cfb0(s, "table index is nil");
    if (HksNode *node = FUN_00dbd610(table, key)) {
        if (!(node->value.type & 0xf))
            gcBarrier(s, reinterpret_cast<HksGcObject *>(table), key);
        setValue(&node->value, *value);
        stepCacheAndSeed(table);
        return;
    }
    int index;
    if (HksNode *node = FUN_00dbccb0(table, s, key, value, &index)) {
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), key);
        setValue(&node->value, *value);
        return;
    }
    const HksObject object = *value;
    setArray(table, s, index, object);
}

/* derived name: the link after a node, kept before the nodes (the link of
 * node i at index ~i) */
static inline HksNode *&linkOf(HksNode *nodes, const HksNode *node)
{
    return reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
}

/* derived name: the node a key's chain starts at: a string's at its
 * pointer folded with itself shifted by 5 and 8, a number's at its
 * truncation, any other value's at its pointer over 8 times the golden
 * ratio's constant, each masked */
static inline HksNode *mainPosition(const HksTable *table, const HksObject *key)
{
    const u32 mask = table->mask;
    u32 index;
    switch (key->type & 0xf) {
    case 4: {
        const u64 pointer = reinterpret_cast<u64>(key->value.pointer);
        index = u32(pointer ^ (pointer >> 5) ^ (pointer >> 8)) & mask;
        break;
    }
    case 3:
        index = static_cast<int>(key->value.number) & mask;
        break;
    default:
        index = u32(reinterpret_cast<u64>(key->value.pointer) >> 3) * 0x9e3779b1 & mask;
        break;
    }
    return &table->nodes[index];
}

/* derived name: the free node below the last one found, the table's mark
 * of it moved down; null when none is left */
static inline HksNode *freeNode(HksTable *table)
{
    while (table->lastFree > table->nodes) {
        --table->lastFree;
        if (!(table->lastFree->key.type & 0xf))
            return table->lastFree;
    }
    return 0;
}

/* derived names: the largest power of two an array part may have (its
 * size's exponent), the integer keys counted by the exponent of the power
 * of two at least each */
static const int maxArrayBits = 24;

/* derived name: the array part's values counted by those exponents, the
 * total returned */
static inline u32 countArray(const HksTable *table, u32 *counts)
{
    u32 total = 0;
    u32 i = 1;
    u32 power = 1;
    for (u32 bits = 0; bits < maxArrayBits; ++bits, power *= 2) {
        u32 limit = power;
        if (limit > table->arraySize) {
            limit = table->arraySize;
            if (i > limit)
                break;
        }
        u32 used = 0;
        for (; i <= limit; ++i) {
            if (table->array[i - 1].type & 0xf)
                ++used;
        }
        counts[bits] += used;
        total += used;
    }
    return total;
}

/* derived name: a key's index in an array part when it is a whole number,
 * else -1 */
static inline int arrayIndex(const HksObject *key)
{
    if ((key->type & 0xf) == 3) {
        const float number = key->value.number;
        const int k = static_cast<int>(number);
        if (static_cast<float>(k) == number)
            return k;
    }
    return -1;
}

/* derived name: 1 with a key that could go in an array part (a whole
 * number from 1 to 2^24) counted, else 0 */
static inline u32 countIntegerKey(const HksObject *key, u32 *counts)
{
    const int k = arrayIndex(key);
    if (0 < k && k <= 1 << maxArrayBits) {
        ++counts[ceilLog2(k)];
        return 1;
    }
    return 0;
}

/* derived name: the hash part's values counted, those of the keys that
 * could go in an array part added to the count given */
static inline u32 countHash(const HksTable *table, u32 *counts, u32 *integerKeys)
{
    u32 total = 0;
    u32 keys = 0;
    u32 i = table->mask + 1;
    while (i--) {
        const HksNode *node = &table->nodes[i];
        if (node->value.type & 0xf) {
            keys += countIntegerKey(&node->key, counts);
            ++total;
        }
    }
    *integerKeys += keys;
    return total;
}

/* derived name: the array part's size, the largest power of two more than
 * half full of integer keys (written back over their count), and the
 * count of the keys it holds returned */
static inline u32 arraySizeFor(const u32 *counts, u32 *integerKeys)
{
    u32 keys = 0;
    u32 held = 0;
    u32 size = 0;
    for (u32 i = 0, power = 1; power / 2 < *integerKeys; ++i, power *= 2) {
        if (counts[i]) {
            keys += counts[i];
            if (keys > power / 2) {
                size = power;
                held = keys;
            }
        }
        if (keys == *integerKeys)
            break;
    }
    *integerKeys = size;
    return held;
}

/* derived names: the sizes a table grows to for its values and a new key:
 * the array part the size arraySizeFor finds, the rest in the hash part */
static inline void newSizes(const HksTable *table, const HksObject *key, u32 *arraySize,
                            u32 *hashSize)
{
    u32 counts[maxArrayBits + 1] = {};
    u32 integerKeys = countArray(table, counts);
    u32 total = integerKeys;
    total += countHash(table, counts, &integerKeys);
    integerKeys += countIntegerKey(key, counts);
    ++total;
    const u32 held = arraySizeFor(counts, &integerKeys);
    *arraySize = integerKeys;
    *hashSize = total - held;
}

/* derived name: whether a key is a whole number of the array part, its
 * index then written */
static inline bool arrayKey(const HksTable *table, const HksObject key, u32 *index)
{
    if ((key.type & 0xf) == 3) {
        const float number = key.value.number;
        const int k = static_cast<int>(number);
        if (k > 0 && static_cast<float>(k) == number && u32(k - 1) < table->arraySize) {
            *index = k - 1;
            return true;
        }
    }
    return false;
}

/* derived names: Lua's luaH_newkey by its arguments: a new key's node, the
 * key's main position when it is free; else a free node, the main
 * position's node moved there when it is not in its own chain (its key
 * and value barriered when the free node lies below it), else the free
 * node chained after it. With no free node the table grows (the value
 * kept for the collector meanwhile, the growth recorded and counted; a
 * table prepared for luaL_ref one node more, any other sized for its
 * values), and the key is placed again: null with its index written for
 * a whole number of the array part */
// NONMATCHING: 1872 bytes for 1787 (round 1616E, 5 compiles; written beside FUN_00dbc790 for the
// lever above). Every block is the base's in its order (the main position a switch, string first in
// source so that the lowering tests the number first, the per-case loads by pointer; one call of the
// resize for both sizes). Left: (1) the colliding key's main position: the base loads its word whole
// (`mov rsi, [r12+8]`, `vmovd` for the number), as a key taken by value gives; a copy here is
// reassembled from two halves (SROA), by value for both calls loads the new key's word up front too;
// (2) the key pointer kept in r14 in the base, spilled here; (3) the new key's count an `inc` in the
// base, a 0/1 add here; (4) the profiler's byte swap terms (cookbook 17423).
HksNode *FUN_00dbccb0(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value,
                      int *index)
{
    HksNode *position = 0;
    if (table->nodes)
        position = mainPosition(table, key);
    if (!position || (position->key.type & 0xf)) {
        HksNode *free = freeNode(table);
        if (!free) {
            HksGlobal *global = s->global;
            if (!global->collector.errorJump)
                global->collector.storedValue = *value;
            ++s->global->rehashCount;
            if (Writer00dcaee0 *writer = s->global->profiler) {
                FUN_013bcc20(writer, 0x2c);
                writer->buffer->write(reinterpret_cast<u64>(table));
                if (writer->buffer->full)
                    FUN_00dca5c0(writer, 0);
            }
            u32 arraySize;
            u32 hashSize;
            if (isUsedForReffing(table, s)) {
                arraySize = table->arraySize;
                hashSize = table->mask + 2;
            } else {
                newSizes(table, key, &arraySize, &hashSize);
            }
            FUN_00dbd7a0(table, s, arraySize, hashSize);
            global = s->global;
            if (global->collector.gcState == 1 && (table->flags & 1))
                FUN_00dc6280(&global->collector, table);
            global = s->global;
            if (!global->collector.errorJump)
                global->collector.storedValue.type = 0;
            u32 slot;
            if (arrayKey(table, *key, &slot)) {
                *index = slot;
                return 0;
            }
            return FUN_00dbccb0(table, s, key, value, index);
        }
        HksObject collidingKey;
        setObject(&collidingKey, &position->key);
        HksNode *other = mainPosition(table, &collidingKey);
        if (other != position) {
            HksNode *nodes = table->nodes;
            while (linkOf(nodes, other) != position)
                other = linkOf(nodes, other);
            linkOf(nodes, other) = free;
            *free = *position;
            nodes = table->nodes;
            linkOf(nodes, free) = linkOf(nodes, position);
            if (free < position && (free->value.type & 0xf)) {
                HksObject movedKey;
                setObject(&movedKey, &free->key);
                HksObject movedValue;
                setObject(&movedValue, &free->value);
                gcBarrier(s, reinterpret_cast<HksGcObject *>(table), &movedKey);
                gcBarrier(s, reinterpret_cast<HksGcObject *>(table), &movedValue);
            }
            nodes = table->nodes;
            linkOf(nodes, position) = 0;
            position->value.type = 0;
            position->value.value.pointer = 0;
        } else {
            HksNode *nodes = table->nodes;
            linkOf(nodes, free) = linkOf(nodes, position);
            nodes = table->nodes;
            linkOf(nodes, position) = free;
            position = free;
        }
    }
    setObject(&position->key, key);
    return position;
}

/* derived name: an array part of a size for a table, its values cleared
 * and those of the old one copied up to the smaller size; the old part
 * returned */
static inline HksObject *newArray(HksTable *table, lua_State *s, u32 size, u32 copied)
{
    HksObject *old = table->array;
    table->array = static_cast<HksObject *>(FUN_013bd790(s, size_t(size) * sizeof(HksObject), 2));
    table->arraySize = size;
    memset(table->array, 0, size_t(size) * sizeof(HksObject));
    memcpy(table->array, old, size_t(copied) * sizeof(HksObject));
    return old;
}

/* derived names: Lua's luaH_resize by its arguments: the array part grown
 * first; the hash part made anew for a power of two of nodes at least the
 * size asked (none for 0, an error past 2^24), each with its link before
 * the nodes; the array part shrunk, the values past its new end placed
 * again under their numbers; the old nodes' values placed again (in the
 * array part when their key is one of its numbers), and the old nodes
 * freed */
// NONMATCHING: 1127 bytes for 1139 single-unit (round 1626E, 4 compiles; written beside its caller
// FUN_00dbccb0, which it calls back for each value placed again). Every block is the base's in its
// order. The old node's key is tested by value (arrayKey's key a copy: its type and its whole word
// loaded before the number's test, the number `vmovd` from the word) and copied into the local only on
// the path that calls FUN_00dbccb0, from those registers: the node loop's blocks are the base's but
// for registers (1616E's copy before the test was 1137 bytes, the store and the float load the
// base's not). Left: the register and spill choices around the calls (the base keeps the table and
// the new array size on the stack, rbp-0x50 and rbp-0x64, and the state in r8 with a spill at
// rbp-0x58: a frame of 0x68, here 0x58).
void FUN_00dbd7a0(HksTable *table, lua_State *s, int arraySize, int hashSize)
{
    const u32 oldSize = table->arraySize;
    HksNode *oldNodes = table->nodes;
    const int oldLast = table->mask;
    if (oldSize < u32(arraySize)) {
        HksObject *old = newArray(table, s, arraySize, oldSize);
        if (oldSize)
            freeBlock(s, old, size_t(oldSize) * sizeof(HksObject), 2);
    }
    if (hashSize == 0) {
        table->nodes = 0;
        table->mask = -1;
        table->lastFree = 0;
    } else {
        const u32 bits = ceilLog2(hashSize);
        const u32 count = 1u << bits;
        const size_t bytes = size_t(count) * (sizeof(HksNode *) + sizeof(HksNode));
        if (bits > maxArrayBits)
            FUN_00d9cfb0(s, "Table overflow (hash part too big)");
        void *block = FUN_013bd790(s, bytes, 1);
        memset(block, 0, bytes);
        table->mask = count - 1;
        table->nodes = reinterpret_cast<HksNode *>(static_cast<HksNode **>(block) + count);
        table->lastFree = table->nodes + count;
    }
    if (u32(arraySize) < oldSize) {
        HksObject *old = newArray(table, s, arraySize, arraySize);
        for (u32 i = arraySize; i < oldSize; ++i) {
            if (old[i].type & 0xf) {
                HksObject value;
                setObject(&value, &old[i]);
                HksObject key;
                key.type = 3;
                key.value.number = static_cast<float>(i + 1);
                int index;
                HksNode *node = FUN_00dbccb0(table, s, &key, 0, &index);
                setObject(&node->value, &value);
            }
        }
        freeBlock(s, old, size_t(oldSize) * sizeof(HksObject), 2);
    }
    for (int i = oldLast; i >= 0; --i) {
        const HksNode *old = &oldNodes[i];
        if (old->value.type & 0xf) {
            u32 slot;
            if (arrayKey(table, old->key, &slot)) {
                setObject(&table->array[slot], &old->value);
            } else {
                HksObject key;
                setObject(&key, &old->key);
                int index;
                HksNode *node = FUN_00dbccb0(table, s, &key, 0, &index);
                setObject(&node->value, &old->value);
            }
        }
    }
    if (const u32 count = oldLast + 1)
        freeBlock(s, reinterpret_cast<HksNode **>(oldNodes) - count,
                  size_t(count) * (sizeof(HksNode *) + sizeof(HksNode)), 1);
}

/* derived name: the node after a node in its chain, kept before the nodes
 * (the link of node i at index ~i) */
static inline HksNode *nextNode(HksNode *nodes, const HksNode *node)
{
    return reinterpret_cast<HksNode **>(nodes)[~(node - nodes)];
}

/* derived name: whether two values of one type are equal: nil always,
 * booleans and numbers by their values, any other value by its pointer */
static inline int sameValue(int type, HksObject a, HksObject b)
{
    if (type == 1)
        return a.value.boolean == b.value.boolean;
    if (type == 3)
        return a.value.number == b.value.number;
    if (type == 0)
        return 1;
    return a.value.pointer == b.value.pointer;
}

/* derived names: the node of a table's hash part that holds a key, null
 * when there is none, for no hash part (the mask all ones) and for a nil
 * key. A string's chain starts at its pointer folded with itself shifted by
 * 5 and 8, a whole number's at the number, a fractional number's at its
 * truncation, any other value's at its pointer over 8 times the golden
 * ratio's constant. Called by FUN_00db98e0 and FUN_00d9bf30. */
// NONMATCHING: same size (386), 110/114 in a mini with vm-aux.cpp and hks_assert.cpp (round 2078S):
// the string chain's start is the base's (its index made before the nodes are read, as mainPosition
// makes it); left: the order of the found-node returns at the end, the base's the general chain's
// (0xdbd782), the whole number's (0xdbd786), the string's (0xdbd78a); here the string's comes before
// the number's. The number's arm written first moves the type tests (3 tested before 4, 382 bytes).
HksNode *FUN_00dbd610(HksTable *table, const HksObject *key) /* derived name */
{
    const u64 mask = table->mask;
    if (mask == 0xffffffff)
        return 0;
    const int type = key->type & 0xf;
    if (type == 0)
        return 0;
    u32 hash;
    if (type == 4) {
        const u64 pointer = reinterpret_cast<u64>(key->value.pointer);
        const u64 index = u32(pointer ^ (pointer >> 5) ^ (pointer >> 8)) & mask;
        HksNode *nodes = table->nodes;
        HksNode *node = &nodes[index];
        do {
            if (node->key.value.pointer == key->value.pointer && (node->key.type & 0xf) == 4)
                return node;
            node = nextNode(nodes, node);
        } while (node);
        return 0;
    } else if (type == 3) {
        const float number = key->value.number;
        const int index = static_cast<int>(number);
        const float whole = static_cast<float>(index);
        if (whole == number) {
            HksNode *nodes = table->nodes;
            HksNode *node = &nodes[index & mask];
            do {
                if ((node->key.type & 0xf) == 3 && node->key.value.number == whole)
                    return node;
                node = nextNode(nodes, node);
            } while (node);
            return 0;
        }
        hash = index;
    } else {
        hash = u32(reinterpret_cast<u64>(key->value.pointer) >> 3) * 0x9e3779b1;
    }
    const HksObject wanted = *key;
    HksNode *nodes = table->nodes;
    HksNode *node = &nodes[hash & mask];
    do {
        if ((node->key.type & 0xf) == type && sameValue(type, node->key, wanted))
            return node;
        node = nextNode(nodes, node);
    } while (node);
    return 0;
}

/* FUN_00dc6090: a value pushed on the collector's stack of values to
 * traverse, the stack's room doubled (32 values at first) when it is full:
 * a new block (kind 25) asked for until there is one, the memory error
 * raised each time there is none, the values copied and the old block
 * freed. derived name */
// NONMATCHING: 487 bytes for 487, 3 lines of 122 differ single-unit by an aligned diff (match_check counts
// 17/122: its count is by position and the build's extra load is at instruction 16; round 926E, 4
// compiles; the object is the same at every commit since, round 1392E): one class, the retry loop's
// rotation. The base's allocation block is the loop's header, entered by a jump, with its own schedule (the
// manager's load, the two zeros, the size, the user data's load, the call); this build rotates the loop on the
// header's exit to the assertion (LoopRotation.cpp: the header is an exiting block), the two copies of the
// call are merged again by the code generator and the manager's first load stays before the loop. Measured
// (a throwaway diagnostic, not saved): with the assertion's failure not leaving the loop in the unit's stage
// the loop is not rotated and that block is the base's instruction for instruction. Lead: what keeps the
// header from being an exiting block in the unit's stage (cookbook 17980; every site of the memory error,
// sixteen functions, has the base's unrotated form).
void FUN_00dc6090(HksCollector *collector, const HksObject *value)
{
    const size_t room = collector->valueCapacity;
    if (collector->valueCount == room) {
        const size_t capacity = room ? room * 2 : 32;
        HksObject *old = collector->values;
        while (!(collector->values = static_cast<HksObject *>(
                     allocateBlock(collector->memory, capacity * sizeof(HksObject), 25))))
            raiseMemoryError(collector->state);
        if (old) {
            memcpy(collector->values, old, collector->valueCount * sizeof(HksObject));
            freeBlock(collector->state, old, collector->valueCapacity * sizeof(HksObject), 25);
        }
        collector->valueCapacity = capacity;
    }
    collector->values[collector->valueCount] = *value;
    ++collector->valueCount;
}

/* FUN_00dc6280: a table pushed on the collector's stack of tables, the
 * stack's room doubled (8 tables at first) when it is full, as the stack of
 * values (kind 26). derived name */
// NONMATCHING: 487 bytes for 487, 3 lines of 119 differ single-unit by an aligned diff (match_check's count
// by position 17/119; round 926E, 4 compiles): FUN_00dc6090's residual, the
// retry loop rotated in this build and not in the base (cookbook 17980).
void FUN_00dc6280(HksCollector *collector, HksTable *table)
{
    const size_t room = collector->tableCapacity;
    if (collector->tableCount == room) {
        const size_t capacity = room ? room * 2 : 8;
        HksTable **old = collector->tables;
        while (!(collector->tables = static_cast<HksTable **>(
                     allocateBlock(collector->memory, capacity * sizeof(HksTable *), 26))))
            raiseMemoryError(collector->state);
        if (old) {
            memcpy(collector->tables, old, collector->tableCount * sizeof(HksTable *));
            freeBlock(collector->state, old, collector->tableCapacity * sizeof(HksTable *), 26);
        }
        collector->tableCapacity = capacity;
    }
    collector->tables[collector->tableCount] = table;
    ++collector->tableCount;
}

/* derived names: a table's value under an integer key set (Lua's
 * luaH_setnum by its arguments, the callee of FUN_00db8c70): in the array
 * part when the key falls in it, else under the key as a number; then the
 * collector's barrier for the table */
// One unit with FUN_00dbc790, FUN_00dbd610, FUN_00dbccb0 and FUN_00dc6090 (round 1616E): every callee
// the number key's address reaches is defined here, so stage-1 FunctionAttrs makes it nocapture in
// FUN_00dbc790, the key is no escape point and the barrier's last call is a tail call (cookbook 13781).
void FUN_00db8f50(HksTable *table, lua_State *s, int n, const HksObject *value) /* derived name */
{
    const u32 index = n - 1;
    if (index < table->arraySize) {
        setArray(table, s, index, *value);
    } else {
        HksObject key;
        key.value.number = static_cast<float>(n);
        key.type = 3;
        FUN_00dbc790(table, s, &key, value);
    }
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}
