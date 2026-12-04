/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"

/* derived names: a view (self) of a record (+0xa0) whose parts it copies.
 * The record's +0x48 is of the type D_5821208 points to (the class whose
 * +0x58 FUN_013803d0 also reads: 3 and 4 are special, above 1 is a second
 * kind). Field meanings are not traced; widths and offsets are from the
 * loads and stores. */
extern Type00503fb0 *D_5821208; /* derived name */

class Mode01399ac0 : public Object016b9108 /* derived name */
{
  public:
    static Mode01399ac0 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_5821208) ? static_cast<Mode01399ac0 *>(object) : 0;
    }

    u8 unknown24[0x58 - 0x24];
    int mode58; /* +0x58 */
};

struct Floats01399ac0_6 { /* derived name */
    float value[6];
};

struct Floats01399ac0_3 { /* derived name */
    float value[3];
};

struct Floats01399ac0_2 { /* derived name */
    float value[2];
};

struct PartA01399ac0 { /* derived name: the record's +0x58 */
    u8 unknown0[0x40];
    Floats01399ac0_6 unknown40; /* +0x40 */
};

struct PartB01399ac0 { /* derived name: the record's +0x60 */
    u8 unknown0[0x40];
    Floats01399ac0_3 unknown40; /* +0x40 */
};

struct PartC01399ac0 { /* derived name: the record's +0x40 */
    u8 unknown0[0x4c];
    int unknown4c; /* +0x4c */
    int unknown50; /* +0x50 */
};

struct Values01399ac0 { /* derived name: thirteen values copied one by one */
    int value[11];
    Floats01399ac0_2 value2c; /* +0x2c */
};

struct ItemHead01399ac0 { /* derived name: the item's first 0x40 bytes */
    u8 unknown0[0x40];
};

/* derived name: what the record's +0x68 points to, its values a base at
 * +0x40 (the conversion's null test: `lea rcx, [rax+0x40]; test rax, rax;
 * cmove rcx, rax`) */
struct Item01399ac0 : ItemHead01399ac0, Values01399ac0 {};

struct Record01399ac0 { /* derived name */
    u8 unknown0[0x40];
    PartC01399ac0 *partc; /* +0x40 */
    Object016b9108 *mode; /* +0x48 */
    u8 unknown50[0x58 - 0x50];
    PartA01399ac0 *parta; /* +0x58 */
    PartB01399ac0 *partb; /* +0x60 */
    Item01399ac0 **item;  /* +0x68 */
    int unknown70;        /* +0x70 */
};

struct View01399ac0 { /* derived name */
    u8 unknown0[0x64];
    int unknown64;              /* +0x64 */
    int unknown68;              /* +0x68 */
    Floats01399ac0_6 unknown6c; /* +0x6c */
    Floats01399ac0_3 unknown84; /* +0x84 */
    int unknown90;              /* +0x90 */
    int parts94;                /* +0x94: bit 0 part A copied, bit 1 part B */
    bool unknown98;             /* +0x98 */
    u8 unknown99[0xa0 - 0x99];
    Record01399ac0 *record; /* +0xa0 */
    u8 unknowna8[0xb0 - 0xa8];
    Values01399ac0 values; /* +0xb0 */
};

// NONMATCHING: equal under selnull-01 (round 614E)
// the type test's flag: under the installed compiler the walk flags the match (`mov cl, 1`
// before the loop, `cmovne` to the object); the base flags the walk's end (`mov sil, 1` in
// the loop, `xor` on each match, `cmovne` to null): cookbook 6526. Round 616E's held-out
// test of tools/patches/proposed/llvm-3.7.1-selnull-01: equal under it (scratch e616).
void FUN_01399ac0(View01399ac0 *self) /* derived name */
{
    Record01399ac0 *record = self->record;
    if (!record || !record->unknown70 || !*record->item)
        return;
    Mode01399ac0 *mode = Mode01399ac0::cast(record->mode);
    const bool second = mode->mode58 >= 2;
    self->unknown64 = 18;
    if (second) {
        if (mode->mode58 == 3)
            self->unknown68 = 122;
        else if (mode->mode58 == 4)
            self->unknown68 = 149;
        else
            self->unknown68 = 25;
    } else {
        self->unknown68 = 25;
    }
    PartA01399ac0 *parta = record->parta;
    PartC01399ac0 *partc = record->partc;
    PartB01399ac0 *partb = record->partb;
    self->parts94 = 0;
    if (parta) {
        self->unknown6c = parta->unknown40;
        self->parts94 |= 1;
    }
    if (partb) {
        self->unknown84 = partb->unknown40;
        self->parts94 |= 2;
    }
    if (partc) {
        self->unknown98 = partc->unknown4c == 1;
        self->unknown90 = partc->unknown50;
    }
    const Values01399ac0 *values = *record->item;
    self->values.value[0] = values->value[0];
    self->values.value[1] = values->value[1];
    self->values.value[2] = values->value[2];
    self->values.value[3] = values->value[3];
    self->values.value[4] = values->value[4];
    self->values.value[5] = values->value[5];
    self->values.value[6] = values->value[6];
    self->values.value[7] = values->value[7];
    self->values.value[8] = values->value[8];
    self->values.value[9] = values->value[9];
    self->values.value[10] = values->value[10];
    self->values.value2c = values->value2c;
}
