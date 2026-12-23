/* src/include/tlg_game_playgo00d006b0.h: the game's PlayGo state (game
 * region; docs/TARGETS.md). */
#ifndef TLG_GAME_PLAYGO00D006B0_H
#define TLG_GAME_PLAYGO00D006B0_H

#include "tlg_types.h"
#include "tlg_game_mutex00bed400.h"
#include "tlg_sce_kernel.h"

/* The PlayGo types as the calls in the base pass them: the handle 32-bit,
 * the chunk numbers 16-bit, a locus a byte; the initialisation's
 * parameters a buffer and its size in 16 bytes */
typedef int ScePlayGoHandle;
typedef u16 ScePlayGoChunkId;
typedef s8 ScePlayGoLocus;

enum { PLAYGO_CHUNKS = 27 }; /* derived name */

/* derived names: the game's PlayGo state (0x58 bytes, made by FUN_00cfeed0
 * and kept at +0xf58 of its object): the library's buffer and handle, the
 * locus of each of the 27 chunks (the file system's slot 29, 0xe5f5f7, mounts
 * an archive only once its chunk's is not 0), the thread that reads them
 * again, a semaphore and a lock */
class PlayGo00d006b0 /* derived name */
{
  public:
    PlayGo00d006b0();

    /* the thread made (func_00c32940.cpp; in line at the one place that
     * calls it, 0xc36785 to 0xc367bd) */
    void start(); /* derived name */

    /* the thread's body (0xd008d0), handed the object */
    static void update(void *argument); /* derived name */

    void *buffer;                       /* +0x0: 2 MiB for the library */
    ScePlayGoHandle handle;             /* +0x8 */
    int unknown0c;                      /* +0xc */
    int unknown10;                      /* +0x10 */
    ScePlayGoLocus loci[PLAYGO_CHUNKS]; /* +0x14 */
    pthread_t thread;                   /* +0x30: "PlayGoThread"'s (0xc367bd); derived name */
    SceKernelSema sema;                 /* +0x38 */
    Mutex00bed400 *lock;                /* +0x40 */
    /* +0x48: the request's state (2 ends the thread), set by the threads
     * that wake this one and taken back to 0 by it with a compare-and-swap
     * (`lock cmpxchg` at 0xd009e5), each read after a barrier */
    int state;
    u8 unknown4c[0x4];
    u64 unknown50; /* +0x50 */
};

#endif
