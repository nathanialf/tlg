/* src/include/tlg_game_object016ac7c8.h: the class whose vtable is at 0x16ac7c8
 * (game region; docs/TARGETS.md). The field names in quotes are the
 * registration's strings; every other name here is derived. */
#ifndef TLG_GAME_OBJECT016AC7C8_H
#define TLG_GAME_OBJECT016AC7C8_H

#include <stddef.h>

#include "tlg_game_animassoctransitcontext.h"
#include "tlg_game_array.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_boxquery013398d0.h"
#include "tlg_game_characteranimationext.h"
#include "tlg_game_collection00214e10.h"
#include "tlg_game_commandtable0135f060.h"
#include "tlg_game_counted007262a0.h"
#include "tlg_game_creation.h"
#include "tlg_game_holder013678f0.h"
#include "tlg_game_joints0148a5e0.h"
#include "tlg_game_name.h"
#include "tlg_game_nametable.h"
#include "tlg_game_node.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_object00cf14d0.h"
#include "tlg_game_object0135e680.h"
#include "tlg_game_object01367090.h"
#include "tlg_game_object0136a700.h"
#include "tlg_game_object0139d760.h"
#include "tlg_game_object013d35e0.h"
#include "tlg_game_object016a7620.h"
#include "tlg_game_part007595d0.h"
#include "tlg_game_object016b7c98.h"
#include "tlg_game_object016b7e70.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016cb9c8.h"
#include "tlg_game_part0134af20.h"
#include "tlg_game_record013665e0.h"
#include "tlg_game_result013685a0.h"
#include "tlg_game_rigidbodyext.h"
#include "tlg_game_ring00b0c450.h"
#include "tlg_game_table00205f60.h"
#include "tlg_game_table01352a50.h"
#include "tlg_game_volumeentry01366fb0.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: an entry of the table of 32 buckets at +0x1ed8 of CustomProxyExt, as FUN_00719c40
 * empties it in line (0x71b802 to 0x71b8bd): the hash, the name, an array of its own that it
 * deletes (the array's destructor, FUN_0134f620, then operator delete, ahead of the name's
 * release), the next entry at +0x10. The shape is tlg_game_namelists01347f20.h's entry over
 * another value. INFERRED: the array's element type, from the push that fills it (FUN_0057e6b0,
 * rowed as RefArray0134f620<Object016b7c98>::push; 0x71b966) */
struct MarkerEntry00719c40 /* derived name */
{
    ~MarkerEntry00719c40()
    {
        delete value;
    }

    u32 hash;                                /* +0x0 */
    Name name;                               /* +0x4 */
    RefArray0134f620<Object016b7c98> *value; /* +0x8 */
    MarkerEntry00719c40 *next;               /* +0x10 */
};

/* derived names: a body of the character's impacts, the joint it stands at and the joint's index, and
 * the entry of the table at +0xed8 of CustomProxyExt that holds them under the joint's name
 * (FUN_0072d3d0: the pair's destructor called at 0x72d598 and 0x72db2b, the index at +0x10 of it) */
struct ImpactObjects0072d3d0 /* derived name */
{
    ~ImpactObjects0072d3d0();

    AtomicRef0045c470<RigidBodyExt> body; /* +0x0: made from the component of its type (0x72dc39) */
    AtomicRef0045c470<Joint0148a5e0> joint; /* +0x8: one of the skeleton's joints (0x72dc46) */
};

struct ImpactBody0072d3d0 /* derived name */
{
    ImpactObjects0072d3d0 objects; /* +0x0 */
    int index;                     /* +0x10: left as it is in a new entry (0x72d95f, 0x72d96d) */
};

struct ImpactBodyEntry0072d3d0 /* derived name */
{
    u32 hash;                      /* +0x0 */
    Name name;                     /* +0x4 */
    ImpactBody0072d3d0 value;      /* +0x8 */
    ImpactBodyEntry0072d3d0 *next; /* +0x20 */
};

void FUN_007261e0(Array05943280<Ref00503fb0<Counted007261e0>> *array,
                  const Ref00503fb0<Counted007261e0> &value); /* derived name */

/* derived names: a place the character landed on and the normal there, 0x20 bytes (0x723138) */
struct Landing007204d0 { /* derived name */
    Float4 point;        /* +0x0 */
    Float4A normal;      /* +0x10 */
};

/* derived names: a level eased toward a target over a tenth of a second, at +0x508 of
 * CustomProxyExt (FUN_00b09040, func_00b0bd60.cpp, which FUN_00719c40 calls with it at 0x71c0d9):
 * the character it reads the markers of, the ease's length and clock, the level it left from, the
 * one it goes to and the one it is at. 0x1c bytes of members */
struct Ease00b09040 /* derived name */
{
    CustomProxyExt *owner; /* +0x0 */
    float duration;        /* +0x8 */
    float time;            /* +0xc */
    float from;            /* +0x10 */
    float target;          /* +0x14 */
    float level;           /* +0x18 */
};

void FUN_00b09040(Ease00b09040 *self, const Start00774760 *step); /* derived name */

/* derived names: the class whose vtable is at 0x16ac7c8
 * (config/vtables.derived.base.txt, stored by FUN_00704230 FUN_00712f40),
 * the class of the type D_5814e08 points to: FUN_006e1f00 registers it
 * (FUN_00cbb0e0 at 0x70407e: the name "CustomProxyExt", the parent
 * "CharacterProxyExt", the size 0xade0, the creator FUN_006e1da0, which
 * allocates 0xade0 bytes for it). Slot 7, 0x719ab0, runs PhysicsExt's slot
 * 7, 0xcebe40, first, then names the object at +0xbf8 after itself and its
 * node (leaf_00719ab0.cpp). Its constructor 0x704230 stores this
 * vtable at +0x0 (0x70434a); the 0x16b4ac0 it also stores (0x70f9af) is
 * another object's, one it allocates. Its constructor and its destructor
 * (slot 0, 23,170 bytes) are not written; of its fields only the ones slots
 * 7 and 10 and the step read are traced. */
class CustomProxyExt;

/* derived names: a ray in two parts and the queries of both, seven of them made by the character's
 * constructor (0x705354 and on). The first three members carry the names registered behind
 * "GroundFrontJumpRay_" (+0x2cf0 of the character) and "GroundStickJumpRay_" (+0x2e80).
 * FUN_00774db0 sets the three to its file's VECTOR_W and resets both queries after their
 * constructors (FUN_013455b0, called); FUN_00774fd0 resets each again (0x775005 to 0x7750bc,
 * 0x77518b to 0x775247) */
struct Record00774db0 { /* derived name */
    Record00774db0();   /* FUN_00774db0 */

