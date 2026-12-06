/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b85e0.h"

/* derived names: how many references the table below holds
 * (leaf_0094ca00.cpp) */
extern unsigned D_5821080;

/* derived names: the object whose table of counted references is at +0x28
 * (leaf_0094ca00.cpp's) */
struct Table0094ca00 { /* derived name */
    u8 unknown0[0x28];
    Array05943280<AtomicRef0045c470<Object016b9108>> items28; /* +0x28 */
};

/* derived names: the object at +0xa8 of the one the pointer at 0x57c9390
 * holds (leaf_013413a0.cpp), that table's owner: the target at +0x88
 * handed to FUN_01367fa0 and a float at +0xa1d4 */
struct Member057c9390_a8 : Table0094ca00 { /* derived name */
    u8 unknown40[0x48];
    Object016b9108 *unknown88; /* +0x88 */
    u8 unknown90[0xa144];
    float unknowna1d4; /* +0xa1d4: 1/6 when mode 1 starts */
};

/* derived names: a node of the table: slots 10 and 24 its own, flags at
 * +0x274, +0x27c and +0x280, an int at +0x48c */
class Element0094d230 : public Object016b85e0 /* derived name */
{
  public:
    virtual void slot10();       /* derived name */
    virtual void slot11();       /* derived name; not traced */
    virtual void slot12();       /* derived name; not traced */
    virtual void slot13();       /* derived name; not traced */
    virtual void slot14();       /* derived name; not traced */
    virtual void slot15();       /* derived name; not traced */
    virtual void slot16();       /* derived name; not traced */
    virtual void slot17();       /* derived name; not traced */
    virtual void slot18();       /* derived name; not traced */
    virtual void slot19();       /* derived name; not traced */
    virtual void slot20();       /* derived name; not traced */
    virtual void slot21();       /* derived name; not traced */
    virtual void slot22();       /* derived name; not traced */
    virtual void slot23();       /* derived name; not traced */
    virtual void slot24(int on); /* derived name */

    u8 unknown238[0x3c];
    u32 flags274; /* +0x274: bits 0 and 29 */
    u8 unknown278[0x4];
    u32 flags27c; /* +0x27c: bit 3 */
    u32 flags280; /* +0x280: bit 0 */
    u8 unknown284[0x208];
    int unknown48c; /* +0x48c */
};

void FUN_0094ca00(Table0094ca00 *self);     /* derived name */
void FUN_0094cc40(Member057c9390_a8 *self); /* derived name; not traced */
void FUN_01367fa0(Object016b9108 *target);  /* derived name */

extern float D_16dcd64; /* derived name */
extern float D_16dcd68; /* derived name (leaf_00948bf0.cpp) */

/* derived names: slot 6 of the vtable at 0x16c6cd0 through FUN_013413a0:
 * nothing unless `phase` is 0; then mode 1 calls slot 10 of each node of
 * the table (last first) with bit 3 of +0x27c and bit 29 of +0x274 set,
 * drains the target at +0x88 and sets +0xa1d4 to 1/6; mode 0 calls slot 24
 * with 1 of each with bits 0 and 29 of +0x274 set, clears its +0x48c and,
 * when bit 0 of its +0x280 is set, marks it (0x80 at +0x24) and empties its
 * reference, then closes up the table (FUN_0094ca00), calls FUN_0094cc40
 * and sets the floats at 0x16dcd64 and 0x16dcd68 to 1. Returns 1. */
int FUN_0094d230(Member057c9390_a8 *self, int mode, int phase) /* derived name */
{
    if (phase == 0) {
        if (mode == 0) {
            for (unsigned i = D_5821080; i > 0; --i) {
                Element0094d230 *element = static_cast<Element0094d230 *>(
                    static_cast<Object016b85e0 *>(self->items28.at(i - 1).get()));
                if (element && (element->flags274 & 0x20000001) == 0x20000001) {
                    element->slot24(1);
                    if (element->flags280 & 1) {
                        element->unknown24 |= 0x80;
                        element->unknown48c = 0;
                        self->items28.at(i - 1).clear();
                    } else {
                        element->unknown48c = 0;
                    }
                }
            }
            FUN_0094ca00(self);
            FUN_0094cc40(self);
            D_16dcd64 = 1.0f;
            D_16dcd68 = 1.0f;
        } else if (mode == 1) {
            for (unsigned i = D_5821080; i > 0; --i) {
                Element0094d230 *element = static_cast<Element0094d230 *>(
                    static_cast<Object016b85e0 *>(self->items28.at(i - 1).get()));
                if (element && (element->flags27c & 8) && (element->flags274 & 0x20000000))
                    element->slot10();
            }
            FUN_01367fa0(self->unknown88);
            self->unknowna1d4 = 1.0f / 6.0f;
        }
    }
    return 1;
}
