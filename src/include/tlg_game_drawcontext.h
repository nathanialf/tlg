/* src/include/tlg_game_drawcontext.h: the render's draw context (its draw
 * functions' assertions name JsDeviceContext.cpp), as far as its draws read
 * it, with the graphics library context's inline setters it expands
 * (FUN_01314290, FUN_013198b0, FUN_01319a00). Every name here is derived. */
#ifndef TLG_GAME_DRAWCONTEXT_H
#define TLG_GAME_DRAWCONTEXT_H

#include "tlg_game_commandbuffer.h"
#include "tlg_game_gnm.h"
#include "tlg_game_member01313f00.h"

#define BASE_GFX_CONTEXT_HEADER /* derived name */                                                 \
    "..\\..\\..\\external\\ps4\\include_common\\gnmx/basegfxcontext.h"
#define DEVICE_CONTEXT_FILE /* derived name */                                                     \
    "D:\\trico\\engine\\anzu\\engine_src\\render\\ps4\\JsDeviceContext.cpp"

/* the graphics library's import (config/imports.base.txt), declared here
 * until tlg_sce_gnm.h takes it: writes a draw of indexCount indices from
 * indexOffset into `dwords` words of a command buffer; zero when written.
 * The parameter names are derived. */
extern "C" int sceGnmDrawIndexOffset(unsigned *commands, unsigned dwords, unsigned indexOffset,
                                     unsigned indexCount, unsigned flags);
/* likewise: a draw of indexCount generated indices into `dwords` words */
extern "C" int sceGnmDrawIndexAuto(unsigned *commands, unsigned dwords, unsigned indexCount,
                                   unsigned flags);

/* the graphics library's import (config/imports.base.txt), declared here
 * until tlg_sce_gnm.h takes it: writes the choice of one of the library's
 * own vertex shaders into `dwords` words of a command buffer; zero when
 * written. The parameter names are derived, read from this call. */
extern "C" int sceGnmSetEmbeddedVsShader(unsigned *commands, unsigned dwords, int shaderId,
                                         unsigned modifier);

/* likewise (config/imports.base.txt): writes the vertex grouper's control
 * into `dwords` words of a command buffer; zero when written. The parameter
 * names are derived, read from FUN_013299d0's call. */
extern "C" int sceGnmSetVgtControl(unsigned *commands, unsigned dwords, unsigned primGroupSize,
                                   unsigned partialVsWaveMode, unsigned switchOnEopMode);

/* derived names: the graphics library's context (JsDeviceContext's at
 * +0x47c0): three command buffers, the state of a draw, the words handed
 * over (FUN_01329f80) and the shader state at +0x2e8 (ClearDepthStencil),
 * with the packets FUN_01330140 writes, each when there is room for it. */
struct DrawCommands01330140;

/* derived name: the context's answer when one of its buffers has fewer words
 * left than a packet needs (not written) */
bool FUN_01329f80(CommandBuffer01496a80 *buffer, u32 dwords, void *userData);

struct DrawCommands01330140 /* derived name */
{
    /* defined with the setup functions: the device context's constructor
     * forms the context's address before its first call (0x130c6a7) */
    DrawCommands01330140();

    ConstantBuffer0132eb10 commands;         /* +0x0 */
    ConstantBuffer0132eb10 constantCommands; /* +0x40: a second buffer (FUN_013299d0) */
    ConstantBuffer0132eb10 constantEngine;   /* +0x80: the member's constants */
    void *unknownc0;                         /* +0xc0 */
    /* +0xc8: called with its data when a buffer's real end is reached
     * (FUN_01329f80, 0x132a031) */
    bool (*bufferFull)(DrawCommands01330140 *context, CommandBuffer01496a80 *buffer, u32 dwords,
                       void *userData);
    void *bufferFullData; /* +0xd0 */
    u64 unknownd8;
    u32 indexAddressLow;  /* +0xe0 */
    u32 indexAddressHigh; /* +0xe4 */
    u8 unknowne8[0xf2 - 0xe8];
    u16 unknownf2;
    u8 unknownf4[0x114 - 0xf4];
    u32 unknown114;
    u16 unknown118;
    u16 unknown11a;
    u16 unknown11c;
    u16 unknown11e;
    /* +0x120: where the words not yet handed over start, and the real ends
     * of the three buffers' memory (FUN_01329f80) */
    u32 *commandStart;
    u32 *constantCommandStart;
    u32 *constantEngineStart;
    const u32 *commandLimit; /* +0x138 */
    const u32 *constantCommandLimit;
    const u32 *constantEngineLimit;
    u64 unknown150[2];
    u32 unknown160;

    /* +0x164: the words handed over, each buffer's start and size */
    struct Range {
        u32 commandStart;
        u32 commandDwords;
        u32 constantCommandStart;
        u32 constantCommandDwords;
        u32 constantEngineStart;
        u32 constantEngineDwords;
    } ranges[16];

