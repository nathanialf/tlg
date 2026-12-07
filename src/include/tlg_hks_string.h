/* Havok Script: pushing a C string, as the game's script C functions inline
 * it (0xe70540 "GetDataPath", 0xa45c20 "Sound_GetCSV", 0x1b58b0). */
#ifndef TLG_HKS_STRING_H
#define TLG_HKS_STRING_H

#include "tlg_hks.h"

/* derived name: the string of the VM's table for a text of known length and
 * hash, made when there is none (FUN_00db9de0) */
void *FUN_00db9de0(lua_State *state, const char *text, size_t length, u32 hash);

/* Bob Jenkins' lookup3 mixing steps (its mix() and final()) */
#define HKS_ROT(x, k) (((x) << (k)) | ((x) >> (32 - (k))))
#define HKS_MIX(a, b, c)                                                                           \
    {                                                                                              \
        a -= c;                                                                                    \
        a ^= HKS_ROT(c, 4);                                                                        \
        c += b;                                                                                    \
        b -= a;                                                                                    \
        b ^= HKS_ROT(a, 6);                                                                        \
        a += c;                                                                                    \
        c -= b;                                                                                    \
        c ^= HKS_ROT(b, 8);                                                                        \
        b += a;                                                                                    \
        a -= c;                                                                                    \
        a ^= HKS_ROT(c, 16);                                                                       \
        c += b;                                                                                    \
        b -= a;                                                                                    \
        b ^= HKS_ROT(a, 19);                                                                       \
        a += c;                                                                                    \
        c -= b;                                                                                    \
        c ^= HKS_ROT(b, 4);                                                                        \
        b += a;                                                                                    \
    }
#define HKS_FINAL(a, b, c)                                                                         \
    {                                                                                              \
        c ^= b;                                                                                    \
        c -= HKS_ROT(b, 14);                                                                       \
        a ^= c;                                                                                    \
        a -= HKS_ROT(c, 11);                                                                       \
        b ^= a;                                                                                    \
        b -= HKS_ROT(a, 25);                                                                       \
        c ^= b;                                                                                    \
        c -= HKS_ROT(b, 16);                                                                       \
        a ^= c;                                                                                    \
        a -= HKS_ROT(c, 4);                                                                        \
        b ^= a;                                                                                    \
        b -= HKS_ROT(a, 14);                                                                       \
        c ^= b;                                                                                    \
        c -= HKS_ROT(b, 24);                                                                       \
    }

/* derived name: the hash of a string's text, the key of the VM's string
 * table: lookup3 over the first 31 characters at most, seeded with the
 * whole length, whole words read as they lie and a last partial word's
 * characters from the high byte down (lookup3's hashbig); the empty string's
 * is the seed (0xdd41f0 passes 0x6b6f7265, 0xde9960 "file (closed)"'s
 * 0x377b9582). Inlined by the VM's string pushes (0x13aacc0, 0x13aa820,
 * 0xd94bc0, 0xdb6b20 and others). Static: each unit has its own copy, so
 * a unit that hashes once has it inlined as the only call of a local
 * function (InlineCost.cpp:1110-1117, LastCallToStaticBonus) at any size; a shared
 * inline of its size is kept out of line from the second caller written. */
static inline u32 hashString(const char *text, size_t length)
{
    u32 a, b, c;
    a = b = c = 0x6b6f7265 + u32(length);
    const u32 *k = reinterpret_cast<const u32 *>(text);
    size_t remaining = length < 31 ? length : 31;
    /* at most two whole blocks of twelve in 31 characters */
    if (remaining > 12) {
        a += k[0];
        b += k[1];
        c += k[2];
        HKS_MIX(a, b, c);
        remaining -= 12;
        k += 3;
        if (remaining > 12) {
            a += k[0];
            b += k[1];
            c += k[2];
            HKS_MIX(a, b, c);
            remaining -= 12;
            k += 3;
        }
    }
    const u8 *k8 = reinterpret_cast<const u8 *>(k);
    switch (remaining) {
    case 12:
        c += k[2];
        b += k[1];
        a += k[0];
        break;
    case 11:
        c += u32(k8[10]) << 8;
    case 10:
        c += u32(k8[9]) << 16;
    case 9:
        c += u32(k8[8]) << 24;
    case 8:
        b += k[1];
        a += k[0];
        break;
    case 7:
        b += u32(k8[6]) << 8;
    case 6:
        b += u32(k8[5]) << 16;
    case 5:
        b += u32(k8[4]) << 24;
    case 4:
        a += k[0];
        break;
    case 3:
        a += u32(k8[2]) << 8;
    case 2:
        a += u32(k8[1]) << 16;
    case 1:
        a += u32(k8[0]) << 24;
        break;
    case 0:
        return c;
    }
    HKS_FINAL(a, b, c);
    return c;
}

/* derived name: pushes a string of a given length (FUN_013aacc0; Lua's
 * lua_pushlstring by its arguments) */
void FUN_013aacc0(lua_State *state, const char *string, size_t length);

/* derived name: lua_pushstring as Lua writes it: nil (tag 0) on the stack's
 * top for a null string, else the string with its length from strlen */
inline void pushString(lua_State *state, const char *string)
{
    if (string == 0) {
        HksObject *top = state->top;
        top->type = 0;
        state->top = top + 1;
    } else {
        FUN_013aacc0(state, string, strlen(string));
    }
}

/* derived name: Lua's lua_pushliteral as the VM's libraries write it: the
 * VM's string for a literal pushed (tag 4), its length and its hash
 * (hashString's, tlg_hks_string.h) given as constants, as FUN_00de9960
 * gives "file (closed)"'s (FUN_00dc1230, FUN_00dbe830) */
