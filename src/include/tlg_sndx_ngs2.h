/* The NGS2 functions and parameter blocks the sound runtime uses. Each
 * function name is the import's verified NID name (tools/nid_names.py); the
 * parameter types are read from the calls in the base. */
#ifndef TLG_SNDX_NGS2_H
#define TLG_SNDX_NGS2_H

#include "tlg_types.h"

struct Ngs2Handle00ecc780; /* derived name: opaque */

struct Ngs2ParamHead00ecc780 { /* derived name */
    u16 size;
    s16 next;
    u32 id;
};

struct Ngs2EventParam00ecc780 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 event;
};

/* the callers (FUN_00eccf50) pass a rack, a voice's or mixer's index in it
 * (0 for a one-voice rack) and the address the handle is written to */
extern "C" int sceNgs2RackGetVoiceHandle(Ngs2Handle00ecc780 *rack, u32 index,
                                         Ngs2Handle00ecc780 **voice);
extern "C" int sceNgs2VoiceControl(Ngs2Handle00ecc780 *voice,
                                   const Ngs2ParamHead00ecc780 *parameters);

/* derived name: an event sent to a voice of a rack (the block of id 6); in
 * line in leaf_00eccf50.cpp, leaf_00ec6590.cpp and in FUN_00ec18b0 (0xec30c7,
 * 0xec3223) */
static inline void sndxVoiceEvent(Ngs2Handle00ecc780 *voice, u32 event) /* derived name */
{
    Ngs2EventParam00ecc780 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 6;
    parameter.event = event;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived names: the parameter block of id 5, 24 bytes: a voice's port named to
 * another voice */
struct Ngs2PatchParam00ed1740 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 port; /* +0x8 */
    u32 unknownc;
    Ngs2Handle00ecc780 *voice; /* +0x10 */
};

/* derived name: a voice's port patched to `target` (the block of id 5); in line
 * in leaf_00eccf50.cpp (FUN_00ed1740) and in FUN_00ec18b0 (0xec1f58 to
 * 0xec1f8f) */
static inline void sndxVoicePatch(Ngs2Handle00ecc780 *voice, u32 port,
                                  Ngs2Handle00ecc780 *target) /* derived name */
{
    Ngs2PatchParam00ed1740 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 5;
    parameter.port = port;
    parameter.voice = target;
    parameter.unknownc = 0;
    sceNgs2VoiceControl(voice, &parameter.header);
}

/* derived names: the parameter block of id 2, 16 bytes: a level for one of a voice's ports */
struct Ngs2LevelParam00ecd060 { /* derived name */
    Ngs2ParamHead00ecc780 header;
    u32 port;    /* +0x8 */
    float level; /* +0xc */
};

/* derived name: a voice's port given a level (the block of id 2); in line in
 * leaf_00eccf50.cpp (FUN_00ecccc0, FUN_00ecd060) and in FUN_00ec18b0 (0xec20c7
 * to 0xec2240) */
static inline void sndxVoiceLevel(Ngs2Handle00ecc780 *voice, u32 port,
                                  float level) /* derived name */
{
    Ngs2LevelParam00ecd060 parameter;
    parameter.header.size = sizeof(parameter);
    parameter.header.next = 0;
    parameter.header.id = 2;
    parameter.port = port;
    parameter.level = level;
    sceNgs2VoiceControl(voice, &parameter.header);
}

#endif
