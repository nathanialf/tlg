/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_component002a45c0.h"
#include "tlg_game_gameobjectext.h"
#include "tlg_game_name.h"
#include "tlg_game_names057d3430.h"
#include "tlg_game_node.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_vector.h"

/* derived names: FUN_003f6c20 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt). Then, in declaration order, 4 names from
 * strings, each registered with Name's destructor (0x1331800), and a list,
 * destroyed by the array destructor the compiler writes for it (0x3f6f60).
 * FUN_003f6830 reads the list and D_57d3478; FUN_004021a0 reads D_57d3474
 * (0x402931); what reads the others is not traced. */

extern const char D_15691f5[16];
extern const char D_1569205[16];
extern const char D_1569215[15];
extern const char D_1569224[15];
extern const char D_1569233[20];
extern const char D_1569247[20];
extern const char D_156925b[11];
extern const char D_1569266[23];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d3478(D_15cb5dd, false);
Name D_57d35a0(D_15cb5e6, false);

static Name D_57d3430[] = {Name(D_15691f5), Name(D_1569205), Name(D_1569215),
                           Name(D_1569224), Name(D_1569233), Name(D_1569247)};

Name D_57d3470(D_156925b, false);
Name D_57d3474(D_1569266, false);

extern Type00503fb0 *D_5939080; /* derived name: the node's type */
extern Type00503fb0 *D_581b510; /* derived name: GameObjectExt's type */

/* derived names: the object FUN_003f6830 fills (its class not traced): a
 * node for each name of the list and an object for each */
struct Object003f6830 { /* derived name */
    u8 unknown0[0x28];
    Ref00503fb0<Object016b85e0> nodes28[6];   /* +0x28 */
    Ref00503fb0<Object016b9108> objects58[6]; /* +0x58 */
};

/* derived names: the node of a place of the list put at a position (called
 * six times by FUN_004021a0, places 0 to 5, 0x4029ed to 0x402a72). Made the
 * first time: a node with bit 1 of its int at +0x24 set, under the world,
 * with a GameObjectExt whose "Type" is the Name at 0x57d3478 and whose
 * "SubType" is the list's name at the place, added under the world's write
 * lock. Then the position, slot 7, the place's object, and bit 0 of the
 * record's "Flags": clear when `enabled`, set (passed over) when not. */
void FUN_003f6830(Object003f6830 *self, unsigned place, const Float4A &position,
                  Object016b9108 *object, int enabled) /* derived name */
{
    if (!self->nodes28[place].get()) {
        self->nodes28[place].set(
            static_cast<Object016b85e0 *>(FUN_00cbc5a0(D_5945a38, D_5939080, Name(), 0)));
        self->nodes28[place].get()->unknown24 |= 2;
        FUN_00c55dd0(self->nodes28[place].get(), D_5938c40->world.get(), 0);
        GameObjectExt *record =
            static_cast<GameObjectExt *>(FUN_00cbc5a0(D_5945a38, D_581b510, Name(), 0));
        record->name = D_57d3478;
        record->name58 = D_57d3430[place];
        Object016b85e0 *node = self->nodes28[place].get();
        WorldWriteLock05938c40 lock;
        node->addChild(record);
    }
    self->nodes28[place].get()->setPosition(position);
    self->nodes28[place].get()->FUN_00c59010();
    self->objects58[place].set(object);
    GameObjectExt *record = FUN_002a45c0(self->nodes28[place].get(), &D_57d3478, 0);
    if (record) {
        if (enabled)
            record->flags5c &= ~1u;
        else
            record->flags5c |= 1;
    }
}

int findListedName(const Name &name, bool *listed) /* derived name */
{
    for (int i = 0; i < 6; ++i) {
        if (D_57d3430[i] == name) {
            *listed = true;
            return i;
        }
    }
    return -1;
}
