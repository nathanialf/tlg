/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b93f8.h"
#include "tlg_game_object016d1dc0.h"

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* the constructor (0xcd7ee0): every list empty, room for 0x1000 bodies,
 * 0x800 and 0x1000 more made at once, the heap named "physics", a step of a
 * thirtieth of a second; then the command "physics" added to the game's
 * commands unless there is one */
Object016b93f8::Object016b93f8()
    : unknown8(), unknown268(0), bodies270(0x1000), bodies288(0x800), shapeObjects(0x1000),
      readers{0}, heap(new Object016b8c00("physics")), unknown370(0), block(0), cursor(0), used(0),
      capacity(0), halfOffset(0), step39c(1.0f / 30.0f), unknown3a0(1.0f / 30.0f), unknown3a4(0.0f),
      unknown3a8(1.0f / 30.0f), unknown3ac(0.0f), unknown3b0(3), unknown3b4(0), unknown3b8(0),
      unknown3bc(1)
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!FUN_013a2c70(game->commands, "physics", &found))
        FUN_00c521e0(game->commands, "physics", &D_5946430);
}

/* derived name: the complete destructor: the body is empty; the members
 * are torn down, last first. FUN_00cd8e00, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016b93f8::~Object016b93f8() {}
