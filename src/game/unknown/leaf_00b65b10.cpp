/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node0139c910.h"

/* derived names: the last group number handed out; read and written by
 * direct address here */
static int D_58352e0;

/* derived name: the three animations of each kind of sprite. The base
 * reaches it with a `lea` (0xb66cc9): it is this file's own (D17), twelve
 * records to be generated (D18: `D_14f0eb0 AnimationSet00b659c0 12
 * src/include/tlg_game_sprite00b659c0.h` in config/data_schema.base.txt and
 * its row in config/data.base.txt, then `static const` over
 * gen/D_14f0eb0.inc; equal single-unit that way apart from the residual of
 * FUN_00b66bf0). Declared only while the function is a draft, so no data
 * row rides on it. */
extern const AnimationSet00b659c0 D_14f0eb0[12];

/* derived names: two floats copied whole (one 8-byte store at 0xb66dda) */
struct Pair05827ee0 { /* derived name */
    float first;      /* +0x0 */
    float second;     /* +0x4 */
};

/* derived names: a record of D_5827ee0, a position and three floats */
struct Record05827ee0 {     /* derived name */
    Point0139c660 position; /* +0x0 */
    float unknown8;         /* +0x8 */
    Pair05827ee0 unknownc;  /* +0xc */
};

struct Object05827ee0 { /* derived name */
    u8 unknown0[0x48d3c];
    Record05827ee0 records[8]; /* +0x48d3c */
    int recordCount;           /* +0x48ddc */
};

extern Object05827ee0 *D_5827ee0;

/* derived name: the animation `which` of the sprite's kind played from its
 * first frame at the rate */
inline void Sprite00b659c0::play(int which, float playRate, bool loop)
{
    playing = true;
    unknowncc = which;
    rate = playRate;
    timer = 1.0f / 15.0f;
    frame = 0;
    animation = D_14f0eb0[id].animations[which];
    showCell(animation.firstCell);
    looping = loop;
}

/* derived names: the node's joined sockets each parted from the other
 * node's and from this one, this node given a new group number each time;
 * then the node marked unjoined */
static void partAll(Node0139c910 *node) /* derived name */
{
    if (node->joined) {
        for (int i = 0; i < 8; ++i) {
            Socket0139c910 &socket = node->sockets[i];
            if (socket.state == 2) {
                FUN_0139c970(socket.other, socket.otherIndex);
                FUN_0139c970(node, i);
                FUN_0139c910(node, ++D_58352e0);
            }
        }
    }
    node->unknowne0 = 0;
    node->joined = false;
}

/* derived names: slot 0 of the vtable at 0x16b6b78 (FUN_00b659b0 is slot 0
 * of its sibling 0x16b6b50; leaf_00b65860.cpp): the node parted from all
 * and its id set to -1 */
void FUN_00b65b10(Node0139c910 *node) /* derived name */
{
    partAll(node);
    node->id = -1;
}

/* derived names: the end `index` of the node joined to the socket
 * `otherIndex` of the other node when it lies within the node's radius
 * (and not on it): both sockets joined, the end counted, and a new group
 * number handed to the node (when it had no link before) and the nodes
 * below the other, or to the node's tree. Called from FUN_00b6b670. */
// NONMATCHING: 70/76 at the base's 431 bytes: the radius (+0xf0) is loaded
// before the two index extensions, the base loads it after them (schedule);
// with the radius in the test it comes after the sum, between: after the
// subtraction
bool FUN_00b66730(Node0139c910 *node, int index, Node0139c910 *other,
                  int otherIndex) /* derived name */
{
    const Point0139c660 &from = node->ends[index].position;
    const Point0139c660 &to = other->sockets[otherIndex].position;
    const float reach = node->radius * node->radius;
    const float dx = to.x - from.x;
    const float dy = to.y - from.y;
    const float distance = dx * dx + dy * dy;
    if (!(distance < reach) || !(distance > 0.0f))
        return false;
    node->join(index, other, otherIndex);
    other->join(otherIndex, node, index);
    End0139c910 &end = node->ends[index];
    end.state = 2;
    node->joinedEnds[node->endCount] = &end;
    ++node->endCount;
    if (node->linkCount == 1) {
        const int group = ++D_58352e0;
        node->unknown450 = group;
        FUN_0139c910(other, group);
    } else {
        FUN_0139c910(node, ++D_58352e0);
    }
    return true;
}

/* derived names: the owner of a node at +0x128 (FUN_00a5ede0 restarts it
 * with FUN_00b66bf0) */
struct Owner00b66bf0 { /* derived name */
    int state;         /* +0x0 */
    u8 unknown4[0x8];
    float unknownc;         /* +0xc */
    Point0139c660 position; /* +0x10 */
    u8 unknown18[0x110];
    Node0139c910 node; /* +0x128 */
};

/* derived names: the owner in state 1 or 2 restarted (state 3): its node
 * parted from all, the node's third animation played at twice the rate
 * once, its scale doubled from +0x45c, and a record at the owner's
 * position added to D_5827ee0's eight; false when not in those states */
// NONMATCHING: at 513 bytes the cell's corners differ in one copy: the base
// copies the byte (mov cl, al) for the row and masks the column in eax, the
// build copies the dword for the column; the table is extern while a draft
// (a GOT load where the base has its lea)
bool FUN_00b66bf0(Owner00b66bf0 *owner) /* derived name */
{
    if (owner->state != 1 && owner->state != 2)
        return false;
    owner->state = 3;
    Node0139c910 &node = owner->node;
    partAll(&node);
    owner->unknownc = 0.0f;
    node.unknown470 = 0;
    node.play(2, 2.0f, false);
    node.unknown458 = node.unknown45c + node.unknown45c;
    node.setScale(node.unknown458);
    Object05827ee0 *object = D_5827ee0;
    if (object->recordCount < 8) {
        Record05827ee0 &record = object->records[object->recordCount];
        record.position = owner->position;
        record.unknown8 = 2000.0f;
        const Pair05827ee0 pair = {4000000.0f, 1500.0f};
        record.unknownc = pair;
        ++object->recordCount;
    }
    return true;
}
