/* src/include/tlg_game_object016a7758.h: the class whose vtable is at 0x16a7758 (game region;
 * docs/TARGETS.md). The fields' names are the registration's; the others
 * are derived. */
#ifndef TLG_GAME_OBJECT016A7758_H
#define TLG_GAME_OBJECT016A7758_H

#include "tlg_game_object016b9108.h"
#include "tlg_simd.h"

/* derived names: the class whose vtable is at 0x16a7758
 * (config/vtables.derived.base.txt, stored by FUN_00206b60), derived from
 * Object016b9108: its slots 2 to 4 are the base's. Registered
 * "FadeController" (0x70 bytes, regs FUN_001bd010 0x1c73dc): a value and a
 * colour each for the camera, the spell and the system (the colours four
 * floats in one register, their zero stores 16-byte vector stores), and
 * flags. */
class Object016a7758 : public Object016b9108 /* derived name */
{
  public:
    /* inlined in the creator FUN_00206b60: the vptr, the flags zero, then
     * each value 1.0 and its colour zero, the camera's, the spell's and the
     * system's, no store merged with another (0x206c7f to 0x206cae) */
    Object016a7758(const Name &name) : Object016b9108(name), flags(0)
    {
        CameraValue = 1.0f;
        CameraColor = _mm_setzero_ps();
        SpellValue = 1.0f;
        SpellColor = _mm_setzero_ps();
        SystemValue = 1.0f;
        SystemColor = _mm_setzero_ps();
    }

    virtual ~Object016a7758();

    /* the system's fade cleared: the start's last store (0x1db879) */
    void clearSystemValue() /* derived name */
    {
        SystemValue = 0.0f;
    }

  private:
    float CameraValue; /* +0x24: registered */
    float SpellValue;  /* +0x28: registered */
    float SystemValue; /* +0x2c: registered */
    Vec4 CameraColor;  /* +0x30: registered */
    Vec4 SpellColor;   /* +0x40: registered */
    Vec4 SystemColor;  /* +0x50: registered */
    unsigned flags;    /* +0x60: registered */
    u8 unknown64[0xc]; /* not traced */
};

#endif
