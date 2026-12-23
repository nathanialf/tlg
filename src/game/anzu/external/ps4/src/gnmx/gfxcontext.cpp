/* src/game/anzu/external/ps4/src/gnmx/gfxcontext.cpp: the graphics library's
 * context set up and its answer to a full buffer. The file is the one the
 * executable names (0x15cf172, in the submission's report of
 * FUN_00b97280); that these functions are of it is read from their place at
 * the head of the library's stretch (0x1329f80). In the base their loops
 * keep the test at the top (0x130c89f, 0x130cae9, 0x130cc6a) and std::min's
 * two parameters are chosen by address and read twice (0x132a19e to
 * 0x132a1c2). All but FUN_01329f80 are inlined at the link into the device
 * context's constructor. Every other name here is derived. */
#include "tlg_types.h"

#include "tlg_game_drawcontext.h"
#include "tlg_libc.h"

#include <algorithm>

static const u32 kMaxBufferDwords = 0xfffff;

void ConstantBuffer0132eb10::init(void *block, u32 dwords, Reserve01496a80 callback, void *data)
{
    begin = cursor = static_cast<u32 *>(block);
    bufferDwords = dwords;
    end = begin + dwords;
    reserve = callback;
    userData = data;
    unknown28 &= ~3u;
    unknown30 = 0;
    unknown3c = 0;
}

/* the counts rounded up to whole groups of eight slots */
static u8 wholeGroups(u8 slots)
{
    return (slots + 7) & ~7;
}

/* the bytes the seven stages' rings take with the counts given */
u32 Member01313f00::ringBlockBytes(SlotCounts0130c660 counts, u32 entries)
{
    counts.resources = wholeGroups(counts.resources);
    counts.unordered = wholeGroups(counts.unordered);
    counts.samplers = wholeGroups(counts.samplers);
    counts.constantBuffers = wholeGroups(counts.constantBuffers);
    const u32 resourceBytes = counts.resources * 32 * entries;
    const u32 unorderedBytes = counts.unordered * 32 * entries;
    const u32 samplerBytes = counts.samplers * 16 * entries;
    const u32 constantBufferBytes = counts.constantBuffers * 16 * entries;
    return (resourceBytes + unorderedBytes + samplerBytes + constantBufferBytes +
            0x50 * 4 * entries) *
           7;
}

void Member01313f00::init(void *ringBlock, u32 entries, SlotCounts0130c660 counts)
{
    slotCounts = counts;
    slotCounts.resources = wholeGroups(counts.resources);
    slotCounts.unordered = wholeGroups(counts.unordered);
    slotCounts.samplers = wholeGroups(counts.samplers);
    slotCounts.constantBuffers = wholeGroups(counts.constantBuffers);
    unknown24 = 0;
    commands = nullptr;
    constants = nullptr;
    ringEntries = entries;
    slotsDirty = 0;
    unknowne55c = 1;
    unknowne480 = 0;
    shadersDirty = 0;
    shadersSet = 0;
    unknowne554 = 0;
    vsShader = nullptr;
    psShader = nullptr;
    unknowne418[0] = 0;
    unknowne418[1] = 0;
    esShader = nullptr;
    unknowne430[0] = 0;
    unknowne430[1] = 0;
    unknowne588 = 1;
    memset(stageTables, 0, sizeof(stageTables));
    unknowne3e8 = 0;
    unknowne3ea = 0;
    unknowne55f = 0;
    unknowne560 = 0;
    unknowne562 = 0;
    unknowne3f0[0] = 0;
    unknowne3f0[1] = 0;
    memset(unknowne490, 0, sizeof(unknowne490));
    unknowne550 = 0;
    ringBytes = ringBlockBytes(slotCounts, entries);
    const u32 resourceBytes = wholeGroups(counts.resources) * 32 * entries;
    const u32 unorderedBytes = wholeGroups(counts.unordered) * 32 * entries;
    const u32 samplerBytes = wholeGroups(counts.samplers) * 16 * entries;
    const u32 constantBufferBytes = wholeGroups(counts.constantBuffers) * 16 * entries;
    u8 *block = static_cast<u8 *>(ringBlock);
    for (u32 i = 0; i < 7; ++i) {
        Stage0132a670 &stage = stageTables[i];
        stage.rings[0].init(block, slotCounts.resources * 8, ringEntries);
        block += resourceBytes;
        stage.rings[1].init(block, slotCounts.unordered * 8, ringEntries);
        block += unorderedBytes;
        stage.rings[2].init(block, slotCounts.samplers * 4, ringEntries);
        block += samplerBytes;
        stage.rings[3].init(block, slotCounts.constantBuffers * 4, ringEntries);
        block += constantBufferBytes;
        stage.rings[4].init(block, 0x50, ringEntries);
        block += 0x50 * 4 * entries;
    }
    unknowne55e = false;
    unknowne589 = 0;
    csBits = 0;
    unknowne580 = 0;
    for (u32 i = 0; i < 8; ++i)
        memset(stageTables[i].unknown350, 0, sizeof(stageTables[i].unknown350));
}

