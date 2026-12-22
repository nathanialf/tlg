/* src/include/tlg_game_object016b2d48.h: the class whose vtable is at
 * 0x16b2d48 (game region; docs/TARGETS.md), registered "Ai2InterestObject"
 * (type record 0x582a300, 0xd0 bytes: FUN_00a9af80 at 0xa9e818). derived
 * names throughout. */
#ifndef TLG_GAME_OBJECT016B2D48_H
#define TLG_GAME_OBJECT016B2D48_H

#include "tlg_types.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_vector.h"

/* derived names: the class whose vtable is at 0x16b2d48
 * (config/vtables.derived.base.txt, stored by its constructor, inlined in
 * FUN_00a9adc0, and its destructor FUN_00a9e9c0), derived from
 * Object016b9108: its slots 2 to 4 are the base's. The destructor releases
 * the counted references at +0x98, +0x30, +0x28 and the Names at +0x74,
 * +0x44, +0x40, +0x3c, +0x38. */
class Object016b2d48 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00a9adc0 (in func_00a9f950.cpp, for the
     * including unit's VECTOR_W at 0x582a310 it copies): the vptr, the
     * references and the names cleared, the position zero (one 16-byte store,
     * before the +0x28 run: 0xa9aef3), the rotation the
     * unit's VECTOR_W lane by lane, the levels and the times zero, the debug
     * levels -1 (0xa9aee9 to 0xa9af3e; +0x48, +0x94 and the tail are not
     * stored) */
    Object016b2d48(const Name &name)
        : Object016b9108(name), pos(),
          rotation(Float4Data(reinterpret_cast<const Float4Data &>(VECTOR_W))), distance(0.0f),
          level(0.0f), baseLevel(0.0f), eventLevel(0.0f), distanceLevel(0.0f), inflateLevel(0.0f),
          levelState(0), stateElapsedTime(0.0f), gazeLevel(0.0f), gazeEventLevel(0.0f),
          gazeInflateLevel(0.0f), recognitionFlags(0), recognitionCauseFlags(0),
          unsenseElapsedTime(0.0f), lostStateElapsedTime(0.0f), requestRemove(0), debugLevel(-1.0f),
          debugGazeLevel(-1.0f)
    {
    }

    virtual ~Object016b2d48();

  private:
    u8 unknown24[0x4];
    Ref00503fb0<Object016b9108> held28; /* +0x28: registered "Entity" */
    Ref00503fb0<Object016b9108> held30; /* +0x30: registered "GameObjectExt" */
    Name sensorEntityName;              /* +0x38: registered */
    Name gameObjectName;                /* +0x3c: registered */
    Name type;                          /* +0x40: registered */
    Name instEntityName;                /* +0x44: registered */
    u8 unknown48[0x8];
    Float4Data pos;         /* +0x50: registered; value-initialised (a memset of its own) */
    Float4 rotation;        /* +0x60: registered */
    float distance;         /* +0x70: registered */
    Name levelParam;        /* +0x74: registered */
    float level;            /* +0x78: registered */
    float baseLevel;        /* +0x7c: registered */
    float eventLevel;       /* +0x80: registered */
    float distanceLevel;    /* +0x84: registered */
    float inflateLevel;     /* +0x88: registered */
    int levelState;         /* +0x8c: registered */
    float stateElapsedTime; /* +0x90: registered */
    u8 unknown94[0x4];
    Ref00503fb0<Object016b9108> held98; /* +0x98: registered "Ai2InstabilityEvaluator" */
    float gazeLevel;                    /* +0xa0: registered */
    float gazeEventLevel;               /* +0xa4: registered */
    float gazeInflateLevel;             /* +0xa8: registered */
    u32 recognitionFlags;               /* +0xac: registered */
    u32 recognitionCauseFlags;          /* +0xb0: registered */
    float unsenseElapsedTime;           /* +0xb4: registered */
    float lostStateElapsedTime;         /* +0xb8: registered */
    int requestRemove;                  /* +0xbc: registered */
    float debugLevel;                   /* +0xc0: registered */
    float debugGazeLevel;               /* +0xc4: registered */
    u8 unknownC8[0x8];
};

extern Type00503fb0 *D_582a300;

#endif
