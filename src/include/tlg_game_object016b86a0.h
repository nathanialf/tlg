/* src/include/tlg_game_object016b86a0.h: the class whose vtable is at 0x16b86a0, registered as
 * "ExtraMaterialData" (game region; docs/TARGETS.md). The class name is derived; the type's name
 * and the field names marked registered are the registration's. Its registry, the constructor
 * and the destructor are in func_00c650d0.cpp. */
#ifndef TLG_GAME_OBJECT016B86A0_H
#define TLG_GAME_OBJECT016B86A0_H

#include "tlg_game_object016b9108.h"

/* derived names: the class whose vtable is at 0x16b86a0
 * (config/vtables.derived.base.txt), 0x58 bytes (FUN_00c64bc0's new), made
 * by FUN_00c64bc0 under the creation lock. Its type registers as "ExtraMaterialData"
 * (FUN_00e10cd0 at 0xe432e1: 0x58 bytes, fields +0x2c to +0x54 as named below). Slot 5 is its own empty body
 * (0x1af750); the destructor 0xc64ed0 (the key function, not written)
 * leaves the registry. The fields past the index are not traced: the
 * constructor clears them again under the registry's lock. */
class Object016b86a0 : public Object016b9108 /* derived name */
{
  public:
    Object016b86a0(const Name &name); /* FUN_00c64d20 */
    virtual ~Object016b86a0();
    virtual void slot5(); /* derived name; 0x1af750 */

    /* the colour, the intensity and the words after them back to what the
     * constructor makes */
    void reset() /* derived name */
    {
        blue = 0xff;
        green = 0xff;
        red = 0xff;
        alpha = 0xff;
        intensity = 1.0f;
        backlightRange = 0.0f;
        rampRange = 0.0f;
        rampIntensity = 0.0f;
        albedoRatio = 0.0f;
        scatteringRange = 0.0f;
        backlightIndirectIntensity = 0.0f;
        backlightIndirectRampRange = 0.0f;
    }

  private:
    int index; /* +0x24: the registry's index, -1 when not held */
    /* +0x28: three words FUN_00b997d0 copies out with each held object's
     * colour and the rest (+0x2c and +0x30 registered) */
    float unknown28;
    float fogCanceller; /* +0x2c */
    float saoCanceller; /* +0x30 */
    /* +0x34: "backlightColor", a byte each: FUN_00b997d0 hands red (+0x36), green
     * and blue on as floats, each times the intensity */
    u8 blue;
    u8 green;
    u8 red;
    u8 alpha;
    float intensity;                  /* +0x38 */
    float backlightRange;             /* +0x3c */
    float rampRange;                  /* +0x40 */
    float rampIntensity;              /* +0x44 */
    float albedoRatio;                /* +0x48 */
    float scatteringRange;            /* +0x4c */
    float backlightIndirectIntensity; /* +0x50 */
    float backlightIndirectRampRange; /* +0x54 */
};

#endif
