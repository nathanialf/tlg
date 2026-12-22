/* src/include/tlg_game_object016aff88.h: the class whose vtable is at 0x16aff88
 * (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_OBJECT016AFF88_H
#define TLG_GAME_OBJECT016AFF88_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016cbbf8.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0134f620.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object01343880.h"

/* the class whose vtable is at 0x16aff88 (config/vtables.derived.base.txt,
 * stored by FUN_008b5220 FUN_008b54e0), registered as BreakableExt with
 * EntityExt (Object01343880) as its parent and 0x1a0 bytes (0x8b5072 in
 * FUN_008b2860; the field names below are the registration's). Its
 * constructor 0x8b5220 calls 0xcb6310 (Object016b9108's) and clears +0x28
 * and +0x30 before its vptr store: Object01343880's; +0x38 and +0x40,
 * cleared before the vptr store too (one xmm at 0x8b524c), are
 * Base016d2068's, the list link, as in Object016ba7f8 (cookbook 2321).
 * The destructor is the
 * class's key function (leaf_008b54e0.cpp), so that unit emits the vtable
 * and the destructors. */
class Object016aff88 : public Object01343880, public Base016d2068 /* derived name */
{
  public:
    Object016aff88(const Name &name); /* 0x8b5220, its row named after it (D15) */
    virtual ~Object016aff88();
    /* slot 7: the object entered in the manager's breakables, once
     * (leaf_008b5da0.cpp) */
    virtual void FUN_001af750();

    /* the object held at +0x70, as a reference of its own (FUN_008bfc30
     * raises it, reads the name at +0x2c and drops it) */
    Ref00503fb0<Object016b9108> held() const /* derived name */
    {
        return BreakEvent;
    }

  private:
    /* slot 8, called first by the destructor with the object (0x8b54f8;
     * leaf_008b6370.cpp): the objects at +0xa8 handed to FUN_00c57220 and
     * the array emptied, FUN_008b6090, the references at +0xa0 and +0x70
     * emptied, the state reset */
    void FUN_008b6370(); /* derived name */

    int need_initialize; /* +0x48: zero from the constructor, cleared by the destructor */
    int initialized;     /* +0x4c: 0 from FUN_008b6370 */
    int activated;       /* +0x50: -1 from the constructor and FUN_008b6370 */
    u8 unknown54[0x8];   /* not set by the constructor */
    int unknown5c;
    int sync_msext; /* +0x60 */
    /* +0x64: set once the object is in the manager's list (FUN_008b5da0),
     * cleared by FUN_008b6370 while the game's +0x80 is set */
    int entered; /* derived name */
    u64 unknown68;
    Ref00503fb0<Object016b9108> BreakEvent; /* +0x70 */
    Name previous_state;                    /* +0x78 */
    Name next_state;                        /* +0x7c */
    Name prenext_state;                     /* +0x80 */
    Name pivot;                             /* +0x84 */
    unsigned object_id;                     /* +0x88 */
    int unknown8c;
    Name referenced_object;                              /* +0x90 */
    Name breakTree_path;                                 /* +0x94 */
    Ref00503fb0<Object016b9108> BreakTree;               /* +0x98 */
    Ref00503fb0<Object016b9108> Entity;                  /* +0xa0 */
    Array01343a80<Ref00503fb0<Object016b9108>> entities; /* +0xa8: registered as Entity too */
    Array01343a80<Name> objects_loaded_pivot;            /* +0xc0 */
    Array01343a80<Name> using_partial_object;            /* +0xd8 */
    Array01343a80<Name> skipping_partial_object;         /* +0xf0 */
    Array01343a80<Name> deleting_partial_object;         /* +0x108 */
    Array01343a80<Name> used_partial_object;             /* +0x120 */
    Array01343a80<Name> skipped_partial_object;          /* +0x138 */
    Array01343a80<Name> deleted_partial_object;          /* +0x150 */
    Array01343a80<Ref00503fb0<Object016b9108>> sources;  /* +0x168 */
    Array01343a80<Name> status;                          /* +0x180 */
    int delay_frame;                                     /* +0x198: 0 from FUN_008b6370 */
};

#endif
