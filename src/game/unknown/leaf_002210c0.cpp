/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9108.h"
#include "tlg_game_array.h"

/* derived names: an owner keeping three lists of objects by their exact
 * type (D_57d35a8, D_57cc6c8 the condor's, D_57d5980), each entry an object
 * of the class whose type D_5829020 points to; FUN_002210c0 takes an object
 * out of the list its type selects. */
extern Type00503fb0 *D_57d35a8;
extern Type00503fb0 *D_57cc6c8; /* the condor's type (leaf_003cbaf0.cpp) */
extern Type00503fb0 *D_57d5980;
extern Type00503fb0 *D_5829020; /* derived name: the entries' class's type */

class Entry002210c0 : public Object016b9108 /* derived name */
{
  public:
    static Entry002210c0 *cast(Object016b9108 *object) /* derived name */
    {
        return object->isKindOf(D_5829020) ? static_cast<Entry002210c0 *>(object) : 0;
    }
};

struct Owner002210c0 { /* derived name */
    u8 unknown0[0x858];
    Array05943280<Entry002210c0 *> entries858; /* +0x858: of type D_57d35a8 */
    Array05943280<Entry002210c0 *> entries870; /* +0x870: of type D_57cc6c8 */
    Array05943280<Entry002210c0 *> entries888; /* +0x888: of type D_57d5980 */
};

static void remove(Array05943280<Entry002210c0 *> &entries, Entry002210c0 *entry) /* derived name */
{
    const int index = entries.indexOf(entry);
    if (index >= 0)
        entries.removeAt(index);
}

// The walk's end flagged and null selected on it (`mov sil, 1` in the loop, `xor` on each match, `cmovne`
// to null) is selnull-01's (tools/patches/llvm-3.7.1-selnull-01-bool-phi-select-null-first.patch, D98).
/* derived name: takes the object out of the list its own type selects */
void FUN_002210c0(Owner002210c0 *self, Object016b9108 *object) /* derived name */
{
    const Type00503fb0 *type = object->type;
    if (type == D_57d35a8)
        remove(self->entries858, Entry002210c0::cast(object));
    else if (type == D_57cc6c8)
        remove(self->entries870, Entry002210c0::cast(object));
    else if (type == D_57d5980)
        remove(self->entries888, Entry002210c0::cast(object));
}