    /* 16-byte aligned: each is copied whole by an aligned move (0x7750dd, 0x7750ea, 0x77526b) */
    Float4A StartOs; /* +0x0 */
    Float4A ViaOs;   /* +0x10 */
    Float4A EndOs;   /* +0x20 */
    /* +0x30, +0xe0: handed on as one array of two (0x775386, the count beside it) */
    Member013455b0 queries[2];
};

static_assert(sizeof(Record00774db0) == 0x190, "Record00774db0");

/* derived name: the ray cast from the place, turned by the rotation. INFERRED from its calls (0x71ce66,
 * 0x71d0ed) and its head (0x774fe8 to 0x774ff2): four pointers, the last the character */
void FUN_00774fd0(Record00774db0 *ray, const Quaternion &rotation, const Float4A &place,
                  CustomProxyExt *owner);

class CustomProxyExt : public CharacterProxyExt
{
  public:
    CustomProxyExt(const Name &name); /* 0x704230, its row named after it (D15) */
    virtual ~CustomProxyExt();

    /* slot 7 (FUN_00719ab0): named as the base's slot is */
    virtual void FUN_001af750();

    /* the slot ahead of that one (its word stands at 0x16ac850; func_007253f0.cpp). No direct call
     * reaches it, and no string names it; a plain member as the two below are */
    void FUN_00719c40(float elapsed); /* derived name */

    /* the slot ahead of the step's (its word stands at 0x16ac858): what the step takes in before the
     * physics (func_007253f0.cpp). No direct call reaches it */
    void FUN_0071f220(float elapsed); /* derived name */

    /* the character's step (func_007253f0.cpp): its word stands at 0x16ac860 in the class's
     * vtable, behind FUN_00719c40's and FUN_0071f220's; the slots between are not declared yet,
     * so it is a plain member here */
    void FUN_007204d0(float elapsed); /* derived name */

    /* what FUN_00719c40 calls behind the markers' gathering (0x71bd1c), not written yet. INFERRED
     * from that one call: a member given the step's time (rdi is `this`, xmm0 the 16-byte slot
     * the step's time is kept in) */
    void FUN_00b02470(float elapsed); /* derived name */
    /* what FUN_00719c40 calls with the step's record behind FUN_0072bd40 (0x71bdc8), not written
     * yet. INFERRED a member from that one call (`this` in rdi, the record in rsi) */
    void FUN_0072c040(Start00774760 *step); /* derived name */

    unsigned FUN_00724a90(Array05943280<Object016b9108 *> &objects) const;

    /* whether an object of the table at +0x1190 has the name given: 1 or 0
     * (leaf_0072cf70.cpp; asked by the step at 0x721964 and by FUN_00742080) */
    int FUN_0072cf70(const Name &name) const; /* derived name */

    /* the object at +0xb38, by value (slot 10 reads it before the array
     * grows) */
    Object016b9108 *object() const /* derived name */
    {
        return OverlapSensorExt;
    }

    /* the node held at +0xbf8, null when none is (leaf_00719ab0.cpp, the
     * class's own unit) */
    Object016b85e0 *entity() const; /* derived name */

    /* the character's dynamics whose type has a name, null for none
     * (leaf_00724ca0.cpp) */
    Object00774560 *FUN_00724ca0(const char *name); /* derived name */

    /* the rotation turned by another, handed as the vector inside: its
     * address is formed at the call, before the body's own (`lea rdx,
     * [r14+0x160]` before `lea rsi, [r12+0xb90]` at 0x79d4fa, 0x76512f) */
    void turn(const Float4A &by) /* derived name */
    {
        Quaternion product;
        FUN_013439c0(&product.xyzw, &rotDelta.xyzw, &by);
        rotDelta = product;
    }

    /* by a point, its x, y and z read where they stand: the step's position, stored whole in the
     * record (0x7209e4 to 0x720aa3) and read lane by lane by each slot 14 (FUN_0077bac0) */
    void move(const Float4A &by) /* derived name */
    {
        posDelta = Float4A(posDelta.x + by.x, posDelta.y + by.y, posDelta.z + by.z, posDelta.w);
    }

    /* the point moved by a vector, its w left as it is */
    void move(const Vector0077bac0 &by) /* derived name */
    {
        posDelta = posDelta + by;
    }

    /* one more of slot 20's requests added to what they come to, its w left as it is (0x767981 to
     * 0x7679a9, 0x79f9a0 to 0x79f9c8) */
    void addRequested(const Vector0077bac0 &by) /* derived name */
    {
        Float4 &sum = sensors.wall.point90;
        const Vector0077bac0 total = Vector0077bac0(sum.x, sum.y, sum.z) + by;
        sum.x = total.x;
        sum.y = total.y;
        sum.z = total.z;
    }