    u32 rangeCount;        /* +0x2e4 */
    Member01313f00 member; /* +0x2e8 */

    /* derived names: the buffers over the two blocks given, the state and
     * the member's rings (gfxcontext.cpp); the second buffer over a block of
     * its own, with its first packet */
    void init(void *block, u32 bytes, void *constantBlock, u32 constantBytes, void *ringBlock,
              u32 ringEntries);
    void setConstantCommands(void *block, u32 bytes);
    void writeConstantStart();

    /* derived name: the marker packet owed after a draw, written into the
     * buffer the member keeps */
    void writeOwedMarker()
    {
        if (member.flagse55d & 1) {
            member.writeMarker();
            member.flagse55d = 0;
            member.unknowne55e = true;
        }
    }

    /* the library's vertex shader, 29 words, kept only when it succeeds */
    void setEmbeddedVsShader(int shaderId, u32 modifier)
    {
        if (commands.remaining() < 29 && !commands.reserve(&commands, 29, commands.userData))
            return;
        if (sceGnmSetEmbeddedVsShader(commands.cursor, 29, shaderId, modifier) == 0)
            commands.cursor += 29;
    }

    /* the three-word packet 0xc0017900 setting the register 0x242, which
     * carries the bit 0x10000000 in the console's Neo mode */
    void setRegister242(u32 value)
    {
        if (commands.remaining() < 3 && !commands.reserve(&commands, 3, commands.userData))
            return;
        const bool neoMode = FUN_012fcfd0() == 1;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0017900;
        packet[1] = neoMode ? 0x10000242 : 0x242;
        packet[2] = value;
        commands.cursor = packet + 3;
    }

    /* the two-word packet 0xc0002a00 */
    void writePacket2a(u32 value)
    {
        if (commands.remaining() < 2 && !commands.reserve(&commands, 2, commands.userData))
            return;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0002a00;
        packet[1] = value;
        commands.cursor += 2;
    }

    /* the auto-index draw, seven words, kept only when it succeeds */
    void drawIndexAuto(u32 indexCount)
    {
        if (commands.remaining() < 7 && !commands.reserve(&commands, 7, commands.userData))
            return;
        if (sceGnmDrawIndexAuto(commands.cursor, 7, indexCount, commands.unknown28 & 1) == 0)
            commands.cursor += 7;
    }

    /* the three-word packet 0xc0012600: an index buffer's address without
     * its bit 0, and the address's bits 32 to 39 */
    void setIndexBuffer(u32 addressHigh, u32 addressLow)
    {
        if (commands.remaining() < 3 && !commands.reserve(&commands, 3, commands.userData))
            return;
        u32 *packet = commands.cursor;
        const u32 low = addressLow & 0xfffffffe;
        const u32 high = addressHigh & 0xff;
        packet[0] = 0xc0012600;
        packet[1] = low;
        packet[2] = high;
        commands.cursor += 3;
    }

    /* the two-word packet 0xc0002f00 */
    void writePacket2f(u32 value)
    {
        if (commands.remaining() < 2 && !commands.reserve(&commands, 2, commands.userData))
            return;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0002f00;
        packet[1] = value;
        commands.cursor += 2;
    }

    /* the vertex grouper's control, three words, kept only when it
     * succeeds */
    void setVgtControl(u32 primGroupSize)
    {
        if (commands.remaining() < 3 && !commands.reserve(&commands, 3, commands.userData))
            return;
        if (sceGnmSetVgtControl(commands.cursor, 3, primGroupSize, 0, 0) == 0)
            commands.cursor += 3;
    }

    /* the WRITE_DATA packet of CommandBuffer01496a80::writeData without the
     * confirmation bit (0x4000500 where that one has 0x4100500) */
    void writeDataUnconfirmed(u64 address, const u32 *data, u32 dwords)
    {
        if (commands.remaining() < dwords + 4 &&
            !commands.reserve(&commands, dwords + 4, commands.userData))
            return;
        u32 *packet = commands.cursor;
        const u32 low = static_cast<u32>(address) & 0xfffffffc;
        const u32 high = static_cast<u32>(address >> 32);
        packet[0] = 0xc0003700 | (dwords + 2) << 16;
        packet[1] = 0x4000500;
        packet[2] = low;
        packet[3] = high;
        commands.cursor += 4;
        u32 *payload = commands.cursor;
        for (u32 i = 0; i < dwords; ++i)
            *payload++ = *data++;
        commands.cursor = payload;
    }

    /* the three-word packet 0xc0013900 in the second buffer: an address's
     * low word, and its bits 32 to 47 under 0xe0100000 */
    void writeConstantPacket39(u64 address)
    {
        if (constantCommands.remaining() < 3 &&
            !constantCommands.reserve(&constantCommands, 3, constantCommands.userData))
            return;
        u32 *packet = constantCommands.cursor;
        const u32 low = static_cast<u32>(address);
        const u32 high = static_cast<u16>(address >> 32) | 0xe0100000;
        packet[0] = 0xc0013900;
        packet[1] = low;
        packet[2] = high;
        constantCommands.cursor += 3;
    }

