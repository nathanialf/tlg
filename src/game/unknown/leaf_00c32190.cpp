/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013b3a80.h"

/* derived names: the game's parts are not made yet: every pointer null, the
 * object at +0xe8 let go, the input cleared whole, a view of 800
 * by 600, the rates at +0x1b0 to +0x1b8 one, the longest step a twentieth of
 * a second, the mode kept at +0xf38 */
Object00c324b0::Object00c324b0(int mode)
{
    fileSystem = 0;
    game = 0;
    unknown38 = 0;
    functions = 0;
    unknown48 = 0;
    tasks = 0;
    memset(views, 0, sizeof(views));
    memset(printers, 0, sizeof(printers));
    memset(unknown78, 0, sizeof(unknown78));
    current = 0;
    unknown8c = 0;
    unknown90 = 0;
    unknowna8 = 0;
    queue = 0;
    unknownb8 = 0;
    holderc0 = 0;
    unknownc8 = 0;
    links = 0;
    emitters = 0;
    objects = 0;
    sound = 0;
    snoopers = 0;
    unknowne8.clear();
    modules = 0;
    memset(&input, 0, sizeof(input));
    memset(viewports, 0, sizeof(viewports));
    viewportCount = 0;
    width = 800;
    height = 600;
    unknown1e0 = 0;
    unknown1e4 = 1;
    unknown1e8 = 0;
    unknown1b0 = 1.0f;
    unknown1b4 = 1.0f;
    unknown1b8 = 1.0f;
    unknown1bc = 0;
    paused = 0;
    unknown1c4 = 0;
    unknown1f0 = 0;
    unknown1f4 = 0;
    unknown1f8 = 0;
    unknown1fc = 0;
    unknown204 = 1;
    unknown200 = 0;
    unknown208 = 0;
    unknown20c = 0;
    unknown210 = 0;
    unknown15c = 0;
    longestStep = 0.05f;
    unknown18c = 0.0f;
    edt = 0.0f;
    unknown198 = 0.0f;
    unknown19c = 0.0f;
    unknown1a0 = 0.0f;
    unknown1a4 = 0.0f;
    unknown1a8 = 0;
    unknown1c8[0] = 0;
    unknown1c8[1] = 0;
    unknown1c8[2] = 0;
    unknown1c8[3] = 0;
    unknownf38 = mode;
    unknownf3c = 0;
    unknownf40 = 0;
    unknownf50 = 0;
    chunks = 0;
    unknownf60 = 0;
    trophies = 0;
    unknownf70 = 0;
    unknownf80 = 0;
    unknownf84 = 0;
    unknownf88 = 0;
}

/* derived name: the base's destructor (0xc324b0): the empty body, then the
 * members from the last: the names, the objects held, the array's block */
Object00c324b0::~Object00c324b0() {}
