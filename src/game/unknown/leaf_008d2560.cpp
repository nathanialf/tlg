/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"
#include "tlg_game_object05945a38.h"

int FUN_008e4cd0();  /* derived name */
void FUN_008eb740(); /* derived name */

extern Type00503fb0 *D_59459e8; /* derived name: the type of Object0135f9e0 */

/* FUN_008d19c0: the constructor: the base's (colour 0xff00ced1, group 7, id
 * 0x9d), the members empty; the object made the one the pointer at
 * 0x581f4b8 holds; the music's object made and its script functions
 * registered (FUN_008e4cd0); room for 64 lists and 1,024 impulses; the
 * search cache's object; then the three chain hanger gates, the condor's,
 * the player's and the command's, each closed */
Object016b02e0::Object016b02e0(const Name &name) : Object016c81c0(name, 0xff00ced1, 7, 0x9d)
{
    reference98.clear();
    impulse = 0;
    D_581f4b8 = this;
    reference148.clear();
    reference150.clear();
    reference158.clear();
    blendTime = 0.0f;
    blendElapsed = 0.0f;
    object1c8 = new Object016b0448;
    FUN_008e4cd0();
    object1c8->unknown8 = this;
    current = 0;
    previous = 1;
    handedOut.resizeOwned(64);
    entriesb0.setSizeZeroed(1024);
    reference1f0.set(static_cast<Object0135f9e0 *>(
        D_5945a38->object(Name("__SearchObjectCache", false), D_59459e8)));
    for (int i = 0; i < 3; ++i) {
        ChainHangerGate008d69a0 &gate = gates[i];
        switch (i) {
        case 0:
            gate.name = Name("Condor");
            gate.unknown4 = 0.7f;
            gate.unknown8 = 4.2f;
            gate.unknownc = 0.3f;
            break;
        case 1:
            gate.name = Name("Player");
            gate.unknown4 = 12.0f;
            gate.unknown8 = 10.0f;
            gate.unknownc = 0.5f;
            break;
        case 2:
            gate.name = Name("Command");
            gate.unknown4 = 12.0f;
            gate.unknown8 = 10.0f;
            gate.unknownc = 0.5f;
            break;
        }
        gate.ratioFactor = 0.0f;
        gate.ratioTarget = 0.0f;
        gate.ratio = 0.0f;
    }
}

/* FUN_008d2560, the complete destructor (tlg_game_object016b02e0.h): the
 * reference at +0x1f0 emptied by compare-and-swap; the object at +0x1c8,
 * when there is one, deleted after FUN_008eb740 and the pointer cleared;
 * the pointer to the one object at 0x581f4b8 cleared; then the members
 * released, last first, and Object016c81c0's destructor (0xd687e0).
 * FUN_008d31c0, slot 1, is the deleting one. */
Object016b02e0::~Object016b02e0()
{
    reference1f0.clear();
    if (object1c8) {
        FUN_008eb740();
        delete object1c8;
        object1c8 = 0;
    }
    D_581f4b8 = 0;
}
