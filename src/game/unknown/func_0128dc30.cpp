/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their
 * translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_libc.h"
#include "tlg_game_clamp.h"
#include "tlg_game_debugcolor013e8e90.h"
#include "tlg_game_direction.h"
#include "tlg_game_ease01401530.h"
#include "tlg_game_footturn.h"
#include "tlg_game_matrix010c25d0.h"
#include "tlg_game_object00774560.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_framevalues.h"
#include "tlg_game_localframe.h"
#include "tlg_game_pose013e58c0.h"
#include "tlg_game_object016c2e58.h"
#include "tlg_game_object016d7a28.h"
#include "tlg_game_reachframe.h"
#include "tlg_game_aimslot00fef530.h"
#include "tlg_game_axis01353470.h"
#include "tlg_game_debug_draw.h"
#include "tlg_game_difference.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_frame.h"
#include "tlg_game_placeframe.h"
#include "tlg_game_query01345900.h"
#include "tlg_game_rayhit013455b0.h"
#include "tlg_game_rotation.h"
#include "tlg_game_walkoffset013e5710.h"
#include "tlg_game_walkoffsetstate013e5710.h"
#include "tlg_device_thunk.h"
#include "tlg_math.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_base016b4560.h"
#include "tlg_game_object012ada80.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object016c2e90.h"
#include "tlg_game_object00c14000.h"
#include "tlg_game_owner00f707b0.h"

/* derived name: the pair of tables of Object016c2e58 and of the class below
 * (leaf_0128a210.cpp) */
extern Tables00c1ac70 D_5ad8298;

/* derived names: the types of the four components an instance finds on its
 * node (func_010ef520.cpp) */
extern Type00503fb0 *D_57db090;
extern Type00503fb0 *D_5814678;
extern Type00503fb0 *D_5814e08;
extern Type00503fb0 *D_5829020;

/* the joints' names */
extern const char D_15ca12f[10]; /* jt_Pelvis */
extern const char D_15ca367[8];  /* jt_Root */
extern const char D_15ca27a[9];  /* jt_Spine */
extern const char D_15ca283[10]; /* jt_Spine1 */
extern const char D_15ca28d[10]; /* jt_Spine2 */
extern const char D_15cb266[10]; /* jt_Spine3 */
extern const char D_15cb090[12]; /* jt_LegUp_Lf */
extern const char D_15cb083[13]; /* jt_LegLow_Lf */
extern const char D_15cb078[11]; /* jt_Foot_Lf */
extern const char D_15ca25a[10]; /* jt_Toe_Lf */
extern const char D_15cb0dd[12]; /* jt_LegUp_Rt */
extern const char D_15cb0d0[13]; /* jt_LegLow_Rt */
extern const char D_15cb0c5[11]; /* jt_Foot_Rt */
extern const char D_15ca264[10]; /* jt_Toe_Rt */
extern const char D_15ca1f0[10]; /* jt_Attach */

void FUN_0128ddf0(View010ef7f0 *batch); /* derived name: leaf_0128ddf0.cpp */

/* the instance bound to the context's node in its first pass 1 (0x1288378 to
 * 0x12885f5) */
inline void Object016c2e58::bindTo(Object016b85e0 *node)
{
    componentc0 = node->componentInLine(D_57db090);
    unknown228 = node;
    Owner00f707b0 *first = static_cast<Owner00f707b0 *>(owner.get());
    unknown230 = first->unknownb8;
    first->held.add(Ref00503fb0<Object016b9108>(this));
    componentc8 = node->componentInLine(D_5814678);
    componentd0 = node->componentInLine(D_5814e08);
    componentd8 = node->componentInLine(D_5829020);
    unknown238 = static_cast<Owner00f707b0 *>(owner.get());
    unknown240 = static_cast<const Record01282210 *>(unknown238);
}

/* the owner's rate under the instance's name read (0x1288678, 0x12888fb) */
inline void Object016c2e58::readRate()
{
    unknown194.rate1b0 = owner28->rateOf(name1f4)->values.state;
    unknown194.rate1b4 = owner28->rateOf(name1f4)->values.direction;
}

/* the instance made ready once its slots are made (0x1288a90 to 0x1289ce3) */
void Object016c2e58::setUp()
{
    /* 0x1288a93 to 0x1288dbf: the feet and the tracks */
    feeta70.resize(2);
    entriesc20.setSizeOwned(2);
    track250.FUN_013e8390(this, &owner28->rateOf(name30)->values);
    slopea90.track = &track250;
    feeta70.at(0).track = &track250;
    feeta70.at(1).track = &track250;
    trackc40.owner = &track250;
    trackd30.owner = &track250;
    tracke70.owner = &track250;

    /* 0x1288dbf to 0x12892f2: the spine */
    trackc40.FUN_014873b0(this, 3, 0, 2);
    trackc40.setBone(0, jointIndex(Name(D_15ca12f)));
    trackc40.setBone(1, jointIndex(Name(D_15ca367)));
    trackc40.setBone(2, jointIndex(Name(D_15ca27a)));
    trackc40.setBone(3, jointIndex(Name(D_15ca283)));
    trackc40.setBone(4, jointIndex(Name(D_15ca28d)));
    trackc40.setBone(5, jointIndex(Name(D_15cb266)));
    trackc40.unknownc8 = &recordb40;
    trackc40.unknownd0 = &recordbb0;
    const int at = trackc40.keptIndex();
    for (unsigned i = 0; i < trackc40.size(); ++i) {
        /* read once a key (0x1289292), ahead of the frames and the bones (0x1289299,
         * 0x12892a0), and read through twice (0x12892ae, 0x12892d3) */
        Object016c2e58 *const posed = trackc40.posed();
        Frame016c1128 &frame = trackc40.kept(i, at);
        const int bone = trackc40.bone(i);
        frame.unknown10 = posed->model->transforms->at(bone).rotation;
        frame.unknown0 = posed->model->transforms->at(bone).position;
    }

    /* 0x12892f2 to 0x1289981: the legs */
    trackd30.FUN_01487be0(this, 0, 3, 0, 2);
    trackd30.setBone(0, jointIndex(Name(D_15cb090)));
    trackd30.setBone(1, jointIndex(Name(D_15cb083)));
    trackd30.setBone(2, jointIndex(Name(D_15cb078)));
    trackd30.setBone(3, jointIndex(Name(D_15ca25a)));
    trackd30.FUN_0128e090();
    tracke70.FUN_01487be0(this, 1, 3, 0, 2);
    tracke70.setBone(0, jointIndex(Name(D_15cb0dd)));
    tracke70.setBone(1, jointIndex(Name(D_15cb0d0)));
    tracke70.setBone(2, jointIndex(Name(D_15cb0c5)));
    tracke70.setBone(3, jointIndex(Name(D_15ca264)));
    tracke70.FUN_0128e090();

    /* 0x1289981 to 0x12899ff */
    slopea90.unknown8 = &recordb40;
    slopea90.unknown10 = &recordbb0;
    slopea90.setReach(0, trackd30.reach());
    slopea90.setReach(1, tracke70.reach());
    recordb40.unknown50.v = trackd30.kept(0, 2).unknown0.vector();
    recordb40.unknown60.v = tracke70.kept(0, 2).unknown0.vector();
    recordbb0.unknown50.v = trackd30.kept(0, 2).unknown0.vector();
    recordbb0.unknown60.v = tracke70.kept(0, 2).unknown0.vector();

    /* 0x12899ff to 0x1289ce3; both blocks grown through the owner their header names, its tag
     * tested (0x1289b13, 0x1289c3a) */
    bonesfb0.pushOwned(jointIndex(Name(D_15ca1f0, false)));
    /* both vectors from VECTOR_W, read once (0x1289ba7, 0x1289bae) and laid by lanes (0x1289caa to
     * 0x1289cd3) */
    const Float4A unit(VECTOR_W);
    framesfc8.pushOwned(Frame016c1128(unit, unit));
    active204 = 1;
}