DrawCommands01330140::DrawCommands01330140() {}

/* the second buffer's first packet, when it has a block of more than the
 * packet's five words (0x130cd68, 0x130d515, 0x132a267) */
void DrawCommands01330140::writeConstantStart()
{
    if (constantCommands.begin && constantCommands.end - constantCommands.begin > 5) {
        if (constantCommands.remaining() < 5 &&
            !constantCommands.reserve(&constantCommands, 5, constantCommands.userData))
            return;
        u32 *packet = constantCommands.cursor;
        packet[0] = 0xc0031000;
        packet[1] = 0x68750013;
        packet[2] = 0;
        packet[3] = 0;
        packet[4] = 0;
        constantCommands.cursor = packet + 5;
    }
}

void Member01313f00::setBuffers(CommandBuffer01496a80 *buffer,
                                CommandBuffer01496a80 *constantBuffer,
                                CommandBuffer01496a80 *secondBuffer)
{
    commands = buffer;
    constants = constantBuffer;
    unknown10 = secondBuffer;
}

void DrawCommands01330140::init(void *block, u32 bytes, void *constantBlock, u32 constantBytes,
                                void *ringBlock, u32 ringEntries)
{
    u32 *const words = static_cast<u32 *>(block);
    u32 *const constantWords = static_cast<u32 *>(constantBlock);
    const u32 dwords = bytes / 4;
    const u32 constantDwords = constantBytes / 4;
    commands.init(words, std::min(dwords, kMaxBufferDwords), FUN_01329f80, this);
    constantEngine.init(constantWords, std::min(constantDwords, kMaxBufferDwords), FUN_01329f80,
                        this);
    constantCommandLimit = nullptr;
    constantCommandStart = nullptr;
    constantCommands.begin = nullptr;
    constantCommands.end = nullptr;
    constantCommands.cursor = nullptr;
    for (u32 i = 0; i < 16; ++i) {
        ranges[i].commandStart = 0;
        ranges[i].commandDwords = 0;
        ranges[i].constantCommandStart = 0;
        ranges[i].constantCommandDwords = 0;
        ranges[i].constantEngineStart = 0;
        ranges[i].constantEngineDwords = 0;
    }
    rangeCount = 0;
    commandStart = commands.begin;
    constantEngineStart = constantEngine.begin;
    commandLimit = words + dwords;
    constantEngineLimit = constantWords + constantDwords;
    bufferFull = nullptr;
    bufferFullData = nullptr;
    unknownd8 = 0;
    indexAddressLow = 0;
    indexAddressHigh = 0;
    memset(unknowne8, 0, sizeof(unknowne8));
    unknownf2 = 0;
    memset(unknownf4, 0, sizeof(unknownf4));
    unknownf2 = 1;
    unknownc0 = nullptr;
    unknown11c = 0;
    unknown11e = 0;
    unknown114 = 0;
    unknown118 = 0;
    unknown11a = 0;
    unknown150[0] = 0;
    unknown150[1] = 0;
    SlotCounts0130c660 counts;
    counts.resources = 128;
    counts.unordered = 16;
    counts.samplers = 16;
    counts.constantBuffers = 32;
    member.init(ringBlock, ringEntries, counts);
    member.setBuffers(&commands, &constantEngine, &constantCommands);
}

