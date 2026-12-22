/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_systemshader.h"

/* derived names: the fill a SystemShaderSetup starts with, adding nothing:
 * FUN_00b9ced0 (lea at 0xba4247), FUN_00bb2bc0 (0xbb3cfa) and FUN_00bd1860
 * (0xbd1920) store it at +0x38 of a new SystemShader with the options and
 * the flags zeroed after it, and FUN_00bd1480 calls through the field with
 * the two parameters */
void FUN_00bd2cd0(ShaderDefines *defines, u32 options) {} /* derived name */
