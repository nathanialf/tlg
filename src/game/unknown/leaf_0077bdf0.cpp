/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ad3b8.h"

/* derived name: the constructor: its base Object00774560 is built from the
 * name passed on (FUN_00774370), the Name at +0xfc starts empty, the base's
 * float at +0x7c is set to 0.2 and the Name to "jt_ProxySamplingA", interned
 * as a copy (`xor ecx, ecx`), as Object016ad6d8's (leaf_00794380.cpp) */
Object016ad3b8::Object016ad3b8(const Name &name) : Object00774560(name)
{
    unknown7c = 0.2f;
    namefc = Name("jt_ProxySamplingA", false);
}

/* derived name: the complete destructor (the class in tlg_game_object016ad3b8.h) */
Object016ad3b8::~Object016ad3b8() {}

/* derived name: slot 14: the body at +0x68 turned by the pose's rotation (the
 * body read once for the product and its store) and moved by the pose's
 * position (the body read again); FUN_0077bac0's body */
void Object016ad3b8::slot14(Pose0077bac0 *pose)
{
    follow(pose);
}
