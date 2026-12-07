/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_game_name.h"
#include "tlg_game_vector.h"
#include "tlg_hks.h"

/* derived names: FUN_003243b0 is this file's static initializer. It builds
 * the vector constants of tlg_game_vector.h into the file's own copies
 * (config/header_statics.base.txt), then 6 names from strings, in this order,
 * each registered with Name's destructor (0x1331800). */

extern const char D_1564ba3[14];
extern const char D_1564bb1[15];
extern const char D_1564bc0[15];
extern const char D_15ca420[7];
extern const char D_15cb5dd[9];
extern const char D_15cb5e6[13];

Name D_57cd500(D_15ca420, false);
Name D_57cd504(D_15cb5dd, false);
Name D_57cd508(D_15cb5e6, false);
/* derived name: a vector of the file's own (pool 0x1528d60) */
static const Vector4 D_57cd3c0(12.0f, 1e+01f, 12.0f, 1.0f);
/* derived name: a vector of the file's own (pool 0x1528d70) */
static const Vector4 D_57cd380(0.01f, 1e+01f, 0.01f, 1.0f);
Name D_57cd394(D_1564ba3);
Name D_57cd390(D_1564bb1);
Name D_57cd398(D_1564bc0);

/* derived names: the game's kind of a script value by its type and Lua's
 * lua_next without its assertions, both read out of line
 * (leaf_00c91140.cpp); the link inlines them here */
int scriptKind(int type);
int nextEntryAt(lua_State *s, int index);

void FUN_0134c2c0(Array05943280<Float4A> *values, const Float4A &value, int operation,
                  int index); /* derived name: the operation over vectors, not written */

/* derived names: FUN_01348360's template over vectors, the copy the link
 * kept being this file's: the value read when the operation is not 0 or
 * the index is outside the array starts as this file's VECTOR_W
 * (0x57cd480, its header static). A table read with the operation 2
 * appends each value under a number key (read through the reader at -1,
 * FUN_00c8edb0); any other value is read as one and the array changed by
 * the operation with it (FUN_0134c2c0). Called by FUN_003e3570. */
// NONMATCHING: 112/321 in a mini with leaf_00c91140, leaf_013bcf40, leaf_01344a20, leaf_013493e0,
// 1232 bytes for 1216: the base copies the element out (`vmovups` load) and into the array
// (`vmovaps` store) as one vector move each, and gives each table entry's value the unit's
// VECTOR_W before its read (two qword loads, four dword stores, in the loop); here Float4A's own
// copy constructor moves four dwords each way. The element type's copy is the lead (a trivially
// copied 16-byte type: cookbook 13482, 16022); the same residual as FUN_013cd810's copies.
void FUN_0134be00(ArgumentReader00c8c290 *reader, lua_State *state, Array05943280<Float4A> *out,
                  int index, int kind, int count)
{
    if (scriptKind(typeAtUnchecked(state, index)) == 4) {
        if (kind != 2)
            return;
        pushNil(state);
        while (nextEntryAt(state, index - 1)) {
            HksObject *key;
            if (!indexToHksObjectUnchecked(state, -2, &key) && FUN_00db70c0(state, key)) {
                const int saved = reader->index;
                reader->index = -1;
                Float4A value;
                FUN_00c8edb0(reader, &value);
                reader->index = saved;
                out->pushOwned(value);
            }
            pop(reader->state, 1);
        }
        return;
    }
    Float4A value = kind == 0 && count >= 0 && count < (int)out->size()
                        ? out->at(count)
                        : Float4A(reinterpret_cast<const Float4Data &>(VECTOR_W));
    FUN_00c8edb0(reader, &value);
    FUN_0134c2c0(out, value, kind, count);
}
