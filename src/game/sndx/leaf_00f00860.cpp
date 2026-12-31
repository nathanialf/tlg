/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_arena.h"
#include "tlg_libc.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_slot.h"
#include "tlg_sndx_stream00f00860.h"
#include "tlg_types.h"

int FUN_00f01270(Object00f00860 *object); /* derived name; 0xf01270, not traced */

/* derived name: the stream's place in its requests moved `count` bytes: a
 * request played its number of times is left */
static inline void advanceRequests(Object00f00860 *object, u64 count) /* derived name */
{
    if (!object->requestCount)
        return;
    for (u64 done = 0; done < count;) {
        Request00f01cb0 *request = object->request();
        if (!request)
            break;
        const u64 step = smaller(count - done, request->size - object->requestOffset);
        object->requestOffset += step;
        if (request->size <= object->requestOffset) {
            object->requestOffset = 0;
            if (request->repeats <= ++object->requestPlayed) {
                object->requestPlayed = 0;
                object->requestRead = (object->requestRead + 1) % D_5a8e0e0->ringSize;
                --object->requestCount;
            }
        }
        done += step;
    }
}

/* derived name: the stream's write place moved `count` bytes through its
 * blocks */
static inline void advanceWrite(Object00f00860 *object, u32 count) /* derived name */
{
    if (!count)
        return;
    const Slot00f004c0 *blocks = object->blocks;
    u64 offset = object->writeOffset;
    for (u64 done = 0; done < count;) {
        const u32 step = smaller(count - done, blocks[object->writeBlock].size - offset);
        offset += step;
        if (blocks[object->writeBlock].size <= offset) {
            offset = 0;
            object->writeBlock = (object->writeBlock + 1) % object->blockCount;
        }
        done += step;
    }
    object->writeOffset = offset;
}

/* derived name: up to `count` bytes written to the stream, as far as its
 * limit leaves room: the write place moved through the blocks; a block
 * written up to its margin when the mark read ends there is closed early
 * (its size cut to the place written, the next block taken) or opened again */
void FUN_00f01930(Object00f00860 *object, u64 count) /* derived name */
{
    if (!count)
        return;
    object->written = 1;
    const u64 taken = smaller(count, object->limit - object->queued);
    advanceWrite(object, taken);
    const u64 queued = object->queued;
    const u8 index = object->writeBlock;
    Slot00f004c0 *block = &object->blocks[index];
    if (D_5a8e0e0->unknown198) {
        const u64 margin = object->unknown48;
        const u64 offset = object->writeOffset;
        const u64 size = block->size;
        const u64 limit = object->limit;
        if (offset == size - margin &&
            object->unknownc0 + taken == object->marks[object->mark].unknown18) {
            if (size == block->unknown20) {
                block->size = offset;
                object->limit = limit - margin;
                object->writeBlock = (index + 1) % object->blockCount;
                object->writeOffset = 0;
            } else {
                block->size = block->unknown20;
                object->limit = limit + margin;
            }
        }
    }
    object->queued = queued + taken;
    object->capacity += taken;
}

/* derived name: up to `count` bytes read off the stream's capacity: the
 * read place moved through the blocks, then through the requests; the bytes
 * read */
u32 FUN_00f01cb0(Object00f00860 *object, u64 count) /* derived name */
{
    const u64 taken = smaller(count, object->capacity);
    if (taken) {
        const Slot00f004c0 *blocks = object->blocks;
        u64 offset = object->readOffset;
        for (u32 done = 0; done < taken;) {
            const u32 step = smaller(taken - done, blocks[object->readBlock].size - offset);
            offset += step;
            if (blocks[object->readBlock].size <= offset) {
                offset = 0;
                object->readBlock = (object->readBlock + 1) % object->blockCount;
            }
            done += step;
        }
        object->readOffset = offset;
    }
    object->capacity -= taken;
    advanceRequests(object, taken);
    return taken;
}

/* derived name: a mark put in the stream's ring under its lock when the
 * ring has room and the place is not 0, then FUN_00f01270 run */
