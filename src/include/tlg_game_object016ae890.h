/* src/include/tlg_game_object016ae890.h: the game objects by type, the
 * object at +0x48 of the game's record (tlg_game_object016a7650.h), moved
 * from leaf_008192d0.cpp, the unit of its creator and its destructor (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE890_H
#define TLG_GAME_OBJECT016AE890_H

#include <stddef.h>
#include <stdlib.h>

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

struct GameObjectExt; /* tlg_game_gameobjectext.h */

/* derived names: the game objects by type, behind the script C functions
 * "FindGameObject" and "GetNumGameObject" that its creator FUN_008191e0
 * registers (0x8196e0 and 0x819b40). One entry, 0x18 bytes (the creator's
 * entry size at +0x83c): the type name's hash at +0x0, the name at +0x4,
 * the array of the type's objects the entry owns at +0x8 (deleted with it:
 * `call 0x134f620` then operator delete), the next entry of the bucket or
 * of the free list at +0x10. */
struct ObjectsByType008192d0Entry { /* derived name */

    ~ObjectsByType008192d0Entry()
    {
        delete value;
    }

    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    /* +0x8: locked (FUN_0075de10 takes the lock at +0x14, 0x75e2c6); the
     * typed layer over the game objects: its append is FUN_00751ca0
     * (0x81a883), its removal FUN_0081aaf0 (0x819fa8) */
    RefArray0134f620<GameObjectExt> *value;
    ObjectsByType008192d0Entry *next; /* +0x10 */
};

/* derived names: the table of 256 buckets, NameTable's own (its blocks,
 * its free entries and its walk: FUN_0081a530 takes an entry and links it as
 * insert() does, 0x81a5f9 to 0x81a74d), with a lock after it */
class ObjectsByType008192d0 : public NameTable<ObjectsByType008192d0Entry, 256> /* derived name */
{
  public:
    /* the array of a type's objects, null for none: the entry's hash is
     * the name's index, compared before the name (`cmp [rcx], eax; jne;
     * cmp [rcx+4], eax`), its bucket the index's low byte */
    RefArray0134f620<GameObjectExt> *find(const Name &name) const /* derived name */
    {
        for (ObjectsByType008192d0Entry *entry = buckets[name.index & 0xff]; entry;
             entry = entry->next)
            if (entry->hash == name.index && entry->name == name)
                return entry->value;
        return 0;
    }

    /* the entry of a name taken out as NameTable::remove() takes one, the
     * name by reference beside its hash: its index is read ahead of the walk
     * (0x819ff2), behind the test of the bucket (0x819fe9) */
    void remove(const Name &name, unsigned hash) /* derived name */
    {
        ObjectsByType008192d0Entry *previous = 0;
        for (ObjectsByType008192d0Entry *entry = buckets[hash & 0xff]; entry;
             previous = entry, entry = entry->next)
            if (entry->hash == hash && entry->name == name) {
                if (previous)
                    previous->next = entry->next;
                else
                    buckets[hash & 0xff] = entry->next;
                entry->~ObjectsByType008192d0Entry();
                entry->next = pool.freeList;
                pool.freeList = entry;
                --count;
                return;
            }
    }

  private:
    u8 unknown81c[0x4];
    Lock059458a4 lock; /* +0x820: made free by the creator, the last store */
    u8 unknown824[0x4];
};

/* derived names: the class whose vtable is at 0x16ae890
 * (config/vtables.derived.base.txt, stored by its creator FUN_008191e0 and
 * its complete destructor 0x8192d0), 0x850 bytes (the creator's `mov edi,
 * 0x850` before operator new). A counted object: its slots 0 to 2 are
 * the destructors and 0x69a0 (as Object016cccc0's in
 * tlg_game_object016cc6c0.h), its count at +0x8 zeroed before its vptr is
 * stored (the creator: `mov dword [rbx+8], 0` first), and the game's record
 * holds it by a reference at +0x48 (Object016a7650's destructor releases it:
 * 0x1bcb52 to 0x1bcbcd, the count at +0x8, slot 2 at +0x10). */
class Object016ae890 : public Counted00c14bc0 /* derived name */
{
  public:
    virtual ~Object016ae890();
    virtual void destroy(); /* derived name; 0x69a0, not traced */

  private:
    void FUN_008193f0(); /* derived name: the destructor calls it first */

  public:
    /* +0x10: the objects put in since the last frame; the typed layer, as the arrays of the table:
     * FUN_0081aaf0 is the removal of both (0x81a256 and 0x819fa8) */
    RefArray0134f620<GameObjectExt> held10;
    ObjectsByType008192d0 types; /* +0x28 */
};

void FUN_0081a140(
    Object016ae890 *objects); /* derived name: the frame of the table (leaf_008192d0.cpp) */

#endif
