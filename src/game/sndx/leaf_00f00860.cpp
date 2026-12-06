/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_slot.h"
#include "tlg_types.h"

/* derived names: an entry of a stream's ring of requests (FUN_00f01a70's
 * Request00f01a70), 32 bytes: how many times it is to be played and its size */
struct Request00f01cb0 { /* derived name */
    u8 repeats;          /* +0x0 */
    u64 size;            /* +0x8 */
    u64 unknown10;       /* +0x10 */
    void *unknown18;     /* +0x18 */
};

/* derived names: an entry of a stream's ring of marks, 48 bytes, filled in
 * by FUN_00f00950: set, then the values it is given */
struct Mark00f01930 { /* derived name */
    u8 set;           /* +0x0: 1 once filled in */
    u8 unknown1;      /* +0x1 */
    u64 unknown8;     /* +0x8 */
    u64 unknown10;    /* +0x10 */
    u64 unknown18;    /* +0x18: the place it marks */
    u64 unknown20;    /* +0x20 */
    u64 unknown28;    /* +0x28 */
};

/* derived names: the callbacks a stream is given, each called with the
 * stream's id and its two words at +0xd0 and +0xd8 (FUN_00f00600) */
struct Callbacks00f00600 { /* derived name */
    u8 unknown0[0x8];
    void (*close)(int id, void *unknownd0, void *unknownd8); /* +0x8 */
    u8 unknown10[0x10];
    void (*stop)(int id, void *unknownd0, void *unknownd8); /* +0x20 */
};

/* derived names: what a stream holds at +0x30, its count of readers at +0x14 */
struct Owner00f00600 { /* derived name */
    u8 unknown0[0x14];
    s32 readers; /* +0x14 */
};

/* derived names: a stream with a lock word at +0x18 (sndxSpinLock's): a ring
 * of blocks written at one place and read at another, and a ring of
 * requests; a link of the runtime's ring of streams first */
struct Object00f00860 { /* derived name */
    Link05a8e0e0 link;  /* +0x0 */
    u8 unknown10[0x8];
    s32 lock; /* +0x18 */
    u8 unknown1c[0x4];
    u64 unknown20; /* +0x20 */
    int id;        /* +0x28: what the callbacks are given */
    u8 unknown2c[0x4];
    Owner00f00600 *owner; /* +0x30 */
    u8 written;           /* +0x38: set once bytes have been written */
    u8 stopped;           /* +0x39: set once the stop callback has run */
    u8 unknown3a;         /* +0x3a */
    u8 unknown3b[0xd];
    u64 unknown48;        /* +0x48 */
    Slot00f004c0 *blocks; /* +0x50 */
    u8 blockCount;        /* +0x58 */
    u8 writeBlock;        /* +0x59 */
    u8 readBlock;         /* +0x5a */
    u8 unknown5b[0x5];
    u64 writeOffset;           /* +0x60: in the block written */
    u64 readOffset;            /* +0x68: in the block read */
    u64 queued;                /* +0x70 */
    u64 capacity;              /* +0x78 */
    u64 unknown80;             /* +0x80 */
    u64 unknown88;             /* +0x88 */
    u64 unknown90;             /* +0x90 */
    u64 limit;                 /* +0x98: the most it queues */
    Request00f01cb0 *requests; /* +0xa0 */
    u8 requestCount;           /* +0xa8 */
    u8 requestPlayed;          /* +0xa9: the times the request read has been played */
    u8 unknownaa;
    u8 requestRead;      /* +0xab: the request read */
    u32 requestOffset;   /* +0xac: the place in the request read */
    Mark00f01930 *marks; /* +0xb0 */
    u8 markCount;        /* +0xb8: the marks held */
    u8 unknownb9;
    u8 markWrite; /* +0xba: the mark filled in next */
    u8 mark;      /* +0xbb: the mark FUN_00f01930 compares */
    u8 unknownbc[0x4];
    u64 unknownc0; /* +0xc0 */
    int unknownc8; /* +0xc8: while it is set a stream given back waits for its data */
    u8 unknowncc[0x4];
    void *unknownd0; /* +0xd0 */
    void *unknownd8; /* +0xd8 */
    u8 unknowne0[0x8];
    Callbacks00f00600 *callbacks; /* +0xe8 */

    /* derived name: the request read, when there is one */
    Request00f01cb0 *request() /* derived name */
    {
        return requestCount ? &requests[requestRead] : 0;
    }
};

int FUN_00f01270(Object00f00860 *object); /* derived name; 0xf01270, not traced */

/* derived name: the smaller of two counts */
static inline u32 smaller(u32 a, u32 b)
{
    return a < b ? a : b;
}

/* derived name: the stream's read place moved `count` bytes through its
 * blocks */
static inline void advanceRead(Object00f00860 *object, u32 count) /* derived name */
{
    if (!count)
        return;
    const Slot00f004c0 *blocks = object->blocks;
    u64 offset = object->readOffset;
    for (u32 done = 0; done < count;) {
        const u64 size = blocks[object->readBlock].size;
        const u32 step = smaller(count - done, size - offset);
        offset += step;
        if (size <= offset) {
            offset = 0;
            object->readBlock = (object->readBlock + 1) % object->blockCount;
        }
        done += step;
    }
    object->readOffset = offset;
}

