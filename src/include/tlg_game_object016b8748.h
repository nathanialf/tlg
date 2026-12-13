/* src/include/tlg_game_object016b8748.h: the class whose vtable is at 0x016b8748 (game region;
 * docs/TARGETS.md). The registered names are facts; the others are derived. */
#ifndef TLG_GAME_OBJECT016B8748_H
#define TLG_GAME_OBJECT016B8748_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b9108.h"

/* derived name: the objects the array holds (counted, derived from the
 * root class); not traced. The array's destructor over them is this unit's
 * alone, so the link inlines it in the destructor below, as the base shows
 * (no call to 0x134f620 for it) */
class Element016b8748 : public Object016b9108
{
};

/* derived names: the class whose vtable is at 0x16b8748
 * (config/vtables.derived.base.txt), derived from Object016ba268 (the
 * class whose destructor is 0xd30550): the base's slots and fields are not
 * traced, so the bytes below the first member here are the base's or this
 * class's. Its own fields are traced where the destructor tears them down
 * (three counted references from +0x48, an array of them with its lock at
 * +0x60, another at +0x80 and a name at +0x98). */
class Object016b8748 : public Object016ba268 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c68d00 (GeometryBuffer, regs 0x593a510:
     * 0xa0 bytes, parent RenderResource): the base's list insertion, the
     * vptr, the references and the two arrays empty (each with its owner
     * index and its lock: 0xc68e96, 0xc68ecd), the name, then the body's
     * format with +0x44 (one quadword, 0xc68ee7) and +0x78 (0xc68eef) */
    Object016b8748(const Name &name) : Object016ba268(name)
    {
        format = 0;
        unknown44 = 0;
        unknown78 = 0;
    }

    virtual ~Object016b8748();

  private:
    int format;                         /* +0x40: registered */
    u32 unknown44;                      /* +0x44: zero from the constructor; not traced */
    Ref00503fb0<Object016b9108> held48; /* +0x48 */
    Ref00503fb0<Object016b9108> held50; /* +0x50 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    /* +0x60: an array of references with its lock, torn down (`lea rdi,
     * [r15+0x60]; call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array60;
    u32 unknown78; /* +0x78: zero from the constructor; not traced */
    /* +0x80: an array of references (registered RenderShape) with its owner
     * index and its lock, each released, then its block */
    Array01343a80<Ref00503fb0<Element016b8748>> array80;
    Name name98; /* +0x98 */
};

extern Type00503fb0 *D_593a510;

#endif
