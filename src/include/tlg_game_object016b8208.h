/* src/include/tlg_game_object016b8208.h: the class whose vtable is at
 * 0x16b8208 (game region; docs/TARGETS.md). Every name here is derived
 * but the registered ones. */
#ifndef TLG_GAME_OBJECT016B8208_H
#define TLG_GAME_OBJECT016B8208_H

#include <stddef.h>

#include "tlg_game_fieldvector.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b82c8.h"
#include "tlg_game_object016b9e98.h"
#include "tlg_math.h"

/* derived names: the class whose vtable is at 0x16b8208
 * (config/vtables.derived.base.txt, stored by its constructor 0xc1e120 and
 * its destructor 0xc1e640), registered as "Camera" (the type D_5938308,
 * 0x510 bytes, the parent "Projector", whose constructor is in line in this
 * class's: its vptr first, 0xc1e13c); the field names in quotes are the
 * registration's. */
class Object016b8208 : public Object016b9e98 /* derived name */
{
  public:
    Object016b8208(const Name &name); /* 0xc1e120 */
    virtual ~Object016b8208();

  private:
    Float4 unknown430; /* +0x430: four ones from the constructor */
    Float4 unknown440; /* +0x440: (0, 0, 0, 1) from the constructor */
    u8 unknown450[0x10];
    FieldVector DOFParams; /* +0x460: "DOFParams" */
    float unknown470;      /* +0x470: 0.2 */
    float unknown474;      /* +0x474: 32 */
    float unknown478;      /* +0x478: 1 */
    float unknown47c;      /* +0x47c */
    float unknown480;      /* +0x480: 0.15 */
    float unknown484;      /* +0x484 */
    float unknown488;      /* +0x488 */
    float unknown48c;      /* +0x48c: 8 */
    float unknown490;      /* +0x490: 2.5 */
    bool unknown494;       /* +0x494 */
    u8 unknown498[0x8];
    float unknown4a0[8];             /* +0x4a0 */
    FieldVector wipeParams;          /* +0x4c0: "wipeParams" */
    FieldVector blackoutParams;      /* +0x4d0: "blackoutParams" */
    FieldVector waterBlackoutParams; /* +0x4e0: "waterBlackoutParams" */
    float distance;                  /* +0x4f0: "distance" */
    int mode;                        /* +0x4f4: "mode" */
    Ref00503fb0<Object016b9108> held4f8;
    Ref00503fb0<Object016b82c8> CascadeSettings; /* +0x500: "CascadeSettings" */
};

static_assert(sizeof(Object016b8208) == 0x510, "Camera's registered size");

#endif
