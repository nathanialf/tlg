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
        if (connection->state == 4) {
            const u8 *data = buffer->data;
            const u64 size = buffer->size;
            connection->send(size, data);
        }
        buffer->size = 0x18;
        global = s->global;
        global->apiLastCycle = hksReadTimeStampCounter();
        global->apiCounter = counter - 1;
    }
    FUN_013bcc20(writer, 0x25);
    writer->flushedCount = writer->counts[0x28];
}