    u8 unknowne4[0x4];
    /* +0xe8: the commands the character's controller names (0x722e79 to 0x722ec5) */
    CommandTable0135f060 commands; /* derived name */
    u8 unknown4f8[0x10];
    /* +0x508: the level FUN_00b09040 eases each step (0x71c0d9: `lea rdi, [character + 0x508]`) */
    Ease00b09040 markerEase; /* derived name */
    u8 unknown528[0x18];
    /* +0x540, +0x550: the turn and the move the commands have made, one step's upon the last's
     * (0x723001 to 0x7230b5) */
    Quaternion commandsRotation; /* derived name */
    Float4A commandsPosition;    /* derived name */
    /* +0x560: what the dynamics leave about the way (0x723e79 hands it whole to FUN_00725d60). Its
     * reference, +0x660, is handed to both fall detectors as their segment's owner (0x721cae, 0x721e57);
     * CustomProxyExt's held660 (tlg_game_object00774560.h) */
    Object0136b6f0 limits; /* derived name */
    /* to 0x6b0: two arrays last, the one at +0x680 of the character's 26
     * dynamics ("DynamicsCharacter" and the classes registered under it),
     * made by the constructor (0x710561 on) */
    /* +0x670, +0x678: set, the step hands its record to slot 15 of the dynamics at this index and to
     * slot 13 of the one in force (0x723188 to 0x7231be). INFERRED from those two calls: that the one
     * is left and the other entered */
    int dynamicsChanged; /* derived name */
    /* +0x674: registered name; FUN_00719c40 stores it where the dynamics change (0x71bd72) */
    int PreviousDynamicsState;
    int PreviousFrameDynamicsState; /* +0x678: registered name */
    /* +0x67c: the one of them in force: the step reads it once, ahead of all it does (0x7208aa to
     * 0x7208e0) */
    int DynamicsState;                                             /* +0x67c: registered name */
    Array01343a80<AtomicRef0045c470<Object00774560>> dynamicsList; /* +0x680 (derived name) */
    /* +0x698: the dynamics of each state of the proxy: FUN_00719c40 reads it by the state left
     * and by the new one (0x71bd48 to 0x71bd55). INFERRED: the array's class (0x18 bytes, made
     * with the one above by the constructor) and its element, an int (32-bit loads compared
     * with each other, the new one sign-extended as dynamicsList's index, 0x71bd58) */
    Array01343a80<int> stateDynamics; /* derived name */
    /* +0x6b0: the same dynamics by the names of their types: filled in line
     * by the constructor (0x711c04 to 0x712410) */
    Table00205f60<AtomicRef0045c470<Object00774560>, 128> dynamics;
    /* +0xad0: taken around FUN_00725050 by the script function
     * FUN_007d6590 (`lock cmpxchg [rcx+0xad0]` at 0x7d67f2) and around
     * FUN_007251f0 by FUN_007d6b30 (0x7d6ddf) */
    Lock059458a4 lockad0;
    int unknownad4; /* +0xad4: bit 0 has the animation follow the one at +0x1a50 (0x71e387) */
    /* +0xad8: "CustomProxyFlags": its bit 5 is "FallDetectorAfterPhysics", its bit 9
     * "DivideRayFilterTargetToGroundAndWall" */
    int CustomProxyFlags;
    /* +0xadc: "ColliderFlags" (registered): bit 6 has FUN_00b06810 handed no turn, bits 4 and 8 keep
     * down the two flags that bits 3 and 7 set (0x71e712 to 0x71e7a2) */
    int ColliderFlags;
    int unknownae0; /* +0xae0: bit 2 puts the object at +0x14d0 back (0x7208b1) */
    /* +0xae4: what the step leaves out behind the dynamics, a bit each and bit 0 all of it (0x723fa1 to
     * 0x72416f) */
    int leftOut; /* derived name */
    u8 unknownae8[0x8];
    /* +0xaf0: "sensorAvailableFlags" (registered); the step gives every sensor what the dynamics
     * in force do not mask of it (FUN_00719c40, 0x71be09) */
    int sensorAvailableFlags;
    /* +0xaf4: "rayFilterSelf" (registered): goes into the collection at +0x14d0 beside the target
     * chosen of the two below (0x71c557, 0x71c586). INFERRED: int, as those two are */
    int rayFilterSelf;
    int rayFilterTarget;       /* +0xaf8: "rayFilterTarget" */
    int groundRayFilterTarget; /* +0xafc: "groundRayFilterTarget" */
    int unknownb00; /* +0xb00: a flag Object016ad480's slot 6 joins to those at +0x3928 (FUN_00785d40) */
    u8 unknownb04[0x4];
    int unknownb08; /* +0xb08: masked by Object016accb0's int at +0x168 in its slot 7 */
    /* +0xb0c: the state's at +0x64 (the overrides of slot 6 in func_00775420.cpp); Object016acbe8's
     * slot 7 hands it over with bit 31 set (0x76aad2), its slot 9 without it */
    int unknownb0c;
    u8 unknownb10[0x8];
    /* +0xb18, +0xb1c: registered names: what FUN_0072d3d0 sets a body's selfFilter and targetFilter to
     * (0x72e528 to 0x72e54a) */
    unsigned impactRigidBodyFilterSelf;
    unsigned impactRigidBodyFilterTarget;
    u8 unknownb20[0x4];
    /* +0xb24, +0xb28: "sensorFilterSelf" and "sensorFilterTarget" (registered): what FUN_00719c40 sets
     * the sensor's selfFilter and targetFilter to (0x71c507 to 0x71c537). INFERRED: unsigned, as those
     * two are */
    unsigned sensorFilterSelf;
    unsigned sensorFilterTarget;
    int unknownb2c; /* +0xb2c, +0xb30: a ray's command is given both (0x775329, 0x775330) */
    int unknownb30;
    u8 unknownb34[0x4];
    /* +0xb38: what slot 10 hands out: an object of a node (its node at +0x28 is read at 0x719f7b and
     * it is FUN_00c5a160's argument at 0x719f85), put under the character's node where it is under
     * another (FUN_00719c40) */
    /* registered "OverlapSensorExt" (the class is tlg_game_rigidbodyext.h's); its shape at +0x68
     * is read for FUN_0075ee90 at 0x71b7f1 */
    class OverlapSensorExt *OverlapSensorExt;
    /* +0xb40, +0xb48, +0xb50: three queues of messages: the step takes the first's and the
     * second's (0x720aea, 0x72131b), or empties the first when no step is made (0x720640); slot 9
     * empties the first and the third (leaf_007204a0.cpp). References: FUN_00712b60 hands each one's
     * address on as the links' (0x712bec, 0x712df8, 0x712ee2) */
    AtomicRef0045c470<Object016bdb18> unknownb40;
    AtomicRef0045c470<Object016bdb18> unknownb48;
    AtomicRef0045c470<Object016bdb18> unknownb50;
    u8 unknownb58[0x10];
    /* +0xb68, +0xb6c: bit 0 of the requests of the node's snooper, 1 where the node has none
     * (0x719f58 to 0x719f6d), and what it was the time before (0x719efa, 0x719f0a); FUN_00719c40 */
    int unknownb68;
    int unknownb6c;
    Quaternion rotDeltaOs;         /* +0xb70: "rotDeltaOs" */
    Float4A posDeltaOs;            /* +0xb80: "posDeltaOs" */
    Quaternion rotDelta;           /* +0xb90: "rotDelta", its flag 0x20 */
    Float4A posDelta;              /* +0xba0: "posDelta" */
    Quaternion preProcessRotDelta; /* +0xbb0: registered name */
    Float4A preProcessPosDelta;    /* +0xbc0: registered name */
    /* +0xbd0, +0xbe0: the node's turn and place as FUN_00719c40 leaves them (0x71eb72, 0x71eb7b) */
    Quaternion preProcessRotation; /* derived name */
    Float4A preProcessPosition;    /* derived name */
    /* +0xbf0: "RequestColliderMass": a mass asked for the body at +0xc00, -1 once it is given
     * (0x71a02c to 0x71a084); +0xbf4: the one given last (0x71a07d) */
    float RequestColliderMass;
    float unknownbf4;
    Ref00503fb0<Object016b85e0> Entity; /* +0xbf8: "Entity": the node slot 7 names */
    Ref00503fb0<RigidBodyExt> bodyc00;  /* +0xc00: "RigidBodyExt"; tested by slot 7 */
    u8 unknownc08[0x8];
    /* +0xc10: a counted reference FUN_00719c40 empties behind the record's reset: exchanged with
     * null, then let go (0x71b352 to 0x71b3d6). Its class is that of Object016ac990's at +0x120,
     * which FUN_00764ef0 copies here (0x764f2d) */
    AtomicRef0045c470<CustomProxyExt> unknownc10;
    u8 unknownc18[0x8];
    float ColliderRigidBodyShapeInterpolateDefaultTime; /* +0xc20: registered name */
    u8 unknownc24[0x4];
    /* +0xc28: a physics shape, a sphere or a capsule by its type (0x7233a6, 0x72336e): what the
     * step looks along its raise with. Who holds it is not traced */
    Object016b9108 *unknownc28;
    u8 unknownc30[0x20];
    /* +0xc50: (0, 0, 0, 1) from Object016ad480's slot 6 (FUN_00785d40) */
    Float4A unknownc50;
    u8 unknownc60[0x10];
    /* +0xc70: what looks for the way of the capture collider (FUN_00b08b70, 0xb08ca3), and the bits its
     * filter leaves out of the body's (+0xe60, 0xb08d33) */
    Object016cb318 colliderDetector; /* derived name */
    int colliderFilterOff;           /* derived name */
    u8 unknowne64[0x14];
    /* +0xe78, +0x12b8, +0x1490: "Entity" each, as the member at +0xbf8 is registered, which has the
     * name: a node put under the character's node where it has no parent (0x71a0a7 to 0x71a0ef) */
    Ref00503fb0<Object016b85e0> entitye78; /* derived name */
    Ref00503fb0<RigidBodyExt> bodye80;     /* +0xe80: "RigidBodyExt" (leaf_007267f0.cpp) */
    Name impactParameters; /* +0xe88: the marker whose texts FUN_00726d00 looks for; derived name */
    u8 unknowne8c[0x1c];
    /* +0xea8: registered name: the joints whose bodies FUN_0072d3d0 carries with the character, one
     * for each node of the array behind it */
    Array01343a80<Name> MultiImpactRigidBodyJointNames;
    /* +0xec0: "Entity": the nodes whose rigid bodies FUN_00719c40 enters in the node's snooper
     * (0x71a830 to 0x71a865: the count at +0xec8, eight bytes an element). Inferred: references,
     * as the other members registered "Entity" are */
    Array01343a80<Ref00503fb0<Object016b85e0>> entitiesec0; /* derived name */
    /* +0xed8: the bodies and the joints of the array above by the joints' names, made again where
     * their number is not the array's (0x72d53f to 0x72db48) */
    NameTable<ImpactBodyEntry0072d3d0, 32> impactBodies; /* derived name */
    /* +0xff8 to +0x106f: what FUN_0072c040 makes the table behind them of, an element of each for
     * one volume (0x72c140 to 0x72c1b3). The last two are registered as arrays of kind 7
     * (leaf_006e1f00.cpp), which FUN_00e81fb0 makes as arrays of Float4A */
    Array01343a80<Name> MarkerVolumeNames;            /* registered name */
    Array01343a80<Name> MarkerVolumeAttachJointNames; /* registered name */
    Array01343a80<Name> MarkerVolumeFilters;          /* registered name */
    Array01343a80<Float4A> MarkerVolumeSizes;         /* registered name */
    Array01343a80<Float4A> MarkerVolumeOffsets;       /* registered name */
    /* +0x1070: the volumes by name, made again where their number is not the arrays' (0x72c0ac) */
    NameTable<Entry01366fb0, 32> volumeSettings; /* derived name */
    /* +0x1190: walked whole for an object's own name by FUN_0072cf70 (`lea r15, [rdi+0x1190]`);
     * FUN_0072c040 walks it too and takes entries out (FUN_0072d130) */
    NameTable<TableEntry01352a50, 32> namedObjects; /* derived name */
    Object016b9108
        *unknown12b0; /* +0x12b0: none and FUN_00b08b70 does nothing (0xb08ba3); not traced */
    Ref00503fb0<Object016b85e0> entity12b8; /* derived name; +0x12b8: "Entity" */
    /* +0x12c0: "RigidBodyExt": a body messages of the third queue name (0x71f85b) */
    Ref00503fb0<RigidBodyExt> body12c0;
    u8 unknown12c8[0x48];
    /* +0x1310, +0x1320: set by FUN_00719c40 in one 32-byte store ahead of the record's reset
     * (0x71b2bf, 0x71b344): a thousand million along each axis, then the same below zero, each
     * with a w of 1 (the constant at 0x14e4800): a box made empty; whether it is empty is asked
     * by its x alone (0x71c86f to 0x71c885), and its eight corners are turned (0x71c89c on) */
    Box013398d0 box1310; /* derived name */
    /* +0x1330: emptied by FUN_013665e0 (0x71b34d). CustomProxyExt holds fields of its offsets
     * (tlg_game_object00774560.h) */
    Record013665e0 record1330;              /* derived name */
    Ref00503fb0<Object016b85e0> entity1490; /* derived name; +0x1490: "Entity" */
    Ref00503fb0<RigidBodyExt> body1498;     /* +0x1498: "RigidBodyExt" (leaf_007267f0.cpp) */
    u8 unknown14a0[0x10];
    /* +0x14b0, +0x14c0: the turn and the move of the step (0x724595 to 0x7245a8) */
    Quaternion lastRotDelta; /* derived name */
    Float4A lastPosDelta;    /* derived name */
    /* +0x14d0: put back by FUN_00214e10 (0x7208f3), then stepped by FUN_00216780 while its int
     * at +0x8 is set (0x7208f8 to 0x72090e) */
    Object00214e10 unknown14d0;
    /* +0x1790: a second one, put back beside the first (FUN_007196a0, 0x7199b8). Its int at +0x8 and its
     * vector at +0x290 are what a demo gives the walk: whether there is an offset, and the one, for a step
     * but for its w (FUN_013e5710) */
    Object00214e10 demoOffset; /* derived name */
    /* +0x1a50: the animation the character's own follows, taken anew each step (0x71e111, 0x71e1b0,
     * 0x71e2f0); +0x1a58: what the character's own had at its +0x54 before (0x71e39e, 0x71e3af).
     * INFERRED: its class, from the int at +0x54 both have */
    AtomicRef0045c470<AnimationExt> followed1a50; /* derived name */
    int kept1a58;                                 /* derived name */
    u8 unknown1a5c[0x4];
    /* +0x1a60, +0x1a70: the velocity of what the character stands on, at its place, and the normal it
     * landed on (0x7224f8 to 0x72250d, 0x72254e) */
    Float4A groundVelocity; /* derived name */
    Float4A landNormal;     /* derived name */
    u8 unknown1a80[0x20];
    /* +0x1aa0: the character's own pose: FUN_00719c40 empties it and makes it again over the
     * animation's first table where their counts differ (0x71b0ac to 0x71b246) */
    Object016b7e70 unknown1aa0;
    u8 unknown1af8[0x14];
    int onLand;                    /* +0x1b0c: "onLand" */
    int isPreventedPenetration;    /* +0x1b10: "isPreventedPenetration" */
    int preventedPenetrationPhase; /* +0x1b14: "preventedPenetrationPhase" */
    u8 unknown1b18[0x8];
    Result013685a0 result1b20; /* +0x1b20: copied whole into the step's record (0x720a14) */
    /* +0x1b90 to +0x1c0f: set at the head of the step's second half (0x721a50 to 0x721b37): the
     * second is what the first was, the next four are what +0x13d0, +0x13a0, +0x13b0 and +0x1330
     * are, the first and the last two this file's VECTOR_W */
    Float4A unknown1b90;
    Float4A previous1b90; /* derived name */
    Float4A kept13d0;     /* derived name */
    Float4A kept13a0;     /* derived name */
    Float4A kept13b0;     /* derived name */
    int kept1330;         /* derived name */
    u8 unknown1be4[0xc];
    Float4A unknown1bf0;
    Float4A unknown1c00;
    /* +0x1c10 to +0x1c1b: the three registered states of the proxy, taken over by FUN_00719c40
     * (0x71bd21 to 0x71bd41). INFERRED: that each is an int (32-bit loads and stores; the one
     * at +0x1c18 sign-extended as an index, 0x71bd2c) */
    int PreviousState;
    int PreviousFrameState;
    int State;
    u8 unknown1c1c[0x4];
    /* +0x1c20: the change from the association left to the one the clip has now: FUN_006e1f00
     * registers its three m_ fields at +0x1c20, +0x1c28 and +0x1c34 of this class
     * (tlg_game_animassoctransitcontext.h); FUN_00719c40 hands its address to FUN_01367c70 with the
     * clip's first association (`lea rdi, [r13 + 0x1c20]`, 0x71b7bb). The member's own name is not
     * registered */
    AnimAssocTransitContext transitContext; /* derived name */
    u8 unknown1c40[0x30];
    /* +0x1c70, +0x1c78: registered names (leaf_006e1f00.cpp) */
    Ref00503fb0<PhysicsAssociationData> DefaultPhysicsAssociationData;
    Ref00503fb0<Object016cb9c8> ImpactRigidBodyParams;
    u8 unknown1c80[0x10];
    /* +0x1c90: registered name: the children whose bodies the wind pushes (0x72886e, the count at 0x728556) */
    Array05943280<Name> WindImpulseReceiveRdNodeNames;
    u8 unknown1ca8[0x230];
    /* +0x1ed8: the animation's markers gathered by name, 32 buckets (0x120 bytes: the free
     * entries' list at +0x1fe0, the count at +0x1ff0); FUN_00719c40 empties it in line (0x71b802
     * to 0x71b8bd) and fills it from the animation's markers (0x71b8bd to 0x71bd10). The member's
     * name is not registered */
    NameTable<MarkerEntry00719c40, 32> markersByName; /* derived name */
    u8 unknown1ff8[0x18];
    /* +0x2010: flags with the bits of CustomProxyFlags, a word of their own: FUN_00719c40 writes them
     * (0x71be12) and tests bit 5 (0x71d168), as FUN_0071f220 (0x71fdfe) and FUN_007204d0 (0x7229f0) do */
    int stepFlags; /* derived name */
    u8 unknown2014[0xc];
    /* +0x2020: built by the constructor (0x7052a5); FUN_010532f0 reads its wall's marks and
     * distances to the left and to the right (0x1059977 to 0x10599b8) */
    Object0136a700 sensors; /* derived name */
    /* +0x2590: the hits a landing's result is made from when the collection at +0x14d0 has none
     * (0x722ae7 to 0x722b05) */
    Hits013685a0 *landingHits; /* derived name */
    /* +0x2598: the same for the places a condor may land on (0x71d546 to 0x71e06f) */
    Hits013685a0 *condorLandingHits; /* derived name */
    u8 unknown25a0[0x10];
    float GeneralSensor_GroundDetectRayStartOffset; /* +0x25b0: registered name */
    float GeneralSensor_GroundDetectRayEndOffset;   /* +0x25b4: registered name */
    u8 unknown25b8[0x8];
    /* +0x25c0 to +0x25f3: what the association moves that ray by, eased as its start is
     * (0x71cb31 to 0x71cce8). The first two have no registered field */
    Float4A groundRayOffsetFrom;                                     /* derived name */
    Float4A groundRayOffsetTo;                                       /* derived name */
    Float4A GeneralSensor_GroundDetectRayOffsetMsCurrent;            /* +0x25e0: registered name */
    float GeneralSensor_GroundDetectRayOffsetMsInterpolateTimeCount; /* +0x25f0: registered name */
    /* +0x25f4 to +0x2603: the start of the ray that looks for the ground, eased from the association
     * left to the one taken by FUN_00719c40 (0x71c74b to 0x71c85e): where it began, where it goes to,
     * where it is and for how long it has gone. No field is registered at the four */
    float groundRayStartFrom;    /* derived name */
    float groundRayStartTo;      /* derived name */
    float groundRayStartCurrent; /* derived name */
    float groundRayStartTime;    /* derived name */
    u8 unknown2604[0x98];
    Name name269c; /* +0x269c: the held node's attribute is found by it (0x79f611); set by the
                    * constructor (0x705aa7, 0x705ab2) */
    u8 unknown26a0[0x8];
    /* +0x26a8, +0x26ac: "General_EventIdVolumeEnter", "General_EventIdVolumeLeave": the kinds of the
     * two messages of the second queue that name a volume (the type D_581cb60): one lists it below
     * (0x7217ea), the other takes it off (0x7218a0) */
    Name General_EventIdVolumeEnter;
    Name General_EventIdVolumeLeave;
    u8 unknown26b0[0x10];
    /* +0x26c0: the kind of the message of the second queue whose second name is kept at +0x6308
     * when an object of namedObjects has it (0x721950) */
    Name namedObjectKind;
    u8 unknown26c4[0x8];
    /* +0x26cc: the name of the component that receives the wind (0x7286b9) */
    Name windReceiverName; /* derived name */
    u8 unknown26d0[0x30];
    /* +0x2700, +0x2900: what looks for the ground under the character: they are given their
     * segment here only with the flag "FallDetectorAfterPhysics" (0x721c0b); FUN_00719c40 gives
     * it to them too. INFERRED from that flag: that they are the fall detectors it names */
    Object016cb318 fallDetector; /* derived name */
    /* +0x28f0: what the radius of the character's shape is scaled by (0x71fbc2, 0x71fc8e) */
    float shapeRadiusScale; /* derived name */
    u8 unknown28f4[0xc];
    Object016cb318 secondFallDetector; /* derived name */
    u8 unknown2af0[0x200];
    Record00774db0 GroundFrontJumpRay; /* +0x2cf0: registered "GroundFrontJumpRay_..." */
    Record00774db0 GroundStickJumpRay; /* +0x2e80: registered "GroundStickJumpRay_..." */
    u8 unknown3010[0x4e0];
    /* +0x34f0, +0x36e0: what looks for a place a condor may land on, ahead of the character as he moves
     * and where the stick points (0x71daa3, 0x71e0d6), and how far ahead, from how high, to how far
     * under and how wide */
    Object016cb318 condorLandingDetector;                /* derived name */
    Object016cb318 stickCondorLandingDetector;           /* derived name */
    float General_CondorLandingPlaceSensorFrontDistance; /* +0x38d0: registered name */
    float General_CondorLandingPlaceSensorHeight;        /* +0x38d4: registered name */
    float General_CondorLandingPlaceSensorUnderDistance; /* +0x38d8: registered name */
    float General_CondorLandingPlaceSensorSphereRadius;  /* +0x38dc: registered name */
    u8 unknown38e0[0x8];
    /* +0x38e8, +0x3900: the volumes listed and what slot 16 of each names it by, one index for
     * both (0x721607 on): added to at 0x7213c9 and 0x7213e5, taken from at 0x7215b1 and 0x72160f */
    RefArray0134f620<Counted007262a0> volumes;
    Array05943280<Name> volumeNames;
    u8 unknown3918[0x8];
    /* +0x3920 to +0x5a90: thirteen of the ints the step stores the sensors' flags to
     * (FUN_00719c40, 0x71be19 to 0x71be9e). INFERRED: each is the first int of an object not
     * typed yet (the registered Chain_HeightDiff and Entity stand at +0x4f80 and +0x5120; their
     * types were not read) */
    int unknown3920;
    u8 unknown3924[0x4];
    int unknown3928; /* +0x3928: flags Object016ad480's slot 6 copies (FUN_00785d40) */
    u8 unknown392c[0x364];
    int unknown3c90;
    u8 unknown3c94[0x48c];
    int unknown4120;
    u8 unknown4124[0x50c];
    Object007540e0 edges4630; /* +0x4630: its path at +0x46d0 */
    u8 unknown4ae0[0x480];
    /* +0x4f60: the up of the hit FUN_0077b4f0 makes of a point */
    Float4A unknown4f60;
    u8 unknown4f70[0x10];
    Part00799560 part4f80; /* +0x4f80 */
    /* +0x5060: a copy of the point FUN_00799350 sets */
    Float4A unknown5060;
    u8 unknown5070[0x10];
    Part007762c0 part5080; /* +0x5080: walked by Object016ace40's slot 6 */
    u8 unknown50d8[0x8];
    /* +0x50e0: its first word is cleared by FUN_00777cb0 (0x777cda) */
    TrackerA00777cb0 trackerA;
    Part0079af40 part5120; /* +0x5120: walked by Object016ad930's slot 6 */
    /* +0x5180: FUN_0079af40 takes its address (0x79b095) */
    TrackerB0079c700 trackerB1;
    /* +0x51e0: the second of the two */
    TrackerB0079c700 trackerB2;
    u8 unknown5240[0x110];
    int unknown5350;
    u8 unknown5354[0x6c];
    Object01367690 walker53c0; /* +0x53c0: walked by Object016ad548's slot 17 (FUN_00790260) */
    int unknown56a0;
    u8 unknown56a4[0x1c];
    /* +0x56c0: the point FUN_0077c1b0 puts the body by (0x77c295 to 0x77c2ab) */
    Float4A unknown56c0;
    u8 unknown56d0[0x30];
    /* +0x5700: a direction, four floats read whole without the vector's alignment (`vmovdqu` at
     * 0x77c001, FUN_0077bec0, and 0x77c2cb, FUN_0077c1b0) */
    Float4 unknown5700;
    u8 unknown5710[0x20];
    int unknown5730;
    u8 unknown5734[0x24];
    /* +0x5758: a counted reference to a node (0x79ff03, FUN_0079fdd0); FUN_00733dc0 hands on its
     * address (0x7343ef) */
    Ref00503fb0<Object016b85e0> held5758;
    /* +0x5760: a counted reference to an object (0x79ffc3, FUN_0079fdd0); the constructor clears the
     * two references by one store (0x709c19) */
    Ref00503fb0<Object016b9108> held5760;
    u8 unknown5768[0x68];
    int unknown57d0;
    int unknown57d4; /* +0x57d4: its bit 0 has FUN_0076d6d0 turn a direction it does not use */
    u8 unknown57d8[0x124];
    int unknown58fc; /* +0x58fc: cleared by Object016acbe8's slot 15 (FUN_0076cd70) */
    u8 unknown5900[0x190];
    int unknown5a90;
    u8 unknown5a94[0x4];
    int unknown5a98; /* +0x5a98: zero and the pair below is not taken (FUN_007633f0, 0x763603) */
    u8 unknown5a9c[0x14];
    int unknown5ab0; /* +0x5ab0: 1 once the three below are set (FUN_007251f0) */
    u8 unknown5ab4[0x4];
    /* +0x5ab8, +0x5ac0, +0x5ac8: a pair of nodes and a name FUN_007251f0
     * sets for the script function FUN_007d6b30 */
    AtomicRef0045c470<Object016b85e0> unknown5ab8;
    AtomicRef0045c470<Object016b85e0> unknown5ac0;
    Name unknown5ac8;
    u8 unknown5acc[0x4];
    int unknown5ad0; /* +0x5ad0: the sensors' flags (0x71be6d) */
    u8 unknown5ad4[0x6c];
    int pairSet; /* +0x5b40: 1 once the pair is set (FUN_00725050) */
    u8 unknown5b44[0x4];
    /* +0x5b48, +0x5b50: the pair of nodes FUN_00725050 sets; each node's
     * class is one over the reference's (`cmp rsi, rbx` at 0x725094, the
     * argument first) */
    AtomicRef0045c470<Object016b9108> first;  /* +0x5b48 */
    AtomicRef0045c470<Object016b9108> second; /* +0x5b50 */
    u8 unknown5b58[0x8];
    int unknown5b60; /* +0x5b60: the sensors' flags (0x71be74) */
    u8 unknown5b64[0x5c];
    /* +0x5bc0: zeroed by FUN_00719c40 ahead of the step's record (0x71bda2); int INFERRED from the
     * 32-bit store; the registration was not searched for it */
    int unknown5bc0;
    u8 unknown5bc4[0x2c];
    Holder013678f0
        chainSensor; /* +0x5bf0, derived name: "IsReleaseRequestChainSensor" resets it (0x7249f8) */
    Part007595d0 part5f50; /* +0x5f50 */
    /* +0x6090, +0x60f0, +0x6220, +0x626c: the sensors' flags (0x71be89 to 0x71bea5) */
    int unknown6090;
    u8 unknown6094[0x5c];
    int unknown60f0;
    u8 unknown60f4[0x12c];
    int unknown6220;
    u8 unknown6224[0x48];
    int unknown626c;
    u8 unknown6270[0x10];
    int unknown6280; /* +0x6280: zero and the model below is not taken (FUN_007633f0, 0x7635ad) */
    u8 unknown6284[0x1c];
    /* +0x62a0: the model a joint is looked for in (0x7635ba, FUN_007633f0) */
    AtomicRef0045c470<Object016b85e0> held62a0;
    u8 unknown62a8[0x28];
    int unknown62d0; /* +0x62d0: the int at +0x3e0 of the component Object016ac990's slot 17 finds (FUN_00765280) */
    u8 unknown62d4[0xc];
    /* +0x62e0: a counted reference another thread may replace (0x7652a0, FUN_00765280) */
    AtomicRef0045c470<Object016b85e0> unknown62e0;
    /* +0x62e8: the second such reference (0x765356, FUN_00765280) */
    AtomicRef0045c470<Object016b85e0> unknown62e8;
    u8 unknown62f0[0x14];
    Name name6304;    /* +0x6304: emptied by FUN_0076c070 (0x76c915) */
    Name namedObject; /* +0x6308: the name the last such message gave (0x721975 to 0x7219d2) */
    u8 unknown630c[0x4];
    int unknown6310; /* +0x6310: the sensors' flags (0x71beac) */
    u8 unknown6314[0x1c];
    /* +0x6330: "IsAllowShapeParameterUpdate": FUN_00719c40 tests it against 0 as a word behind the
     * transit's call (`cmp dword [r13 + 0x6330], 0`, 0x71b7ca). INFERRED: int, as the three behind it */
    int IsAllowShapeParameterUpdate;
    /* +0x6334, +0x6338, +0x633c: asked for by name, served and put back at the step's end (0x7249b1 to
     * 0x724a04) */
    int IsResetRequest;
    int IsReleaseRequestAllSensor;
    int IsReleaseRequestChainSensor;
    u8 unknown6340[0xc];
    /* +0x634c: the time of the step before, a thirtieth of a second from the constructor (0x70fd3a);
     * the step keeps its own there (0x72463e) */
    float lastElapsed; /* derived name */
    Name fallJoint;    /* +0x6350: the joint the fall's points move with (0x71f4e1); derived name */
    u8 unknown6354[0x4];
    Name flagKind; /* +0x6358: the kind of the message that sets the int below (0x7210f3) */
    u8 unknown635c[0x18];
    int flagged; /* +0x6374: 1 from 0x721104 */
    u8 unknown6378[0x10];
    /* +0x6388: the receiver of the wind, kept once found (0x728722 to 0x728734): "WindRecvExt" */
    AtomicRef0045c470<Object016bab08> windReceiver; /* derived name */
    u8 unknown6390[0x30];
    /* +0x63c0: landing on a node with an "AreaFx" of one of these names is no landing (0x722c8d to
     * 0x722d3c) */
    Array05943280<Name> areasNotLandedOn; /* derived name */
    u8 unknown63d8[0x8];
    /* +0x63e0: the collection at +0x14d0 is put back where its node's parent has one of these names
     * (0x71e3d0 to 0x71e3f0) */
    Array05943280<Name> parentsNotFollowed; /* derived name */
    u8 unknown63f8[0x2b8];
    /* +0x66b0: the ray the ground is looked for along: reset by FUN_00719c40 (0x71c618 to 0x71c70a),
     * its two ends the fall detectors' segment as set, before the step moves them (0x71f8de to
     * 0x71f96f) */
    Member013455b0 groundRay; /* derived name */
    u8 unknown6760[0xb0];
    /* +0x6810: the ray from the ground ray's height at the character's place to 25 under it, put in
     * the world's queue by FUN_00719c40 (0x71d346 to 0x71d508) */
    Member013455b0 placeRay; /* derived name */
    u8 unknown68c0[0x2aa0];
    /* +0x9360: the collider's last sixty penetrations, which the script function
     * "CharacterColliderPenetrationHistoryPicker" picks among (0x7d89a1 to 0x7d8bae) */
    Ring00b0c450 penetrationHistory; /* derived name */
    /* +0xa630: what a record's box is grown by, its sign dropped (0x7d8a7e) */
    float penetrationMargin; /* derived name */
    u8 unknowna634[0xc];
    /* +0xa640, +0xadc0: the last 60 places landed on, each with its normal, and where the next one
     * goes (0x723121 to 0x723181) */
    Landing007204d0 landings[60]; /* derived name */
    unsigned nextLanding;         /* derived name */
    u8 unknownadc4[0xc];
    /* +0xadd0, +0xadd8: two debug geometries FUN_00719c40 puts under the character's node where the
     * node has no component of ProxyDebugMesh's type (0x71b462, 0x71b503: each handed to the node's
     * slot 5 under the world's write lock); it then sets each one's layer again and hands every
     * entry of its table on (0x71b5a3 to 0x71b6e8: the layer at +0x48, the flags at +0x100, the 128
     * lists at +0x110). INFERRED: that they are ProxyDebugMesh, the class over this one that the
     * node is asked for; the bytes show DebugGeometry's fields */
    Object016a76f8 *unknownadd0[2];
};

