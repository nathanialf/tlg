/* src/include/tlg_game_holder057ca570.h: the object the reference at
 * 0x57ca570 holds and the object its +0x28 leads to (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_HOLDER057CA570_H
#define TLG_GAME_HOLDER057CA570_H

#include "tlg_types.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: an object reached from the pointer at 0x57ca570 (its
 * pointer at +0x28 to the object's pointer) whose base at +0x68 answers an
 * int for a string through its slot 6 (`mov rax, [rdi+0x68]; add rdi,
 * 0x68; call [rax+0x30]`); the slots before it, the first base and the rest
 * of the classes are not traced */
class Head007d8e60
{ /* derived name */
  public:
    virtual ~Head007d8e60();

  private:
    u8 unknown8[0x60];
};

class Table007d8e60
{ /* derived name */
  public:
    virtual void slot0();                 /* derived name */
    virtual void slot1();                 /* derived name */
    virtual void slot2();                 /* derived name */
    virtual void slot3();                 /* derived name */
    virtual void slot4();                 /* derived name */
    virtual void slot5();                 /* derived name */
    virtual int find(const char *string); /* derived name: slot 6 */
};

class Object007d8e60 : public Head007d8e60, public Table007d8e60
{ /* derived name */
};

/* the object the reference at 0x57ca570 holds (one of the root class's,
 * FUN_0021c350's file defines the reference) */
struct Holder057ca570 : Object016b9108 { /* derived name */
    u8 unknown24[0x4];
    Object007d8e60 **object28; /* +0x28 */
};

extern AtomicRef0045c470<Object016b9108> D_57ca570;

#endif