    /* the one-word packet 0x80000000 in the second buffer */
    void writeConstantNop()
    {
        if (constantCommands.remaining() < 1 &&
            !constantCommands.reserve(&constantCommands, 1, constantCommands.userData))
            return;
        u32 *packet = constantCommands.cursor;
        packet[0] = 0x80000000;
        constantCommands.cursor = packet + 1;
    }
};

/* derived name: a draw of three generated indices with the library's
 * vertex shader 0 (leaf_01330140.cpp) */
void FUN_01330140(DrawCommands01330140 *self);

/* the vertex shader as Draw's check reads it (JsVertexShader.cpp): the
 * compute-and-vertex part's shader, which a plain draw must not have */
struct JsVertexShader {
    u8 unknown0[0x420];

    struct {
        void *m_pGnmShader; /* +0x420 */
    } m_gnmShaderCsVs;
};

struct DrawContext01314290; /* derived name */

/* derived names: the state a draw needs written before it (false: the
 * draw is dropped; the arguments are not traced; not written) */
bool FUN_013143e0(DrawContext01314290 *self, u32 unknown, bool indexed);

struct DrawContext01314290 { /* derived name */
    u8 unknown0[0x30];
    u32 drawCount; /* +0x30 */
    u8 unknown34[4];
    u32 indexTotal; /* +0x38: the indices drawn, every instance counted */
    u8 unknown3c[0x23c];
    u32 unknown278; /* +0x278: 0x200 writes no index buffer */
    u8 unknown27c[0x41f4];
    u64 indexAddress; /* +0x4470 */
    u32 indexCount;   /* +0x4478 */
    u8 unknown447c[0x4698 - 0x447c];
    JsVertexShader *m_pCurrentVertexShader; /* +0x4698 */
    u8 unknown46a0[0x4724 - 0x46a0];
    u32 instanceCount; /* +0x4724 */
    u8 unknown4728[0x74];
    u32 unknown479c; /* +0x479c */
    u32 unknown47a0; /* +0x47a0 */
    u8 unknown47a4[0x1c];
    CommandBuffer01496a80 commands; /* +0x47c0 */
    u32 unknown47e8;                /* +0x47e8: bit 0 goes with each draw */
    u8 unknown47ec[0xf2];
    u8 dispatchDrawOpen : 1; /* +0x48de, bit 0 */
    u8 unknown48df[0x1c9];
    Member01313f00 secondCommands; /* +0x4aa8 */

    void Draw(u32 VertexCount, u32 StartVertexLocation);
    void DrawIndexedCommon(u32 indexCount, u32 indexOffset, u32 value479c, bool indexed);
    void DrawIndexedInstanced(u32 indexCount, u32 instances, u32 indexOffset, u32 value479c);

    void setIndexBuffer(u64 indexAddr)
    {
        GNM_ASSERT_MSG(BASE_GFX_CONTEXT_HEADER, 246, !dispatchDrawOpen,
                       "setIndexBuffer can't be called between beginDispatchDraw and "
                       "endDispatchDraw");
        if (commands.remaining() < 3 && !commands.reserve(&commands, 3, commands.userData))
            return;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0012600;
        packet[1] = static_cast<u32>(indexAddr) & 0xfffffffe;
        packet[2] = static_cast<u32>(indexAddr >> 32) & 0xff;
        commands.cursor += 3;
    }

    void setIndexCount(u32 count)
    {
        if (commands.remaining() < 2 && !commands.reserve(&commands, 2, commands.userData))
            return;
        u32 *packet = commands.cursor;
        packet[0] = 0xc0001300;
        packet[1] = count;
        commands.cursor += 2;
    }

    /* the draw itself, written by the library (sceGnmDrawIndexOffset) into
     * nine words; kept only when it succeeds */
    void drawIndexOffset(u32 indexOffset, u32 indexCount)
    {
        if (commands.remaining() < 9 && !commands.reserve(&commands, 9, commands.userData))
            return;
        if (sceGnmDrawIndexOffset(commands.cursor, 9, indexOffset, indexCount, unknown47e8 & 1) ==
            0)
            commands.cursor += 9;
    }

    /* the auto-index draw, written by the library (sceGnmDrawIndexAuto)
     * into seven words; kept only when it succeeds */
    void drawIndexAuto(u32 indexCount)
    {
        if (commands.remaining() < 7 && !commands.reserve(&commands, 7, commands.userData))
            return;
        if (sceGnmDrawIndexAuto(commands.cursor, 7, indexCount, unknown47e8 & 1) == 0)
            commands.cursor += 7;
    }
};

#endif
