/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_frames013fb310.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_game_object0140dc00.h"
#include "tlg_game_object016c1520.h"
#include "tlg_game_mutex.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_device_thunk.h"
#include "tlg_sce_kernel.h"

/* derived names: FUN_010ef520 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 2 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_5ad2850(D_15cb5dd, false);
Name D_5ad2854(D_15cb5e6, false);

/* derived names: 0x70 bytes, 16-byte aligned: three pairs of a vector set to
 * zero and one set to this unit's VECTOR_W, then a pointer cleared, by the
 * default constructor; not traced further. */
struct Element0140d5c0 { /* derived name */

    Element0140d5c0()
        : unknown0(_mm_setzero_ps()), unknown10(VECTOR_W.v), unknown20(_mm_setzero_ps()),
          unknown30(VECTOR_W.v), unknown40(_mm_setzero_ps()), unknown50(VECTOR_W.v), unknown60(0)
    {
    }

    Vec4 unknown0;   /* +0x0 */
    Vec4 unknown10;  /* +0x10 */
    Vec4 unknown20;  /* +0x20 */
    Vec4 unknown30;  /* +0x30 */
    Vec4 unknown40;  /* +0x40 */
    Vec4 unknown50;  /* +0x50 */
    void *unknown60; /* +0x60 */
};

/* FUN_0140d5c0: sets the count of an array of them (tlg_game_array.h's
 * resize). Called from 3 sites in 2 functions (FUN_010d9730, FUN_0140d390). */
template void Array05943280<Element0140d5c0>::resize(unsigned);

/* derived name: this file's frame entry (tlg_game_frames013fb310.h): one
 * element type per file, as the base holds one resize of them per file */
struct FrameEntry010ef520 : FrameEntry013fb310 { /* derived name */
};

/* FUN_0140d8d0 */
template void Array05943280<FrameEntry010ef520>::resize(unsigned);

/* derived name: this file's frame set (tlg_game_frames013fb310.h) */
struct FrameSet010ef520 : FrameSet013fa8d0 { /* derived name */
    FrameSet010ef520();
};

/* FUN_0140d2b0 */
FrameSet010ef520::FrameSet010ef520()
{
    frames.resize(4);
}

/* derived name: FUN_010ef6e0 makes every frame set of a poser (tlg_game_frames013fb310.h)
 * 3 frames long, the array's resize in line with this file's VECTOR_W (its
 * callers FUN_010d9730 and FUN_010dbbd0 are not written) */
void FUN_010ef6e0(FramePoser013fccf0 *self) /* derived name */
{
    for (unsigned i = 0; i < self->count; ++i)
        self->sets.at(i).frames.resize(3);
}

/* derived name: slot 0 of Object016d5a48, its key function: the base holds
 * one body for it and 64 other slots (FUN_013e7660, leaf_013e7660.cpp), so
 * this definition is not a row; it makes the unit emit the class's vtable,
 * which the link stage merges with the identical one of Part016d5a48
 * (tlg_game_object0140dc00.h) */
void Object016d5a48::FUN_013e7660(const Frame016c1128 &frame)
{
    frame60 = frame;
}

/* FUN_01411be0: FUN_013ef390's body (func_0101dcc0.cpp) with this file's VECTOR_W */
Object016d5a48::Object016d5a48(unsigned count) : model(0), count(count)
{
    values10.resize(count);
    sets28.resize(count);
    frames40.resize(count);
    values80.resize(count);
    for (u8 key = 0; key < count; ++key) {
        values10[key] = 0;
        values80[key] = 0;
        frames40[key].unknown0 = _mm_setzero_ps();
        frames40[key].resetSecond();
    }
}

/* derived names: the types of the four components an object of
 * Object016c1520 finds on its node (FUN_010e9860) */
extern Type00503fb0 *D_57db090;
extern Type00503fb0 *D_5814678;
extern Type00503fb0 *D_5814e08;
extern Type00503fb0 *D_5829020;

/* derived names: the worker a run hands its pass to while the owner keeps
 * its objects waiting: a semaphore signalled for it, one waited on for its
 * answer, then, under the mutex, the count of the passes asked one less
 * (0x10e9ec4 to 0x10e9f49) */
extern SceKernelSema D_5823558;
extern SceKernelSema D_5823568;
extern Mutex013847e0 D_5823570;
extern int D_58235a8;

/* derived names: what FUN_010ef7f0 is handed for an element of the run's
 * array (0x10ea40d: its pointer and count, a zero and its int at +0x14) */
struct View010ef7f0 { /* derived name */
    void *data;
    int count;
    int unknownc;
    int unknown10;
};

void FUN_010ef7f0(View010ef7f0 *view); /* derived name: not traced */

