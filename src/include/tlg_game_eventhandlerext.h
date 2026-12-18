/* src/include/tlg_game_eventhandlerext.h: the classes whose types register
 * as "EventHandlerExt" and "ActionHandler" (game region; docs/TARGETS.md).
 * The class and field names in quotes are the registrations' strings
 * (FUN_00e10cd0: 0xe25d32 and 0xe25186); every other name here is
 * derived. */
#ifndef TLG_GAME_EVENTHANDLEREXT_H
#define TLG_GAME_EVENTHANDLEREXT_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* "ActionHandler": 0x50 bytes, its parent the root's name at 0x5949950;
 * fields "event" +0x24, "sender" +0x28, "action" +0x2c, "command" +0x30,
 * "value" +0x34 and "continue" +0x38, their widths not read. FUN_00430630
 * makes one (the type at 0x59394c0) and hands a reference to it to its
 * component's FUN_01350c60 (0x4307dc) */
class ActionHandler : public Object016b9108
{
  public:
    u8 unknown24[0x2c];
};

/* "EventHandlerExt": 0x78 bytes, a component (parent EntityExt); fields
 * "ActionHandler" +0x50 (the locked array of references below),
 * "processTiming" +0x68, "maxEvents" +0x6c and "isFlushWhenDisconnected"
 * +0x70, the last three not read */
class EventHandlerExt : public Object01343880
{
  public:
    /* the handler appended under the array's lock, and bit 1 of the flags
     * set before the lock is given back (FUN_01350c60; called by
     * FUN_00430630, FUN_002256f0 and FUN_00481170) */
    void FUN_01350c60(const Ref00503fb0<ActionHandler> &handler);

    u8 unknown38[0x18];
    /* +0x50: "ActionHandler" */
    Array01343a80<Ref00503fb0<ActionHandler>> actionHandlers; /* derived name */
    u8 unknown68[0x10];
};

#endif
