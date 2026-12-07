/* src/include/tlg_game_object016ae740.h: the class whose vtable is at
 * 0x16ae740 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016AE740_H
#define TLG_GAME_OBJECT016AE740_H

#include <stddef.h>

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"

/* derived names: the class whose vtable is at 0x16ae740
 * (config/vtables.derived.base.txt, stored by FUN_00818730 FUN_00818910
 * FUN_008189e0), derived from Object01343880. 0x70 bytes (`mov edi,
 * 0x70` before operator new in the creator). Its own fields are traced
 * where its creator FUN_00818730 sets them and its destructor FUN_00818910
 * tears them down. The destructor is the class's key function
 * (leaf_00818910.cpp), so that unit emits the vtable and the
 * destructors. */
class Object016b85e0;

/* derived names: a record of Object016ae740's arrays, as FUN_009f0260 reads
 * it: a kind at +0x58 and an id at +0x5c (`cmp dword ptr [rax + 0x58], r14d`,
 * `cmp dword ptr [rax + 0x5c], r12d`). The arrays hold counted references
 * to Object016b9108: the destructor releases both through the one
 * instantiation (FUN_00818910's calls). The rest is not traced. */
class Record016ae740 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0x34];
    int kind; /* +0x58 */
    int id;   /* +0x5c */
};

static_assert(offsetof(Record016ae740, kind) == 0x58, "Record016ae740::kind");

class Object016ae740 : public Object01343880 /* derived name */
{
  public:
    /* inlined in the creator: the base built from the name, the vptr, `mov dword [r15+0x34], 0`
     * (the name), `mov dword [r15+0x38], 0`, the two arrays, each cleared
     * (`vmovdqu [r15+0x40], xmm0`, `vmovdqu [r15+0x58], xmm0`) with its owner
     * index from the thread's heap and its state */
    Object016ae740(const Name &name) : Object01343880(name), unknown38(0) {}

    virtual ~Object016ae740();

    /* the records searched: the second array when it holds any, else the
     * first (FUN_009f0260: `cmp dword [rcx+0x60], 0`, then `add rcx, 0x58`
     * or `add rcx, 0x40`) */
    const Array01343a80<Ref00503fb0<Object016b9108>> &records() const /* derived name */
    {
        return record58.size() ? record58 : record40;
    }

  private:
    Name name34;   /* +0x34: empty from the constructor, released by the destructor */
    int unknown38; /* +0x38: zero from the constructor; not traced */
    u8 unknown3c[0x4];
    Array01343a80<Ref00503fb0<Object016b9108>> record40; /* +0x40: an array of counted references */
    Array01343a80<Ref00503fb0<Object016b9108>> record58; /* +0x58: an array of counted references */
};

/* derived name: the record of the class's type, left for Object016b9108's
 * constructor (`mov rax, [0x581b3d0]; mov [0x59458a8], rax` before the
 * constructor's call in the creator, leaf_00818730.cpp) and searched for
 * among a node's components (FUN_009f0260) */
extern Type00503fb0 *D_581b3d0;

/* derived names: the record of `kind` and `id` among the records of the
 * node's components of Object016ae740's class (the type the pointer at
 * 0x581b3d0 holds), kind 2 matching any kind; 0 when there is none
 * (leaf_009f0260.cpp) */
Record016ae740 *FUN_009f0260(Object016b85e0 *node, int kind, int id);

#endif