/* derived names: an object of Object016c1520 bound to the context's node in
 * its first pass 1: the components of the four types, the node, the
 * owner's pointer at +0xb8 and its waiter, the object entered in the
 * owner's array of references (0x10e9bf0 to 0x10e9e66) */
static void bind(Object016c1520 *object, Context016b4560 *context) /* derived name */
{
    Object016b85e0 *node = context->node;
    object->componentc0 = node->component(D_57db090);
    object->node240 = node;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
    object->unknown248 = holder->unknownb8;
    holder->held.add(Ref00503fb0<Object016b9108>(object));
    object->componentc8 = node->component(D_5814678);
    object->componentd0 = node->component(D_5814e08);
    object->componentd8 = node->component(D_5829020);
    object->owner250 = static_cast<Owner00f707b0 *>(object->owner.get());
    object->waiter258 = object->owner250->unknown188;
}

/* derived names: the object's run in a pass of the maker's slot 5, inlined
 * there (a file's static with one caller): bound in its first pass 1, then,
 * while the owner lets it, its slots and rates set up and the pass run; an
 * owner that holds its objects has the pass handed to the worker instead */
static void run(Object016c1520 *object, Context016b4560 *context) /* derived name */
{
    const int pass = context->pass678;
    if (pass == 1) {
        if (!object->bound224)
            bind(object, context);
    } else if (!object->active220)
        return;
    Owner00f707b0 *holder = static_cast<Owner00f707b0 *>(object->owner.get());
    if (!holder || !object->componentc0)
        return;
    if (holder->unknownb0 || object->unknown1ac) {
        if (pass == 2)
            return;
        Waiter010e9860 *waiter = object->waiter258;
        if (waiter->unknownaf28) {
            scePthreadSelf(); /* asked before the semaphores and not kept (0x10e9ec4) */
            sceKernelSignalSema(D_5823558, 1);
            sceKernelWaitSema(D_5823568, 1, 0);
            {
                MutexLock013847e0 lock(D_5823570);
                --D_58235a8;
            }
            waiter->unknownaf2c = 1;
        }
        return;
    }
    object->FUN_013cd810(context, holder, object->name210, pass != 2);
    if (pass == 1 && !object->bound224) {
        holder->startRate(object->name210);
        object->readRate();
        object->makeSlots();
        object->FUN_010dbbd0();
        object->active220 = 1;
    } else {
        object->readRate();
        object->resetSlots();
    }
    if (object->done214)
        return;
    if (pass == 1) {
        object->FUN_010ddf10();
        const int count = object->array108.size();
        for (int i = 0; i < count; ++i) {
            Element013cd320 &element = object->array108[i];
            if (element.unknown8) {
                View010ef7f0 view = {element.unknown0, element.unknown8, 0, element.unknown14};
                FUN_010ef7f0(&view);
            }
            if (object->array108[i].unknown20)
                object->FUN_013cdc40(&object->array108[i]);
        }
    } else
        object->FUN_013cd5c0();
    if (pass == 2 && !object->bound224)
        object->bound224 = 1;
}

/* derived names: slot 5, the slot 5 of FUN_00fc5680 (leaf_00fc5a20.cpp) for
 * the objects of Object016c1520's type, the object's run inlined */
// NONMATCHING: 450/766 in a mini module (3118 bytes, base 3137): the rate's 1/30 and 30.0f are stored as one paired qword (movabs) where the base keeps two dword stores, and the values' 0x1c clear is cut short by the stores after it (one vmovups where the base has two overlapping); the rate push's growth reads the block's owner with the null default (`cmp edx, 0xa`, the open split of tlg_game_block.h); the slot loop has two first iterations peeled where the base has three; register choices around them
void Object016c1558::slot5(Context016b4560 *context)
{
    if (!context)
        return;
    Owner00f707b0 *owner = static_cast<Owner00f707b0 *>(context->component670);
    void *group = context->group668;
    Object016c1520 *object = static_cast<Object016c1520 *>(owner->object(name.index));
    if (!object) {
        Entry00f516f0 entry;
        object = static_cast<Object016c1520 *>(
            D_5945a38->object(Name(), reinterpret_cast<Type00503fb0 *>(D_5ad1ef8.first)));
        if (object) {
            entry.object = object;
            entry.name = name;
            owner->registry.push(entry);
            object->registry = &owner->registry;
            object->maker = this;
            object->held.set(group);
            object->owner = AtomicRef0045c470<Object016b9108>(owner);
        }
    }
    if (context->code == fourCharCode('X', 'A', 'A', 'S') && context->topTransform() &&
        (context->mode4 == 2 || context->mode4 == 3))
        run(object, context);
}
