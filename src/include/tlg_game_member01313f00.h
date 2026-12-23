/* src/include/tlg_game_member01313f00.h: the shader state the render's
 * device context keeps at +0x4aa8 (the graphics library context's constant
 * update engine, as far as its setters read it; game region,
 * docs/TARGETS.md). One object: the stage tables of the resource setters
 * (leaf_0132a670.cpp, 0x450 bytes each from +0x20) hold the shader setters'
 * slots at their +0x428 (FUN_0132bd70 the compute stage's, 0, at +0x448;
 * FUN_0132bee0 the export stage's, 4, at +0x1588: the library's stage
 * numbering). Every name here is derived. */
#ifndef TLG_GAME_MEMBER01313F00_H
#define TLG_GAME_MEMBER01313F00_H

#include "tlg_types.h"

#include "tlg_game_commandbuffer.h"
#include "tlg_game_group0132a670.h"

/* derived names: a shader stage's state in the member at +0x4aa8, 0x1828
 * bytes apart: the compute stage's at the context's +0x6d50, then +0x8578,
 * +0x9da0, +0xb5c8 and the export stage's at +0xcdf0 (FUN_013143e0 hands
 * each to FUN_0132c860 with the shader set for its stage); the contents not
 * traced further than FUN_0132cb90 reads them */
struct Member0132c860 {
    /* what one user data slot became: a descriptor, a word of the stage's table or a call */
    struct Word {         /* derived names */
        u16 offset;       /* +0x0: a word's place in the stage's table, or the call's index */
        u8 startRegister; /* +0x2: or the slot's index, for a call */
    };

    struct Entry { /* derived names */

        union {
            u64 slotMask; /* +0x0: a descriptor's: its slot's bit */
            Word word;
        };

        u32 groupOffset;   /* +0x8: of the slot's group in the stage's table */
        u32 maskOffset;    /* +0xc: of the kind's bound mask */
        u32 groupSlot;     /* +0x10: in descriptors */
        u32 groupBit;      /* +0x14 */
        u32 startRegister; /* +0x18: or the place in the overflow block */
        u32 dwords;        /* +0x1c: 4 or 8 */
        u32 unknown20;     /* +0x20: from the table at 0x1525bc0, by the slot's type */
        u32 slot;          /* +0x24 */
        u32 kind;          /* +0x28 */
        u32 tableSlot;     /* +0x2c: in descriptors */
    };

    u32 tablePointers;            /* +0x0: a bit per table whose pointer goes in registers */
    u32 overflowTablePointers;    /* +0x4: in the overflow block */
    u8 tableRegisters[5];         /* +0x8 */
    u8 overflowTableRegisters[5]; /* +0xd */
    u32 descriptorsEnd;           /* +0x14 */
    u32 wordsEnd;                 /* +0x18 */
    u32 overflowDescriptorsEnd;   /* +0x1c */
    u32 overflowWordsEnd;         /* +0x20 */
    u32 callsEnd;                 /* +0x24 */
    Entry entries[128];           /* +0x28 */
};

/* derived names: a slot of a shader's user data (FUN_0132c860 reads each of the four bytes) */
struct UserDataSlot0132c860 {
    u8 type;          /* +0x0 */
    u8 index;         /* +0x1: in the table of its kind */
    u8 startRegister; /* +0x2: 16 and up are places in the overflow block */
    u8 sizeLessOne;   /* +0x3: the dwords of a region less one (type 10); bit 0: eight dwords */
};

/* derived names: how the slots of a descriptor's type are kept, an entry of the table at 0x1525740 */
struct SlotLayout0132c860 {
    u8 groupSlots;  /* +0x0 */
    u8 descriptors; /* +0x1: of a slot */
};

/* derived names: what FUN_0131cdb0 reads of a shader's resource usage (the
 * compute shader's at +0x30): the masks of the slots the shader reads, its
 * constant buffers in the low 16 bits at +0xb0, its samplers at +0xb4, its
 * shader resources in 128 bits at +0xc0 and its unordered access views at
 * +0xd0 (PrepareDispatch reads the last two); the rest not traced */
