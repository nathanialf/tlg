/* src/include/tlg_game_table00ca41c0.h: the table of counted objects by
 * name the object at 0x5938c40 holds at +0xf8 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TABLE00CA41C0_H
#define TLG_GAME_TABLE00CA41C0_H

#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8db8.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_table01352a50.h"

/* derived names: a list emptied (each object of its first two chains
 * unlinked and released, the array cleared under the lock), one instance
 * for each element class */
void FUN_013ac000(ObjectList00ce2900<Object016cc398> *self); /* derived name */
void FUN_013ac4f0(ObjectList00ce2900<Object016b8db8> *self); /* derived name */

/* derived names: a table of 32 buckets of entries (a name whose index is
 * its hash, the counted object) chained at +0x10, by the
 * id's low five bits (the index of a type's name: Object016b8d40's
 * constructor and destructor look their type's name up in it), then the
 * lists of every ModifierGroup and every ModifierTarget, each object put in
 * its list by its constructor (0xca3bd0, 0xca3e70); 0x190 bytes
 * (FUN_00c32940: `mov edi, 0x190` at 0xc3354f, then its constructor
 * 0xca74d0) */
struct Table00ca41c0 /* derived name */
{
    /* 0xca74d0 (leaf_00ca7660.cpp): empty, and the command "modifier"
     * registered */
    Table00ca41c0();

    /* 0xca7660 (leaf_00ca7660.cpp): reset, then the members go in reverse
     * order: the lists' blocks given back, then the table (emptied again
     * when it holds entries, its blocks freed) */
    ~Table00ca41c0();

    /* the lists, then the table emptied: the destructor's body and, before
     * the game deletes the object, held in line at 0xc38e9d */
    void reset() /* derived name */
    {
        FUN_013ac000(&groups);
        FUN_013ac4f0(&targets);
        nodes.clear();
    }

    /* 0xca41c0 (leaf_00ca41c0.cpp): the object of the node whose two ids
     * are `id`, or null; the found object is copied into a reference of its
     * own, whose pointer is answered as the reference is dropped */
    Object016b9108 *find(unsigned id) const; /* derived name */

    /* 0x900820 (below): a new node of a name and its id put at the head of
     * its bucket and counted, then the object put in it by exchange; the
     * name's index is the id (FUN_00ca7750, Object016b8d40's constructor
     * 0xca371c) */
    void add(const Name &name, unsigned id,
             const AtomicRef0045c470<Object016b9108> &value); /* derived name */

    /* an object put in under a name and its id, a reference to it made for
     * the add: the name's and the id's addresses are formed before it and the
     * id is read at the call (0xca77a8, then 0xca77ca and 0xca783b in
     * FUN_00ca7750), and it lies in the stack slot of the caller's own empty
     * name (0xca77cc, 0xca7769) */
    void put(const Name &name, const unsigned &id, Object016b9108 *object) /* derived name */
    {
        AtomicRef0045c470<Object016b9108> value(object);
        add(name, id, value);
    }

    /* a group put in the list of the groups by its constructor (0xca3bd0):
     * the list's address is formed after the raise of the argument, on both
     * of its paths (0xca3c82, 0xca3c9d) */
    void addGroup(const AtomicRef0045c470<Object016cc398> &group) /* derived name */
    {
        groups.add(group);
    }

    NameTable<TableEntry01352a50, 32> nodes;    /* +0x0 */
    ObjectList00ce2900<Object016cc398> groups;  /* +0x120 */
    ObjectList00ce2900<Object016b8db8> targets; /* +0x158 */
};

static_assert(sizeof(Table00ca41c0) == 0x190, "Table00ca41c0");

/* in the header: FUN_00ca7750 tests its object before the call and not
 * after it, on both ways (0xca77d3, 0xca7844), so its unit knew the call only
 * reads the reference. The entry is taken and linked as NameTable's insert()
 * does, its value made empty between the name and the link (0x900941) */
inline void Table00ca41c0::add(const Name &name, unsigned id,
                               const AtomicRef0045c470<Object016b9108> &value)
{
    TableEntry01352a50 *node = nodes.take();
    if (!node)
        return;
    node->hash = id;
    node->name = name;
    AtomicRef0045c470<Object016b9108> *place = new (&node->value) AtomicRef0045c470<Object016b9108>;
    node->next = nodes.buckets[id % 32];
    nodes.buckets[id % 32] = node;
    ++nodes.count;
    *place = value;
}

#endif