/* the instance's step, as Object016c0ed8's FUN_01035ba0 */
void Object016c2e58::run(Context016b4560 *context) /* derived name */
{
    const int pass = context->pass678;
    if (pass == 1) {
        if (!unknown208)
            bindTo(context->node);
    } else if (!active204)
        return;

    /* 0x12885fc to 0x1288636 */
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(owner.get());
    if (!holder || !componentc0 || holder->unknownb0 || unknown194.unknown1ac)
        return;

    FUN_013cd810(context, holder, name1f4, pass != 2);
    if (pass == 1 && !unknown208) {
        holder->startRate(name1f4);
        readRate();
        makeSlots();
        setUp();
    } else {
        readRate();
        resetSlots();
    }
    if (unknown1f8)
        return;
    if (pass == 1) {
        FUN_01282210();
        const int count = array108.size();
        for (int i = 0; i < count; ++i) {
            Element013cd320 &element = array108[i];
            if (element.unknown8) {
                View010ef7f0 view;
                view.data = element.unknown0;
                view.count = element.unknown8;
                view.unknownc = 0;
                view.unknown10 = element.unknown14;
                FUN_0128ddf0(&view);
            }
            if (array108[i].unknown20)
                FUN_013cdc40(&array108[i]);
        }
    } else {
        if (track250.control->state) {
            /* 0x1289dbc to 0x1289e50 */
            offsetByWalk();
            const float raised = track250.unknownc0.y;
            if (!unknown240->unknown1b4) {
                /* the track's bone put at the height kept in framefe0, moved by the
                 * walk's (0x1289e5d to 0x1289f8c) */
                Frame016c1128 frame(Float4A::zero(), VECTOR_W.floats());
                Float4A place = Float4A::zero();
                const int over = unknown240->unknown198; /* behind the frame (0x1289e8e) */
                FUN_013ce2d0(&frame.unknown0, over, poses);
                FUN_013ce660(&frame.unknown10, over, poses);
                FUN_013ce2d0(&place, track250.unknown18, poses);
                place.y = raised + framefe0.unknown0.y;
                place = pointInto(frame, place);
                const int moved = track250.unknown18;
                Float4A &kept = poses[moved].transform.position;
                kept = place;
                kept.w = 1.0f;
                FUN_013d0160(&world, moved, 1);

                /* the same for each of the bones kept (0x1289fa4 to 0x128a1a6) */
                for (unsigned i = 0; i < bonesfb0.size(); ++i) {
                    Float4A point = Float4A::zero();
                    const Float4A unit(VECTOR_W);
                    Frame016c1128 under(unit, unit);
                    const int parent = track250.owner->bone(bonesfb0.at(i))->parentIndex;
                    if (parent != -1) {
                        FUN_013ce2d0(&under.unknown0, parent, poses);
                        FUN_013ce660(&under.unknown10, parent, poses);
                    }
                    FUN_013ce2d0(&point, bonesfb0.at(i), poses);
                    point.y = raised + framesfc8.at(i).unknown0.y;
                    point = pointInto(under, point);
                    const int bone = bonesfb0.at(i);
                    Float4A &out = poses[bone].transform.position;
                    out = point;
                    out.w = 1.0f;
                    FUN_013d0160(&world, bone, 1);
                }
            }
        }
        FUN_013cd5c0();
    }
    if (pass == 2 && !unknown208)
        unknown208 = 1;
}

/* an object of Object016c2e58's type under no name (0x1288059 to 0x1288083). The empty name is
 * this function's own: slot 5 has its word in the cell the loop's frame takes later (rbp-0x90:
 * 0x1288067 and 0x1288077, 0x1289fc7 and 0x128a02b) */
Object016c2e58 *Object016c2e58::newInstance() /* derived name */
{
    return static_cast<Object016c2e58 *>(D_5945a38->object(Name(), D_5ad8298.first));
}

/* derived names: slot 5, the object of Object016c2e58's type made for the
 * context's component once under this object's name, as Object016c3338's
 * (leaf_012b35b0.cpp), then its step */
// NONMATCHING: its size is not the base's 8,753 bytes; as of the link before this text: 8,808
// bytes, 2,026 of 2,129 instructions aligned, the frame 0xa8 as the base's (round 3144F).
// FUN_01282210 and FUN_013ce2d0, which it calls, have no row.
void Object016c2e90::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c2e58 *object = static_cast<Object016c2e58 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = Object016c2e58::newInstance();
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->unknown218 = this;
            object->held.set(group);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        object->run(context);
}

/* derived names: FUN_0128dc30 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad8400(D_15cb5dd, false);
Name D_5ad8404(D_15cb5e6, false);

/* derived name: slot 5 of the vtable at 0x16d79a8: each of the six bones takes
 * its pose from the model, then keeps its frame as the one before
 * (FUN_013e58c0's copy in this file) */
void FUN_01485810(Poser013e58c0 *self) /* derived name */
{
    for (int i = 0; i < 6; ++i) {
        takePose(self->bones[i].frames->current, *self->model, self->indices[i]);
        self->bones[i].frames->keep();
    }
}

/* FUN_01485320 */
FrameRecord0128dc30::FrameRecord0128dc30()
{
    vectors.resize(2);
    frames.resize(2);
}

/* FUN_014854f0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d7a28::Object016d7a28(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
        frames40[key].resetSecond();
    }
}

/* FUN_014873b0: slot 3 of Object016d7a50 (tlg_game_object016d7a28.h), each key's
 * frame set resized with this file's VECTOR_W */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d7a50::FUN_014873b0(Object016c2e58 *model, unsigned frames, int value9c, int valuea0)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* FUN_01487be0: slot 3 of Object016d79e8, the same with a third value */
// The base's loop is split on the frame count being 0 by the unit pipeline's
// LoopUnswitch
// (tools/patches/llvm-3.7.1-unswitch-03-atomic-size-whole-invariant-branch.patch).
void Object016d79e8::FUN_01487be0(Object016c2e58 *model, int value9c, unsigned frames, int valuea0,
                                  int valuea4)
{
    this->model = model;
    unknown9c = value9c;
    unknowna0 = valuea0;
    unknowna4 = valuea4;
    for (unsigned i = 0; i < count; ++i)
        sets28.at(i).frames.resize(frames);
}

/* derived names: a value and a point walked toward a target at a speed (leaf_0128e1e0.cpp,
 * leaf_0128e2b0.cpp) */
void FUN_0128e1e0(float *value, float target, float speed, float step);
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

/* derived names (tlg_game_object016c2e58.h): both vectors are taken by value: their six lanes are
 * read ahead of the first product, the normal's first (0x128d5fd to 0x128d61b) */
inline float Foot016c2ed8::degreesFromAxis() const
{
    const Float4A standing(normal);
    const Float4A upward(axis);
    return degreesBetween(upward, standing);
}

inline Float4A Foot016c2ed8::axisOfReturn() const
{
    return axisBetween(normal, axis);
}

/* derived names: one step of a foot (slot 1): Foot016c0f58::FUN_01045f90 (func_01046bb0.cpp) over
 * this file's constants, without that one's least height and its slower walk: the normal it stands
 * on held within 12.5 degrees of its own axis (eased to 22.5) and turned back to the axis by its
 * share; then the height and the normal walked toward them, quicker or slower by what the track
 * does (its kind 4, 0x128da42) */
void Foot016c2ed8::FUN_0128d040()
{
    drawNormal(*this, debugColor(0));
    if (isLimited) {
        /* the normal held softly to 12.5 degrees of the axis, as in the twin */
        const Vector4Loop from(axis);
        const Vector4Loop direction(normal);
        Vector4Loop within(direction);
        const float degrees = degreesBetween(direction, from);
        if (degrees > 12.5f) {
            const float eased = softLimit01403bc0(degrees, 12.5f, 22.5f);
            Float4A about = axisBetween(from, direction);
            const float scale = 1.0f / sqrtf(lengthSquared(about.x, about.y, about.z));
            about = Float4A(about.x * scale, about.y * scale, about.z * scale, 0.0f);
            Float4A turn;
            turn = VECTOR_W.floats();
            setTurn(turn, about, eased);
            turnedBy(within, turn, from);
        }
        normal = within;
    }
    drawNormal(*this, debugColor(1));
    if (upright >= 1e-5f) {
        const float degrees = degreesFromAxis() * upright;
        if (degrees >= 0.02f) {
            const Float4A about = normalizedOr(axisOfReturn(), Float4A(VECTOR_Y.floats()));
            Float4A turn;
            turn = VECTOR_W.floats();
            setTurn(turn, about, degrees);
            FUN_0134b990(&turn, &normal.floats());
        }
    }
    drawNormal(*this, debugColor(2));
    if (track->isRestarted()) {
        walkedHeight = place[1];
        walked = normal;
    }
    const float speed = track->speedFor(isLimited, 4);
    walkedHeight += track->offset().y;
    FUN_0128e1e0(&walkedHeight, place[1], speed, track->step());
    last = place;
    place[1] = walkedHeight;
    FUN_0128e2b0(&walked, normal, 9.0f, track->step());
    const float scale =
        1.0f / sqrtf(walked[0] * walked[0] + walked[1] * walked[1] + walked[2] * walked[2]);
    const float x = scale * walked[0], y = scale * walked[1], z = scale * walked[2];
    walked[0] = x;
    walked[1] = y;
    walked[2] = z;
    normal = walked;
    drawNormal(*this, debugColor(3));
}