// NONMATCHING: 381 bytes for 397, 74/100: the base tests the ring's room (its two loads and the
// settings' after the lock, the canary's GOT reloaded with them in rbx, the object in r14) before
// the place; the build tests the place first and sinks the loads after it (object in rbx, the
// canary's pointer kept in r14). With the place written first the spills move ahead of the null
// test (worse). Three compiles
void FUN_00f00950(Object00f00860 *object, u64 unknown8, u64 unknown10, u64 place, int unknown1,
                  u64 unknown20, u64 unknown28) /* derived name */
{
    if (!object)
        return;
    sndxSpinLock(&object->lock);
    const u32 size = D_5a8e0e0->markRingSize;
    const u8 count = object->markCount;
    if (count < size && place) {
        const u8 index = object->markWrite;
        Mark00f01930 *mark = &object->marks[index];
        mark->set = 1;
        mark->unknown1 = unknown1;
        mark->unknown8 = unknown8;
        mark->unknown10 = unknown10;
        mark->unknown18 = place;
        mark->unknown20 = unknown20;
        mark->unknown28 = unknown28;
        object->markWrite = (index + 1) % size;
        object->markCount = count + 1;
        FUN_00f01270(object);
    }
    sndxSpinUnlock(&object->lock);
}

/* derived name: the stream is idle with its +0x3a set and `count` is 0 */
static inline bool finished(const Object00f00860 *object, u64 count) /* derived name */
{
    if (count)
        return false;
    if (object->markCount)
        return false;
    return object->unknown3a != 0;
}

/* derived name: the stream's state `ahead` bytes past its read place: the
 * blocks walked from the read place on locals, the run readable there (cut
 * to the request read's end), the request read; FUN_00f01270 run while the
 * stream holds marks */
// NONMATCHING: 377 bytes for 377, 99/121, blocks and order equal but the zeros of the two joins:
// the base clears the room before the request's +0x18 in the short arm and holds the request
// offset's zero (edx) across the request test, the build the +0x18's (esi); the loop keeps the
// block's size in rdx for the base's rbp. The joins' order follows the locals' declaration order
// (declared data, +0x18, room, offset the arms are the base's with other registers, 379 bytes).
// Four compiles
void FUN_00f01b30(Object00f00860 *object, u32 ahead, State00f00ae0 *state) /* derived name */
{
    if (state)
        sndxClear(state, sizeof(State00f00ae0));
    u8 *data = 0;
    u64 room = 0;
    u32 requestOffset = 0;
    u64 requestSize = 0;
    u64 unknown30 = 0;
    void *unknown38 = 0;
    const u64 capacity = object->capacity;
    if (capacity > ahead) {
        u32 offset = object->readOffset;
        const Slot00f004c0 *blocks = object->blocks;
        u32 index = object->readBlock;
        for (u32 done = 0; done < ahead;) {
            const u64 size = blocks[index].size;
            const u32 step = smaller(ahead - done, size - offset);
            offset += step;
            if (size <= offset) {
                offset = 0;
                index = (index + 1) % object->blockCount;
            }
            done += step;
        }
        u32 run = smaller(capacity - ahead, blocks[index].size - offset);
        data = blocks[index].data + offset;
        if (object->requestCount) {
            const Request00f01cb0 *request = &object->requests[object->requestRead];
            requestOffset = object->requestOffset;
            requestSize = request->size;
            unknown30 = request->unknown10;
            run = smaller(run, requestSize - requestOffset);
            unknown38 = request->unknown18;
        }
        room = run;
    }
    if (state) {
        const u64 queued = object->queued;
        state->drained = finished(object, queued);
        state->ended = finished(object, capacity);
        state->data = data;
        state->queued = queued - ahead;
        state->room = room;
        state->requestOffset = requestOffset;
        state->requestSize = requestSize;
        state->unknown30 = unknown30;
        state->unknown38 = unknown38;
    }
    if (object->markCount)
        FUN_00f01270(object);
}

/* derived name: FUN_00f01270's result on the object under its lock; -7
 * without an object */
int FUN_00f00860(Object00f00860 *object) /* derived name */
{
    if (!object)
        return -7;
    sndxSpinLock(&object->lock);
    const int result = FUN_00f01270(object);
    sndxSpinUnlock(&object->lock);
    return result;
}

/* derived name: a stream given back: its stop callback run once, its data
 * waited for while +0xc8 is set (FUN_00f00860 until it fails, a
 * millisecond between), its close callback run, its owner's reader let go,
 * its blocks given back to their pools, and the stream moved onto the
 * runtime's ring of streams under that ring's lock. Nothing without a
 * stream. */
