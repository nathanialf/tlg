/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object016aa5d8.h"
#include "tlg_game_vector.h"

/* derived names: FUN_004e7580 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 33 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_156f97c[29];
extern const char D_156f999[23];
extern const char D_156f9b0[36];
extern const char D_156f9d4[36];
extern const char D_156f9f8[38];
extern const char D_156fa1e[39];
extern const char D_156fa45[29];
extern const char D_156fa62[34];
extern const char D_156fa84[34];
extern const char D_156faa6[27];
extern const char D_156fac1[15];
extern const char D_156fad0[16];
extern const char D_156fae0[23];
extern const char D_156faf7[20];
extern const char D_156fb0b[19];
extern const char D_156fb1e[19];
extern const char D_156fb31[18];
extern const char D_156ff64[13];
extern const char D_1570079[13];
extern const char D_15701c3[12];
extern const char D_15706b7[21];
extern const char D_15706cc[13];
extern const char D_15706d9[21];
extern const char D_15706f8[7];
extern const char D_15abfbb[7];
extern const char D_15c627c[41];
extern const char D_15c62a5[40];
extern const char D_15ca408[10];
extern const char D_15cb21f[8];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57d9440(D_15c627c);
Name D_57d9444(D_15c62a5);
Name D_57d9448(D_15cb5dd, false);
Name D_57d944c(D_15cb5e6, false);
Name D_57d9450;
Name D_57d9454(D_156f97c, false);
Name D_57d9458(D_15ca408);
Name D_57d9340(D_15cb21f);
Name D_57d945c(D_15cb5dd, false);
Name D_57d9460(D_15abfbb, false);
Name D_57d92c8(D_156f999, false);
Name D_57d9464(D_156f9b0, false);
Name D_57d9468(D_156f9d4, false);
Name D_57d946c(D_15706f8, false);
Name D_57d92cc(D_15701c3, false);
Name D_57d92d0(D_156ff64, false);
Name D_57d92d4(D_15706d9, false);
Name D_57d92d8(D_15706b7, false);
Name D_57d92dc(D_15706cc, false);
Name D_57d9470(D_156f9f8);
Name D_57d9474(D_156fa1e);
Name D_57d92ec(D_156fa45);
Name D_57d9314(D_156fa62);
Name D_57d9310(D_156fa84);
Name D_57d9478(D_156faa6);
Name D_57d92e0(D_156fac1);
Name D_57d92e4(D_156fad0);
Name D_57d92e8(D_156fae0);
Name D_57d92c0(D_156faf7);
Name D_57d92f0(D_156fb0b);
Name D_57d92f4(D_156fb1e);
Name D_57d92c4(D_156fb31);
Name D_57d947c(D_1570079);

/* derived names: slot 29 of the class: +0x3a0 made (0, 0, 0, 1) and +0x3b0
 * this file's VECTOR_W; then, while the animation state played is
 * D_57d92e4 or D_57d92e8, D_57d92ec is asked for (the control commands at
 * +0xd8) once for each of D_57d92d0 (the name at +0x424 then emptied),
 * D_57d92d4, D_57d92d8 and D_57d92dc the name at +0x424 is */
void Object016aa5d8::FUN_004e31c0()
{
    frames380.frame20.unknown0 = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);
    _mm_store_ps(&frames380.frame20.unknown10.x, VECTOR_W.v);
    if (playingAnimState == D_57d92e4 || playingAnimState == D_57d92e8) {
        if (name424 == D_57d92d0) {
            reqCtrlCmds.add(D_57d92ec);
            name424.release();
        }
        if (name424 == D_57d92d4)
            reqCtrlCmds.add(D_57d92ec);
        if (name424 == D_57d92d8)
            reqCtrlCmds.add(D_57d92ec);
        if (name424 == D_57d92dc)
            reqCtrlCmds.add(D_57d92ec);
    }
}

/* derived names: the member's part made with its array and the unit's
 * VECTOR_W, then set back as its reset does, the array emptied through the
 * owner its block's header names (0x4e1b55: `movzx ecx, byte [rsi-0x10];
 * xor edi, edi; cmp ecx, 0xa; jne`) */
inline Part016aa5d8_2f0::Part016aa5d8_2f0() : unknown20(VECTOR_W.v)
{
    unknown0 = 0;
    unknown4 = 0;
    values8.clearOwned(0);
    unknown20 = VECTOR_W.v;
}

/* the part's two ints cleared, its array emptied to no capacity, then
 * VECTOR_W */
inline void Part016aa5d8_2f0::reset() /* derived name */
{
    unknown0 = 0;
    unknown4 = 0;
    values8.clear(0);
    unknown20 = VECTOR_W.v;
}

/* derived names: the member made with its vectors cleared and VECTOR_W,
 * then set back by its reset (called, 0x4e1bfa) */
inline Member016aa5d8_260::Member016aa5d8_260()
    : unknown0(_mm_setzero_ps()), offset(0.0f, 0.0f, 0.0f, 0.0f),
      rotation(reinterpret_cast<const Float4A &>(VECTOR_W)), unknown60(), unknownc0()
{
    reset();
}

/* FUN_01353c60: the member's fields set back, its array emptied to no
 * capacity between them */
void Member016aa5d8_260::reset() /* derived name */
{
    unknown0 = _mm_setr_ps(0.0f, 0.0f, 1.0f, 1.0f);
    unknown10 = 0;
    offset = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    rotation = reinterpret_cast<const Float4A &>(VECTOR_W);
    unknown40 = 0;
    unknown48[0] = 0;
    unknown48[1] = 0;
    unknown48[2] = 0;
    part90.reset();
    for (int i = 0; i < 3; ++i)
        unknown60[i] = _mm_setzero_ps();
    for (int i = 0; i < 4; ++i)
        unknownc0[i] = _mm_setzero_ps();
    unknown100 = 0;
}

/* derived names: both frames made, then set back */
inline Frames016aa5d8_380::Frames016aa5d8_380()
{
    frame0.reset();
    frame20.reset();
}

/* FUN_004e1910: the base's constructor, the fields made (the arrays each
 * read the thread's heap for their owner's index, the member reset by its
 * call), the kind of character set (14), then slot 9 (reset()) called */
// NONMATCHING: the member's reset (FUN_01353c60) is inlined here where the
// base calls it (0x4e1bfa); single-unit the heap index is a call (inlined
// in a mini with leaf_0139e0d0.cpp). Mini 88/218, object 1280, base 1035:
// the 245 more are the inlined reset. Every store before it is in the
// base's order (r15/r14 swapped from 0x4e1a2b, the reset's live pointer).
Object016aa5d8::Object016aa5d8(const Name &name)
    : Object016aaa40(name), unknown230(), unknown250(0), unknown3c0(0), unknown3c4(0),
      unknown3c8(0), unknown3d0(_mm_setzero_ps()), unknown3e0(0), unknown3f0(0),
      unknown3f4{1.0f, 1.0f, 1.0f, 4.0f}, unknown404(0.1f), unknown408(0),
      unknown40c{10.0f, 40.0f, 10.0f, 30.0f}, unknown41c(1.7f), unknown420(5.0f)
{
    charaType = 0xe;
    reset();
}
