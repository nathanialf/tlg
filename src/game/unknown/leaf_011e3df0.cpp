/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_holder006dda90.h"
#include "tlg_game_name.h"

/* derived names: the state read at +0x258 of the owner; only its word at
 * +0x1e8 is traced */
struct State011e3df0 { /* derived name */
    u8 unknown0[0x1e8];
    int unknown1e8; /* +0x1e8 */
};

/* derived names: the record read at +0x260 of the owner, its words compared
 * one by one; the rest is not traced */
struct Record011e3df0 { /* derived name */
    u8 unknown0[0x4];
    int kind; /* +0x4 */
    u8 unknown8[0x4];
    int unknownC; /* +0xc */
    u8 unknown10[0x4];
    int unknown14; /* +0x14 */
    u8 unknown18[0x14];
    int unknown2c; /* +0x2c */
    u8 unknown30[0x18];
    int unknown48; /* +0x48 */
    u8 unknown4c[0x724];
    int unknown770; /* +0x770 */
    u8 unknown774[0x36c4];
    int unknown3e38; /* +0x3e38 */
};

/* derived names: the object at +0x60 of the owner, whose holders at +0x198
 * are indexed signed (`movsxd rbx, ebx` at 0x11e3f77) */
struct Group011e3df0 { /* derived name */
    u8 unknown0[0x198];
    Array05943280<Holder006dda90 *> holders; /* +0x198 */
};

/* derived names: the owner at +0x8 of the class below */
struct Owner011e3df0 { /* derived name */
    u8 unknown0[0x60];
    Group011e3df0 *group; /* +0x60 */
    u8 unknown68[0x1f0];
    State011e3df0 *state;   /* +0x258 */
    Record011e3df0 *record; /* +0x260 */
};

class Object011e3df0 /* derived name */
{
  public:
    int FUN_011e3df0();

  private:
    u8 unknown0[0x8];
    Owner011e3df0 *owner; /* +0x8 */
    u8 unknown10[0xb0];
    int unknownC0; /* +0xc0 */
    u8 unknownC4[0x14];
    int unknownD8; /* +0xd8 */
};

/* derived name: FUN_011e3df0 (called twice by FUN_011d38f0, the result
 * tested `test eax, eax`): a flag worked out from the owner's state and
 * record, then cleared where any holder of the owner's group carries the name
 * "DISABLE_TAIL_SUPPORT" (made once: its guard at 0x5ad7150, the name at
 * 0x5ad7158), the holders' names gathered into a local array first */
int Object011e3df0::FUN_011e3df0()
{
    Record011e3df0 *record = owner->record;
    int enabled = owner->state->unknown1e8 == 0;
    if (unknownC0 == 1)
        enabled = 0;
    if (record->unknown48 != 0)
        enabled = 0;
    if (unknownD8 == 1)
        enabled = 0;
    if (record->unknown3e38 == 3)
        enabled = 0;
    if (record->unknown14 == 2 || (record->kind >= 5 && record->kind <= 7) || record->kind == 18 ||
        record->kind == 21 || (record->kind >= 30 && record->kind <= 34) || record->unknown2c != 0)
        enabled = 0;
    if (record->unknown770 == 1 && record->unknownC == 6)
        enabled = 0;
    if (!enabled)
        return 0;

    static Name D_5ad7158("DISABLE_TAIL_SUPPORT");
    Array01343a80<Name> names;
    Group011e3df0 *group = owner->group;
    const unsigned count = group->holders.size();
    for (unsigned i = 0; i < count; ++i)
        names.append(group->holders.at(i)->names);
    if (names.contains(D_5ad7158))
        enabled = 0;
    return enabled;
}