static_assert(offsetof(CustomProxyExt, commands) == 0xe8 &&
                  offsetof(CustomProxyExt, commandsRotation) == 0x540 &&
                  offsetof(CustomProxyExt, areasNotLandedOn) == 0x63c0 &&
                  offsetof(CustomProxyExt, landings) == 0xa640 &&
                  offsetof(CustomProxyExt, nextLanding) == 0xadc0 &&
                  offsetof(CustomProxyExt, limits) == 0x560 &&
                  offsetof(CustomProxyExt, dynamicsChanged) == 0x670 &&
                  offsetof(CustomProxyExt, leftOut) == 0xae4 &&
                  offsetof(CustomProxyExt, dynamics) == 0x6b0 &&
                  offsetof(CustomProxyExt, lockad0) == 0xad0 &&
                  offsetof(CustomProxyExt, CustomProxyFlags) == 0xad8 &&
                  offsetof(CustomProxyExt, rayFilterTarget) == 0xaf8 &&
                  offsetof(CustomProxyExt, OverlapSensorExt) == 0xb38 &&
                  offsetof(CustomProxyExt, unknownb40) == 0xb40 &&
                  offsetof(CustomProxyExt, rotDelta) == 0xb90 &&
                  offsetof(CustomProxyExt, Entity) == 0xbf8 &&
                  offsetof(CustomProxyExt, unknownc10) == 0xc10 &&
                  offsetof(CustomProxyExt, unknownc28) == 0xc28 &&
                  offsetof(CustomProxyExt, bodye80) == 0xe80 &&
                  offsetof(CustomProxyExt, volumeSettings) == 0x1070 &&
                  offsetof(CustomProxyExt, namedObjects) == 0x1190 &&
                  offsetof(CustomProxyExt, body12c0) == 0x12c0 &&
                  offsetof(CustomProxyExt, box1310) == 0x1310 &&
                  offsetof(CustomProxyExt, record1330) == 0x1330 &&
                  offsetof(CustomProxyExt, entity1490) == 0x1490 &&
                  offsetof(CustomProxyExt, shapeRadiusScale) == 0x28f0 &&
                  offsetof(CustomProxyExt, fallJoint) == 0x6350 &&
                  offsetof(CustomProxyExt, groundRay) == 0x66b0 &&
                  offsetof(CustomProxyExt, placeRay) == 0x6810 &&
                  offsetof(CustomProxyExt, unknown14d0) == 0x14d0 &&
                  offsetof(CustomProxyExt, groundVelocity) == 0x1a60 &&
                  offsetof(CustomProxyExt, onLand) == 0x1b0c &&
                  offsetof(CustomProxyExt, result1b20) == 0x1b20 &&
                  offsetof(CustomProxyExt, unknown1b90) == 0x1b90 &&
                  offsetof(CustomProxyExt, WindImpulseReceiveRdNodeNames) == 0x1c90 &&
                  offsetof(CustomProxyExt, windReceiverName) == 0x26cc &&
                  offsetof(CustomProxyExt, windReceiver) == 0x6388 &&
                  offsetof(CustomProxyExt, unknown1c00) == 0x1c00 &&
                  offsetof(CustomProxyExt, sensors) == 0x2020 &&
                  offsetof(CustomProxyExt, landingHits) == 0x2590 &&
                  offsetof(CustomProxyExt, namedObjectKind) == 0x26c0 &&
                  offsetof(CustomProxyExt, fallDetector) == 0x2700 &&
                  offsetof(CustomProxyExt, secondFallDetector) == 0x2900 &&
                  offsetof(CustomProxyExt, preProcessPosDelta) == 0xbc0 &&
                  offsetof(CustomProxyExt, condorLandingHits) == 0x2598 &&
                  offsetof(CustomProxyExt, condorLandingDetector) == 0x34f0 &&
                  offsetof(CustomProxyExt, General_CondorLandingPlaceSensorFrontDistance) ==
                      0x38d0 &&
                  offsetof(CustomProxyExt, volumes) == 0x38e8 &&
                  offsetof(CustomProxyExt, unknown5ab0) == 0x5ab0 &&
                  offsetof(CustomProxyExt, second) == 0x5b50 &&
                  offsetof(CustomProxyExt, chainSensor) == 0x5bf0 &&
                  offsetof(CustomProxyExt, part5f50) == 0x5f50 &&
                  offsetof(CustomProxyExt, IsResetRequest) == 0x6334 &&
                  offsetof(CustomProxyExt, lastElapsed) == 0x634c &&
                  offsetof(CustomProxyExt, flagKind) == 0x6358 &&
                  offsetof(CustomProxyExt, namedObject) == 0x6308 &&
                  offsetof(CustomProxyExt, flagged) == 0x6374 && sizeof(CustomProxyExt) == 0xade0,
              "CustomProxyExt");