void FUN_00f00600(Object00f00860 *object) /* derived name */
{
    if (!object)
        return;
    if (!object->stopped) {
        if (Callbacks00f00600 *callbacks = object->callbacks)
            if (callbacks->stop)
                callbacks->stop(object->id, object->unknownd0, object->unknownd8);
        object->stopped = 1;
    }
    FUN_00f00860(object);
    while (object->unknownd0 && object->unknownc8 && FUN_00f00860(object) >= 0) {
        sceKernelUsleep(1000);
        FUN_00f00860(object);
    }
    if (object->unknownd0) {
        if (Callbacks00f00600 *callbacks = object->callbacks)
            if (callbacks->close)
                callbacks->close(object->id, object->unknownd0, object->unknownd8);
    }
    if (Owner00f00600 *owner = object->owner) {
        sndxReadUnlock(&owner->readers);
        object->owner = 0;
    }
    for (unsigned i = 0; i < object->blockCount; ++i)
        FUN_00f004c0(&object->blocks[i]);
    object->blockCount = 0;
    memset(&object->unknown80, 0, 0x20);
    object->unknown20 = 0;
    sndxSpinLock(&D_5a8e0e0->streamLock);
    Settings05a8e0e0 *settings = D_5a8e0e0;
    Link05a8e0e0 *ring = &settings->streamRing;
    ringRemove(&object->link);
    ringInsert(ring, &object->link);
    sndxSpinUnlock(&settings->streamLock);
}

/* derived name: FUN_00f01b30 on the object with 0 and the argument, under
 * its lock; 0, -7 without an object */
int FUN_00f00bf0(Object00f00860 *object, State00f00ae0 *unknown1) /* derived name */
{
    if (!object)
        return -7;
    sndxSpinLock(&object->lock);
    FUN_00f01b30(object, 0, unknown1);
    sndxSpinUnlock(&object->lock);
    return 0;
}

/* derived name: the object's state taken by FUN_00f01b30 under its lock,
 * its word at +0x10 given back when there is a place for it; 0, -7 without
 * an object */
/* The state is declared at the top (the file is C): its lifetime ends at the
 * shared return, where the base reads the canary after the join (0xf00bca).
 * The lock is the macro's, as FUN_00f00e10's: the count of tries is placed
 * below the state (0xf00b13 [rbp-0x74], the state at [rbp-0x70]) */
int FUN_00f00ae0(Object00f00860 *object, u64 *value) /* derived name */
{
    State00f00ae0 state;
    if (!object)
        return -7;
    SNDX_SPIN_LOCK(&object->lock);
    FUN_00f01b30(object, 0, &state);
    sndxSpinUnlock(&object->lock);
    if (value)
        *value = state.queued;
    return 0;
}

/* derived name: up to `count` taken off what the object has queued, under
 * its lock: FUN_00f01cb0 told the room there is then, when there is any,
 * and FUN_00f01270 run while the object holds marks */
void FUN_00f00cf0(Object00f00860 *object, u64 count) /* derived name */
{
    if (!object)
        return;
    sndxSpinLock(&object->lock);
    const u64 queued = object->queued;
    const u32 taken = smaller(count, queued);
    object->queued = queued - taken;
    if (object->capacity > object->queued)
        FUN_00f01cb0(object, object->capacity - object->queued);
    if (object->markCount)
        FUN_00f01270(object);
    sndxSpinUnlock(&object->lock);
}

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name (leaf_00ed1a40.cpp) */

/* derived name: up to `count` bytes of the stream looked at without taking them, under its lock:
 * FUN_00f00e10's steps up to its copy (0xee1256 to 0xee1301 in FUN_00ee10d0) */
void peekStream(Object00f00860 *object, u8 *destination, u64 count) /* derived name */
{
    if (!object)
        return;
    SNDX_SPIN_LOCK(&object->lock);
    for (u32 done = 0; done < count;) {
        State00f00ae0 state;
        FUN_00f01b30(object, done, &state);
        const u32 step = smaller(state.room, count - done);
        if (!step)
            break;
        FUN_00ed1a40(destination + done, state.data, step);
        done += step;
    }
    sndxSpinUnlock(&object->lock);
}

/* derived name: up to `count` bytes read out of the stream into
 * `destination` under its lock, a run at a time: the state at the bytes
 * read so far (FUN_00f01b30), its run copied and taken off what is queued
 * as FUN_00f00cf0 takes it; no run left ends it. The lock is the macro's:
 * the count of tries cleared (0xf00e43) before the lock's address is taken
 * (0xf00e4a) */
void FUN_00f00e10(Object00f00860 *object, u8 *destination, u64 count) /* derived name */
{
    if (!object)
        return;
    SNDX_SPIN_LOCK(&object->lock);
    for (u32 done = 0; done < count;) {
        State00f00ae0 state;
        FUN_00f01b30(object, done, &state);
        const u32 step = smaller(state.room, count - done);
        if (!step)
            break;
        FUN_00ed1a40(destination + done, state.data, step);
        const u64 queued = object->queued;
        object->queued = queued - smaller(step, queued);
        if (object->capacity > object->queued)
            FUN_00f01cb0(object, object->capacity - object->queued);
        if (object->markCount)
            FUN_00f01270(object);
        done += step;
    }
    sndxSpinUnlock(&object->lock);
}