struct Usage0131cdb0 {
    u8 unknown0[0xb0];
    u32 constantBufferSlots; /* +0xb0 */
    u32 samplerSlots;        /* +0xb4 */
    u8 unknownb8[0xc0 - 0xb8];
    unsigned __int128 resourceSlots; /* +0xc0 */
    u32 uavSlots;                    /* +0xd0 */
    u8 unknownd4[0xe0 - 0xd4];
};

/* derived names: the shader code the compute shader holds at +0x120: a word
 * with its size in bits 0 to 22, a flag in bit 23 and the count of its user
 * data slots in bits 24 to 31 (the byte at +0x3 also handed to FUN_0132c860
 * as the kind), the registers handed to the library at +0x8 (the first word
 * kept by the member, FUN_0132bd70), a byte at +0x24 whose low two bits the
 * member keeps, and the user data slots at +0x28, whose address is
 * handed to FUN_0132c860 (also the object at 0x5adaa90's, 0x131d55e);
 * the low five bits of the byte at +0x25 the member keeps for the one behind
 * a vertex shader (FUN_0132c0a0) */
struct CsShader0132bd70 {
    u32 header;
    u8 unknown4[4];
    u32 registers[7]; /* +0x8 */
    u8 unknown24;     /* +0x24 */
    u8 unknown25;     /* +0x25 */
    u8 pad26[2];

    /* the user data slots after the shader (+0x28), header >> 24 of them */
    const UserDataSlot0132c860 *userData() const
    {
        return reinterpret_cast<const UserDataSlot0132c860 *>(this + 1);
    }
};

/* derived name: the export shader as FUN_0132bee0 reads it: a word with its
 * size in bits 0 to 22, a flag in bit 23 and the count of its user data
 * slots in bits 24 to 31, the registers handed to the library at +0x8 (the
 * first word kept by the member) and the user data slots at +0x20, one word
 * each (a type in bits 0 to 7, a size in bits 8 to 15, a register in bits
 * 16 to 23) */
struct EsShader0132bee0 { /* derived name */
    u32 header;
    u8 unknown4[4];
    u32 registers[6]; /* +0x8 */

    /* the user data slots after the shader (+0x20), header >> 24 of them */
    const UserDataSlot0132c860 *userData() const
    {
        return reinterpret_cast<const UserDataSlot0132c860 *>(this + 1);
    }
};

/* derived name: the pixel shader as ClearDepthStencil hands it on: the
 * header word (its byte at +0x3 the kind given to FUN_0132c860), the
 * registers handed to the library at +0x8 (FUN_0132bad0 compares the eight
 * from +0x18 with the shader set before) and the user data slots at +0x3c,
 * whose address is handed to FUN_0132c860 */
struct PsShader0132bad0 {
    u32 header;
    u8 unknown4[4];
    u32 registers[12]; /* +0x8: handed to the library; the first word kept by the member */
    u8 unknown38[4];

    /* the user data slots after the shader (+0x3c), header >> 24 of them */
    const UserDataSlot0132c860 *userData() const
    {
        return reinterpret_cast<const UserDataSlot0132c860 *>(this + 1);
    }
};

/* derived name: the vertex shader as FUN_0132b850 reads it: the header word
 * as the export shader's, the registers handed to the library at +0x8 (the
 * three from +0x18 compared with the vertex shader set before) and the user
 * data slots at +0x28; behind them a table of four-byte entries and one of
 * two-byte entries, their counts at +0x24 and +0x25 */
struct VsShader0132b850 { /* derived name */
    u32 header;
    u8 unknown4[4];
    u32 registers[7];   /* +0x8 */
    u8 wordEntries;     /* +0x24 */
    u8 halfwordEntries; /* +0x25 */
    u8 pad26[2];

    /* the user data slots after the shader (+0x28), header >> 24 of them */
    const UserDataSlot0132c860 *userData() const
    {
        return reinterpret_cast<const UserDataSlot0132c860 *>(this + 1);
    }
};

/* derived names: a vertex shader with a compute shader of its own, which
 * stands behind the vertex shader's two tables, at the next word
 * (FUN_0132c0a0) */
struct VsShader0132c0a0 {
    VsShader0132b850 vertex;
};

/* derived name: a buffer's descriptor as the library builds it (four
 * words; a constant buffer's: its address's low word, its bits 32 to 43
 * with the stride 16 at bit 20, the count of 16-byte elements and the word
 * 0x20077fac) */