static_assert(offsetof(CustomProxyExt, penetrationHistory) == 0x9360 &&
                  offsetof(CustomProxyExt, penetrationMargin) == 0xa630 &&
                  offsetof(CustomProxyExt, unknownadd0) == 0xadd0,
              "CustomProxyExt penetration history");
static_assert(offsetof(CustomProxyExt, transitContext) == 0x1c20 &&
                  offsetof(CustomProxyExt, stepFlags) == 0x2010 &&
                  offsetof(CustomProxyExt, IsAllowShapeParameterUpdate) == 0x6330,
              "CustomProxyExt transit context");

/* derived names: one of the character's rigid bodies entered in a snooper's array under its lock
 * unless it is there (FUN_007267f0 the one at +0xe80, FUN_00b00e00 the one at +0x1498, FUN_00b01ae0
 * the ones at +0xc00 and +0x12c0), or taken out of it (FUN_00726a70, FUN_00b01080):
 * leaf_007267f0.cpp */
void FUN_007267f0(CustomProxyExt *owner, Object00cf14d0 *snooper);
void FUN_00726a70(CustomProxyExt *owner, Object00cf14d0 *snooper);
void FUN_00b00e00(CustomProxyExt *owner, Object00cf14d0 *snooper);
void FUN_00b01080(CustomProxyExt *owner, Object00cf14d0 *snooper);
void FUN_00b01ae0(CustomProxyExt *owner, Object00cf14d0 *snooper);

