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
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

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
        delete objects;
    }

    u32 hash;  /* +0x0 */
    Name name; /* +0x4 */
    /* +0x8: locked (FUN_0075de10 takes the lock at +0x14, 0x75e2c6) */
    Array01343a80<Ref00503fb0<Object016b9108>> *objects;
    ObjectsByType008192d0Entry *next; /* +0x10 */
};

struct ObjectsByType008192d0Block { /* derived name */
    u8 unknown0[0x8];
    ObjectsByType008192d0Block *next; /* +0x8 */
};

/* derived names: the table of 256 buckets (the creator's count at +0x810 of
 * it) over blocks of entries it allocated; Table00ad4df0's layout
 * (leaf_00ad4df0.cpp) with 256 buckets */
class ObjectsByType008192d0 /* derived name */
{
  public:
    ObjectsByType008192d0()
        : buckets(), blocks(0), freeList(0), bucketCount(256),
          entrySize(sizeof(ObjectsByType008192d0Entry)), count(0)
    {
    }

    inline ~ObjectsByType008192d0()
    {
        if (count)
            clear();
        while (blocks) {
            ObjectsByType008192d0Block *block = blocks;
            blocks = block->next;
            free(block);
        }
    }

    /* every entry let go (its objects' array deleted, its name released)
     * and put on the free list, the buckets emptied and the count cleared
     * (the end of FUN_008193f0, with no test of the count) */
    void clear() /* derived name */
    {
        for (size_t i = 0; i < 256; ++i) {
            ObjectsByType008192d0Entry *entry = buckets[i];
            while (entry) {
                ObjectsByType008192d0Entry *next = entry->next;
                entry->~ObjectsByType008192d0Entry();
                entry->next = freeList;
                freeList = entry;
                entry = next;
            }
            buckets[i] = 0;
        }
        count = 0;
    }

    /* derived names: a walk over every entry, bucket by bucket from the
     * first, as NameTable's (tlg_game_nametable.h): next() answers the entry
     * it stands on, null at the end, and moves on first (FUN_008193f0) */
    class Iterator
    {
      public:
        explicit Iterator(const ObjectsByType008192d0 &table) : table(table), bucket(0), entry(0)
        {
            while (bucket < 256) {
                entry = table.buckets[bucket++];
                if (entry)
                    break;
            }
        }

        ObjectsByType008192d0Entry *next()
        {
            ObjectsByType008192d0Entry *current = entry;
            if (current) {
                entry = current->next;
                while (!entry && bucket < 256)
                    entry = table.buckets[bucket++];
            }
            return current;
        }

      private:
        const ObjectsByType008192d0 &table;
        unsigned bucket;
        ObjectsByType008192d0Entry *entry;
    };

    /* the array of a type's objects, null for none: the entry's hash is
     * the name's index, compared before the name (`cmp [rcx], eax; jne;
     * cmp [rcx+4], eax`), its bucket the index's low byte */
    Array01343a80<Ref00503fb0<Object016b9108>> *find(const Name &name) const /* derived name */
    {
        for (ObjectsByType008192d0Entry *entry = buckets[name.index & 0xff]; entry;
             entry = entry->next)
            if (entry->hash == name.index && entry->name == name)
                return entry->objects;
        return 0;
    }

  private:
    ObjectsByType008192d0Entry *buckets[256]; /* +0x0 */
    ObjectsByType008192d0Block *blocks;       /* +0x800 */
    ObjectsByType008192d0Entry *freeList;     /* +0x808 */
    u32 bucketCount;                          /* +0x810: 256 from the creator */
    u32 entrySize;                            /* +0x814: 0x18 from the creator */
    u32 count;                                /* +0x818 */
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
    Array01343a80<Ref00503fb0<Object016b9108>> held10; /* +0x10 */
    ObjectsByType008192d0 types;                       /* +0x28 */
};

#endif
