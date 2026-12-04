/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_object016b9108.h"

/* derived names: the script C function "SoldierMission_StartInterest"
 * (FUN_002212a0's registration, lea at 0x223312): reads its first argument as an object
 * through FUN_00c8c290 (as leaf_0046bc50.cpp's), taken when it is of the type
 * D_57d4a68 points to (leaf_00ad11a0.cpp's component), the second likewise,
 * taken when it is of the type D_5939080 points to (a node) with bit 0 of
 * its +0x24 set, and the third as a boolean (3 when true, else 4). With
 * both, the component's +0x30 set and a record for the key at 0x57cb0d8 in
 * the node (FUN_002a45c0) whose kind has a value in the table at 0x57d6b00
 * (leaf_004afdb0.cpp's), the component's object at +0xd68 and the node (or,
 * for the values 2 to 7, the object at +0x28 of the game's record at
 * +0x10, when its +0x30 is set) are handed to FUN_00ad7ec0 with the 3 or
 * 4. Pushes whether they were and returns 1. The C function's own name is
 * unknown. */
/* the component: its +0x30 and the object at +0xd68 */
class Component0046b9f0 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    int unknown30; /* +0x30 */
    u8 unknown34[0xd34];
    Object016b9108 *unknownd68; /* +0xd68 */
};

/* the node: bit 0 of its +0x24 */
class Node0046b9f0 : public Object016b9108 /* derived name */
{
  public:
    int unknown24; /* +0x24 */
};

struct Record002a45c0 { /* derived name */
    u8 unknown0[0x58];
    int kind; /* +0x58 */
};

/* the record at +0x10 of the record at +0x900 of the record at +0x38 of
 * the object at 0x57c9390 */
struct Record057c9390_38_900_10 { /* derived name */
    u8 unknown0[0x28];
    Object016b9108 *unknown28; /* +0x28 */
    int unknown30;             /* +0x30 */
};

struct Record057c9390_38_900 { /* derived name */
    u8 unknown0[0x10];
    Record057c9390_38_900_10 *unknown10; /* +0x10 */
};

struct Record057c9390_38 { /* derived name */
    u8 unknown0[0x900];
    Record057c9390_38_900 *unknown900; /* +0x900 */
};

struct Record057c9390 { /* derived name */
    u8 unknown0[0x38];
    Record057c9390_38 *unknown38; /* +0x38 */
};

/* derived names: the table at 0x57d6b00 of a value for each kind, ended by
 * kind 0 (leaf_004afdb0.cpp's) */
struct KindValue004afdb0 /* derived name */
{
    int value;
    int kind;
};

extern KindValue004afdb0 D_57d6b00[];
extern Record057c9390 *D_57c9390;
extern Type00503fb0 *D_57d4a68; /* derived name: the component's type */
extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern const Name D_57cb0d8;    /* derived name: the key of the node's record */

Record002a45c0 *FUN_002a45c0(Node0046b9f0 *node, const Name *key, int unknown2); /* derived name */
void FUN_00ad7ec0(const Object016b9108 *from, const Object016b9108 *to,
                  int value); /* derived name */

/* derived name: the object an argument of the frame holds, read through
 * FUN_00c8c290 (the reader and the object slots reused by the next read,
 * cookbook 3081) */
static inline Object016b9108 *objectArgument(lua_State *state, int argument)
{
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state, argument);
    FUN_00c8c290(&reader, &object);
    return object;
}

/* derived name: the table's value for a kind, -1 for a kind it lacks */
static inline int valueOfKind(int kind)
{
    for (const KindValue004afdb0 *entry = D_57d6b00; entry->kind != 0; ++entry)
        if (entry->kind == kind)
            return entry->value;
    return -1;
}

int FUN_0046b9f0(lua_State *state) /* derived name */
{
    Object016b9108 *object = objectArgument(state, 0);
    Component0046b9f0 *component =
        object && object->isKindOf(D_57d4a68) ? static_cast<Component0046b9f0 *>(object) : 0;
    Object016b9108 *second = objectArgument(state, 1);
    Node0046b9f0 *node = static_cast<Node0046b9f0 *>(second);
    if (!node || !node->isKindOf(D_5939080) || !(node->unknown24 & 1))
        node = 0;
    const int mode = toBoolean(state, 3) ? 3 : 4;
    bool done = false;
    if (component && node && component->unknown30) {
        if (Record002a45c0 *record = FUN_002a45c0(node, &D_57cb0d8, 1)) {
            const int value = valueOfKind(record->kind);
            if (value >= 0) {
                Object016b9108 *to = node;
                if (value >= 2 && value <= 7) {
                    Record057c9390_38_900_10 *game = D_57c9390->unknown38->unknown900->unknown10;
                    to = game && game->unknown30 ? game->unknown28 : 0;
                }
                if (to) {
                    FUN_00ad7ec0(component->unknownd68, to, mode);
                    done = true;
                }
            }
        }
    }
    pushBoolean(state, done);
    return 1;
}