/* the home functions of the character's dynamics (tlg_game_object00774560.h), which read the record */
inline void Object00774560::follow(const Pose0077bac0 *pose)
{
    unknown68->turn(pose->rotation.xyzw);
    unknown68->move(pose->position);
}

inline void Object00774560::goHome()
{
    unknown68->posDelta = unknown68->record1330.unknown90;
    unknown68->rotDelta.xyzw = unknown68->record1330.unknownb0;
}

inline void Object00774560::followFromHome(const Pose0077bac0 *pose)
{
    goHome();
    if (!unknown68->record1330.state)
        follow(pose);
}

static_assert(sizeof(CustomProxyExt) == 0xade0 &&
                  __builtin_offsetof(CustomProxyExt, rotDelta) == 0xb90 &&
                  __builtin_offsetof(CustomProxyExt, record1330) == 0x1330 &&
                  __builtin_offsetof(CustomProxyExt, sensors) == 0x2020 &&
                  __builtin_offsetof(CustomProxyExt, unknown3928) == 0x3928 &&
                  __builtin_offsetof(CustomProxyExt, edges4630) == 0x4630 &&
                  __builtin_offsetof(CustomProxyExt, part4f80) == 0x4f80 &&
                  __builtin_offsetof(CustomProxyExt, unknown5060) == 0x5060 &&
                  __builtin_offsetof(CustomProxyExt, part5120) == 0x5120 &&
                  __builtin_offsetof(CustomProxyExt, walker53c0) == 0x53c0 &&
                  __builtin_offsetof(CustomProxyExt, unknown58fc) == 0x58fc &&
                  __builtin_offsetof(CustomProxyExt, unknown5a98) == 0x5a98 &&
                  __builtin_offsetof(CustomProxyExt, chainSensor.object80) == 0x5c70 &&
                  __builtin_offsetof(CustomProxyExt, part5f50) == 0x5f50 &&
                  __builtin_offsetof(CustomProxyExt, unknown62d0) == 0x62d0,
              "CustomProxyExt");

#endif
