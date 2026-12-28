/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_device_thunk.h"
#include "tlg_game_array.h"
#include "tlg_game_bhvnode.h"
#include "tlg_game_entry00588100.h"
#include "tlg_game_machine005888f0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_play00587130.h"
#include "tlg_game_readlock.h"

/* derived names: the value a clip keeps in the owner's list: its time, the
 * time in frames and a word cleared when the clip starts */
struct ClipValue586470 { /* derived name */
    float time;          /* +0x0 */
    float frame;         /* +0x4 */
    int unknown8;        /* +0x8 */
};

struct Blend00c12650;
int FUN_00c12650(const Blend00c12650 *blend, AnimationClip *track, float *time0,
                 float *time1); /* derived name */
int FUN_00c127a0(Blend00c12650 *blend, AnimationClip *track, const float *time,
                 int find);                                       /* derived name */
int FUN_00587130(void *vm, const CallArguments583950 *arguments); /* derived name */

/* derived name: the number of a marker named "sm_<digit>", else -1 */
static inline int sectionOf(const Object016b7c98 *marker)
{
    const unsigned tag = *reinterpret_cast<const unsigned *>(marker->marker.string());
    return (tag & 0xffffff) == 0x5f6d73 ? int(tag >> 24) - '0' : -1;
}

/* derived name: the frame of the clip's marker of a section, else the
 * clip's first frame (its last one with `last`), read under the clip's lock
 * (the first frame read after the lock is taken, 0x5866e0) */
static inline int sectionFrame(AnimationClip *clip, int section, bool last)
{
    FUN_01331c10(&clip->lock);
    int frame = last ? clip->endFrame : clip->startFrame;
    const Ref00503fb0<Object016b9108> *const end = clip->AnimationMarker.end();
    for (const Ref00503fb0<Object016b9108> *k = clip->AnimationMarker.begin(); k != end; ++k) {
        const Object016b7c98 *marker = static_cast<const Object016b7c98 *>(k->get());
        if (sectionOf(marker) == section) {
            frame = marker->startFrame;
            break;
        }
    }
    __sync_fetch_and_sub(&clip->lock.count, 1);
    return frame;
}

/* derived names: the clip's first frame, and its last: its own, else the
 * key's last */
static inline unsigned firstFrame(const AnimationClip *clip)
{
    return clip->startFrame < 0 ? 0 : clip->startFrame;
}

static inline unsigned lastFrame(const AnimationClip *clip)
{
    const unsigned frames = clip->dataBind.get() ? clip->dataBind.get()->frames - 1 : 0;
    return clip->endFrame < 0 ? frames : clip->endFrame;
}

/* derived name: an entry appended to an array, where there is one */
static inline void addTo(Array05943280<Entry00588100> *entries, Entry00588100 entry)
{
    if (entries)
        entries->add(entry);
}

/* derived names: a handler whose address FUN_00525530 takes (lea at
 * 0x525654, the table's slot of kind 40): plays an AnimationClip. In its
 * state 0 the clip starts at the time of its section's marker "sm_<n>"
 * (the owner's +0xf8; its start, or its end when the speed is not above 0)
 * and the state becomes 1; in the states 1 and 2 the clip's slot 9 runs,
 * then, with a key, its length is made again from its frames, its time
 * stepped by the speed and wrapped (looping with bit 0 of its flags, else
 * held at the end and the state 2), the section the new frame lies in kept
 * at +0xf8 and FUN_00587130 queued one level deeper. The state is left at
 * +0xd8. In every case the clip, with its value, is appended to the arrays
 * of the owner's +0x1b0. Returns 0. Handler unknown. */