/* derived name: FUN_011b0780 (func_011af640.cpp) with this file's VECTOR_W */
void FUN_0128e690(Vector4Loop *out, const Float4A *target, const Float4A *vector, float x, float y,
                  float z, float axisX, float axisY, float axisZ) /* derived name */
{
    const Float4A to = relativeTo(*target, x, y, z);
    Float4A up = relativeTo(*vector, x, y, z);
    const float dot = to.x * up.x + to.y * up.y + to.z * up.z;
    const float lengths =
        sqrtf(lengthSquared(to.x, to.y, to.z)) * sqrtf(lengthSquared(up.x, up.y, up.z));
    float angle = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = dot / lengths;
        angle = acosf(cosine < -1.0f ? -1.0f : cosine > 1.0f ? 1.0f : cosine) * 57.295776f;
    }
    if (angle < 5.0f) {
        const float toUp = ((angle > 2.0f ? angle : 2.0f) - 2.0f) / 3.0f;
        const float toAxis = 1.0f - toUp;
        const Vector0077bac0 turned =
            toUp * Vector0077bac0(up) + toAxis * Vector0077bac0(axisX, axisY, axisZ);
        up.set(turned.x, turned.y, turned.z, vector->w);
        makeUnit(up);
    }
    _mm_store_ps(out->v, VECTOR_W.v);
    Matrix010c25d0 matrix;
    if (FUN_00f52470(&matrix, &up, 0.0f, 0.0f, 0.0f, to.x, to.y, to.z, 1)) {
        matrix.getRotation(*out);
    } else {
        const Float4A w(VECTOR_W);
        out->set(w.x, w.y, w.z, w.w);
    }
}

/* derived name: FUN_013f4950 (func_01046bb0.cpp), the same bytes but for the addresses: a leg's end
 * brought toward its rest: nothing where the product of the owner's two shares is none (0x1485eb0);
 * else the first frames of three keys placed one under the other from the track's own, the fourth
 * frame taken under the third (0x1486223), the third moved toward the placed one by the product,
 * the fourth placed under it again and the second turned so that its x axis points at it */
void Track016d79e8::FUN_01485df0()
{
    /* the leg's 1.5 is its own part's 2 with the 0.75 */
    const float part = partBetween(owner->share(), 0.0f, 0.5f);
    const float partBeside = partBetween(owner->shareBeside(unknown9c), 0.2f, 0.6f);
    const float amount = part * partBeside * 0.75f;
    if (amount < 1e-10f)
        return;
    Frame016c1128 rest(frame60);
    /* a frame of its own, begun from the rest and walked by the keys */
    Frame016c1128 placed(static_cast<const Float4Data &>(rest.unknown0),
                         static_cast<const Float4Data &>(rest.unknown10.xyzw));
    for (int i = 0; i < 3; ++i)
        place(placed, placed, kept(i, 0));
    rest = Frame016c1128(static_cast<const Float4Data &>(placed.unknown0),
                         static_cast<const Float4Data &>(placed.unknown10.xyzw));
    framesb0[3] = localOf(framesb0[3], framesb0[2]);
    const JointFrame013eb0a0 &between = blend(framesb0[2], rest, amount);
    framesb0[2].unknown0 = between.position;
    framesb0[2].unknown10.xyzw = between.rotation;
    place(framesb0[3], framesb0[2], framesb0[3]);
    aimAt(framesb0[1], framesb0[2].unknown0);
}

/* derived names: the two bones' turns about an axis for their lengths (a,
 * b) and the distance to reach (c) (func_00f509e0.cpp) */
int FUN_00f53f00(float a, float b, float c, const Float4 &axis, Float4A &first, Float4A &second);

/* FUN_013e63b0's copy (func_00fda5c0.cpp) over this file's VECTOR_Z */
void Object016d79e8::FUN_01486680()
{
    const Float4A &from = framesb0[1].unknown0; /* derived name */
    const Float4A &to = framesb0[2].unknown0;   /* derived name */
    const float reach =
        sqrtf(lengthSquared(from.x - to.x, from.y - to.y, from.z - to.z)); /* derived name */
    FUN_00f53f00(values80[1], values80[2], reach, Float4(VECTOR_Z), frames40.at(0).unknown10.xyzw,
                 frames40.at(1).unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(0).unknown10.xyzw, framesb0[1].unknown10.xyzw);
    FUN_013cf1d0(&frames40.at(1).unknown10.xyzw, frames40.at(0).unknown10.xyzw);
    frames40.at(2).unknown10 = framesb0[2].unknown10;
    frames40.at(3).unknown10 = framesb0[3].unknown10;
    frames40.at(0).unknown0 = framesb0[1].unknown0;
    layKey(1);
    layKey(2);
    layKey(3);
}

/* derived name: a point held within the longest reach of a root: past 0.995 of
 * it the distance is eased toward the whole, the point's w kept (Object016d4c68's, the same
 * bytes) */
inline void Object016d79e8::holdWithin(Float4A &point, const Float4A &root)
{
    const float x = point.x;
    const float y = point.y;
    const float z = point.z;
    const float rootX = root.x;
    const float rootY = root.y;
    const float rootZ = root.z;
    const float limit = longestReach * 0.995f;
    const float distance = sqrtf(lengthSquared(rootX - x, rootY - y, rootZ - z));
    if (distance > limit) {
        const float held = softLimit01403bc0(distance, limit, longestReach);
        const float offsetX = point.x - root.x;
        const float offsetY = point.y - root.y;
        const float offsetZ = point.z - root.z;
        const float scale = held / distance;
        point.x = offsetX * scale;
        point.y = offsetY * scale;
        point.z = offsetZ * scale;
        const float placedX = root.x + point.x;
        const float placedY = root.y + point.y;
        const float placedZ = root.z + point.z;
        point.x = placedX;
        point.y = placedY;
        point.z = placedZ;
    }
}

/* slot 5 of the class at 0x16d79e8 (FUN_013e7cf0's body with this file's VECTOR_W): the first
 * frame at +0xb0 set to the target; the fourth taken under the third, the third set to the target
 * with its position held within the longest reach of the second's, the second
 * turned so that its x axis points at it, and the fourth placed under the
 * third again */
void Object016d79e8::reachTo(const Frame016c1128 &target)
{
    framesb0[0] = target;
    takeUnder(framesb0[3], framesb0[2]);
    framesb0[2] = target;
    holdWithin(framesb0[2].unknown0, framesb0[1].unknown0);
    aimAt(framesb0[1], framesb0[2].unknown0);
    placeWhole(framesb0[3], framesb0[2], framesb0[3]);
}

/* derived name: the name the object is made under */
extern const char D_15ca11b[20];

/* derived name: the complete constructor (called by the creator
 * FUN_01280cd0): Object00c1b7f0's and the part's constructors inlined, the
 * vptr, the fields after the part, the members, then the name set and the
 * pointers after it cleared (Object016c0ce0's form, func_0101dcc0.cpp) */
Object016c2e58::Object016c2e58(const Name &name)
    : FadeModelBase013d4610(name), unknown194(), _disp_param_2d(1), _disp_raycast(0),
      _disp_contactPoint(0), _disp_footPlane(1), _disp_pose(1), _disp_axis(1),
      _ray_offs_land(0.035f), _ray_length_stand_P(0.38f), _ray_length_stand_M(0.38f),
      _ray_length_run_P(0.45f), _ray_length_run_M(0.475f), _ray_length_land_P(0.275f),
      _ray_length_land_M(0.05f)
{
    unknown1f8 = false;
    unknown1fc = -1;
    unknown200 = -1;
    active204 = 0;
    unknown208 = 0;
    name1f4 = Name(D_15ca11b, false);
    registry = 0;
    unknown228 = 0;
    unknown230 = 0;
}

/* FUN_0128e5a0: the point moved along the normal onto the plane through
 * another point; a normal without length leaves it. The normal and the plane's
 * point by reference: the link passes their lanes in xmm0 to xmm5. Never
 * inlined (D106): its nine calls are calls (the first at 0x1283f1e). */
static NOINLINE void FUN_0128e5a0(Float4A *point, const Float4A &normal,
                                  const Float4A &origin) /* derived name */
{
    if (fabsf(normal.x) < 1e-10f && fabsf(normal.y) < 1e-10f && fabsf(normal.z) < 1e-10f)
        return;
    const float scale =
        1.0f / sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
    const float x = normal.x * scale;
    const float y = normal.y * scale;
    const float z = normal.z * scale;
    const float d = -(point->x * x + point->y * y + point->z * z);
    const float distance = (x * origin.x + y * origin.y + z * origin.z) + d;
    const Float4A move(distance * x, distance * y, distance * z, 0.0f);
    *point = Float4A(point->x + move.x, point->y + move.y, point->z + move.z, point->w);
}

