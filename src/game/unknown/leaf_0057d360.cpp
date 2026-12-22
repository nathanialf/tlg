/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"

#include "tlg_game_bhvnode.h"
#include "tlg_game_creation.h"
#include "tlg_game_node.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_text01342f30.h"

extern int D_5945a14;           /* derived name: a counter of the objects made */
extern Type00503fb0 *D_58b6720; /* the type "AnimationMarker" registers */
extern Type00503fb0 *D_582e848; /* the type "AnimationPaInfluence" registers */

Object016b9108 *FUN_00cb8ac0(const Type00503fb0 *type, int unknown, Object016b9108 *source,
                             int serial); /* derived name */

/* derived name: the 32-bit FNV-1a hash of a string (offset basis
 * 0x811c9dc5, prime 0x1000193), each char sign-extended */
static inline u32 hashString(const char *string)
{
    u32 hash = 0x811c9dc5;
    const u32 length = strlen(string);
    for (u32 i = 0; i < length; ++i)
        hash = (hash ^ string[i]) * 0x1000193;
    return hash;
}

/* derived name: whether the marker's name starts "sm_" or "tm_" */
static inline bool marksSection(const Object016b7c98 *marker)
{
    const unsigned tag = *reinterpret_cast<const unsigned *>(marker->marker.string()) & 0xffffff;
    return tag == 0x5f6d73 || tag == 0x5f6d74;
}

/* derived name: the text a marker placed on an animation is named by: its
 * own name, its frames and flags, and the hashes of its argument and of the
 * animation's name */
static inline void formatPlaced(Text01342f30 *text, const Object016b7c98 *marker,
                                const Object016c7fb0 *bind)
{
    text->format("%s[%d,%d,%d,%x,%x]", marker->marker.string(), marker->startFrame,
                 marker->endFrame, marker->flags, hashString(marker->eventArg.string()),
                 hashString(bind->animName.string()));
}

/* derived name: the marker as it stands on the clip's animation: a negative
 * frame counts back from the end, and frames outside the animation go to
 * 999999. The marker itself when its frames stay as they are, else the copy
 * of it with those frames, one for each name formatPlaced() makes. */
static inline Object016b7c98 *placedMarker(const CustomAnimationClip *clip, Object016b7c98 *marker)
{
    if (!marker)
        return 0;
    const Object016c7fb0 *bind = clip->getDataBind();
    if (!bind)
        return marker;
    const int frames = bind->frames + (marksSection(marker) ? 1 : 0);
    int start = marker->startFrame;
    int end = marker->endFrame;
    if (start < 0)
        start += frames;
    if (end < 0)
        end += frames;
    if (start < 0 || start >= frames || end <= 0 || end > frames || start >= end) {
        start = 999999;
        end = 999999;
    }
    if (int(marker->startFrame) == start && int(marker->endFrame) == end)
        return marker;
    Object016b7c98 *copy = 0;
    if (!(marker->type->flags & 2))
        copy = static_cast<Object016b7c98 *>(
            FUN_00cb8ac0(marker->type, 1, marker, __sync_add_and_fetch(&D_5945a14, 1)));
    copy->startFrame = start;
    copy->endFrame = end;
    Text01342f30 text;
    formatPlaced(&text, copy, clip->getDataBind());
    const Name name(Name::intern(text.text));
    if (Object016b7c98 *placed = findNamed<Object016b7c98>(name, D_58b6720))
        return placed;
    FUN_00cbc2d0(D_5945a38, copy, name);
    return copy;
}

/* derived name: an attribute of the data bind added to the clip's array of its
 * type, a marker only without bit 4 of the clip's flags. The two references
 * handed on have stack slots apart (0x57d721, 0x57d7f1), each shared with the
 * other locals of FUN_0057d360: temporaries of one function in line */
static inline void takeAttribute(CustomAnimationClip *clip, Object016b9108 *attribute)
{
    if (!(clip->flags & 0x10) && attribute->type == D_58b6720)
        clip->AnimationMarker.push(
            Ref00503fb0<Object016b7c98>(static_cast<Object016b7c98 *>(attribute)));
    if (attribute->type == D_582e848)
        clip->animationPaInfluences.push(
            Ref00503fb0<Object016b3d68>(static_cast<Object016b3d68 *>(attribute)));
}

/* derived name: under the clip's lock as the writer: with a data bind, the
 * markers and the influences dropped and filled again from the bind's
 * attributes by their type (the markers stay empty with bit 4 of the clip's
 * flags); then each marker put where it stands on the bound animation
 * (placedMarker). Called by CustomAnimationClip's slots 7 and 9. */
void FUN_0057d360(CustomAnimationClip *self)
{
    self->lock.lockWrite();
    if (Object016c7fb0 *bind = self->getDataBind()) {
        self->dataBind.set(bind);
        self->AnimationMarker.removeAll();
        self->AnimationMarker.shrinkOwned();
        self->animationPaInfluences.clear();
        const unsigned count = self->getDataBind()->attributes.size();
        for (unsigned i = 0; i < count; ++i)
            takeAttribute(self, self->getDataBind()->attributes.at(i).get());
    }
    for (unsigned i = 0; i < self->AnimationMarker.size(); ++i) {
        Ref00503fb0<Object016b9108> &marker = self->AnimationMarker.slot(i);
        marker.set(placedMarker(self, static_cast<Object016b7c98 *>(marker.get())));
    }
    self->lock.unlockWrite();
}
