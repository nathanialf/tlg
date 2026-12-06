/* src/include/tlg_game_object016c7880.h: the class whose vtable is at
 * 0x16c7880 and the classes over it (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_OBJECT016C7880_H
#define TLG_GAME_OBJECT016C7880_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object01343880.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016b85e0.h"

/* derived names: the component at +0xb0 of the classes below (handed to
 * FUN_00c5a160 when its node at +0x28 is set): two counted references
 * another thread may replace, at +0x68 and +0x70; emptying one sets bit 3
 * of the root class's flags (`or byte [r15+0x20], 8` after each, through
 * the object read before the exchange) */
class Node016c7880 : public Object01343880 /* derived name */
{
  public:
    void clearUnknown68() /* derived name */
    {
        unknown68.clear();
        flags |= 8;
    }

    void clearUnknown70() /* derived name */
    {
        unknown70.clear();
        flags |= 8;
    }

  private:
    u8 unknown34[0x34];
    AtomicRef0045c470<Object016b9108> unknown68; /* +0x68 */
    AtomicRef0045c470<Object016b9108> unknown70; /* +0x70 */
};

/* derived names: the node the classes below follow at +0x40: the first of
 * the references in its array at +0x240 (FUN_007a88e0) */
class Leader016c7880 : public Object016b85e0 /* derived name */
{
  public:
    u8 unknown238[0x8];
    Array01343a80<Ref00503fb0<Object016b85e0>> followed; /* +0x240 */

    /* the first node followed, or none (FUN_007a88e0: the reference copied
     * and dropped around the read) */
    Ref00503fb0<Object016b85e0> first() const /* derived name */
    {
        return followed.size() ? followed.at(0) : Ref00503fb0<Object016b85e0>();
    }
};

/* derived names: a vector added to a position (FUN_007a88e0) */
struct Offset016c7880 { /* derived name */
    float x;
    float y;
    float z;
};

/* derived names: the class whose vtable is at 0x16c7880
 * (config/vtables.derived.base.txt, stored by FUN_007a7110 and by its
 * destructor FUN_007a7960): counted references at +0x38, +0x40, +0x48,
 * +0xa8, +0xc0 and +0xd8 and the node at +0xb0, held by one more. Its
 * destructor (leaf_007a7960.cpp) and the destructors of the classes over it
 * each begin by letting the node go: its two references emptied, then the
 * node handed to FUN_00c5a160 when its pointer at +0x28 is set (`cmp qword
 * [rdi+0x28], 0` before the call at 0x7a9ba9), the node read again from
 * +0xb0 after each reference is emptied; then the references are released,
 * the last first. The destructor is the class's key function, so that unit
 * emits the vtable and the destructors. */
class Object016c7880 : public Object016b9108 /* derived name */
{
  public:
    virtual ~Object016c7880();

    /* derived name: FUN_007a88e0: the position at +0x60 taken from the
     * node's +0x120, then moved by the mode at +0xcc: 3 by the offset, 2 by
     * the velocity of the first followed node's component times the time,
     * 1 by the node's own the same way */
    void move(float time, const Offset016c7880 *offset);

  private:
    u8 unknown24[0x14];
    Ref00503fb0<Object016b85e0> node38;   /* +0x38 */
    Ref00503fb0<Leader016c7880> leader40; /* +0x40 */

  protected:
    /* +0x48: a scene node, handed to FUN_00c57220 by Object016add18's
     * destructor */
    Ref00503fb0<Object016b85e0> node48;

  private:
    u8 unknown50[0x10];
    Float4A position60; /* +0x60 */
    u8 unknown70[0x38];
    Ref00503fb0<Object016b9108> helda8; /* +0xa8 */

  protected:
    /* +0xb0: the node each destructor of this family lets go first: its
     * two references emptied, then the node handed to FUN_00c5a160 when its
     * pointer at +0x28 is set */
    Ref00503fb0<Node016c7880> unknownb0; /* +0xb0 */

  private:
    u8 unknownb8[0x8];
    Ref00503fb0<Object016b9108> heldc0; /* +0xc0 */
    u8 unknownc8[0x4];
    int mode; /* +0xcc: 1, 2 or 3 (FUN_007a88e0) */
    u8 unknownd0[0x8];
    Ref00503fb0<Object016b9108> heldd8; /* +0xd8 */
};

#endif