// NONMATCHING: 57/818, 3223 bytes for 3253 single-unit (round 1795E, 1 compile; 1793E, 2; 28/818 in 1791E,
// 14/818 in 1789E): the step's times are locals of their own and the queued arguments are made at
// the queue, stored field by field; the states are a switch (`lea eax, [r15-1]; cmp eax, 2; jae` at
// 0x58665b); a section's default frame is read under the lock (0x5866e0); each section's frame is a
// ternary on the section's test and the time a ternary on the frame, so both tests are `cmp r15d, 7;
// ja` as the base's (0x5866c2, 0x58676b) and the times are not speculated. Left: (1) the base reads
// +0xf8 again after the first section on every path (0x586764: its "no section" edge shares the
// zero time's block with a frame not above 0, 0x586760); here the read is threaded on that edge;
// (2) the base keeps the step's rest as a 32-bit integer (`vmovd edx, xmm0`, the -1 as 0xbf800000 at
// 0x586a31, spilled as 8 bytes at [rbp-0xb0], zeroed at 0x5866bb and 0x586680, stored with `mov
// [..+0x24], edx` at 0x586cec), as the times whose addresses FUN_00c12650 takes (loaded only to be
// stored); here it is a float: the rest passed by reference to an inline wrap helper stays a float
// (compile 2, taken back). No call takes the rest's address (the calls near it, 0x5869b6 and
// 0x586b07, take &from, &to and &value->time); the int phi with -1.0f as 0xbf800000 is what GVN
// or SROA make of float stores read back as an int, so the rest goes through memory read back
// only to be copied: a lead is a wrap function out of this unit, inlined at the link stage (round
// 1797E: none found: the owner's table, 0x5256bf..0x52576e, stores this function at +0xae0 and
// +0xbc0 and FUN_00585cb0 and FUN_00586150 at +0xad0 and +0xad8; neither calls a wrap, and
// FUN_00c0a000, which FUN_00586150 calls at 0x586431, has the same wrap inline, vroundss at
// 0xc0a16a and 0xc0a195; no small game function of two floor roundings and a divide is one); (3) the
// stack guard's address kept in r15 in the base; then the registers. Round 1795E: the first time
// written as `from = 0` and an `if` on the section and the frame gives the same code (3223 bytes).
int FUN_00586470(FrameOwner583950 *self, AnimationClip *clip) /* derived name */
{
    void *key = self->cursor.select(clip) ? self->cursor.value() : 0;
    Machine005888f0 *machine = self->unknown1b0;
    if (self->cursor.select(clip)) {
        ClipValue586470 *value = reinterpret_cast<ClipValue586470 *>(
            self->cursor.select(clip) ? self->cursor.value() : 0);
        u8 *state = self->selectState(clip);
        unsigned next = *state;
        float offset = 0;
        bool restart = false;
        switch (next) {
        case 0: {
            const int start =
                unsigned(self->unknownf8) < 8 ? sectionFrame(clip, self->unknownf8, false) : 0;
            const float from = start > 0 ? unsigned(start) * (1.0f / 30.0f) : 0;
            const int end =
                unsigned(self->unknownf8) < 8 ? sectionFrame(clip, self->unknownf8 + 1, true) : 0;
            const float to = end > 0 ? unsigned(end) * (1.0f / 30.0f) : clip->duration;
            value->time = clip->speed > 0 ? from : to;
            next = 1;
            offset = clip->startOffset;
            value->unknown8 = 0;
            restart = self->unknownf8 == -1;
        }
            /* the clip started: played as at the later states */
            // fall through
        case 1:
        case 2: {
            clip->slot9(static_cast<Object016b85e0 *>(self->unknown28));
            float stepFrom = 0;
            float stepTo = 0;
            float stepTime = 0;
            float stepRest = 0;
            if (clip->dataBind.get()) {
                if (self->unknown168 && self->unknown28)
                    FUN_00be3040(clip->dataBind.get(), static_cast<Map00be3040 *>(self->unknown168),
                                 self->unknown28);
                FUN_01331c10(&clip->lock);
                const unsigned frames = lastFrame(clip) - firstFrame(clip);
                clip->durFrames = frames;
                clip->duration = frames * (1.0f / 30.0f);
                if (restart)
                    value->time =
                        (clip->speed > 0 ? firstFrame(clip) : lastFrame(clip)) * (1.0f / 30.0f);
                stepFrom = value->time;
                stepTo = clip->speed * self->timeStep + offset + value->time;
                Blend00c12650 *blend = static_cast<Blend00c12650 *>(self->unknown108);
                if (blend)
                    FUN_00c12650(blend, clip, &stepFrom, &stepTo);
                const bool loops = clip->flags & 1;
                const float first = firstFrame(clip);
                const float last = lastFrame(clip);
                const float span = (last - first) * (1.0f / 30.0f);
                float time = 0;
                float rest = 0;
                bool wrapped = false;
                bool done = false;
                if (span != 0) {
                    const float start = first * (1.0f / 30.0f);
                    const float end = last * (1.0f / 30.0f);
                    if (end > stepTo) {
                        rest = -1.0f;
                        time = stepTo;
                        if (start > stepTo) {
                            float over = start - stepTo;
                            over -= (loops ? floorf(over / span) : 1.0f) * span;
                            time = loops ? end - over : start;
                            rest = over;
                            wrapped = loops;
                            done = !loops;
                        }
                    } else {
                        float over = stepTo - start;
                        over -= (loops ? floorf(over / span) : 1.0f) * span;
                        time = loops ? over + start : end;
                        rest = over;
                        wrapped = loops;
                        done = !loops;
                    }
                }
                stepRest = rest;
                self->unknownf4 = loops ? 1.0f : rest;
                value->time = time;
                if (blend)
                    FUN_00c127a0(blend, clip, &value->time, wrapped | done);
                stepTime = time;
                value->frame = time * 30.0f;
                const unsigned frame = value->frame;
                FUN_01331c10(&clip->lock);
                int marks[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
                const Ref00503fb0<Object016b9108> *const end = clip->AnimationMarker.end();
                for (const Ref00503fb0<Object016b9108> *k = clip->AnimationMarker.begin(); k != end;
                     ++k) {
                    const Object016b7c98 *marker = static_cast<const Object016b7c98 *>(k->get());
                    const int mark = sectionOf(marker);
                    if (unsigned(mark) < 8)
                        marks[mark] = marker->startFrame;
                }
                int section = -1;
                for (int i = 0; i < 8; ++i)
                    if (unsigned(marks[i]) <= frame)
                        section = i;
                __sync_fetch_and_sub(&clip->lock.count, 1);
                self->unknownf8 = section;
                __sync_fetch_and_sub(&clip->lock.count, 1);
                next = done + 1;
            }
            const Play00587130 play = {
                stepFrom, stepTo, stepTime,        stepRest, clip->dataBind.get(),
                0,        clip,   self->unknown170};
            CallQueue583950 *queue = self->frame->queue;
            const unsigned size = queue->size;
            if (size + 1 < queue->capacity) {
                queue->calls[size].function = FUN_00587130;
                memcpy(&self->frame->queue->calls[size].arguments, &play, sizeof(play));
                self->frame->queue->size = size + 1;
                ++self->frame->depth;
            }
            break;
        }
        }
        *state = next;
        self->unknownd8 = next;
    }
    Entry00588100 entry = {key, Ref00503fb0<Object016b9108>(clip)};
    if (machine->mode == 1)
        machine->entries.add(entry);
    addTo(machine->thirdMode.slot, entry);
    if (!(machine->flags & 1)) {
        addTo(machine->entries360, entry);
        addTo(machine->scopes[machine->scopes.size() - 1].entries, entry);
        Array05943280<Scope005888f0> *scopes = machine->current;
        addTo(scopes && scopes->size() ? (*scopes)[scopes->size() - 1].entries : 0, entry);
    }
    return 0;
}
