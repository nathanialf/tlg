/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_call.h"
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
        const u64 index = table->mask & (p ^ (p >> 5) ^ (p >> 8));
        HksNode *nodes = table->nodes;
        HksNode *node = &nodes[index];
        do {
            if ((node->key.value.pointer == key) & ((node->key.type & 0xf) == 4))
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

/* derived name: a value copied, taken whole first */
static inline void setValue(HksObject *to, const HksObject from)
{
    *to = from;
}

/* derived names: Lua's luaH_setstr: a value stored under a string key: in
 * the key's node when the hash part has one (the key marked again when the
 * node's value was nil), the table's cache cleared and its register
 * stepped; else in a new node (FUN_00dbccb0); the value barriered */
void FUN_00dbca50(HksTable *table, lua_State *s, HksString *key,
                  const HksObject *value) /* derived name */
{
    if (HksNode *node = findString(table, key)) {
        if (!(node->value.type & 0xf))
            markKey(s, table, key);
        setValue(&node->value, *value);
        gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
        stepCacheAndSeed(table);
        return;
    }
    HksObject object;
    object.value.pointer = key;
    object.type = 4;
    int unknown;
    HksNode *node = FUN_00dbccb0(table, s, &object, value, &unknown);
    markKey(s, table, key);
    setValue(&node->value, *value);
    gcBarrier(s, reinterpret_cast<HksGcObject *>(table), value);
}

/* FUN_00dbc790: Lua's luaH_set by its arguments: a value stored under any
 * key, a nil key an error: in the key's node when there is one (the key
 * marked again when the node's value was nil), the table's cache cleared
 * and its register stepped; else in a new node, the key marked; else in
 * the array slot the new key's index names. No barrier for the value (its
 * callers make it). derived name */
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
        index = mask & (pointer ^ (pointer >> 5) ^ (pointer >> 8));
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

/* derived name: 1 with a number key that could go in an array part (a whole
 * number from 1 to 2^24) counted, else 0 */
static inline u32 countNumber(float number, u32 *counts)
{
    const int k = static_cast<int>(number);
    if (static_cast<float>(k) == number && u32(k) - 1 < 1u << maxArrayBits) {
        ++counts[ceilLog2(k)];
        return 1;
    }
    return 0;
}

/* derived name: the hash part's values counted, those of the keys that
 * could go in an array part added to the count given */
static inline u32 countHash(const HksTable *table, u32 *counts, u32 *integerKeys)
{
    u32 keys = 0;
    u32 total = 0;
    u32 i = table->mask + 1;
    while (i--) {
        const HksNode *node = &table->nodes[i];
        if (node->value.type & 0xf) {
            if ((node->key.type & 0xf) == 3)
                keys += countNumber(node->key.value.number, counts);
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
    if ((key->type & 0xf) == 3 && countNumber(key->value.number, counts))
        ++integerKeys;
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
// NONMATCHING: 1775 bytes for 1787, 473 of the base's 477 instructions (round 2176E, 3 compiles): every
// instruction is the base's but the two arguments kept over the resize. The base reloads `index` and
// `value` right after the call of FUN_00dbd7a0 (0xdbd26c, 0xdbd271) and holds them in rbx and r12 across
// FUN_00dc6280 (0xdbd284 to 0xdbd29f); this build leaves them on the stack until after it: the
// allocator's split of the two, not a source form found.
HksNode *FUN_00dbccb0(HksTable *table, lua_State *s, const HksObject *key, const HksObject *value,
                      int *index)
{
    HksNode *position = table->nodes ? mainPosition(table, key) : 0;
    if (!table->nodes || (position->key.type & 0xf)) {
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
        setValue(&collidingKey, position->key);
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
                setValue(&movedKey, free->key);
                HksObject movedValue;
                setValue(&movedValue, free->value);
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
    setValue(&position->key, *key);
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
// NONMATCHING: 1127 bytes for 1139 (rounds 1626E and 2176E): every block is the base's in its order, the
// copies whole (both words read, then both stored), the old nodes counted before the loop (0xdbda8c).
// Left: the register and spill choices around the calls (the base keeps the table and the new array
// size on the stack, rbp-0x50 and rbp-0x64, and the state in r8 with a spill at rbp-0x58: a frame of
// 0x68, here 0x58).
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
                key.value.number = static_cast<float>(i + 1);
                key.type = 3;
                int index;
                HksNode *node = FUN_00dbccb0(table, s, &key, 0, &index);
                setObject(&node->value, &value);
            }
        }
        freeBlock(s, old, size_t(oldSize) * sizeof(HksObject), 2);
    }
    const u32 oldCount = oldLast + 1;
    for (int i = oldLast; i >= 0; --i) {
        const HksNode *old = &oldNodes[i];
        if (old->value.type & 0xf) {
            u32 slot;
            if (arrayKey(table, old->key, &slot)) {
                setValue(&table->array[slot], old->value);
            } else {
                HksObject key;
                setValue(&key, old->key);
                int index;
                HksNode *node = FUN_00dbccb0(table, s, &key, 0, &index);
                setValue(&node->value, old->value);
            }
        }
    }
    if (oldCount)
        freeBlock(s, reinterpret_cast<HksNode **>(oldNodes) - oldCount,
                  size_t(oldCount) * (sizeof(HksNode *) + sizeof(HksNode)), 1);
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
 * ratio's constant. A string's node is told by its pointer and its tag, both
 * read (`&`, as getKey's). Called by FUN_00db98e0 and FUN_00d9bf30. */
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
            if ((node->key.value.pointer == key->value.pointer) & ((node->key.type & 0xf) == 4))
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

/* The rest of this unit stands in one unit with FUN_00dbdce0, FUN_00dc6090
 * and FUN_00d9c340: a new table's blocks and the value handed to the
 * barrier are locals whose addresses only those take, and the base jumps
 * to the store after them (0x13bf4a7, 0x13be910, 0xdca510), which the
 * compiler does only where it sees that they keep no address. The VM is one
 * unit in the base: every header its assertions name has one path, reached
 * through another source's directory (build/../source/virtualMachine/
 * Compiler/../utils.h). */

/* FUN_00dbdce0: the three blocks of a new table, its object (0x40 bytes,
 * kind 0, its head the size and the collector's white, linked first in the
 * list of objects at +0x30 of the memory manager), its hash part (kind 1)
 * and its array part (kind 2), each only when its size is not zero. When
 * one is missing the others are given back (the object cleared and left to
 * the collector), the collector asked for memory and the whole tried again;
 * after three tries the memory error is raised and the tries start over.
 * derived name */
void FUN_00dbdce0(lua_State *s, size_t hashBytes, size_t arrayBytes, void **blocks)
{
    HksGlobal *const global = s->global;
    checkCollector(s, global, 3);
    for (;;) {
        for (int attempt = 0; attempt < 3; ++attempt) {
            HksGcHead *table = 0;
            if (void *block = allocateBlock(global, 0x40, 0)) {
                table = static_cast<HksGcHead *>(block);
                table->flags = static_cast<s64>(global->white) | 0x40 << 10;
                table->next = global->objects;
                global->objects = table;
            }
            blocks[0] = table;
            int complete = table != 0;
            if (hashBytes) {
                blocks[1] = allocateBlock(global, hashBytes, 1);
                complete &= blocks[1] != 0;
            }
            if (arrayBytes) {
                blocks[2] = allocateBlock(global, arrayBytes, 2);
                complete &= blocks[2] != 0;
            }
            if (complete)
                return;
            if (blocks[0]) {
                memset(reinterpret_cast<u8 *>(blocks[0]) + 0x10, 0, 0x30);
                static_cast<HksGcHead *>(blocks[0])->flags &= ~1ull;
                blocks[0] = 0;
            }
            if (blocks[1]) {
                freeBlock(s, blocks[1], hashBytes, 1);
                blocks[1] = 0;
            }
            if (blocks[2]) {
                freeBlock(s, blocks[2], arrayBytes, 2);
                blocks[2] = 0;
            }
            collectForMemory(s);
        }
        raiseMemoryError(s);
    }
}

/* derived name: the floor of the base-2 logarithm of the bytes, plus one
 * (tlg_hks_table.h); generated from the base by tools/gen_data_inc.py,
 * docs/DECISIONS.md D18 */
const u8 D_151f0a0[256] = {
#include "gen/D_151f0a0.inc"
};

/* derived names: a new table with room for its array and hash parts (Lua's
 * luaH_new): the hash part a power of two of nodes (none for no hash
 * count), each node with its link before the nodes (FUN_00db9130), the
 * three blocks from FUN_00dbdce0, each part cleared, the object cleared
 * past its head and given the next seed */
void *FUN_00d9c340(lua_State *state, int arrayCount, int hashCount)
{
    ++state->global->tableCount;
    const unsigned size = hashCount ? 1u << ceilLog2(hashCount) : 0;
    const size_t hashBytes = size_t(size) * (sizeof(void *) + sizeof(HksNode));
    const unsigned arrayBytes = arrayCount * unsigned(sizeof(HksObject));
    void *blocks[3] = {0, 0, 0};
    FUN_00dbdce0(state, hashBytes, arrayBytes, blocks);
    HksTable *table = static_cast<HksTable *>(blocks[0]);
    memset(reinterpret_cast<u8 *>(table) + 0x10, 0, 0x30);
    state->global->tableSeed += 2;
    table->seed = state->global->tableSeed << 4;
    table->mask = size - 1;
    if (void *hash = blocks[1]) {
        memset(hash, 0, hashBytes);
        const unsigned count = table->mask + 1;
        table->nodes = reinterpret_cast<HksNode *>(static_cast<void **>(hash) + count);
        table->lastFree = table->nodes + count;
    } else {
        table->nodes = 0;
        table->lastFree = 0;
    }
    table->array = static_cast<HksObject *>(blocks[2]);
    if (arrayBytes && table->array)
        memset(table->array, 0, arrayBytes);
    table->arraySize = arrayCount;
    return table;
}

/* derived name: a value checked against the type of a structure's slot
 * (leaf_00dba2b0.cpp) */
void FUN_00dba2b0(lua_State *s, const HksStructSlot *slot, const HksObject *value,
                  const char *format, ...);

/* derived name: the names of the types, from the one of none (-2)
 * (leaf_00da9860.cpp) */
extern const char *const D_16bc020[];

/* derived name: the type tag's byte of a structure's word, in its block's
 * first word (structureTag, leaf_00dba3a0.cpp) */
static inline u8 &slotTag(HksStruct *structure, size_t index)
{
    return reinterpret_cast<u8 *>(structure->words)[index / 8 * 64 + index % 8];
}

/* derived name: a value checked against its slot's type when both have
 * one, a structure against the slot's own */
static inline void checkSlotType(lua_State *s, const HksStructSlot &slot, const HksObject *value)
{
    const int tag = value->type & 0xf;
    if (tag && slot.type &&
        (tag != slot.type ||
         (slot.type == 12 && value->value.structure->type->id != slot.structure)))
        FUN_00dba2b0(s, &slot, value, "Type check failed:");
}

/* derived name: a value stored in a structure's slot, its tag and its word
 * written, barriered */
static inline void setSlot(HksStruct *structure, lua_State *s, const HksStructSlot &slot,
                           const HksObject *value)
{
    slotTag(structure, slot.index) = value->type & 0xf;
    structure->words[slot.index] = reinterpret_cast<u64>(value->value.pointer);
    gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), value);
}

/* derived name: a structure's backing table made, with room for one key */
static inline HksTable *makeBackingTable(HksStruct *structure, lua_State *s)
{
    HksTable *table = static_cast<HksTable *>(FUN_00d9c340(s, 0, 1));
    structure->table = table;
    HksObject object;
    object.value.table = table;
    object.type = 5;
    gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
    return table;
}

/* FUN_013bf230: a structure's raw store of a value under a string key: the
 * named slot's word and type tag when its type has one (the value checked
 * against the slot's type), else its table's, the table made (room for
 * one key) when the type allows one, an error when it does not; each store
 * barriered against the structure. derived name */
void FUN_013bf230(HksStruct *structure, lua_State *s, HksString *key, const HksObject *value)
{
    const HksStructurePrototype *type = structure->type;
    for (size_t i = 0; i < type->slotCount; ++i) {
        if (type->slots[i].name == key) {
            checkSlotType(s, type->slots[i], value);
            setSlot(structure, s, type->slots[i], value);
            return;
        }
    }
    HksTable *table = structure->table;
    if (!table) {
        if (!type->allowsBackingTable)
            FUN_00d9cfb0(s, "Key '%s' is not defined on instances of structure '%s'.", key->data,
                         type->name->data);
        table = makeBackingTable(structure, s);
    }
    FUN_00dbca50(table, s, key, value);
}

/* FUN_013be510: a structure's raw store of a value under any key: a string
 * as FUN_013bf230 does, any other key in its table, made when the type
 * allows one. derived name */
void FUN_013be510(HksStruct *structure, lua_State *s, const HksObject *key, const HksObject *value)
{
    const int keyType = key->type & 0xf;
    if (keyType == 4) {
        HksString *name = static_cast<HksString *>(key->value.pointer);
        const HksStructurePrototype *type = structure->type;
        for (size_t i = 0; i < type->slotCount; ++i) {
            if (type->slots[i].name == name) {
                checkSlotType(s, type->slots[i], value);
                setSlot(structure, s, type->slots[i], value);
                return;
            }
        }
        HksTable *table = structure->table;
        if (!table) {
            if (!type->allowsBackingTable)
                FUN_00d9cfb0(s, "Key '%s' is not defined on instances of structure '%s'.",
                             name->data, type->name->data);
            table = makeBackingTable(structure, s);
        }
        FUN_00dbca50(table, s, name, value);
    } else {
        HksTable *table = structure->table;
        if (!table) {
            const HksStructurePrototype *type = structure->type;
            if (!type->allowsBackingTable)
                FUN_00d9cfb0(s,
                             "Cannot set key of type %s on instances of structure '%s' as it does "
                             "not allow a backing table.",
                             D_16bc020[keyType + 2], type->name->data);
            table = makeBackingTable(structure, s);
        }
        FUN_00d9c0e0(table, s, key, value);
    }
}

extern const char D_15bbe24[99]; /* the error for no backing table, a number key */

/* derived name: a table's raw store of a value under a number key
 * (its body not written) */
void FUN_00dbd3b0(HksTable *table, lua_State *s, const HksObject *value, float key);

/* derived name: a structure's backing table, made when it has none (an
 * error when its type allows none) */
static inline HksTable *backingTable(lua_State *s, HksStruct *structure, float key)
{
    HksTable *table = structure->table;
    if (!table) {
        const HksStructurePrototype *type = structure->type;
        if (!type->allowsBackingTable)
            FUN_00d9cfb0(s, D_15bbe24, key, type->name->data);
        table = newTable(s);
        structure->table = table;
        HksObject object;
        object.value.table = table;
        object.type = 5;
        gcBarrier(s, reinterpret_cast<HksGcObject *>(structure), &object);
    }
    return table;
}

/* derived names: Lua's luaV_settable for a number key (FUN_00dc9270's for a
 * string): a structure's backing table's or a table's store when the key is
 * there or the metatable has no method of event 2 (newindex); a function
 * method called with the object, the key and the value (no result); any
 * other method stored into in turn, the depth left counted down ("loop in
 * settable" at 0); a value of another type has its metatable from its own
 * (a userdata's) or the registry's for its type, and "attempt to index a %s
 * value" without one or without a method */
// NONMATCHING: 2956 bytes for 2951 (round 2178E, 4 compiles): every instruction outside the third
// making of a table is the base's. There (0xdca111, 0xdca3f3 to 0xdca4c8) the base holds the address of
// the state's global in a register of its own (r12) through the making and the barrier; here the
// barrier reads it off the state. FUN_00d9c340(s, 0, 0) called in backingTable is not the form: the
// helper then stays a call (1990 bytes).
void FUN_00dc9a30(lua_State *s, HksObject object, float key, const HksObject *value, const void *pc,
                  int depth) /* derived name */
{
    const int type = object.type & 0xf;
    HksObject method;
    if (type == 5) {
        HksTable *table = object.value.table;
        if (getNumber(table, key).type & 0xf) {
            FUN_00dbd3b0(table, s, value, key);
            return;
        }
        method = metamethod(s, table->metatable, 2);
        if (!(method.type & 0xf)) {
            FUN_00dbd3b0(table, s, value, key);
            return;
        }
    } else if (type == 12) {
        HksStruct *structure = object.value.structure;
        if (structureNumber(structure, key).type & 0xf) {
            FUN_00dbd3b0(backingTable(s, structure, key), s, value, key);
            return;
        }
        method = metamethod(s, structure->metatable, 2);
        if (!(method.type & 0xf)) {
            FUN_00dbd3b0(backingTable(s, structure, key), s, value, key);
            return;
        }
    } else {
        const void *metatable;
        if (type == 7) {
            metatable = static_cast<HksUserdata *>(object.value.pointer)->metatable;
        } else {
            HksGlobal *global = s->global;
            const HksObject name = global->unknown208[type + 27];
            const HksObject found = getKey(global->registry.value.table, name);
            switch (found.type & 0xf) {
            case 0:
                metatable = 0;
                break;
            case 12:
                metatable = reinterpret_cast<const void *>(
                    reinterpret_cast<u64>(found.value.structure) | 1);
                break;
            default:
                metatable = found.value.table;
                break;
            }
        }
        if (!metatable)
            FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
        method = metamethod(s, metatable, 2);
        if (!(method.type & 0xf))
            FUN_00d9cfb0(s, D_15bc7ae, hksi_lua_typename(s, type));
    }
    const int tag = method.type & 0xf;
    if (tag == 9 || tag == 10) {
        HksObject v;
        v.type = value->type;
        v.value = value->value;
        if (s->top + 4 > s->last)
            FUN_00dbb2e0(&s->callInfos, s, 4);
        HksObject *top = s->top;
        top[0].type = method.type;
        top[0].value = method.value;
        top[1].type = object.type;
        top[1].value = object.value;
        top[2].type = 3;
        top[2].value.number = key;
        top[3].type = v.type;
        top[3].value = v.value;
        s->top = top + 4;
        vm_call(s, 3, 0, pc);
        return;
    }
    if (depth == 0)
        FUN_00d9cfb0(s, D_15bc7ca);
    if (tag == 5 && !method.value.table->metatable) {
        FUN_00dbd3b0(method.value.table, s, value, key);
        return;
    }
    if (tag == 12 && !method.value.structure->metatable) {
        FUN_00dbd3b0(backingTable(s, method.value.structure, key), s, value, key);
        return;
    }
    FUN_00dc9a30(s, method, key, value, pc, depth - 1);
}
