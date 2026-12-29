/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ac7c8.h"
#include "tlg_game_object016ace40.h"

/* derived name: the constructor (tlg_game_object016ace40.h): its base
 * Object00774560 is built from the name passed on (FUN_00774370), the Name
 * and the two links start empty (16 bytes at +0x130 cleared before the 20 at
 * +0xfc); then the body: the base's float at +0x7c set to 0.2, the Name set
 * to "jt_ProxySamplingA" (the string at 0x1595794, its length 17 passed, not
 * added), and each link reset, the one at +0x100 first. Object016ad930's
 * constructor FUN_0079ab40 (leaf_0079adb0.cpp) is the same, instruction for
 * instruction. */
Object016ace40::Object016ace40(const Name &name) : Object00774560(name)
{
    unknown7c = 0.2f;
    namefc = Name("jt_ProxySamplingA", false);
    link100.reset();
    link130.reset();
}

/* derived name: the complete destructor: the body is empty; the members are released, last first, then the base's
 * destructor FUN_00774560 runs as a tail call. FUN_007762a0, slot 1, is
 * the deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016ace40::~Object016ace40() {}

/* derived name: slot 14: when slot 22 allows it, the body at +0x68 turned
 * and moved by the pose as Object016ad2f0's slot 14 does (FUN_0077bac0),
 * then the point at +0x120 set: the pose's point at +0xe0 moved by the
 * body's position and by the point at +0x150 turned by the product of the
 * pose's rotation at +0xd0 and the body's (that point's w the pose's) */
void Object016ace40::slot14(Pose0077bac0 *pose)
{
    if (slot22()) {
        follow(pose);
        Quaternion turn;
        FUN_013439c0(&turn.xyzw, &pose->rotationd0.xyzw, &unknown68->rotDelta.xyzw);
        link100.unknown20 = pose->pointe0 + Vector0077bac0(unknown68->posDelta) +
                            Vector0077bac0(turnedPoint(link130.unknown20, turn.xyzw));
    }
}

/* derived name: slot 17: the int at +0x160 handed to the body's tracker at
 * +0x50e0 (the body read once), which is cleared when the held object at
 * +0x108 has a zero at +0x58; the argument is not read */
void Object016ace40::slot17(Pose0077bac0 *)
{
    TrackerA00777cb0 &tracker = unknown68->trackerA;
    tracker.unknown30 = unknown160;
    if (link100.held8.get() && link100.held8.get()->unknown58 == 0)
        tracker.reset();
}
