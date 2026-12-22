/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object013baac0.h"
#include "tlg_game_object016baa48.h"

/* derived names: the stream buffers held in the three arrays of
 * func_00d667c0.cpp: one buffer let go of, and the arrays gone through by
 * the renderer (FUN_00e944f0, FUN_00d3b1c0, FUN_00d38f30). */

/* derived name: a buffer emptied. Of kind 1 or 2, bit 6 of its data's flags
 * clear, it is taken out of the array at 0x59497d0, and marked as held (bit
 * 2 of +0x80, FUN_00d665c0's) out of the one at 0x59497e8, each under the
 * array's lock (0xd651b5, 0xd6536b); then its kind, stride, number and marks
 * are cleared, its own data given back and the object made for it handed to
 * the game's holder and forgotten */
void FUN_00d65170(Object016baa48 *self)
{
    if (self->isDynamic() && !(self->buffer.flags & 0x40)) {
        D_59497d0.lock.lock();
        const int index = D_59497d0.indexOf(Ref00503fb0<Object016b9108>(self));
        if (index >= 0)
            D_59497d0.removeUnordered(index);
        D_59497d0.lock.unlock();
    }
    if (self->unknown80 & 4) {
        D_59497e8.lock.lock();
        const int index = D_59497e8.indexOf(Ref00503fb0<Object016b9108>(self));
        if (index >= 0)
            D_59497e8.removeUnordered(index);
        D_59497e8.lock.unlock();
    }
    self->type = 0;
    self->stride = 0;
    self->num = 0;
    self->unknown80 = 0;
    self->buffer.reset();
    if (self->object() && D_5938c40->unknown48)
        FUN_0139d9f0(D_5938c40->unknown48, self->object());
    self->setObject(0);
}

/* derived name: the buffers of kinds 1 and 2 that wait to be sent (bit 1 of
 * +0x80, FUN_00d662a0's) appended to `buffers` and no longer marked, room
 * made for all of the array's first (0xd65750); a buffer the array holds the
 * last reference to and whose flag 2 at +0x16 is set is taken out of it */
void FUN_00d65670(Array01343a80<Object016baa48 *> *buffers)
{
    D_59497d0.lock.lock();
    buffers->reserve(D_59497d0.size());
    for (int i = 0; i < int(D_59497d0.size()); ++i) {
        Object016baa48 *buffer = D_59497d0.at(i);
        if (buffer->references == 1 && (buffer->flags16 & 2)) {
            D_59497d0.removeAt(i);
            --i;
        } else if ((buffer->unknown80 & 2) && (buffer->flags16 & 2)) {
            buffers->push(buffer);
            buffer->unknown80 &= ~2;
        }
    }
    D_59497d0.lock.unlock();
}

/* derived name: FUN_00d65670's walk over the large buffers at 0x59497e8,
 * every one whose flag 2 at +0x16 is set appended to `buffers`; then the
 * ones held since the last time (0x5949800, FUN_00d665c0's) appended to the
 * array and their own array emptied, under both locks; nothing where none
 * is held (0xd65cc2) */
// NONMATCHING: 286/311, 1258 bytes of 1265 (round 2140S). The array's emptying (FUN_00d66b70,
// called at 0xd65e5b) is handed its array in the base (`lea rdi, [0x5949800]`, 0xd65e54): with this
// function and FUN_00d65eb0 its only written callers the link folds the one array into the callee;
// FUN_00c36a80 (not written) hands it all three. Besides, the unlock's 0 is in ecx and the 1 made
// after it in the base (0xd65cae..0xd65cbd).
void FUN_00d659b0(Array01343a80<Object016baa48 *> *buffers)
{
    D_59497e8.lock.lock();
    buffers->reserve(D_59497e8.size());
    for (int i = 0; i < int(D_59497e8.size()); ++i) {
        Object016baa48 *buffer = D_59497e8.at(i);
        if (buffer->references == 1 && (buffer->flags16 & 2)) {
            D_59497e8.removeAt(i);
            --i;
        } else if (buffer->flags16 & 2) {
            buffers->push(buffer);
        }
    }
    D_59497e8.lock.unlock();
    if (D_5949800.size()) {
        D_5949800.lock.lock();
        D_59497e8.lock.lock();
        FUN_00d66cb0();
        D_5949800.clear();
        D_59497e8.lock.unlock();
        D_5949800.lock.unlock();
    }
}

/* derived name: the large buffers at 0x59497e8 nothing else holds let go
 * of, then the ones held since taken over the same way (0xd660b6) */
// NONMATCHING: 213/238, 986 bytes of 993 (round 2140S): as FUN_00d659b0 (0xd66244; 0xd660a2).
void FUN_00d65eb0()
{
    D_59497e8.lock.lock();
    for (int i = 0; i < int(D_59497e8.size()); ++i) {
        const Object016baa48 *buffer = D_59497e8.at(i);
        if (buffer->references == 1 && (buffer->flags16 & 2)) {
            D_59497e8.removeAt(i);
            --i;
        }
    }
    D_59497e8.lock.unlock();
    if (D_5949800.size()) {
        D_5949800.lock.lock();
        D_59497e8.lock.lock();
        FUN_00d66cb0();
        D_5949800.clear();
        D_59497e8.lock.unlock();
        D_5949800.lock.unlock();
    }
}
