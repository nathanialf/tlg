/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_block.h"

/* The PlayGo types as the calls in the base pass them: the handle 32-bit,
 * the chunk numbers 16-bit, a locus a byte; the initialisation's
 * parameters a buffer and its size in 16 bytes */
typedef int ScePlayGoHandle;
typedef u16 ScePlayGoChunkId;
typedef s8 ScePlayGoLocus;

struct ScePlayGoInitParams {
    const void *bufAddr;
    u32 bufSize;
    u32 reserved;
};

/* the PlayGo error for a package that is not split into chunks (compared at
 * 0xd0083a), and the locus of a chunk installed on the fast local storage */
#define SCE_PLAYGO_ERROR_NOT_SUPPORT_PLAYGO 0x80b20008
#define SCE_PLAYGO_LOCUS_LOCAL_FAST 3

extern "C" {
int sceSysmoduleLoadModule(u16 id);
int scePlayGoInitialize(const ScePlayGoInitParams *param);
int scePlayGoOpen(ScePlayGoHandle *outHandle, const void *param);
int scePlayGoGetLocus(ScePlayGoHandle handle, const ScePlayGoChunkId *chunkIds, u32 numberOfEntries,
                      ScePlayGoLocus *outLoci);
}

/* derived names: a recursive mutex and whether it was made, its count
 * cleared when it is allocated (the mutex's handle cleared as it is made) */
struct CriticalSection00d006b0 { /* derived name */

    CriticalSection00d006b0() : depth(0), created(0) {}

    /* a recursive (type 3) mutex named "critsec" */
    void create() /* derived name */
    {
        mutex = 0;
        pthread_mutexattr_t attr;
        scePthreadMutexattrInit(&attr);
        scePthreadMutexattrSettype(&attr, 3);
        scePthreadMutexattrSetprotocol(&attr, 0);
        const int result = scePthreadMutexInit(&mutex, &attr, "critsec");
        scePthreadMutexattrDestroy(&attr);
        created = result == 0;
    }

    pthread_mutex_t mutex; /* +0x0 */
    int depth;             /* +0x8 */
    int created;           /* +0xc */
};

enum { PLAYGO_CHUNKS = 27 }; /* derived name */

/* derived names: the game's PlayGo state (0x58 bytes, made by FUN_00cfeed0
 * and kept at +0xf58 of its object): the library's buffer and handle, the
 * locus of each of the 27 chunks, a semaphore and a lock */
class PlayGo00d006b0 /* derived name */
{
  public:
    PlayGo00d006b0();

  private:
    void *buffer;                       /* +0x0: 2 MiB for the library */
    ScePlayGoHandle handle;             /* +0x8 */
    int unknown0c;                      /* +0xc */
    int unknown10;                      /* +0x10 */
    ScePlayGoLocus loci[PLAYGO_CHUNKS]; /* +0x14 */
    u64 unknown30;                      /* +0x30 */
    SceKernelSema sema;                 /* +0x38 */
    CriticalSection00d006b0 *lock;      /* +0x40 */
    int unknown48;                      /* +0x48 */
    u64 unknown50;                      /* +0x50 */
};

/* derived name: the lock and the semaphore made, the PlayGo modules loaded,
 * the library given its buffer and opened, and the loci of the chunks read;
 * a package with no chunks has them all on the fast local storage */
// NONMATCHING: 124/126, size equal: the base clears the new lock's mutex handle (+0x0) before
// storing the lock at +0x40, unmerged with the count and flag stores (+0x8, +0xc) before it; here
// the handle's store follows the lock's (create() clears it), and beside them it would be one memset
PlayGo00d006b0::PlayGo00d006b0()
    : unknown0c(0), unknown10(0), unknown30(0), sema(0), lock(0), unknown48(0), unknown50(0)
{
    lock = new CriticalSection00d006b0;
    lock->create();
    if (!sema)
        sceKernelCreateSema(&sema, "sema", 0, 0, 0x7fffffff, 0);
    memset(loci, 0, sizeof loci);
    sceSysmoduleLoadModule(0x83);
    sceSysmoduleLoadModule(0xf1);
    buffer = allocateBlock(0x200000, 0x20);
    ScePlayGoInitParams params;
    memset(&params, 0, sizeof params);
    params.bufAddr = buffer;
    params.bufSize = 0x200000;
    scePlayGoInitialize(&params);
    if (scePlayGoOpen(&handle, 0) == int(SCE_PLAYGO_ERROR_NOT_SUPPORT_PLAYGO)) {
        memset(loci, SCE_PLAYGO_LOCUS_LOCAL_FAST, sizeof loci);
    } else {
        ScePlayGoChunkId chunks[PLAYGO_CHUNKS];
        for (int i = 0; i < PLAYGO_CHUNKS; ++i)
            chunks[i] = i;
        scePlayGoGetLocus(handle, chunks, PLAYGO_CHUNKS, loci);
    }
}
