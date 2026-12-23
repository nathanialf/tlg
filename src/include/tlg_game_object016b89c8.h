/* src/include/tlg_game_object016b89c8.h: the class whose vtable is at
 * 0x16b89c8, the object at +0x40 of the game (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B89C8_H
#define TLG_GAME_OBJECT016B89C8_H

#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_holder00c8b1f0.h"
#include "tlg_game_mutex.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_part0134af20.h"

/* derived name: the objects the array at +0x1088 holds (counted, derived
 * from the root class); not traced. The array's destructor over them is
 * this unit's alone and has one caller, so the link inlines it in the
 * destructor below, as the base shows (no call to 0x134f620) */
class Element1088016b89c8 : public Object016b9108
{
};

/* derived name: the object an entry of the table at +0x68b8 owns, deleted
 * through its virtual destructor (slot 1); not traced */
class Value016b89c8
{
  public:
    virtual ~Value016b89c8();
};

/* derived names: an entry of the table at +0x68b8: a hash, a name, the
 * object it owns and the next entry */
struct Entry016b89c8 {
    ~Entry016b89c8()
    {
        delete value;
    }

    u32 hash;             /* +0x0 */
    Name name;            /* +0x4 */
    Value016b89c8 *value; /* +0x8 */
    Entry016b89c8 *next;  /* +0x10 */
};

/* derived name: an element of the array at +0x70d8, 16 bytes: a name at
 * +0x4; the rest is not traced */
struct Element70d8016b89c8 {
    u32 unknown0;
    Name name; /* +0x4 */
    u8 unknown8[0x8];
};

/* derived names: the class whose vtable is at 0x16b89c8
 * (config/vtables.derived.base.txt, stored by its constructor FUN_00c32940
 * and its destructor FUN_00c832f0), with no base whose destructor does
 * anything. Its fields are traced where the destructor tears them down: a
 * mutex at +0x8, counted references at +0x30 and +0x10a0, an array of
 * references at +0x1088, a fixed table of 128 records at +0x10b0, a table
 * of 256 buckets of named entries at +0x68b8, an array of named elements
 * at +0x70d8, an array of the requests a script made (FUN_00e6fc90 appends
 * to it: `mov ebx, [rsi+0x70f8]; lea eax, [rbx+1]; cmp eax, [rsi+0x70fc]`
 * at 0xe6ff71) at +0x70f0 and an array of names at +0x7110. */
/* derived name: the script VM's thread the game's functions run on (the
 * registry's +0x20) */
struct ScriptThread00ad4580 { /* derived name */
    u8 unknown0[0x8];
    lua_State *state; /* +0x8 */
};

class Object016b89c8 /* derived name */
{
  public:
    /* in line in FUN_00c32940 (0xc33192 to 0xc334a5): the members, then the
     * two references emptied by exchange and the words cleared */
    Object016b89c8() : unknown1078(0), unknown107c(0), unknown1080(0)
    {
        unknown28 = 0;
        held30.clear();
        thread = 0;
        held10a0.clear();
        unknown68b0 = 0;
        unknown68b4 = 0;
        unknown710c = 0;
        ticking = 0;
    }

    virtual ~Object016b89c8();

    /* derived name: one more request held (FUN_00e6fc90) */
    void addRequest(Holder00c8b1f0 *request)
    {
        requests70f0.pushOwned(request);
    }

    /* derived name: the state of the VM's thread, none without one
     * (leaf_00c832f0.cpp, out of line: the link inlines it, so two calls stay
     * two reads, 0xa2eb19 and 0xa2eb35) */
    lua_State *state() const;

    /* +0x8: the lock the game's calls into scripts take (tlg_game_scripteval00a2efa0.h) */
    Mutex013847e0 mutex;
    ScriptThread00ad4580 *thread; /* +0x20 */

  private:
    void *unknown28;                    /* +0x28: null from the constructor; not traced */
    Ref00503fb0<Object016b9108> held30; /* +0x30 */
    u8 unknown38[0x1040];
    int unknown1078; /* +0x1078 to +0x1080: 0 from the constructor; not traced */
    int unknown107c;
    int unknown1080;
    /* this array and the three below have a lock each, made free by the
     * constructor (0xc33229, 0xc332ca, 0xc33304, 0xc3333e) */
    Array01343a80<Ref00503fb0<Element1088016b89c8>> array1088; /* +0x1088 */
    Ref00503fb0<Object016b9108> held10a0;                      /* +0x10a0 */
    u8 unknown10a8[0x8];
    Member013455b0 records10b0[0x80]; /* +0x10b0 (FUN_013455b0 called for each, 0xc33244) */
    int unknown68b0;                  /* +0x68b0, +0x68b4: 0 from the constructor; not traced */
    int unknown68b4;
    NameTable<Entry016b89c8, 256> table68b8;      /* +0x68b8 */
    Array01343a80<Element70d8016b89c8> array70d8; /* +0x70d8 */
    Array01343a80<Holder00c8b1f0 *> requests70f0; /* +0x70f0 */
    int unknown7108;                              /* +0x7108: not traced */
    int unknown710c;                              /* +0x710c: 0 from the constructor; not traced */

  public:
    /* +0x7110: the descriptions of the functions registered, kept as names
     * (FUN_00c87e30) */
    Array01343a80<Name> descriptions; /* derived name */
    /* +0x7128: set while the script's "Tick" function runs
     * (leaf_013a64a0.cpp), cleared by FUN_00c32940 (0xc3349a) */
    int ticking; /* derived name */
};

#endif
