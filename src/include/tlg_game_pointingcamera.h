/* src/include/tlg_game_pointingcamera.h: PointingCamera (game region;
 * docs/TARGETS.md). */
#ifndef TLG_GAME_POINTINGCAMERA_H
#define TLG_GAME_POINTINGCAMERA_H

#include "tlg_math.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object016c7d08.h"
#include "tlg_game_object016cb428.h"
#include "tlg_game_object016cb5f0.h"

/* PointingCamera (the class's name from its messages
 * "PointingCamera(%s)::Init" and "PointingCamera(%s)::Term"; derived names
 * otherwise), its vtable at 0x16ac538 (config/vtables.derived.base.txt),
 * 0xb00 bytes (`mov edi, 0xb00` before operator new in its creator
 * FUN_006908d0). Its constructor FUN_00690a30 (func_0069b090.cpp, the unit
 * whose VECTOR_W it reads) builds Object016c7d08 with index 3, then the
 * members in their order (the objects of the family of Object016cb3e8 in
 * line, the three at +0x530 by their constructor), and calls slot 5, Init
 * (FUN_006910d0, leaf_006910d0.cpp, with the destructors). The other fields
 * are not traced. The name at +0xc is the root class's, through
 * Object016c7d08 (tlg_game_object016c7d08.h). */
class PointingCamera : public Object016c7d08
{
  public:
    PointingCamera(const Name &name); /* 0x690a30 */
    virtual ~PointingCamera();
    virtual void Init(); /* slot 5: FUN_006910d0 */

    AtomicRef0045c470<Object016b9108> held60; /* +0x60 */
    u8 unknown68[0x8];
    Ref00503fb0<Object016b9108> held70; /* +0x70 */
    Ref00503fb0<Object016b9108> held78; /* +0x78 */
    Ref00503fb0<Object016b9108> held80; /* +0x80 */
    u8 unknown88[0x8];
    Object016cb3e8 object90;             /* +0x90 */
    Object016cb448 object110;            /* +0x110 */
    Object016cb5f0 object190;            /* +0x190 */
    int unknown350;                      /* +0x350 */
    Ref00503fb0<Object016b9108> held358; /* +0x358 */
    Object016cb448 object360;            /* +0x360 */
    Object016cb3e8 object3e0;            /* +0x3e0 */
    Object016cb3e8 object460;            /* +0x460 */
    Float4A unknown4e0;                  /* +0x4e0 */
    Float4A unknown4f0;                  /* +0x4f0 */
    Float4A unknown500;                  /* +0x500 */
    u64 unknown510;                      /* +0x510 */
    u8 unknown518[0x18];
    Object016cb358 members530[3]; /* +0x530 */
};

#endif
