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

extern "C" int sceNgs2RackGetVoiceHandle(Ngs2Handle00ecc780 *rack, u32 voiceIndex,
                                         Ngs2Handle00ecc780 **voice);
extern "C" int sceNgs2VoiceControl(Ngs2Handle00ecc780 *voice,
                                   const Ngs2ParamHead00ecc780 *parameters);

#endif