/* derived names: a value and a point walked toward a target at a speed (leaf_0128e1e0.cpp,
 * leaf_0128e2b0.cpp) */
void FUN_0128e1e0(float *value, float target, float speed, float step);
void FUN_0128e2b0(Vector4Loop *value, const Vector4Loop &target, float speed, float step);

/* derived name: a vector without what lies along a normal (leaf_0128ea60.cpp) */
void FUN_0128ea60(Float4A &out, const Float4 &v, float nx, float ny, float nz);

/* derived name: the batch of rays run (leaf_0128ddf0.cpp) */
void FUN_0128ddf0(View010ef7f0 *batch);

/* derived name: one of a foot's two frames drawn (leaf_0128e3b0.cpp) */
void FUN_0128e3b0(const Foot016c2ed8 *self, int first, const Float4A &colour, int enabled);

/* derived name: a point turned back by a rotation */
Float4A *FUN_0135b050(const Quaternion *rotation, Float4A *point);

/* derived name: the angle between two directions of any length, in degrees, none where one
 * has no length (0x12839ec, 0x1286529) */
static inline float degreesApart(const Float4 &a, const Float4 &b)
{
    const float lengths =
        sqrtf(a.x * a.x + a.y * a.y + a.z * a.z) * sqrtf(b.x * b.x + b.y * b.y + b.z * b.z);
    float degrees = 0.0f;
    if (lengths >= 1e-10f) {
        const float cosine = (a.x * b.x + a.y * b.y + a.z * b.z) / lengths;
        degrees = acosf(cosine < -1.0f ? -1.0f : (cosine < 1.0f ? cosine : 1.0f)) * 57.295776f;
    }
    return degrees;
}

/* derived name: the way from one point to another, with the second's w (0x1285ee2, 0x1285f51) */
static inline Float4A wayTo(const Float4A &to, const Float4A &from)
{
    return Float4A(to.x - from.x, to.y - from.y, to.z - from.z, to.w);
}

/* derived name: the way from one point to another, turned by a rotation (0x12853cf to 0x1285446,
 * 0x1285cc2 to 0x1285d45, 0x1285ec1 to 0x1285f24) */
static inline Float4A turnedWay(const Quaternion &rotation, const Float4A &to, const Float4A &from)
{
    Float4A way = wayTo(to, from);
    const Float4A &turned = *FUN_0135b050(&rotation, &way);
    return Float4A(turned[0], turned[1], turned[2], turned[3]);
}

/* derived name: the slope's rotation, copied whole ahead of each way it turns: four copies in four
 * cells in the base ([rsp + 0x320], [rsp + 0x300], [rsp + 0x360], [rsp + 0x2f0]: 0x1285cc6,
 * 0x1285d49, 0x1285ec5, 0x1285f38) */
static inline Quaternion rotationOf(SlopeOf01281273<Track016d7a88> &slope)
{
    Quaternion rotation;
    rotation.xyzw = slope.frame().unknown10.xyzw;
    return rotation;
}

/* derived name: a frame drawn: the axis alone is left of it (0x1286be0, 0x1286cd9); the colours'
 * indexes leave no trace */
static inline void drawFrame(const Frame016c1128 frame, const Float4A &, int enabled)
{
    if (enabled)
        debugDrawVector(axisY(frame.unknown10.xyzw));
}

/* derived name: what a leg has across an axis (0x1285fa8 to 0x128602e, 0x128605c to 0x12861fd) */
static inline Float4A acrossAxis(const Float4A &leg, const AxisValue01353470 &axis)
{
    Float4A across;
    FUN_0128ea60(across, leg.unaligned(), axis.x, axis.y, axis.z);
    return across;
}

/* derived names: the height a leg of a length reaches over its end, the length read behind the
 * end's lanes (0x1286097 to 0x128614d, 0x128628d to 0x1286307) */
static inline float reachHeight(const Float4A &end, const Float4A &under, const float &length)
{
    const float x = end.x - under.x;
    const float y = end.y - under.y;
    const float z = end.z - under.z;
    const float left = -x * x - y * y - z * z + length * length;
    return sqrtf(left < 0.0f ? 0.0f : left);
}

/* derived names: the length between two points, the second taken from the first (0x12860cc to
 * 0x1286151, 0x1286300 to 0x1286344) */
static inline float lengthBetween(const Float4A &to, const Float4A &from)
{
    const float x = to.x - from.x;
    const float y = to.y - from.y;
    const float z = to.z - from.z;
    return sqrtf(y * y + (x * x + z * z));
}

/* derived name: a leg drawn for the debug view (0x128741f to 0x128753b, 0x128759f to 0x12876bb), as
 * func_01046bb0.cpp's: the colour an object of its own, the instance asked whether */
static inline void drawLeg(Track016d79e8 &leg)
{
    leg.FUN_001af750(solid(debugColor(0)), leg.posed()->isPoseDrawn(), 0.015f);
}

/* derived name: a track's keys take their bones' poses and keep them in the second frame, as
 * FUN_01485810's six (0x1282a60, 0x1282b70, 0x1282c80) */
static inline void takePoses(Object016d7a28 &track, int count)
{
    for (int i = 0; i < count; ++i) {
        takePose(track.kept(i, 0), *track.posed(), track.bones()[i]);
        track.kept(i, 1) = track.kept(i, 0);
    }
}

/* derived name: a frame moved by one given in its own space, in place (0x12830d0, 0x128317b) */
static inline void moveBy(Frame016c1128 &frame, const Frame016c1128 &local)
{
    Float4A offset;
    offset = static_cast<const Float4Data &>(local.unknown0);
    FUN_0134b990(&frame.unknown10.xyzw, &offset);
    const float x = frame.unknown0.x + offset.x;
    const float y = frame.unknown0.y + offset.y;
    const float z = frame.unknown0.z + offset.z;
    frame.unknown0.x = x;
    frame.unknown0.y = y;
    frame.unknown0.z = z;
    FUN_00616e70(&frame.unknown10.xyzw, &local.unknown10.xyzw);
}

/* derived name: how far a foot's joint comes up again: the joint is carried from the foot's
 * first frame into its second, lowered by a height; where the point under it then lies below
 * the foot's last height, the way up to it by the weight (0x1285475 to 0x12857f7). One site: its
 * frame lies in a place used outside it again (0x340) */
static float raisedBy(const Frame016c1128 &joint, const Foot016c2ed8 &foot, const Float4A &under,
                      float drop, float weight)
{
    /* w and the rotation's four lanes stored one by one (0x1285506 to 0x128553a), where the
     * second site has w and three lanes in one move (0x128588d) */
    Frame016c1128 lowered(joint);
    lowered = underRotation(offsetFrom(lowered, foot.frames[0].unknown0), foot.frames[0].unknown10);
    lowered.unknown0.y -= drop; /* 0x1285655 */
    place(lowered, foot.frames[1], lowered);

    Float4A tip(under);
    FUN_0134b990(&lowered.unknown10.xyzw, &tip);
    const float height = lowered.unknown0.y + tip.y;
    return (height < foot.last[1] ? foot.last[1] - height : 0.0f) * weight;
}

/* derived name: a foot's joint taken out of the foot's first frame and into its second, moved
 * down and up again on the way (0x128539e to 0x1285b3e in FUN_01282210, its frame at 0x1f0) */
Frame016c1128 carried(const Frame016c1128 &joint, const Foot016c2ed8 &foot, const Float4A &under,
                      float weight)
{
    /* derived name: how far the joint goes down: three quarters of what the foot stands over its
     * own frame by, no more than the second frame stands over the first (0x128539e to 0x1285466) */
    const float standing = foot.unknown50 - 0.075f;
    const float most = standing < 0.0f ? 0.0f : standing;
    const Frame016c1128 &from = foot.frames[0];
    const Frame016c1128 &into = foot.frames[1];
    const float between = turnedWay(foot.frame.unknown10, into.unknown0, from.unknown0).y;
    const float risen = between < 0.0f ? 0.0f : between;
    const float drop = (most < risen ? most : risen) * 0.75f;

    const float raised = foot.isLimited != 0 ? raisedBy(joint, foot, under, drop, weight) : 0.0f;

    Frame016c1128 moved(joint);
    moved = underRotation(offsetFrom(moved, from.unknown0), from.unknown10);
    moved.unknown0.y += raised - drop; /* 0x12859a4 to 0x12859bf */
    place(moved, into, moved);
    return moved;
}

/* key 1 is taken out of key 0, key 0 moved twice and key 1 placed under it again (0x1286f58 to
 * 0x1287179); then the two are kept in the second frame of their sets, key 1 in the pose's frame,
 * key 0 in key 1 (0x1287184 to 0x12873a9). One site: the three turned frames lie apart (0x340,
 * 0x320, 0x300) in places used outside it again */