struct Buffer0132acd0 {
    u32 regs[4];

    void initAsConstantBuffer(void *baseAddr, u32 size)
    {
        const u64 address = reinterpret_cast<u64>(baseAddr);
        regs[0] = static_cast<u32>(address);
        regs[1] = (static_cast<u32>(address >> 32) & 0xfff) | 0x100000;
        regs[3] = 0x20077fac;
        regs[2] = size / 16;
    }

    /* derived name: the memory type of a buffer the GPU only reads (word 3's
     * bits 27 to 29 at 4, word 1's bits 12 to 15 at 0; JsBuffer's constructor
     * gives it to an immutable buffer) */
    void setMemoryTypeReadOnly()
    {
        regs[3] = (regs[3] & ~0x38000000u) | 0x20000000;
        regs[1] = regs[1] & ~0xf000u;
    }
};

/* derived names: a ring of a stage's tables in the block the member's init
 * is given: `count` entries of `dwords` words from `address`, the last entry
 * written and the one half the ring behind it (FUN_0130d070's reset, 0x130d0d0
 * to 0x130d0e5) */
struct Ring0130c660 {
    u32 last;
    void *address;  /* +0x8 */
    u32 dwords;     /* +0x10 */
    u32 count;      /* +0x14 */
    u64 unknown18;  /* +0x18: the entry last written */
    u64 halfBehind; /* +0x20 */

    void init(void *block, u32 entryDwords, u32 entries)
    {
        last = entries - 1;
        address = block;
        dwords = entryDwords;
        count = entries;
        unknown18 = 0;
        halfBehind = entries / 2;
    }

    /* the entry last written while it is current, or the one the next dump writes */
    u32 *entry(bool current) const
    {
        u32 index = last;
        if (!current)
            index = (last + 1) % count;
        return static_cast<u32 *>(address) + index * dwords;
    }
};

/* derived names: how many slots of a kind a stage's ring entry holds: shader
 * resources, unordered views, samplers and vertex buffers (32 at most, in
 * the place of the constant engine's memory behind the samplers') */
struct SlotCounts0130c660 {
    u8 resources;
    u8 unordered;
    u8 samplers;
    u8 vertexBuffers;
};

/* derived names throughout: a stage's table of shader resources (the
 * resource setters, leaf_0132a670.cpp): a table is kept in groups of eight
 * slots, each group's words in a block of the constant engine's command
 * buffer; the masks say which slots are set; then the shader's slots as
 * the shader setters keep them */
struct Stage0132a670 {
    Group0132a670 resources[16];      /* +0x0: two descriptors a slot */
    Group0132a670 samplers[2];        /* +0x180 */
    Group0132a670 constantBuffers[3]; /* +0x1b0 */
    Group0132a670 vertexBuffers[4];   /* +0x1f8 */
    Group0132a670 unordered[2];       /* +0x258 */
    /* +0x288: the rings of the shader resources, the unordered views, the
     * samplers, the vertex buffers and the constant buffers */
    Ring0130c660 rings[5];
    /* +0x350: a table given whole, by kind; cleared by the member's init and reset */
    const void *userTables[5];
    u8 pad378[0x380 - 0x378];
    u64 resourceMask[2];     /* +0x380 */
    u64 resourceBound[2];    /* +0x390 */
    u64 samplerMask;         /* +0x3a0 */
    u64 samplerBound;        /* +0x3a8 */
    u64 constantBufferMask;  /* +0x3b0 */
    u64 constantBufferBound; /* +0x3b8 */
    u64 unorderedMask;       /* +0x3c0 */
    u64 unorderedBound;      /* +0x3c8 */
    u64 vertexBufferMask;    /* +0x3d0 */
    u8 padding3d8[4];
    /* +0x3dc: words of the stage's own, written by FUN_0132b5d0 and copied to its user data by
     * FUN_0132c370 */
    u32 constants[16];
    u32 constantCount;                    /* +0x41c */
    Member0132c860 *state;                /* +0x420: the state given with the shader */
    const UserDataSlot0132c860 *userData; /* +0x428 */
    u32 *overflow;                        /* +0x430: user data past the registers */
    u32 firstRegister;                    /* +0x438: the shader's first register word */
    u32 size;                             /* +0x43c: bits 0 to 22 of its header */
    u16 userDataCount;                    /* +0x440 */
    u16 userDataEnd;                      /* +0x442: the register after its last slot, 0 for none */
    /* +0x444: the kinds of slot changed in bits 24 to 31 (0x20000000 the
     * samplers, written as a word: FUN_0131cdb0 keeps the word's address
     * and sets its high byte, `or byte [rdx + 3], 0x20`) */
    u32 changes;
    /* +0x448: the compute stage's, where its counters are (FUN_0131cdb0) */
    u32 counterRange;
    u8 pad44c[4];
};

