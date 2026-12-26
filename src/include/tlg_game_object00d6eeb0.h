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
    /* inlined in the creator FUN_00d6de50 (Texture, regs 0x5989e80: 0x90
     * bytes, parent RenderResource) and the TextureArray creator
     * FUN_00e97eb0: the base's list insertion, the vptr, then the fields
     * (0xd6dfc9 to 0xd6dfee): the data and +0x48 / +0x4c zero (one xmm) and
     * +0x60 one from the initialiser list, then the body in its order: the
     * size, 1, 0x57, 4 and 1 at +0x4c (one xmm from 0x15488c0, stored after
     * the size and before the levels), the levels the shared default
     * D_57ac878, the flags and the file's fields. Defined with the Texture
     * creator (leaf_00d6de50.cpp): TextureArray's creator inlines it only at
     * the link, after its MemCpyOpt has seen the Texture vptr between +0x38
     * and +0x40 (the two stores kept apart, 0xe9801d, 0xe98025) */
    Object00d6eeb0(const Name &name);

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
    /* +0x70: five flags, cleared by the constructor (`and byte [+0x70],
     * 0xe0`: 0xd6dfe5, 0xe98041); bits 1 and 2 set by the makers, bit 3 by
     * FUN_00d6ef10 for a name it finds and by FUN_00d6fa40 */
    u8 flag0 : 1; /* derived name */
    u8 flag1 : 1; /* derived name */
    u8 flag2 : 1; /* derived name */
    u8 flag3 : 1; /* derived name */
    u8 flag4 : 1; /* derived name */
    u8 unknown71[0x7];
    const char *fileData; /* +0x78: the bytes of the GNF file it was loaded from (FUN_00d6ef10) */
    u32 fileSize;         /* +0x80 */
    unsigned width;       /* +0x84: the image's own, for one without levels (FUN_00e981c0) */
    unsigned height;      /* +0x88 */
    unsigned depth;       /* +0x8c: the file's (FUN_00d6ef10) */

    /* the width and the height in pixels: the first level's, else the
     * image's own (FUN_00e981c0 selects the address, then loads:
     * `lea rsi, [rax+0x10]; cmove rsi, rcx`; as leaf_008a9930.cpp); the case
     * without levels first (0xb1a3ff, 0xb1a405: `cmovne` for the width, `cmove`
     * for the height) */
    const unsigned &pixelWidth() const /* derived name */
    {
        return !levels ? width : levels->width;
    }

    const unsigned &pixelHeight() const /* derived name */
    {
        return !levels ? height : levels->height;
    }
};

extern Type00503fb0 *D_5989e80;

#endif