inline void Object016d79a8::settleKeys()
{
    frames40.at(1) = localOf(frames40.at(1), frames40.at(0));
    FUN_014868f0();
    FUN_014868f0();
    place(frames40.at(1), frames40.at(0), frames40.at(1));

    kept(1, 1) = localOf(frames40.at(1), frame60);
    kept(0, 1) = localOf(frames40.at(0), frames40.at(1));
}

/* derived name: the rays' four points, two of each entry. Two sites, an arm each: 0x1283c9b to
 * 0x1283cc5 and 0x1283e31 to 0x1283e5b */
static inline void takePoints(Float4A (&points)[4], Array01343a80<Entry01288cff> &entries)
{
    for (int i = 0; i < 2; ++i) {
        points[2 * i] = entries.at(i).unknown0;
        points[2 * i + 1] = entries.at(i).unknown10;
    }
}

/* derived name: the point halfway between two, with the first's w (0x1283442, 0x1283550) */
static inline Float4A halfway(const Float4A &a, const Float4A &b)
{
    return Float4A((b.x + a.x) * 0.5f, (b.y + a.y) * 0.5f, (b.z + a.z) * 0.5f, a.w);
}

/* derived name: a value of the track written on the screen, empty in this build: its
 * colour is asked for (0x128277a, 0x1282838, 0x12828f6) */
static inline void drawParam(const Float4A &) {}

inline void Track016d7a88::walkShare(float target, float &share)
{
    FUN_0128e1e0(&share, target, 9.0f, control->step);
    if (restarted)
        share = target;
}

inline void Track016d7a88::walkSharesToOne()
{
    Vector4Loop whole(_mm_setzero_ps());
    whole[0] = 1.0f;
    whole[1] = 1.0f;
    whole[2] = 1.0f;
    if (restarted) {
        if (unknown7c == 1) {
            unknown90[0] = 1.0f; /* the pair ahead of the first (0x1282657, 0x1282663, 0x1282677) */
            unknown90[1] = 1.0f;
            unknown8c = 1.0f;
        } else {
            unknown8c = 0.0f;
            memset(unknown90, 0, sizeof(unknown90)); /* one store of both (0x12826d8) */
        }
    }
    /* derived name: the speed the shares are walked at (0x12826e4 to 0x12826fb) */
    const float speed = control->direction == 1 ? 8.0f : 10.0f;
    Vector4Loop shares;
    shares.set(unknown8c, unknown90[0], unknown90[1], 1.0f);
    FUN_0128e2b0(&shares, whole, speed, step());
    unknown8c = shares[0];
    unknown90[0] = shares[1];
    unknown90[1] = shares[2];
}

inline void Track016d7a88::walkSharesTo(float share, float behind, float ahead)
{
    if (restarted) {
        unknownd0 = 0.0f;
        memset(unknownd4, 0, sizeof(unknownd4)); /* one store of both (0x1283b0f) */
    }
    Vector4Loop sides;
    sides.set(unknownd0, unknownd4[0], unknownd4[1], 1.0f);
    Vector4Loop asked;
    asked.set(share, behind, ahead, 1.0f);
    FUN_0128e2b0(&sides, asked, 8.5f, step());
    unknownd0 = sides[0];
    unknownd4[0] = sides[1];
    unknownd4[1] = sides[2];
}

inline void Object016c2e58::offsetByWalk()
{
    Float4A walk;
    FUN_013e5710(walk, this);
    const float period = owner28->rateOf(name30)->values.step;
    track250.unknownc0 = Float4A(period * walk.x, period * walk.y, period * walk.z, walk.w);
}

inline void Object016c2e58::sidesOfWay(const Frame016c1128 &slope)
{
    /* derived names: how far and which way the track moves over the slope, in the slope's own
     * frame: none under one unit, all from two and a half (0x12836a2 to 0x12836c3) */
    const Entry01288cff *ends = &entriesc20.at(0);
    Float4 moving(directionInto(slope, track250.unknowna0).unaligned());
    const float *up = track250.unknown50;
    Float4A across;
    FUN_0128ea60(across, moving, up[0], up[1], up[2]);
    moving = across.unaligned();
    const float length = sqrtf(moving.x * moving.x + moving.y * moving.y + moving.z * moving.z);
    const float share = partBetween(length, 1.0f, 2.5f);
    if (fabsf(length) > 1e-10f) {
        const float scale = 1.0f / length;
        moving.x *= scale;
        moving.y *= scale;
        moving.z *= scale;
    }

    /* the two entries' first points, without what lies along the normal (0x1283738 to 0x12838f6) */
    Float4 first(pointInto(slope, ends[0].unknown0).unaligned());
    Float4 last(pointInto(slope, ends[1].unknown0).unaligned());
    FUN_0128ea60(across, first, up[0], up[1], up[2]);
    first = across.unaligned();
    Float4A acrossLast;
    FUN_0128ea60(acrossLast, last, up[0], up[1], up[2]);
    last = acrossLast.unaligned();

    /* the share goes to the side the last point lies on, by the angle from the way moved: ahead
     * under 90 degrees, behind over them (0x1283ab4 to 0x1283adc) */
    float ahead = 0.0f;
    float behind = 0.0f;
    if (share > 1e-10f) {
        const float x = last.x - first.x;
        const float z = last.z - first.z;
        const float y = last.y - first.y; /* the height last (0x1283917, 0x1283932, 0x128394e) */
        const float apart = sqrtf(x * x + z * z + y * y);
        if (apart > 0.1f) {
            const float degrees = degreesApart(moving, Float4(x, y, z, 0.0f));
            const float part = partBetween(apart, 0.1f, 0.4f);
            float under = 0.0f;
            float over = 0.0f;
            if (degrees < 90.0f)
                under = 1.0f - degrees / 90.0f;
            else
                over = (degrees - 90.0f) / 90.0f;
            behind = over * (part * share);
            ahead = under * (part * share);
        }
    }

    /* the track's own share and its two sides' walked there (0x1283aea to 0x1283be5) */
    track250.walkSharesTo(share, behind, ahead);
}

/* derived name: the slope's step: it goes along its axis as the feet's joints moved, less what the
 * legs lack, and its height follows (0x1285b62 to 0x1286671). A function of its own: its two legs
 * and what they have across the axis stand in four cells in the base ([rsp + 0x2d0], [rsp + 0x2e0],
 * [rsp + 0x2b0], [rsp + 0x2c0]: 0x1285fb0, 0x1285fa8, 0x1286064, 0x128605c), the first two used
 * again behind it (0x12873a0, 0x1287299). One site */
