/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b0ea0
 * (config/vtables.derived.base.txt, stored by its constructor FUN_0092cec0
 * and its destructor FUN_0092d1a0), with no base: the constructor stores
 * two pointers into its owner at +0x8 and +0x10 and the owner at +0x30.
 * The destructor (the key function; FUN_0092d4d0 the deleting one) has an
 * empty body: its members are released last first. The element types of
 * the four plain arrays are not traced (no destructor: their blocks go
 * back through FUN_00ebf3f0, inlined by the link). */
/* derived name: the class of the references at +0x48, one no other array
 * holds: their array's destructor is in line here (cookbook 6801) */
struct Element0092d1a0 : Object016b9108 {};

class Object016b0ea0 /* derived name */
{
  public:
    virtual ~Object016b0ea0();

  private:
    void *unknown8;  /* +0x8 */
    void *unknown10; /* +0x10 */
    u8 unknown18[0x18];
    void *owner30;                                         /* +0x30 */
    Ref00503fb0<Object016b9108> held38;                    /* +0x38 */
    Ref00503fb0<Object016b9108> held40;                    /* +0x40 */
    Array05943280<Ref00503fb0<Element0092d1a0>> objects48; /* +0x48 */
    u8 unknown60[0x8];
    Array05943280<u32> unknown68; /* +0x68 */
    Array05943280<u32> unknown80; /* +0x80 */
    u8 unknown98[0x10];
    Array05943280<u32> unknowna8; /* +0xa8 */
    Array05943280<u32> unknownc0; /* +0xc0 */
};

Object016b0ea0::~Object016b0ea0() {}
