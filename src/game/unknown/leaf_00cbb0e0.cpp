/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_names05949950.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_property00e78f90.h"
#include "tlg_game_record002033c0.h"

/* the chains cleared, then every node of the table in one block, each linked
 * to the next and the last to none (0xcbb217 to 0xcbb310) */
inline PropertyTable00cbb0e0::PropertyTable00cbb0e0(unsigned count_) : chains(0), chainCount(count_)
{
    if (chainCount) {
        chains = static_cast<PropertyNode00cb7e20 **>(
            allocateBlock(chainCount * sizeof(PropertyNode00cb7e20 *), 32));
        memset(chains, 0, chainCount * sizeof(PropertyNode00cb7e20 *));
    }
    nodes = 0;
    freeNodes = 0;
    if (count_) {
        /* the block made once and used for every link (rax, 0xcbb2cb,
         * 0xcbb2d1, 0xcbb2f3 and 0xcbb2fb) */
        PropertyNode00cb7e20 *block =
            static_cast<PropertyNode00cb7e20 *>(malloc(count_ * sizeof(PropertyNode00cb7e20)));
        nodes = block;
        for (unsigned i = 0; i < count_ - 1; ++i)
            block[i].next = &block[i + 1];
        freeNodes = block;
        block[count_ - 1].next = 0;
    }
    count = 0;
}

inline Property00e78f90 *PropertyTable00cbb0e0::add(const Name &name, unsigned key)
{
    if (!chainCount)
        return 0;
    PropertyNode00cb7e20 *node = freeNodes;
    if (!node)
        return 0;
    freeNodes = node->next;
    new (node) PropertyNode00cb7e20;
    node->key = key;
    node->name = name;
    new (&node->property) Property00e78f90;
    /* made once (`div` at 0xcbb509) and used for both (0xcbb511, 0xcbb51d) */
    const unsigned chain = key % chainCount;
    node->next = chains[chain];
    chains[chain] = node;
    ++count;
    return &node->property;
}

template <class E>
inline ObjectTable00cbb0e0<E>::ObjectTable00cbb0e0(unsigned chains)
    : buckets(0), bucketCount(chains)
{
    if (bucketCount) {
        buckets = static_cast<E **>(allocateBlock(bucketCount * sizeof(E *), 32));
        memset(buckets, 0, bucketCount * sizeof(E *));
    }
    blocks = 0;
    freeEntries = 0;
    blockEntries = chains;
    entrySize = sizeof(E);
    count = 0;
}

inline Type00503fb0::Type00503fb0(Type00503fb0 *parent_,
                                  Object016b9108 *(*create_)(Type00503fb0 *, const Name &),
                                  void (*destroy_)(Object016b9108 *),
                                  TypeListener00cbc5a0 *listener_, const Name &name_, int size_,
                                  int flags_, const RecordList002033c0 *fields, unsigned chains)
    : parent(parent_), create(create_), destroy(destroy_), listener(listener_), name(name_),
      name24(name_), size(size_), flags(flags_), unknown30(0), unknown34(0),
      properties(fields->size()), objects(chains)
{
}

/* derived names: the registry enters a new type under its name and answers it,
 * null when the name has a type already. The type of the parent's name (none
 * for the root's) is its parent: its flags' bits 0 and 1 are handed down, and
 * the nearest parent's listener when none is given. The fields become the
 * type's properties, each with its place in the list. Its creator and deleter are
 * the type's own members (tlg_game_type.h). INFERRED: that the two tables and
 * the type have constructors, from the order of the stores (0xcbb20f to
 * 0xcbb40a, the lock's last). */
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, RecordList002033c0 *fields, int chains,
                           Object016b9108 *(*create)(Type00503fb0 *, const Name &),
                           void (*destroy)(Object016b9108 *), void *listener, int flags)
{
    /* read once (0xcbb104) and used again for the new entry (0xcbb6ab) */
    const unsigned index = name.index;
    if (registry->types.findByHash(index))
        return 0;
    Type00503fb0 *parentType = 0;
    if (parent && parent != D_5949950[0].index) {
        if (TypeEntry05945a38 *entry = registry->types.findByHash(parent))
            parentType = entry->value;
        if (parentType) {
            flags |= parentType->flags & 1;
            flags |= parentType->flags & 2;
        }
    }
    Type00503fb0 *type =
        new Type00503fb0(parentType, create, destroy, static_cast<TypeListener00cbc5a0 *>(listener),
                         name, size, flags, fields, chains);
    for (Type00503fb0 *from = parentType; from && !type->listener; from = from->parent)
        type->listener = from->listener;
    const unsigned count = fields->size();
    for (unsigned i = 0; i < count; ++i) {
        Property00e78f90 *property =
            type->properties.add((*fields)[i].name14, (*fields)[i].name14.index);
        *property = (*fields)[i];
        property->index = i;
    }
    type->lock.create("mutex");
    registry->types.setByHash(name, index, type);
    return type;
}
