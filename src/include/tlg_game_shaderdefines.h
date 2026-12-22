/* src/include/tlg_game_shaderdefines.h: the defines a shader is compiled with
 * (game region; docs/TARGETS.md), filled by FUN_00bcd770 (a material's key),
 * FUN_00bd31e0 (the simulation's options) and FUN_00bd2ce0 (the post effects'
 * options). Every name here is derived. */
#ifndef TLG_GAME_SHADERDEFINES_H
#define TLG_GAME_SHADERDEFINES_H

#include "tlg_types.h"
#include "tlg_libc.h"

/* derived names: a list of up to 63 preprocessor definitions for a shader
 * build: pairs of a name and a value at +0x0, ended by a pair of nulls; the
 * names copied into 128-byte slots at +0x400 (strlcpy of 0x80); the number
 * of definitions at +0x2400 */
struct ShaderDefines { /* derived name */

    struct Define {
        const char *name;  /* +0x0 */
        const char *value; /* +0x8 */
    };

    ShaderDefines()
    {
        clear();
    }

    void clear() /* derived name: between a pair's two shaders (0xbd0f21) */
    {
        count = 0;
        defines[0].name = 0;
        defines[0].value = 0;
    }

    /* the name copied into its slot, the pair added and a pair of nulls
     * after it */
    void add(const char *name, const char *value) /* derived name */
    {
        strlcpy(names[count], name, sizeof names[0]);
        defines[count].name = names[count];
        defines[count].value = value;
        ++count;
        defines[count].name = 0;
        defines[count].value = 0;
    }

    Define defines[64];   /* +0x0 */
    char names[64][0x80]; /* +0x400 */
    u32 count;            /* +0x2400 */
};

#endif