/* derived names: what FUN_0132cb90 hands the calls of a stage's special slots */
struct Record0132c450 {
    const UserDataSlot0132c860 *slots;
    u32 stage;
    Stage0132a670 *state; /* +0x10 */
    u32 *userData;        /* +0x18: the overflow block, null without one */
};

/* a stage's words in the constant engine's memory */
static const u32 kStageWords0132a670 = 0x590; /* derived name */

/* derived names: the member at +0x4aa8, its command buffer first and the
 * constant engine's at +0x8, the stage tables at +0x28, the stages' states
 * at +0x22a8, the shaders last set at +0xe400 (the vertex shader's,
 * FUN_0132b850), +0xe408 (the pixel shader's, FUN_0132bad0), +0xe410 (the
 * compute shader's, FUN_0132bd70) and +0xe428 (the export shader's,
 * FUN_0132bee0), and each stage's bit in the bytes at +0xe564 to +0xe567
 * (compute 0x1, pixel 0x2, vertex 0x4, export 0x10); the rest not traced */
/* derived names: a command buffer as the library's contexts hold it, 0x40
 * bytes (the graphics context's three at +0x0, +0x40 and +0x80; FUN_0132eb10
 * copies all of them, two 32-byte moves) */
struct ConstantBuffer0132eb10 : CommandBuffer01496a80 {
    u32 unknown28; /* +0x28: bit 0 goes with each draw */
    u32 padding2c;
    u64 unknown30;
    u32 bufferDwords; /* +0x38: read back by FUN_0130d070 (0x130d38a) */
    u32 unknown3c;

    /* derived name: the buffer over the words given, nothing written; the
     * three of the context (0x130c7df, 0x130c82d, 0x130cd11) */
    void init(void *block, u32 dwords, Reserve01496a80 callback, void *data);
};

