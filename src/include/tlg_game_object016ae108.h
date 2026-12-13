/* src/include/tlg_game_object016ae108.h: the class whose vtable is at
 * 0x16ae108 (game region; docs/TARGETS.md), registered "DemoUseObj" (type
 * record 0x58199e8, 0x120 bytes: FUN_007dfc40 at 0x7e446d). derived names
 * throughout. */
#ifndef TLG_GAME_OBJECT016AE108_H
#define TLG_GAME_OBJECT016AE108_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_slots0136efa0.h"

/* derived names: the class whose vtable is at 0x16ae108
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_007f4020, and its destructor FUN_007f41d0), derived from
 * Object016b9108. The destructor (the key function; FUN_007f46b0 the
 * deleting one) has an empty body: its members are released last first,
 * then the base's. */
class Object016ae108 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_007f4020: the vptr, +0x24 to +0x87 cleared
     * but +0x70 (the array's fields first, then three overlapping 32-byte stores), the
     * array's owner index and its lock, then the slots' constructor
     * FUN_0136f080 out of line (0x7f4138 to 0x7f4193) */
    Object016ae108(const Name &name) : Object016b9108(name), isPlayExtraTrack(0) {}

    virtual ~Object016ae108();

  private:
    Name objName;                       /* +0x24: registered */
    Name instanceName;                  /* +0x28: registered */
    Name childName;                     /* +0x2c: registered */
    Name childInstanceName;             /* +0x30: registered */
    Name stateMachineName;              /* +0x34: registered */
    Name breakObjectName;               /* +0x38: registered */
    int isPlayExtraTrack;               /* +0x3c: registered */
    Ref00503fb0<Object016b9108> held40; /* +0x40: registered "Entity" */
    Ref00503fb0<Object016b9108> held48; /* +0x48: registered "InstanceCtx" */
    Ref00503fb0<Object016b9108> held50; /* +0x50: registered "Entity" */
    Ref00503fb0<Object016b9108> held58; /* +0x58: registered "InstanceCtx" */
    Ref00503fb0<Object016b9108> held60; /* +0x60: registered "SceneRoot" */
    Ref00503fb0<Object016b9108> held68; /* +0x68 */
    void *unknown70;                    /* +0x70: not stored by the constructor; not traced */
    Array01343a80<Ref00503fb0<Object016b9108>> objects78; /* +0x78 */
    Slots0136efa0 slots90;                                /* +0x90 */
};

extern Type00503fb0 *D_58199e8;

#endif
