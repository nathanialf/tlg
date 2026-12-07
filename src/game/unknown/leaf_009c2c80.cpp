/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_mutex.h"
#include "tlg_game_object016b1778.h"
#include "tlg_sce_kernel.h"

/* derived names: the worker the objects of Object016b1778 share
 * (0x9c2ca0 to 0x9c2fb5). Its stop request is set and its event flag set
 * (bit 0); the worker clears the request when it has stopped, and the
 * destructor yields until it reads it clear (read again after each yield,
 * a call that may change it). Then its two event
 * flags and its semaphore are deleted (each tested and cleared), its two
 * mutexes destroyed, its reference emptied by exchange, its array of
 * references emptied and its block given back, and its mutex on the heap
 * destroyed and deleted. */
extern bool D_5823546;
extern SceKernelEventFlag D_5823548;
extern SceKernelEventFlag D_5823558;
extern SceKernelSema D_5823568;
extern Mutex013847e0 D_5823570;
extern Mutex013847e0 D_5823588;
extern Ref00503fb0<Object016b9108> D_58235a0;
extern Mutex00bed400 *D_58222d0;
extern Array05943280<Ref00503fb0<Object016b9108>> D_58222d8;

/* derived names: the game's object whose pool at +0xd8 takes the entries
 * back (FUN_00cb5ce0: under the pool's mutex, the entry's count at +0x8
 * lowered, the last removed from the pool's array at +0x18) */
struct Pool00cb5ce0; /* derived name */

struct Game009c2c80 { /* derived name */
    u8 unknown0[0xd8];
    Pool00cb5ce0 *poold8; /* +0xd8 */
};

extern Game009c2c80 *D_5938c40;

void FUN_00cb5ce0(Pool00cb5ce0 *pool, Entry00cb5ce0 *entry); /* derived name: not traced */

/* FUN_009c2c80, the complete destructor. Each entry is read at a signed
 * index (`movsxd rbx, ebx`) against the unsigned count (`jb`), D_5938c40
 * and the block read again at each. FUN_009c3210, the deleting destructor,
 * calls it and frees the object. */
// NONMATCHING: 1405 bytes in a probe module against 1421 (round 1038C): (a) the stop request's
// wait: the base tests it before the loop (`movzx eax, byte; and eax, 1; cmp eax, 1; jne`) and
// again in it (`mov al, byte; and al, 1; jne`), the build enters the loop at one `cmp byte, 0`; an
// atomic load in a scratch unit gives `mov al; test al, 1`, closer; (b) the entries' loop widens
// the index to 64 bits (`inc rbx`) where the base sign-extends it each turn. The global array's
// clear looks the block's owner up with the null default as the base does at 0x9c2f14 (clearOwned,
// round 1278C); single-unit the release at 0x9c318f is a call.
Object016b1778::~Object016b1778()
{
    D_5823546 = true;
    sceKernelSetEventFlag(D_5823548, 1);
    while (D_5823546)
        scePthreadYield();
    if (D_5823548) {
        sceKernelDeleteEventFlag(D_5823548);
        D_5823548 = 0;
    }
    if (D_5823558) {
        sceKernelDeleteEventFlag(D_5823558);
        D_5823558 = 0;
    }
    if (D_5823568) {
        sceKernelDeleteSema(D_5823568);
        D_5823568 = 0;
    }
    D_5823570.destroy();
    D_5823588.destroy();
    D_58235a0.clear();
    D_58222d8.clearOwned();
    D_58222d0->destroy();
    delete D_58222d0;

    mutex98.destroy();
    for (int i = 0; i < entries.size(); ++i)
        FUN_00cb5ce0(D_5938c40->poold8, entries.begin()[i]);
    entries.removeAll();
}