struct Member01313f00 {
    CommandBuffer01496a80 *commands;  /* +0x0 */
    CommandBuffer01496a80 *constants; /* +0x8 */
    /* +0x10: the context's buffer at +0x40 */
    CommandBuffer01496a80 *unknown10;
    SlotCounts0130c660 slotCounts; /* +0x18 */
    u32 ringBytes;                 /* +0x1c: the rings of the seven stages */
    /* +0x20: the entries of each ring, shifted right 2 into FUN_0132eb10's
     * first packet */
    u32 ringEntries;
    u32 unknown24;
    Stage0132a670 stageTables[8]; /* +0x28 */
    Member0132c860 stages[5];     /* +0x22a8: the hull and local stages' not traced */
    u8 unknown9b70[0xe3e8 - 0x9b70];
    /* +0xe3e8: a group of its own, brought forward by FUN_0132c750 and FUN_0132c800 */
    Group0132a670 blocke3e8;
    const VsShader0132b850 *vsShader; /* +0xe400 */
    const PsShader0132bad0 *psShader; /* +0xe408 */
    const CsShader0132bd70 *csShader; /* +0xe410 */
    u64 unknowne418[2];
    const EsShader0132bee0 *esShader; /* +0xe428 */
    u64 unknowne430;
    /* +0xe438: the compute shader behind the vertex shader's tables (FUN_0132c0a0); its slots
     * are stage 7's, its bit 0x80 */
    const CsShader0132bd70 *vertexCsShader;
    u8 unknowne440[0xe480 - 0xe440];
    /* +0xe480: cleared when the vertex or the pixel shader is set
     * (FUN_0132b850, FUN_0132bad0); tested by FUN_0132e330 before it is
     * handed on (0x132e401) */
    u64 unknowne480;
    void *unknowne488;     /* +0xe488: where FUN_0132eb10 has the words at +0xe490 written */
    u32 unknowne490[0x30]; /* +0xe490 */
    u8 unknowne550;        /* +0xe550: bit 0, the words at +0xe490 are owed */
    u8 unknowne551[0xe554 - 0xe551];
    /* +0xe554: bit 1 a pixel shader, bit 2 a vertex shader set before
     * (FUN_0132bad0, FUN_0132b850) */
    u32 unknowne554;
    u8 unknowne558[0xe55c - 0xe558];
    bool unknowne55c; /* +0xe55c: a ring's last entry met its reader; cleared by FUN_0132eb10 */
    u8 flagse55d;     /* +0xe55d (the context's +0x13005): bit 0, a marker packet is owed */
    bool unknowne55e; /* +0xe55e */
    bool unknowne55f; /* +0xe55f: set by FUN_0132c800 */
    u16 unknowne560;
    u16 unknowne562;
    u8 slotsDirty;   /* +0xe564: the export shader's header bit 23 in bit 4 */
    u8 slotsSet;     /* +0xe565: a bit per stage, also a bound slot changed */
    u8 shadersDirty; /* +0xe566: a bit per stage changed */
    u8 shadersSet;   /* +0xe567: cleared for a null shader */
    u8 unknowne568[0xe578 - 0xe568];
    void *unknowne578; /* +0xe578 */
    u8 vertexCsBits;   /* +0xe580: the two bits at +0x24 of the one at +0xe438, 0 for none */
    /* +0xe581 (the context's +0x13029): the compute shader's two bits at
     * +0x24, 0 for none (FUN_0132bd70); bit 3 of the dispatch's modifier */
    u8 csBits;
    u8 unknowne582[0xe588 - 0xe582];
    u8 unknowne588; /* +0xe588: bit 0, FUN_0132eb10's copy of the compute stage's registers wanted */
    u8 unknowne589; /* +0xe589: the five bits at +0x25 of the one at +0xe438, 0 for none */

    /* derived names: the tables' first state over a block of rings and the
     * bytes such a block takes (gfxcontext.cpp) */
    void init(void *ringBlock, u32 entries, SlotCounts0130c660 counts);
    void setBuffers(CommandBuffer01496a80 *buffer, CommandBuffer01496a80 *constantBuffer,
                    CommandBuffer01496a80 *secondBuffer);
    static u32 ringBlockBytes(SlotCounts0130c660 counts, u32 entries);

    /* the two-word marker packet written into the buffer when there is
     * room */
    void writeMarker()
    {
        CommandBuffer01496a80 *buffer = commands;
        if (buffer->remaining() < 2 && !buffer->reserve(buffer, 2, buffer->userData))
            return;
        u32 *packet = buffer->cursor;
        packet[0] = 0xc0008500;
        packet[1] = 0;
        buffer->cursor += 2;
    }

    /* a group of eight resource slots, two descriptors each: 64 words */
    inline Descriptor0132a670 *allocateResources(u32 stage, u32 group)
    {
        const u16 offset = (stage * kStageWords0132a670 + group * 64) * 4;
        return reinterpret_cast<Descriptor0132a670 *>(constants->allocateConstants(offset, 64));
    }

    /* a group of eight constant buffer slots, four in the third: 32 or 16
     * words */
    inline Descriptor0132a670 *allocateConstantBuffers(u32 stage, u32 group)
    {
        u32 words = group == 2 ? 16 : 32;
        const u16 offset = (stage * kStageWords0132a670 + 0x540 + group * 32) * 4;
        return reinterpret_cast<Descriptor0132a670 *>(constants->allocateConstants(offset, words));
    }

    /* a group of eight sampler slots: 32 words */
    inline Descriptor0132a670 *allocateSamplers(u32 stage, u32 group)
    {
        const u16 offset = (stage * kStageWords0132a670 + 0x480 + group * 32) * 4;
        return reinterpret_cast<Descriptor0132a670 *>(constants->allocateConstants(offset, 32));
    }

    /* a sampler set in a stage's slot (leaf_0132a670.cpp, with the setters of
     * the other tables); its one caller, FUN_0131cdb0, holds it in line */
    void setSampler(u32 stage, u32 index, const u32 *sampler);

