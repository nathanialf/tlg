/* src/include/tlg_game_object016b08a8.h: the class whose vtable is at
 * 0x16b08a8 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B08A8_H
#define TLG_GAME_OBJECT016B08A8_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b8d40.h"
#include "tlg_game_shared.h"

/* derived names: the record the object at +0x140 owns: four shared
 * references at +0x20, +0x38, +0x50 and +0x68, 0x18 bytes apart, dropped
 * last first by its destructor (FUN_008f3d30 holds it in line); the other
 * fields are not traced */
struct Records016b08a8 /* derived name */
{
    u8 unknown0[0x20];
    SharedRef00901550<JsUnknown> shared20; /* +0x20 */
    u8 unknown28[0x10];
    SharedRef00901550<JsUnknown> shared38; /* +0x38 */
    u8 unknown40[0x10];
    SharedRef00901550<JsUnknown> shared50; /* +0x50 */
    u8 unknown58[0x10];
    SharedRef00901550<JsUnknown> shared68; /* +0x68 */
};

/* derived names: the class whose vtable is at 0x16b08a8
 * (config/vtables.derived.base.txt, stored by its creator FUN_008f3b60 and its
 * destructor FUN_008f3d30), derived from Object016b8d40. 0x150 bytes (`mov
 * edi, 0x150` before operator new in the creator, which zeroes +0x54 to
 * +0x80 and +0x90 to +0x148 and stores the thread heap's index at +0x80).
 * The destructor is the class's key function (leaf_008f3d30.cpp), so that
 * unit emits the vtable and the destructors. */
class Object016b08a8 : public Object016b8d40 /* derived name */
{
  public:
    /* "DarkDome" (regs FUN_008f61f0 0x9001ad: 0x150 bytes, parent Modifier; "flags" of
     * kind 1 at +0x54, "StreamBuffer" at +0x60 and +0x68); inlined in the creator
     * (0x8f3c6d to 0x8f3cf1): the base's constructor a call, the members cleared up to
     * the array's heap index (+0x54 to +0x80), then its lock word, and +0x90 to +0x148
     * in one run */
    Object016b08a8(const Name &name) : Object016b8d40(name), flags(0), unknown90(), records140(0) {}

    virtual ~Object016b08a8();

  private:
    u32 flags;                          /* +0x54 */
    Ref00503fb0<Object016b9108> held58; /* +0x58 */
    Ref00503fb0<Object016b9108> held60; /* +0x60 */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    /* +0x70: its elements have no destructor; their type is not traced */
    Array01343a80<u32> values70;
    u8 unknown88[0x8];           /* +0x88: not stored by the creator */
    u8 unknown90[0xb0];          /* +0x90: zero from the creator; not traced */
    Records016b08a8 *records140; /* +0x140: deleted by the destructor */
    u64 unknown148;              /* +0x148: not stored by the creator; not traced */
};

#endif