/* derived name: the stream's place in its requests moved `count` bytes: a
 * request played its number of times is left */
static inline void advanceRequests(Object00f00860 *object, u64 count) /* derived name */
{
    if (!object->requestCount || !count)
        return;
    const Settings05a8e0e0 *settings = D_5a8e0e0;
    for (u64 done = 0; done < count;) {
        Request00f01cb0 *request = object->request();
        if (!request)
            break;
        const u64 size = request->size;
        const u32 step = smaller(count - done, size - object->requestOffset);
        object->requestOffset += step;
        if (size <= object->requestOffset) {
            object->requestOffset = 0;
            if (request->repeats <= ++object->requestPlayed) {
                object->requestPlayed = 0;
                object->requestRead = (object->requestRead + 1) % settings->ringSize;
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
        const u64 size = blocks[object->writeBlock].size;
        const u32 step = smaller(count - done, size - offset);
        offset += step;
        if (size <= offset) {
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
// NONMATCHING: 319 bytes for 318, blocks, order and the tail equal; one allocation class in the
// blocks' loop: the base keeps the bytes left in rbx, the block's size in r15, the place in r14
// and the step in rbx (`mov ebx, esi`), the build rsi, r12, r15 and r14 (`mov r14d, ebx`, the
// byte). Five compiles; not chased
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
// NONMATCHING: 327 bytes for 327, two classes. (1) The requests' guard: the base tests the
// request count, then the bytes, then loads the settings pointer in the loop's preheader; the
// build tests the bytes first (`and i1 count, requests` after instcombine). With the two tests
// apart and the pointer read in the loop the tests are in the base's order and the load stays
// in the loop (not hoisted with the pointer external, nor as a static of the unit: measured).
// (2) The blocks' loop ends `cmp count, done; ja` in the base, `cmp done, count; jb` here
// (r14 for the block's size in the base, rbp here). Six compiles
u32 FUN_00f01cb0(Object00f00860 *object, u64 count) /* derived name */
{
    const u64 taken = smaller(count, object->capacity);
    advanceRead(object, taken);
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

/* derived name: what FUN_00f01b30 fills in (0x40 bytes): the stream as its
 * reader finds it some bytes ahead of the read place */
struct State00f00ae0 { /* derived name */
    u8 drained;        /* +0x0: nothing queued, the stream idle and its +0x3a set */
    u8 ended;          /* +0x1: nothing to read, the stream idle and its +0x3a set */
    u8 *data;          /* +0x8: the place read */
    u64 queued;        /* +0x10: what is queued past the place */
    u64 room;          /* +0x18: the bytes readable in one run there */
    u32 requestOffset; /* +0x20: the place in the request read */
    u64 requestSize;   /* +0x28: the request read's size */
    u64 unknown30;     /* +0x30: the request's +0x10 */
    void *unknown38;   /* +0x38: the request's +0x18 */
};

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
        clearMemory(state, sizeof(State00f00ae0));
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
// NONMATCHING: 601 bytes for 601, 141/157, two scheduling classes. (1) The base stores +0x20
// after the 32-byte zero of +0x80 to +0x9f, the build before it (either source order: MemCpyOpt
// merges the four stores into a memset put where its scan stops, past the +0x20 store; a store
// the scan cannot take, or a memset of its own in the source, would keep the order; not
// compiled). (2) The ring's address: the base forms `lea rax, [rcx+0x70]` before the unlink's
// test (the ring's address taken before ringRemove), the build after it.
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
    object->unknown20 = 0;
    object->unknown80 = 0;
    object->unknown88 = 0;
    object->unknown90 = 0;
    object->limit = 0;
    sndxSpinLock(&D_5a8e0e0->streamLock);
    Settings05a8e0e0 *settings = D_5a8e0e0;
    ringRemove(&object->link);
    ringInsert(&settings->streamRing, &object->link);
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
// NONMATCHING: the returned 0 is formed after the store (`xor eax, eax` in the join) and the
// canary's GOT load before the test; the base the other way round (4 instructions)
int FUN_00f00ae0(Object00f00860 *object, u64 *value) /* derived name */
{
    if (!object)
        return -7;
    State00f00ae0 state;
    sndxSpinLock(&object->lock);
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

void FUN_00ed1a40(void *buffer, const void *data, u64 size); /* derived name (leaf_00f170d0.cpp) */

/* derived name: up to `count` bytes read out of the stream into
 * `destination` under its lock, a run at a time: the state at the bytes
 * read so far (FUN_00f01b30), its run copied and taken off what is queued
 * as FUN_00f00cf0 takes it; no run left ends it */
// NONMATCHING: 434 bytes for 434, 108/114, scheduling only: the base clears the lock's count of
// tries (`mov dword [rbp-0x70], 0`) before the lock's address and the two spills (object at
// -0x88, the lock's address at -0x90), the build after them. Two compiles
void FUN_00f00e10(Object00f00860 *object, u8 *destination, u64 count) /* derived name */
{
    if (!object)
        return;
    sndxSpinLock(&object->lock);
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
