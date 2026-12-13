/* src/include/tlg_game_object016b8040.h: the class whose vtable is at 0x16b8040
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT016B8040_H
#define TLG_GAME_OBJECT016B8040_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

struct ModuleHandle00cb57e0; /* tlg_game_module00cb57e0.h */
class Object016b8040;

/* derived names: what the function "BhvModuleInitialize" of the module
 * named by Object016b8040's name at +0x28 makes, held by that object at
 * +0x50: slot 5 is called with Object016b8040's slot 5 argument (0xc1ac61),
 * slot 7 gives the name of the module it is in use for (compared with the
 * holder's name, 0xc1a111); its +0x28 is the holder (0xc1a239). Registered
 * "BhvModuleImplementation" (0x30 bytes, parent BhvNode), the parent of the
 * behaviours the creators make (FUN_00f1ac10: the int at +0x24 and the
 * holder at +0x28 cleared before the vptr store, 0xf1ad28 and 0xf1ad30) */
class Behavior00c1a0c0 : public Base016b4560 /* derived name */
{
  public:
    Behavior00c1a0c0(const Name &name) : Base016b4560(name), owner28(0) {}

    virtual void slot6();             /* derived name; not traced */
    virtual const char *moduleName(); /* derived name: slot 7 */

    Object016b8040 *owner28; /* +0x28 */
};

/* derived names: the class whose vtable is at 0x16b8040
 * (config/vtables.derived.base.txt, stored by its creator FUN_00c19f10 and
 * its destructor FUN_00c1a5e0), 0x58 bytes (`mov edi, 0x58` before operator
 * new in the creator, which clears the fields from +0x24). Its destructor
 * is its key function (leaf_00c1a5e0.cpp): the deleting one FUN_00c1ac20
 * calls it. Slot 5 is FUN_00c1ac40 (leaf_00c1ac40.cpp: FUN_00c1a0c0, then
 * slot 5 of the object at +0x50), slot 6 FUN_00c1b350. */
class Object016b8040 : public Base016b4560 /* derived name */
{
  public:
    /* inlined in the creator FUN_00c19f10: the kind zero, the vptr, then
     * the names and the array's block in one 16-byte store at +0x28, the
     * array's owner and lock, the module and the behaviour in one at +0x48
     * (0xc1a028 to 0xc1a078) */
    Object016b8040(const Name &name) : Base016b4560(name), module48(0) {}

    virtual ~Object016b8040();
    virtual void slot5(Context016b4560 *context); /* derived name; FUN_00c1ac40 */
    virtual void slot6();                         /* derived name; FUN_00c1b350, not traced */

    /* FUN_00c1a0c0 (leaf_00c1a0c0.cpp): the behaviour of the module the
     * name at +0x28 names opened and made, or the old one closed first
     * when its module's name differs; called by slot 5 and FUN_00c1a0b0 */
    void openBehavior(); /* derived name */

  private:
    Name unknown28; /* +0x28 */
    Name unknown2c; /* +0x2c */
    /* +0x30: an array of references with its lock (the word at +0x44),
     * emptied by the destructor with its block kept, then torn down (`lea
     * r12, [rcx+0x30]`, `call 0x134f620`) */
    Array01343a80<Ref00503fb0<Object016b9108>> array30;
    ModuleHandle00cb57e0 *module48;           /* +0x48 */
    Ref00503fb0<Behavior00c1a0c0> behavior50; /* +0x50 */
};

/* derived name: the type registered "BhvModule" (0x58 bytes, parent BhvNode),
 * left for the root's constructor by the creator (`mov rax, [0x5937ff0]` at
 * 0xc19f21) */
extern Type00503fb0 *D_5937ff0;

#endif
