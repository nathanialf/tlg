/* src/include/tlg_game_object00d6eeb0.h: the class whose vtable is at
 * 0x16baac8, a base of other game classes (game region; docs/TARGETS.md).
 * Every name here is derived. */
#ifndef TLG_GAME_OBJECT00D6EEB0_H
#define TLG_GAME_OBJECT00D6EEB0_H

#include "tlg_game_object00d30550.h"
#include "tlg_game_object016b7840.h"

/* derived names: the class whose vtable is at 0x16baac8
 * (config/vtables.derived.base.txt; stored also by FUN_00d6de50, FUN_00e980d0
 * and FUN_00e98140). Its destructor (leaf_00d6eeb0.cpp, the key function)
 * passes the object to FUN_00d6e9b0 and runs its base's; the destructors of
 * the classes over it hold it in line. An image: levels of pixels made by
 * FUN_00d6f8a0 (one 8 by 8 level of one colour) and FUN_00d6fa40. It is
 * the type registered as Texture (registration 0x5989e80: 0x90 bytes,
 * parent RenderResource, Object016ba268; its field `size` at +0x5c): the
 * asset the renderer makes its texture from (leaf_00dfa570.cpp), kept at
 * +0x38. The other slots are not traced. */

/* derived names: one level of the image (0x20 bytes) */
struct Level00d6eeb0 { /* derived name */

    void setSize(unsigned newWidth, unsigned newHeight) /* derived name */
    {
        width = newWidth;
        height = newHeight;
    }

    u8 *data;        /* +0x0 */
    unsigned size;   /* +0x8: pitch times height */
    unsigned pitch;  /* +0xc */
    unsigned width;  /* +0x10 */
    unsigned height; /* +0x14 */
    int depth;       /* +0x18: 1 */
    u8 unknown1c[0x4];
};

/* derived name: the 4 by 4 level the images share before they have their
 * own (defined in leaf_00dfa570.cpp; its size the renderer's default
 * texture's once an asset falls back to it, FUN_00dfa570) */
extern Level00d6eeb0 D_57ac878;

class Object00d6eeb0 : public Object016ba268 /* derived name; registered as Texture */
{
  public:
    virtual ~Object00d6eeb0();
    /* slot 5, run by the renderer for an asset with flags (+0x20) before
     * its texture is made: the vtable's is the empty 0x1af750 */
    virtual void slot5(); /* derived name */

    /* the renderer's texture made from it (+0x38) */
    Object016b7840 *texture() const /* derived name */
    {
        return static_cast<Object016b7840 *>(getObject());
    }

    void *data; /* +0x40: the image's data; none with the shared level takes the default texture */
    int unknown48;          /* +0x48: FUN_00d6fa40's second argument */
    int unknown4c;          /* +0x4c: 1 from the makers */
    int format;             /* +0x50 */
    unsigned bytesPerPixel; /* +0x54 */
    unsigned levelCount;    /* +0x58 */
    unsigned size;          /* +0x5c: the bytes of the first level */
    int unknown60;          /* +0x60: 1 from the makers */
    u8 unknown64[0x4];
    Level00d6eeb0 *levels; /* +0x68 */
    u8 flags;              /* +0x70: bits 1 and 2 set by the makers */
    u8 unknown71[0x7];
    const char *fileData; /* +0x78: the bytes of the GNF file it was loaded from (FUN_00d6ef10) */
    u32 fileSize;         /* +0x80 */
    unsigned width;       /* +0x84: the image's own, for one without levels (FUN_00e981c0) */
    unsigned height;      /* +0x88 */
    unsigned depth;       /* +0x8c: the file's (FUN_00d6ef10) */

    /* the width and the height in pixels: the first level's, else the
     * image's own (FUN_00e981c0 selects the address, then loads:
     * `lea rsi, [rax+0x10]; cmove rsi, rcx`; as leaf_008a9930.cpp) */
    const unsigned &pixelWidth() const /* derived name */
    {
        return levels ? levels->width : width;
    }

    const unsigned &pixelHeight() const /* derived name */
    {
        return levels ? levels->height : height;
    }
};

#endif