void DrawCommands01330140::setConstantCommands(void *block, u32 bytes)
{
    u32 *const words = static_cast<u32 *>(block);
    const u32 dwords = bytes / 4;
    constantCommands.init(words, dwords, FUN_01329f80, this);
    constantCommandStart = constantCommands.begin;
    constantCommandLimit = words + dwords;
    writeConstantStart();
}

/* the buffer's cursor moved to the end of its words when its end was moved
 * before (0x132a113, 0x132a130, 0x132a15a) */
static void skipToEnd(ConstantBuffer0132eb10 &buffer)
{
    if (buffer.bufferDwords != static_cast<u32>(buffer.end - buffer.begin))
        buffer.cursor = buffer.begin + buffer.bufferDwords;
}

/* FUN_01329f80: a buffer of the context has fewer words left than a packet
 * needs. When the words would pass the end of its memory the full buffer's
 * callback answers; else the words of the three buffers written since the
 * last range become one (false when sixteen are held) and each buffer goes
 * on behind it for 0xfffff words, or to the end of its memory */
// NONMATCHING: 796 of 896 bytes in the game's prefix; 892 of 896, 216 of 221 aligned, with the unit
// built without optimisation, which the library's own files wait for (a prefix of theirs). Left then:
// the first compare is `cmp context, buffer` for the base's `cmp buffer, context` (0x1329f9c), and
// the second buffer's end is kept in a register where the base reads it again (0x132a293).
bool FUN_01329f80(CommandBuffer01496a80 *buffer, u32 dwords, void *userData)
{
    DrawCommands01330140 &context = *static_cast<DrawCommands01330140 *>(userData);
    if (buffer == &context.commands && context.commands.cursor + dwords > context.commandLimit) {
        if (context.bufferFull)
            return context.bufferFull(&context, buffer, dwords, context.bufferFullData);
        return false;
    }
    if (buffer == &context.constantEngine &&
        context.constantEngine.cursor + dwords > context.constantEngineLimit) {
        if (context.bufferFull)
            return context.bufferFull(&context, buffer, dwords, context.bufferFullData);
        return false;
    }
    if (buffer == &context.constantCommands &&
        context.constantCommands.cursor + dwords > context.constantCommandLimit) {
        if (context.bufferFull)
            return context.bufferFull(&context, buffer, dwords, context.bufferFullData);
        return false;
    }
    if (context.rangeCount >= 16)
        return false;
    context.ranges[context.rangeCount].commandStart =
        u32(context.commandStart - context.commands.begin);
    context.ranges[context.rangeCount].commandDwords =
        u32(context.commands.cursor - context.commandStart);
    context.ranges[context.rangeCount].constantEngineStart =
        u32(context.constantEngineStart - context.constantEngine.begin);
    context.ranges[context.rangeCount].constantEngineDwords =
        u32(context.constantEngine.cursor - context.constantEngineStart);
    context.ranges[context.rangeCount].constantCommandStart =
        u32(context.constantCommandStart - context.constantCommands.begin);
    context.ranges[context.rangeCount].constantCommandDwords =
        u32(context.constantCommands.cursor - context.constantCommandStart);
    context.rangeCount++;
    skipToEnd(context.commands);
    skipToEnd(context.constantEngine);
    skipToEnd(context.constantCommands);
    context.commands.end = std::min(context.commands.cursor + kMaxBufferDwords,
                                    const_cast<u32 *>(context.commandLimit));
    context.constantEngine.end = std::min(context.constantEngine.cursor + kMaxBufferDwords,
                                          const_cast<u32 *>(context.constantEngineLimit));
    context.constantCommands.end = std::min(context.constantCommands.cursor + kMaxBufferDwords,
                                            const_cast<u32 *>(context.constantCommandLimit));
    context.commands.bufferDwords = u32(context.commands.end - context.commands.begin);
    context.constantEngine.bufferDwords =
        u32(context.constantEngine.end - context.constantEngine.begin);
    context.constantCommands.bufferDwords =
        u32(context.constantCommands.end - context.constantCommands.begin);
    context.commandStart = context.commands.cursor;
    context.constantEngineStart = context.constantEngine.cursor;
    context.constantCommandStart = context.constantCommands.cursor;
    context.writeConstantStart();
    return true;
}
