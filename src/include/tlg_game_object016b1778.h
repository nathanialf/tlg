/* src/include/tlg_game_object016b1778.h: the object FUN_009c3230 makes,
 * as its destructor (FUN_009c2c80) tears it down (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B1778_H
#define TLG_GAME_OBJECT016B1778_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_game_node.h"
#include "tlg_game_object016c81c0.h"

/* derived names: the class of the vtable 0x16b1778 (stored by its
 * constructor FUN_009c3230 and its destructor FUN_009c2c80), over
 * Object016c81c0 (the constructor calls 0xd68470 first; the destructor's
 * tail call is 0xd687e0). The constructor clears the mutex and the arrays
 * and gives each array the thread's heap (+0xb8, +0xe8, +0x100). The
 * destructor stops the worker the class shares with its kind (the globals
 * of leaf_009c2c80.cpp), destroys its mutex, hands each entry at +0xf0 back
 * to the pool of D_5938c40 (FUN_00cb5ce0) and empties that array; then the
 * members go, last first. */
class Object016b1778 : public Object016c81c0 /* derived name */
{
  public:
    Object016b1778(const Name &name); /* FUN_009c3230, not written */
    virtual ~Object016b1778();

  private:
    Mutex00bed400 mutex98;                              /* +0x98 */
    Array01343a80<u64> unknowna8;                       /* +0xa8: its elements not traced */
    u64 unknownc0;                                      /* +0xc0: zero from the constructor */
    Ref00503fb0<Object016b9108> heldc8;                 /* +0xc8: its class not traced */
    Ref00503fb0<Object016b9108> heldd0;                 /* +0xd0: its class not traced */
    Array01343a80<Ref00503fb0<Object016b9108>> objects; /* +0xd8 */
    Array01343a80<ModuleHandle00cb57e0 *> entries;      /* +0xf0: taken from D_5938c40's pool */
};

#endif