inline void Object016c2e58::raiseSlope()
{
    /* derived names: how far each foot's joint moved, in the slope's own space; both joints' points
     * go along the slope's axis by the larger height, by the first's where the two are less than
     * 0.001 apart (0x1285b62 to 0x1285ebc) */
    const AxisValue01353470 along = axisY(slopea90.frame20.unknown10.xyzw);
    /* derived name: each leg's length ahead of the move (0x1285bbf to 0x1285cac) */
    float lengths[2];
    for (int i = 0; i < 2; ++i) {
        const Float4A &start = slopea90.unknown8->vectors.at(i).floats();
        const Float4A &end = slopea90.unknown8->frames.at(i).unknown0;
        const float x = start.x - end.x;
        const float y = start.y - end.y;
        const float z = start.z - end.z;
        lengths[i] = sqrtf(x * x + y * y + z * z);
    }
    /* cleared ahead of the two calls that give them (0x1285cb9) */
    Float4A moves[2] = {Float4A::zero(), Float4A::zero()};
    moves[0] = turnedWay(rotationOf(slopea90), slopea90.unknown10->frames.at(0).unknown0,
                         slopea90.unknown8->frames.at(0).unknown0);
    moves[1] = turnedWay(rotationOf(slopea90), slopea90.unknown10->frames.at(1).unknown0,
                         slopea90.unknown8->frames.at(1).unknown0);
    int higher = 0;
    int other = 1;
    if (difference(moves[0].y, moves[1].y) >= 0.001f) {
        higher = moves[0].y > moves[1].y ? 0 : 1;
        other = moves[0].y > moves[1].y ? 1 : 0;
    }
    const float lift = moves[higher].y;
    for (int i = 0; i < 2; ++i) {
        Float4A &point = slopea90.unknown10->vectors.at(i).floats();
        const float x = point.x + along.x * lift;
        const float y = point.y + along.y * lift;
        const float z = point.z + along.z * lift;
        point.x = x;
        point.y = y;
        point.z = z;
    }

    /* each leg turned into the slope's space; what the two calls give is not read (0x1285f1f,
     * 0x1285f94) */
    turnedWay(rotationOf(slopea90), slopea90.unknown10->vectors.at(0).floats(),
              slopea90.unknown10->frames.at(0).unknown0);
    turnedWay(rotationOf(slopea90), slopea90.unknown10->vectors.at(1).floats(),
              slopea90.unknown10->frames.at(1).unknown0);

    /* derived names: what the other leg lacks to reach its foot, by a quarter more, and what the
     * higher foot's leg stands over its shortest: the lift is less by the smaller of the two
     * (0x1285f99 to 0x1286396) */
    const Float4A &otherEnd = slopea90.unknown10->frames.at(other).unknown0;
    const Float4A &otherStart = slopea90.unknown10->vectors.at(other).floats();
    const Float4A otherUnder =
        otherEnd + Vector0077bac0(acrossAxis(wayTo(otherStart, otherEnd), along).unaligned());
    const float otherHeight = reachHeight(slopea90.unknown10->frames.at(other).unknown0, otherUnder,
                                          lengths[other]); /* derived name */
    const float lacking =
        (lengthBetween(otherUnder, slopea90.unknown10->vectors.at(other).floats()) - otherHeight) *
        1.25f;
    const Float4A &higherEnd = slopea90.unknown10->frames.at(higher).unknown0;
    const Float4A &higherStart = slopea90.unknown10->vectors.at(higher).floats();
    const Float4A higherUnder =
        higherEnd + Vector0077bac0(acrossAxis(wayTo(higherStart, higherEnd), along).unaligned());
    const float longest = slopea90.unknown90[higher];
    const float shortest = longest * (lengths[higher] / longest < 0.45f ? 0.15f : 0.45f);
    const float higherHeight = reachHeight(slopea90.unknown10->frames.at(higher).unknown0,
                                           higherUnder, shortest); /* derived name */
    const float spare =
        lengthBetween(slopea90.unknown10->vectors.at(higher).floats(), higherUnder) - higherHeight;
    const Track016d7a88 *const track = slopea90.track;
    const float allowed = (1.0f - track->unknownd4[other]) * lacking;
    const float rise = lift - (spare < allowed ? spare : allowed);
    slopea90.frame40.unknown0 = Float4A(
        slopea90.frame20.unknown0.x + along.x * rise, slopea90.frame20.unknown0.y + along.y * rise,
        slopea90.frame20.unknown0.z + along.z * rise, slopea90.frame20.unknown0.w);
    slopea90.frame40.unknown10 = slopea90.frame20.unknown10;

    /* derived names: the slope's height follows the one asked for: the speed that would reach it in
     * one step mixed with the speed of the step before, the more of that one the further the two
     * directions lie apart, from 45 to 90 degrees (0x1286407 to 0x1286671) */
    float height = slopea90.frame40.unknown0.y;
    if (track->restarted) {
        slopea90.unknown9c = height;
        slopea90.unknown98 = height;
        slopea90.unknowna0 = 0.0f;
        slopea90.unknowna4 = 0.0f;
        slopea90.unknowna8 = 0.0f;
    } else {
        slopea90.unknown9c += track->unknownc0.y;
        slopea90.unknown98 += track->unknownc0.y;
        const float step = track->control->step;
        const float wanted =
            (height - slopea90.unknown9c) / step + slopea90.unknowna4 * track->value;
        const float before = slopea90.unknowna0;
        const float stride = 1.0f - track->unknownd0 * 0.25f;
        const float degrees =
            degreesApart(Float4(wanted, stride, 0.0f, 0.0f), Float4(before, stride, 0.0f, 0.0f));
        const float turned = partBetween(degrees, 45.0f, 90.0f);
        const float kept = (1.0f - turned) * 0.4f + turned * 0.75f;
        const float speed = (1.0f - kept) * wanted + kept * before;
        slopea90.unknown98 += speed * step;
        slopea90.unknown9c = height;
        slopea90.unknowna0 = speed;
        slopea90.unknowna4 = track->control->rate * 0.2f * (height - slopea90.unknown98);
        height = slopea90.unknown98;
    }
    slopea90.frame40.unknown0.y = height;
}

// NONMATCHING: written whole. 23748 bytes against 23647; 3596 of its 3885 instructions align
// with the base's 3849, registers and frame slots hidden, 2651 of them equal in place,
// registers and slots read (round 3132F, carried() named in the link's inlined
// list; without that line it stays a call). Its frame is 0x440 bytes, the base's
// 0x400. The rays' four values (0x1283ca9, 0x1283cb7, 0x1283cc5) are the base's highest cells
// under the canary, from 0x3a0. Open from earlier rounds and not read again: x's square and y's
// where a leg's reach is measured (0x12860e5), the axis's lanes behind the switch (0x1284daa).
// Open from round 3124F: the feet's running offset, which starts at 0x104 in the base (0x1284b38)
// and at 0 here; the copied frame at 0x1284cf8, in the shared place in the base (0x340), in another
// here. Open from round 3126F: the rotation's address at 0x128667b, whose store at 0x1286702 goes
// through the object here. Open from round 3128F: the shares' stores at 0x1282748 and 0x128275d,
// through the object in the base and through addresses made ahead here; the point copied whole at
// 0x1285760, in two halves here.
/* derived names: the track's three shares are walked to the record's (none
 * while the fade's state is 2), then its three at +0x8c to one, quicker while
 * it does not fade in; the first point of the first entry is laid on the plane
 * through the slope's first frame, across that frame's y axis */
