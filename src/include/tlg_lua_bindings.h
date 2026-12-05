/* The game's script bindings of vectors and rotations, the C functions whose
 * names FUN_00e80560 gives the VM ("LuaBindings::VectorAdd4", ...): each
 * reads its arguments as userdata (type 7) holding a four-float value at
 * +0x20 and pushes a result. derived names. */
#ifndef TLG_LUA_BINDINGS_H
#define TLG_LUA_BINDINGS_H

#include "tlg_hks.h"
#include "tlg_math.h"

struct LuaVectorUserdata { /* derived name */
    u8 unknown0[0x20];     /* the userdata's header, not traced */
    Float4 value;          /* +0x20 */
};

/* derived names: push a vector and a rotation as new userdata; their bodies
 * are not written. The value they copy is a 16-byte aligned four-float
 * (every caller's local lies at a multiple of 16 from the frame, 0xe7fc50's
 * and 0xe7eee0's with an 8-byte hole below the stack guard). */
void FUN_00c8aa70(lua_State *state, const Float4A *vector);
void FUN_00c8ab10(lua_State *state, const Float4A *rotation);

/* derived names: Lua's lua_newuserdata (FUN_00dba890), the value a table
 * passed by value holds at a key (FUN_00db7fd0) and Lua's lua_setmetatable
 * by its arguments (FUN_00d971b0) */
void *FUN_00dba890(lua_State *state, unsigned long size);
HksObject FUN_00db7fd0(lua_State *state, int type, void *table, const HksObject *key);
void FUN_00d971b0(lua_State *state, HksObject *object, HksObject *table);

/* derived name: the value of a table under a key, both passed by value
 * (FUN_00db8210, its body not written) */
HksObject FUN_00db8210(lua_State *state, HksObject table, HksObject key);

/* derived name: a colour, bytes blue to alpha, and its intensity, as
 * FUN_00c8abb0 reads it */
struct Color00c8abb0 { /* derived name */
    u8 b;
    u8 g;
    u8 r;
    u8 a;
    float intensity; /* +0x4 */

    Color00c8abb0() {}

    /* set byte by byte, then the intensity (FUN_00e57ec0: four `mov byte`
     * stores before the float) */
    Color00c8abb0(u8 r_, u8 g_, u8 b_, u8 a_, float intensity_)
        : b(b_), g(g_), r(r_), a(a_), intensity(intensity_)
    {
    }
};

/* derived name: pushes a colour as a table of R, G, B, A and Intensity with
 * the global Color as its metatable (FUN_00c8abb0) */
void FUN_00c8abb0(lua_State *state, const Color00c8abb0 *color);

/* derived name: the userdata on the stack's top gets the table the registry
 * holds under the key (an address: nothing at it is read) as its metatable.
 * Defined in leaf_00c8a940.cpp, not inline: the link inlines it at every
 * call and the executable keeps no copy. FUN_00c89360 calls it in each arm
 * of its type test, one key for each kind of object: inlined at the link
 * into each arm, the arms are tail-merged by the code generator and each
 * keeps its own read of the stack's top and its key (`mov rcx, [rbx+0x48];
 * lea rax, [key]` at 0xc895cd and 0xc895da) */
void setMetatable(lua_State *state, const char *key); /* derived name */

/* derived name: the value of the userdata an argument holds (its type
 * tested before) */
inline const Float4 &userdataValue(lua_State *state, int argument)
{
    return static_cast<const LuaVectorUserdata *>(state->base[argument - 1].value.pointer)->value;
}

#endif
