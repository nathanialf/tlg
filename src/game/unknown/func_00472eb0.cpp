/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_math.h"

/* derived names: FUN_00472eb0 is this file's static initializer, func_0061a970.cpp's
 * twin in its first part. It builds the vector constants of tlg_game_vector.h into
 * the file's own copies (config/header_statics.base.txt), then a name, two sets of
 * three points (world positions, w 1), a second name and two more sets, in this
 * order; each name registered with Name's destructor (0x1331800). Nothing else in
 * the executable reads the points. */

extern const char D_156c083[14];
extern const char D_156c091[14];

Name D_57d5c60(D_156c083, false);
Float4 D_57d5c80[3] = {
    Float4(78.9863f, 191.601f, -336.83f, 1.0f),
    Float4(79.4072f, 191.69f, -337.448f, 1.0f),
    Float4(79.9261f, 191.24f, -337.133f, 1.0f),
};
Float4 D_57d5cc0[3] = {
    Float4(78.9863f, 193.601f, -336.83f, 1.0f),
    Float4(79.4072f, 193.69f, -337.448f, 1.0f),
    Float4(79.9261f, 189.24f, -337.133f, 1.0f),
};
Name D_57d5cf0(D_156c091, false);
Float4 D_57d5d00[3] = {
    Float4(80.2822f, 166.807f, -339.22f, 1.0f),
    Float4(81.1941f, 166.838f, -338.893f, 1.0f),
    Float4(81.6243f, 166.502f, -338.836f, 1.0f),
};
Float4 D_57d5d40[3] = {
    Float4(80.2822f, 164.807f, -339.22f, 1.0f),
    Float4(81.1941f, 168.838f, -338.893f, 1.0f),
    Float4(83.6243f, 166.502f, -338.836f, 1.0f),
};