void Object016c2e58::FUN_01282210()
{
    track250.kinds = unknown240->kinds;
    offsetByWalk();

    /* the fade's step and its start go through the table (0x1282339, 0x128238b) */
    Object016d7a88 &fade = track250;
    if (track250.control->restart != 0) {
        track250.unknown7c = 0;
        track250.duration = 0.2f;
    }
    fade.FUN_01486be0();
    if (track250.control->state == 2 && unknown240->kinds.kind == 11) {
        track250.restarted = 1;
        track250.value = 0.0f;
    }
    if (track250.control->state == 0)
        return;
    fade.FUN_013e84b0();
    track250.unknown70 = isWalkOffsetOn();

    track250.walkShare(track250.control->state == 2 ? 0.0f : unknown240->parts[0].share,
                       track250.unknown80);
    track250.walkShare(track250.control->state == 2 ? 0.0f : unknown240->parts[1].share,
                       track250.unknown84[0]);
    track250.walkShare(track250.control->state == 2 ? 0.0f : unknown240->parts[2].share,
                       track250.unknown84[1]);

    /* the track's speed over the slope, from where its frame stood before, less the walk's
     * offset; none where it starts anew (0x1282503 to 0x1282608) */
    if (track250.restarted) {
        track250.unknownb0 = track250.frame20.unknown0;
        track250.unknowna0 = Float4A::zero();
    } else {
        const Float4A &now = track250.frame20.unknown0;
        const Float4A &before = track250.unknownb0;
        const Float4A &walked = track250.unknownc0;
        const Float4A moved(-walked.x - before.x + now.x, -walked.y - before.y + now.y,
                            -walked.z - before.z + now.z, now.w);
        const float rate = 1.0f / track250.control->step;
        track250.unknowna0 = Float4A(rate * moved.x, rate * moved.y, rate * moved.z, moved.w);
        track250.unknownb0 = now;
    }

    track250.walkSharesToOne();

    /* three values written on the screen; the colours' indexes leave no trace (0x1282765 to
     * 0x12829b0) */
    if (track250.owner->_disp_param_2d) {
        drawParam(debugColor(0));
        drawParam(debugColor(1));
        drawParam(debugColor(2));
    }

    /* the slope's frame is the track's, or, once the fade is past its first state, lifted by the
     * walk from the height kept (0x12829b4 to 0x1282a2e) */
    slopea90.frame70 = track250.frame20;
    if (slopea90.track->control->state == 1)
        slopea90.frame20 = slopea90.frame70;
    else
        slopea90.frame20.unknown0.y = slopea90.unknown60 + slopea90.track->unknownc0.y;

    /* the three tracks' poses (0x1282a38 to 0x1282d71) */
    takePoses(trackc40, 6);
    takePoses(trackd30, 4);
    takePoses(tracke70, 4);

    /* the hip under the track's frame by the pose's first two keys, then each foot under the hip by
     * its leg's first three (0x1282d77 to 0x1283220) */
    recordb40.frame = track250.frame20;
    place(recordb40.frame, recordb40.frame, trackc40.kept(1, 0));
    place(recordb40.frame, recordb40.frame, trackc40.kept(0, 0));
    recordb40.frames.at(1) = recordb40.frame;
    recordb40.frames.at(0) = recordb40.frames.at(1);
    for (int i = 0; i < 3; ++i) {
        moveBy(recordb40.frames.at(0), trackd30.kept(i, 0));
        moveBy(recordb40.frames.at(1), tracke70.kept(i, 0));
    }

    /* the hip's two points, then each foot's entry: its joint, its toe, the point between them
     * (0x1283226 to 0x12835aa) */
    recordb40.vectors.at(0).floats() = pointOutOf(
        recordb40.frame.unknown0, recordb40.frame.unknown10, recordb40.unknown50.floats());
    recordb40.vectors.at(1).floats() = pointOutOf(
        recordb40.frame.unknown0, recordb40.frame.unknown10, recordb40.unknown60.floats());
    entriesc20.at(0).unknown0 = recordb40.frames.at(0).unknown0;
    entriesc20.at(0).unknown10 = pointOutOf(recordb40.frames.at(0).unknown0,
                                            recordb40.frames.at(0).unknown10, trackd30.placeOf(3));
    entriesc20.at(0).unknown20 = halfway(entriesc20.at(0).unknown0, entriesc20.at(0).unknown10);
    entriesc20.at(1).unknown0 = recordb40.frames.at(1).unknown0;
    entriesc20.at(1).unknown10 = pointOutOf(recordb40.frames.at(1).unknown0,
                                            recordb40.frames.at(1).unknown10, tracke70.placeOf(3));
    entriesc20.at(1).unknown20 = halfway(entriesc20.at(1).unknown0, entriesc20.at(1).unknown10);

    const Frame016c1128 &slope = slopea90.frame();
    sidesOfWay(slope);

    if (track250.control->state == 1) {
        const Frame016c1128 &frame = slopea90.frame();
        const AxisValue01353470 axis = axisY(frame.unknown10.xyzw);

        /* derived names: four rays along the slope's axis, one through each of the entries' points.
         * The kind is read ahead of the list's change (0x1283c35, 0x1283c58) */
        const int kind = track250.kind();
        track250.liste0.count = 4;
        Member013455b0 *rays = track250.liste0.items;
        if (kind == 4) {
            /* a landing: the points at their entry's height, less the offset (0x1283cce) */
            Float4A points[4] = {Float4A::zero(), Float4A::zero(), Float4A::zero(),
                                 Float4A::zero()};
            takePoints(points, entriesc20);
            /* derived name: both taken ahead of the points' change (0x1283cd8 to 0x1283ce8) */
            float heights[2];
            for (int i = 0; i < 2; ++i)
                heights[i] = entriesc20.at(i).unknown20.y - axis.y * _ray_offs_land;
            for (int i = 0; i < 2; ++i) {
                points[2 * i].y = heights[i];
                points[2 * i + 1].y = heights[i];
            }
            for (int i = 0; i < 4; ++i) {
                const Float4A &point = points[i];
                const float above = _ray_length_land_P;
                rays[i].rotation0 = Float4A(point.x + axis.x * above, point.y + axis.y * above,
                                            point.z + axis.z * above, point.w);
                const float below = _ray_length_land_M;
                rays[i].rotation10 = Float4A(point.x - axis.x * below, point.y - axis.y * below,
                                             point.z - axis.z * below, point.w);
            }
        } else {
            Float4A points[4] = {Float4A::zero(), Float4A::zero(), Float4A::zero(),
                                 Float4A::zero()};
            takePoints(points, entriesc20);

            /* the two lengths lie between a stand's and a run's by the track's own share (0x1283e64
             * to 0x1283ea2); each point is laid on the slope's plane ahead of its ray (0x1283f1e)
             * */
            const float running = track250.unknownd0;
            const float above =
                running * _ray_length_run_P + (1.0f - running) * _ray_length_stand_P;
            const float below =
                -((1.0f - running) * _ray_length_stand_M + running * _ray_length_run_M);
            const Float4A up(axis.x * above, axis.y * above, axis.z * above, 0.0f);
            const Float4A down(axis.x * below, axis.y * below, axis.z * below, 0.0f);
            for (int i = 0; i < 4; ++i) {
                FUN_0128e5a0(&points[i], axis, frame.unknown0);
                const Float4A &point = points[i];
                rays[i].rotation0 =
                    Float4A(point.x + up.x, point.y + up.y, point.z + up.z, point.w);
                rays[i].rotation10 =
                    Float4A(point.x + down.x, point.y + down.y, point.z + down.z, point.w);
            }
        }
        if (track250.liste0.count != 0) {
            View010ef7f0 view;
            view.data = track250.liste0.items;
            view.count = track250.liste0.count;
            view.unknownc = 0;
            view.unknown10 = track250.liste0.unknown14;
            FUN_0128ddf0(&view);
        }
    }

    if (track250.control->state == 1) {
        /* each foot stands at its entry's third point, laid on the slope's plane, the axis its
         * normal (0x1284269 to 0x12843ff) */
        const Frame016c1128 &stand = slopea90.frame();
        const AxisValue01353470 normal = axisY(stand.unknown10.xyzw);
        for (int i = 0; i < 2; ++i) {
            Float4A place(entriesc20.at(i).unknown20.unaligned());
            FUN_0128e5a0(&place, normal, stand.unknown0);
            feeta70.at(i).place = place;
            feeta70.at(i).normal.set(normal.x, normal.y, normal.z, normal.w);
        }

        /* a landing: at the entry's point, less the offset along the axis (0x1284415 to 0x12844e2)
         * */
        if (track250.kind() == 4) {
            for (int i = 0; i < 2; ++i) {
                const Float4A &point = entriesc20.at(i).unknown20;
                const float offset = _ray_offs_land;
                feeta70.at(i).place.set(point.x - normal.x * offset, point.y - normal.y * offset,
                                        point.z - normal.z * offset, point.w);
            }
        }

        /* each foot's two rays, 0x10 for the first and 1 for the second: where both hit, the first
     * counts only a tenth above the second (0x1284598 to 0x12845d8). The foot takes the height and
     * the normal of the one that counts */
        if (track250.liste0.count != 0) {
            const Member013455b0 *hits = track250.liste0.items;
            for (int i = 0; i < 2; ++i) {
                const Member013455b0 &one = hits[2 * i];
                const Member013455b0 &other = hits[2 * i + 1];
                int counts = (isHit(one) ? 0x10 : 0) | (isHit(other) ? 1 : 0);
                if (counts == 0x11) {
                    const float height =
                        lerpPoint(one.rotation0, one.rotation10, one.record20.unknown10).y;
                    const float otherHeight =
                        lerpPoint(other.rotation0, other.rotation10, other.record20.unknown10).y;
                    counts = height > otherHeight + 0.1f ? 0x10 : 1;
                }
                switch (counts) {
                case 0x10:
                    feeta70.at(i).place.set(
                        entriesc20.at(i).unknown0.x,
                        lerpPoint(one.rotation0, one.rotation10, one.record20.unknown10).y,
                        entriesc20.at(i).unknown0.z, 1.0f);
                    feeta70.at(i).normal = Float4A(one.record20.unknown0.unaligned());
                    feeta70.at(i).isLimited = 1;
                    break;
                case 1:
                    feeta70.at(i).place.set(
                        entriesc20.at(i).unknown10.x,
                        lerpPoint(other.rotation0, other.rotation10, other.record20.unknown10).y,
                        entriesc20.at(i).unknown10.z, 1.0f);
                    feeta70.at(i).normal = Float4A(other.record20.unknown0.unaligned());
                    feeta70.at(i).isLimited = 2;
                    break;
                default:
                    feeta70.at(i).isLimited = 0;
                    break;
                }
            }
        }
    } else {
        /* the foot keeps the point its last ray named (0x1284770, 0x1284861) */
        const Frame016c1128 &stand = slopea90.frame();
        const AxisValue01353470 normal = axisY(stand.unknown10.xyzw);
        for (int i = 0; i < 2; ++i) {
            Float4A place = Float4A::zero();
            switch (feeta70.at(i).isLimited) {
            case 1:
                place = entriesc20.at(i).unknown0;
                break;
            case 2:
                place = entriesc20.at(i).unknown10;
                break;
            default:
                place = entriesc20.at(i).unknown20;
                break;
            }
            FUN_0128e5a0(&place, normal, stand.unknown0);
            feeta70.at(i).place = place;
            feeta70.at(i).normal.set(normal.x, normal.y, normal.z, normal.w);
        }
    }

    /* derived name: a point of each foot's track, in its joint's space (0x1284924 to 0x1284955) */
    Float4A tips[2];
    tips[0] = trackd30.placeOf(3);
    tips[1] = tracke70.placeOf(3);

    /* the frames as they stood before this step (0x1284962 to 0x1284b2e) */
    recordbb0.frame = recordb40.frame;
    recordbb0.vectors = recordb40.vectors;
    recordbb0.frames = recordb40.frames;

    /* each foot set on the slope from its joint's place, then how far the place lies over the
     * foot's own frame: upright from 0.075 to 0.3 (0x1284b70 to 0x1284cce) */
    for (int i = 0; i < 2; ++i) {
        feeta70.at(i).unknown40 = recordb40.frames.at(i).unknown0;
        feeta70.at(i).FUN_0128cf70(slopea90.frame(), &entriesc20.at(i), track250.kind());
        Foot016c2ed8 &foot = feeta70.at(i);
        const Entry01288cff &ends = entriesc20.at(i);
        const AxisValue01353470 over = pointInto(foot.frame, foot.unknown40.floats());
        foot.unknown50 = over.y;
        foot.upright = partBetween(over.y, 0.075f, 0.3f);
        foot.FUN_0128d040();

        /* the first of the foot's two frames: the entry's point its kind names, laid on the plane
         * through the foot, turned to the foot's front about its axis (0x1284ce3 to 0x1284f2e) */
        const Frame016c1128 placed(foot.frame);
        const AxisValue01353470 front = axisX(placed.unknown10.xyzw);
        Vector4Loop up = foot.axis;
        Frame016c1128 &first = foot.frames[0]; /* its address made once (0x1284dae) */
        switch (foot.isLimited) {
        case 0:
        case 3:
            first.unknown0 = ends.unknown20;
            break;
        case 1:
            first.unknown0 = ends.unknown0;
            break;
        case 2:
            first.unknown0 = ends.unknown10;
            break;
        }
        /* derived name: the foot's place, its three lanes read behind the switch (0x1284d8c,
         * 0x1284d96, 0x1284da0); the w is not in the bytes */
        const Float4A through(foot.frame.unknown0.x, foot.frame.unknown0.y, foot.frame.unknown0.z,
                              1.0f);
        FUN_0128e5a0(&first.unknown0, up.floats(), through);
        look(first.unknown10.xyzw, front, Float4(up.floats()), 0x10);

        /* the second: the foot's place, turned about its normal (0x1284f32 to 0x1285075) */
        foot.frames[1].unknown0 = Float4A(foot.place.floats().unaligned());
        up.floats() = foot.normal.floats().unaligned();
        look(foot.frames[1].unknown10.xyzw, front, Float4(up.floats()), 0x10);

        /* the two frames drawn, the colours' indexes without a trace in the bytes; then the second
         * brought a share of the way from the first, unless the share is over one, and drawn again
         * (0x1285085 to 0x1285399) */
        FUN_0128e3b0(&feeta70.at(i), 1, debugColor(0), _disp_footPlane);
        FUN_0128e3b0(&feeta70.at(i), 0, debugColor(2), _disp_footPlane);
        const float weight = track250.value * track250.unknown90[i] * track250.unknown84[i];
        if (!(weight > 1.0f)) {
            Foot016c2ed8 &blended = feeta70.at(i);
            JointFrame013eb0a0 between;
            FUN_00f861d0(between, blended.frames[0], blended.frames[1], weight);
            setFrame(blended.frames[1], between);
        }
        FUN_0128e3b0(&feeta70.at(i), 0, debugColor(4), _disp_footPlane);

        recordbb0.frames.at(i) = carried(recordb40.frames.at(i), feeta70.at(i), tips[i], weight);
    }

    raiseSlope();

    /* the frame brought a share of the way from the slope's own, unless the share is over one
     * (0x128668b to 0x1286707); its height is kept */
    /* derived name: the slope's second frame, its address made once (0x1286683) */
    Frame016c1128 &brought = slopea90.frame40;
    const float weight = track250.value * track250.unknown8c * track250.unknown80;
    if (!(weight > 1.0f)) {
        JointFrame013eb0a0 between;
        FUN_00f861d0(between, slopea90.frame20, brought, weight);
        setFrame(brought, between);
    }
    slopea90.unknown60 = slopea90.frame40.unknown0.y;

    /* the frame before taken out of the slope's own frame and into the one it moved to, and its two
     * points laid by it from the places kept in its space (0x1286727 to 0x1286ae5) */
    const Frame016c1128 &own = slopea90.frame(); /* a copy (0x1286727, 0x1286736) */
    recordbb0.frame = underRotation(offsetFrom(recordbb0.frame, own.unknown0), own.unknown10);
    /* derived name: its two vectors read as four halves (0x1286868 to 0x1286880) */
    const Frame016c1128 turned(Float4A(slopea90.frame40.unknown0),
                               Float4A(slopea90.frame40.unknown10.xyzw));
    place(recordbb0.frame, turned, recordbb0.frame);
    recordbb0.vectors.at(0).floats() = pointOutOf(
        recordbb0.frame.unknown0, recordbb0.frame.unknown10, recordbb0.unknown50.floats());
    recordbb0.vectors.at(1).floats() = pointOutOf(
        recordbb0.frame.unknown0, recordbb0.frame.unknown10, recordbb0.unknown60.floats());

    /* the slope's two frames drawn (0x1286ae8 to 0x1286cee) */
    drawFrame(slopea90.frame20, debugColor(0), _disp_footPlane);
    drawFrame(slopea90.frame40, debugColor(2), _disp_footPlane);

    /* the pose takes the track's frame, through the table (0x1286d03) */
    Object016d79a8 &pose = trackc40;
    pose.FUN_013e7660(track250.frame20);

    /* key 1 placed under the pose's frame, key 0 under key 1 (0x1286d05 to 0x1286f55) */
    place(pose.frames40.at(1), pose.frame60, pose.kept(1, 0));
    place(pose.frames40.at(0), pose.frames40.at(1), pose.kept(0, 0));

    pose.settleKeys();

    /* each leg moved with the pose's first key so that its foot reaches its frame, the calls
     * through the table but one (0x12873af to 0x12876bb) */
    Frame016c1128 hip(pose.frames40.at(0));
    Track016d79e8 &firstLeg = trackd30; /* derived name */
    firstLeg.FUN_013e7660(hip);
    firstLeg.Object016d79e8::toWorld(0);
    firstLeg.reachTo(recordbb0.frames.at(0));
    firstLeg.FUN_01485df0();
    firstLeg.FUN_01486680();
    firstLeg.toLocal(1);
    drawLeg(firstLeg);
    Track016d79e8 &secondLeg = tracke70; /* derived name */
    secondLeg.FUN_013e7660(hip);
    secondLeg.Object016d79e8::toWorld(0);
    secondLeg.reachTo(recordbb0.frames.at(1));
    secondLeg.FUN_01485df0();
    secondLeg.FUN_01486680();
    secondLeg.toLocal(1);
    drawLeg(secondLeg);

    /* the slope's own move given to each of the bones kept: its place in the world moved, then
     * taken into its parent's space (0x12876be to 0x12879c1) */
    Float4A move = slopea90.frame40.unknown0;
    move.x -= slopea90.frame20.unknown0.x;
    move.y -= slopea90.frame20.unknown0.y;
    move.z -= slopea90.frame20.unknown0.z;
    for (unsigned i = 0; i < bonesfb0.size(); ++i) {
        Float4A point = Float4A::zero();
        track250.owner->FUN_013ce2d0(&point, bonesfb0.at(i), track250.owner->poses);
        const float x = point.x + move.x;
        const float y = point.y + move.y;
        const float z = point.z + move.z;
        point.x = x;
        point.y = y;
        point.z = z;
        Object016c2e58 *const model = track250.owner;
        const int parent = model->bone(bonesfb0.at(i))->parentIndex;
        const Float4A unit(VECTOR_W);
        Frame016c1128 under(unit, unit);
        if (parent != -1) {
            model->FUN_013ce2d0(&under.unknown0, parent, model->poses);
            model->FUN_013ce660(&under.unknown10, parent, model->poses);
        }
        point = pointInto(under, point);
        const int bone = bonesfb0.at(i);
        Object016c2e58 *const posed = track250.owner; /* read once (0x128797a) */
        Float4A &out = posed->poses[bone].transform.position;
        out = point;
        out.w = 1.0f;
        FUN_013d0160(&posed->world, bone, 1);
    }

    /* the three tracks' keys laid in the poses (0x12879c7 to 0x1287d90) */
    layPoses(trackc40);
    layPoses(trackd30);
    layPoses(tracke70);

    /* the track's frame kept, and the place in the world of each of the bones kept (0x1287d96 to
     * 0x1287e44) */
    framefe0 = track250.frame20;
    for (unsigned i = 0; i < bonesfb0.size(); ++i) {
        Object016c2e58 *const model = track250.owner;
        Frame016c1128 &kept = framesfc8.at(i);
        const int bone = bonesfb0.at(i);
        model->FUN_013ce2d0(&kept.unknown0, bone, model->poses);
        model->FUN_013ce660(&kept.unknown10, bone, model->poses);
    }
}