    /* a group of eight unordered slots of the first stage, two descriptors each */
    inline Descriptor0132a670 *allocateUnordered(u32 group)
    {
        const u16 offset = (0x400 + group * 64) * 4;
        return reinterpret_cast<Descriptor0132a670 *>(constants->allocateConstants(offset, 64));
    }

    /* derived names: the calls of FUN_0132cb90's table of member functions (0x16c55c0), by the
     * slot's type times two and one more when it goes to the overflow block: each writes one
     * value of the shader's user data (leaf_0132c450.cpp) */
    void FUN_0132c370(u32 index, Record0132c450 *record);
    void FUN_0132c450(u32 index, Record0132c450 *record);
    void FUN_0132c500(u32 index, Record0132c450 *record);
    void FUN_0132c540(u32 index, Record0132c450 *record);
    void FUN_0132c5e0(u32 index, Record0132c450 *record);
    void FUN_0132c680(u32 index, Record0132c450 *record);
    void FUN_0132c6b0(u32 index, Record0132c450 *record);
    void FUN_0132c750(u32 index, Record0132c450 *record);
    void FUN_0132c800(u32 index, Record0132c450 *record);
};

/* derived name: a call that writes a special user data slot, an entry of the table at 0x16c55c0
 * (leaf_0132c450.cpp), called with the slot's index in the record's list */
typedef void (Member01313f00::*SlotWriter0132cb90)(u32 index, Record0132c450 *record);

/* derived name: the entries made of a shader's user data slots (leaf_0132c450.cpp) */
void FUN_0132c860(Member0132c860 *member, const UserDataSlot0132c860 *slots, u32 count);
void FUN_0132bd70(Member01313f00 *member, const CsShader0132bd70 *shader,
                  Member0132c860 *state); /* derived name */
void FUN_0132bad0(Member01313f00 *member, const PsShader0132bad0 *shader,
                  Member0132c860 *state); /* derived name */
void FUN_0132b850(Member01313f00 *member, const VsShader0132b850 *shader, u32 modifier,
                  u64 fetchAddress, Member0132c860 *state); /* derived name */
/* derived name: the member's preparation before a draw (not written) */
void FUN_0132e330(Member01313f00 *member);
/* derived names: the library's setters of a stage's slots (leaf_0132a670.cpp),
 * each given the descriptor's words: a shader resource as a texture (eight
 * words) or a buffer (four), a constant buffer, and the first stage's
 * unordered access views likewise */
void FUN_0132a670(Member01313f00 *self, u32 stage, u32 index, const u32 *texture);
void FUN_0132a9a0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer);
void FUN_0132acd0(Member01313f00 *self, u32 stage, u32 index, const u32 *buffer);
void FUN_0132b050(Member01313f00 *self, u32 index, const u32 *view);
void FUN_0132b310(Member01313f00 *self, u32 index, const u32 *view);

/* derived name: a compute shader's code set: given to the state first when
 * it is not the one the member last set (PrepareDispatch, and 0x131d4b0 with the code at 0x5adaa90's
 * +0x120 and other members) */
inline void setShader0132bd70(Member01313f00 *member, const CsShader0132bd70 *shader,
                              Member0132c860 *state)
{
    if (shader && member->csShader != shader)
        FUN_0132c860(state, shader->userData(), shader->header >> 24);
    FUN_0132bd70(member, shader, state);
}

/* derived name: a pixel shader's code set likewise (ClearDepthStencil) */
inline void setShader0132bad0(Member01313f00 *member, const PsShader0132bad0 *shader,
                              Member0132c860 *state)
{
    if (shader && member->psShader != shader)
        FUN_0132c860(state, shader->userData(), shader->header >> 24);
    FUN_0132bad0(member, shader, state);
}

/* derived name: a vertex shader's code set likewise (FUN_0132c0a0; FUN_013143e0 at 0x1317d28,
 * 0x131859e and 0x1318b89) */
inline void setShader0132b850(Member01313f00 *member, const VsShader0132b850 *shader, u32 modifier,
                              u64 fetchAddress, Member0132c860 *state)
{
    if (shader && member->vsShader != shader)
        FUN_0132c860(state, shader->userData(), shader->header >> 24);
    FUN_0132b850(member, shader, modifier, fetchAddress, state);
}

#endif