inline void pushLiteral(lua_State *s, const char *text, size_t length, u32 hash)
{
    void *string = FUN_00db9de0(s, text, length, hash);
    HksObject *top = s->top;
    top->type = 4;
    top->value.pointer = string;
    s->top = top + 1;
}

/* derived names: the string library's compiled pattern, a userdata
 * FUN_00dc1c70 makes and returns (the pattern and its length, whether it is
 * anchored, and memory to build it in, null for a new block; its body not
 * written), the count of its captures at +0x20 (the gmatch iterator
 * FUN_00de2870 and gmatch FUN_00de2460 read it) */
struct HksPatternNode;

struct HksPattern {
    u8 unknown0[4];
    int flags; /* 1 anchored at the start ('^'), 2 at the end ('$') */
    u8 unknown8[8];
    HksPatternNode *root;
    u8 unknown18[8];
    int captureCount;
};

/* derived names: a node of a compiled pattern (0x28 bytes, FUN_00dc1c70
 * builds them): a character to match or one of the kinds below; a
 * repetition's count of items taken, or a capture's number from 1; a
 * class's bitmap of 256 bits or a balance's two characters (each widened
 * from a signed char); the node that follows, and the repeated item or the
 * other choice */
enum {
    HKS_PATTERN_ANY = 0x100,
    HKS_PATTERN_CLASS = 0x115,
    HKS_PATTERN_BALANCE = 0x116,
    HKS_PATTERN_END = 0x117,
    HKS_PATTERN_STAR = 0x119,
    HKS_PATTERN_PLUS = 0x11a,
    HKS_PATTERN_LAZY = 0x11b,
    HKS_PATTERN_OPTIONAL = 0x11c,
    HKS_PATTERN_BACKREFERENCE = 0x11d,
    HKS_PATTERN_CAPTURE_OPEN = 0x11e,
    HKS_PATTERN_CAPTURE_CLOSE = 0x11f
};

struct HksPatternNode {
    int type;
    int count;

    union {
        const u32 *set;
        const int *balance;
    };

    HksPatternNode *next;
    HksPatternNode *alt;
};

HksPattern *FUN_00dc1c70(lua_State *state, const char *pattern, size_t length, int anchored,
                         void *memory);

/* derived names: a capture of a match: its start in the string and its end,
 * -1 for a position capture; and the match of a compiled pattern in a
 * string from an index: whether it matched, the match's first and last
 * positions and its captures written (FUN_00dc2730; str_find_aux FUN_00de2b10 and the gmatch iterator FUN_00de2870 call it) */
struct HksCapture {
    int start;
    int end;
};

int FUN_00dc2730(HksPattern *pattern, const char *s, long init, size_t length, long *start,
                 long *end, HksCapture *captures);

/* derived name: Lua's lua_istable: a table (5) or a structure (12) */
inline bool isTable(lua_State *s, int index)
{
    const int type = typeAt(s, index);
    return type == 5 || type == 12;
}

/* derived name: Lua's lua_setfield(state, -2, k) as the VM's libraries
 * write it: room for two more values, the key pushed and swapped under the
 * value, then the table under both given the value at the key; both popped
 * (FUN_00dc01b0, FUN_00dc1230, FUN_00de5850) */
inline void setField(lua_State *s, const char *k)
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    pushString(s, k);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, top - 3, top - 2, top - 1);
    s->top -= 2;
}

/* derived name: setField with a key of a known array (a string of the game
 * declared by its address), its length the array's size less one, as
 * strlen of a literal folds to: FUN_00e818f0 calls the push with `mov edx, 1`
 * after the room test (0xe819a5). The tree's other forms do not give this:
 * PUSH_KNOWN_STRING (tlg_game_property00e78f90.h) followed by setTable
 * pushes the key before the value and drops the room test and the swap
 * (411 bytes against 732); hksi_lua_checkstack, PUSH_KNOWN_STRING,
 * hksi_lua_insert(-2) and setTable carry the two assertions (866 bytes) */
template <unsigned long size> inline void setKnownField(lua_State *s, const char (&k)[size])
{
    if (s->top + 2 > s->last)
        FUN_00dbb2e0(&s->callInfos, s, 2);
    FUN_013aacc0(s, k, size - 1);
    HksObject *top = s->top;
    const HksObject key = top[-1];
    top[-1] = top[-2];
    top[-2] = key;
    s->top = top;
    FUN_00db84e0(s, top - 3, top - 2, top - 1);
    s->top -= 2;
}

/* derived name: the value of a table under a key, both passed by value
 * (FUN_00db8210, its body not written; tlg_lua_bindings.h's declaration) */
HksObject FUN_00db8210(lua_State *state, HksObject table, HksObject key);

/* hksi_lua_getfield (the name from its assertion message), inlined: the
 * value of the table at an index under a string key pushed; the table read
 * before the key is pushed */
inline void hksi_lua_getfield(lua_State *s, int index, const char *k)
{
    if (!(s != 0)) {
        printf("Havok Script Assertion [r 14332] 0x%08X failed:\n\tAssertion (%s) failed\n\tin "
               "%s() : \"%s\"\n\tat %s(%d)\n",
               0xb238a, "s != NULL", "hksi_lua_getfield",
               "Parameter 's' must be a valid state pointer", HKS_LUA_IMPL_FILE, 1104);
        __builtin_trap();
    }
    const HksObject table = *indexToHksObjectFast(s, index);
    pushString(s, k);
    const HksObject field = FUN_00db8210(s, table, s->top[-1]);
    HksObject *top = s->top - 1;
    *top = field;
    s->top = top + 1;
}

#endif
