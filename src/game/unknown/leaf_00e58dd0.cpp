/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_block.h"
#include "tlg_game_name.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_object016c7020.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_record002033c0.h"

/* derived names: the creator and the deleter the registration hands the
 * registry when its caller gives none (leaf_00e58c10.cpp, leaf_00e58dc0.cpp),
 * and the registry's entry of a new type (func_00a06650.cpp) */
class Object00cb65f0;
Object016b9108 *FUN_00e58c10(void *, const Name &name);
void FUN_00e58dc0(Object00cb65f0 *object);
Type00503fb0 *FUN_00cbb0e0(Object05945a38 *registry, const Name &name, unsigned parent,
                           unsigned size, Array05943280<Record002033c0> *fields, int flags,
                           Object016b9108 *(*create)(void *, const Name &),
                           void (*destroy)(Object00cb65f0 *), void *unknown, int unknown2);

/* the registered type of LightShaftEffect */
extern Type00503fb0 *D_598cdc0; /* derived name */

/* derived names: guarded name statics (0x57ca528 (guard 0x57ca520), 0x581fa70 (guard 0x581fa68), 0x598cdd8 (guard 0x598cdd0), 0x581b248 (guard 0x581b240)), each registered with Name's destructor 0x1331800 */
inline const Name &streamBufferName() /* derived name */
{
    static Name D_57ca528("StreamBuffer", false);
    return D_57ca528;
}

inline const Name &textureName() /* derived name */
{
    static Name D_581fa70("Texture", false);
    return D_581fa70;
}

inline const Name &lightShaftEffectName() /* derived name */
{
    static Name D_598cdd8("LightShaftEffect", false);
    return D_598cdd8;
}

inline const Name &effectRendererName() /* derived name */
{
    static Name D_581b248("EffectRenderer", false);
    return D_581b248;
}

/* derived names: the registration of the class "LightShaftEffect" under "EffectRenderer" (0x270 bytes), once, on the heap
 * of the table's third owner (the thread's heap switched and put back in line, as FUN_00d457d0):
 * its fields, each set on one record and appended to a locked local array under the array's lock:
 * "vertex" at +0x240 (kind 0xc, flags 0x2); "matrix" at +0x248 (kind 0xc, flags 0x2); "texture" at
 * +0x250 (kind 0xc); then the registry's entry (0xe5955d) */
void FUN_00e58dd0(Object016b9108 *(*create)(void *, const Name &),
                  void (*destroy)(Object00cb65f0 *), int flags)
{
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0].get();
        D_16dc090 = saved;
    }
    D_16dc090 = D_5943280[2].get();
    if (!D_598cdc0) {
        Array01343a80<Record002033c0> fields;
        Record002033c0 field;
        fields.lock.lock();
        field.set(0xc, 0x2, Name("vertex", false), streamBufferName(), 0x240);
        fields.push(field);
        field.set(0xc, 0x2, Name("matrix", false), streamBufferName(), 0x248);
        fields.push(field);
        field.set(0xc, 0x0, Name("texture", false), textureName(), 0x250);
        fields.push(field);
        fields.lock.unlock();
        D_598cdc0 = FUN_00cbb0e0(D_5945a38, lightShaftEffectName(), effectRendererName().index,
                                 0x270, &fields, flags, create ? create : FUN_00e58c10,
                                 destroy ? destroy : FUN_00e58dc0, 0, 0);
    }
    D_16dc090 = saved;
}
