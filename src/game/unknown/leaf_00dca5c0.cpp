/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_hks.h"
#include "tlg_hks_profiler.h"

/* derived name: the number of the next buffer sent, its header's first
 * word */
static u64 D_598aa18;

/* FUN_00dca5c0: the profiler's buffer sent (between records 0x24 and
 * 0x25), timed as an API call on the state given or the writer's own, the
 * time of the sending taken out of it (FUN_00d91230's form): its header
 * written (the buffer's number, big-endian, and a zero word), the bytes
 * sent when the connection is open, the buffer left with its header
 * alone; the count of records of tag 0x28 kept as the flush's. derived
 * name */
// NONMATCHING: 637 bytes for 637, 113/137 single-unit (round 1380E, 2 compiles): every block and every store
// the base's. Left: the header's swapped number: the base makes the three copies and the four shifts first,
// then the masks, then one chain of `or` from the top byte (`or rdi, rsi`...), the bytes' address loaded
// last; here the shifts, masks and `or`s interleave (the second byte's register the chain's), the address
// loaded early. The high half written as a u32 (`SWAP32(u32(v >> 32))`) gives the same object. Next: the
// pre-RA schedule of tlg_hks_profiler.h's swapBytes(u64) (-print-before=machine-scheduler), shared by the
// profiler's drafts (FUN_00dcb060 holds the base's same chain).
void FUN_00dca5c0(Writer00dcaee0 *writer, lua_State *s)
{
    if (!s)
        s = writer->mainState;
    FUN_013bcc20(writer, 0x24);
    {
        const s64 counter = s->global->apiCounter;
        HksApiTimer timer(s);
        HksGlobal *global = s->global;
        global->apiCounter = 0;
        const u64 now = hksReadTimeStampCounter();
        global->apiCycles += now - global->apiLastCycle;
        ++global->apiCalls;
        global->apiLastCycle = now;
        Buffer00dcaee0 *buffer = writer->buffer;
        buffer->full = 0;
        *reinterpret_cast<u64 *>(buffer->data) = swapBytes(D_598aa18++);
        *reinterpret_cast<u64 *>(buffer->data + 8) = 0;
        Connection00dca5c0 *connection = buffer->owner->connection;
        if (connection->state == 4)
            connection->send(buffer->size, buffer->data);
        buffer->size = 0x18;
        global = s->global;
        global->apiLastCycle = hksReadTimeStampCounter();
        global->apiCounter = counter - 1;
    }
    FUN_013bcc20(writer, 0x25);
    writer->flushedCount = writer->counts[0x28];
}
