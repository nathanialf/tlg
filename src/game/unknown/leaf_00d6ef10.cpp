/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_filebuffer00d45610.h"
#include "tlg_game_format012fd300.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b7840.h"
#include "tlg_libc.h"
#include "tlg_sce_gnf.h"

extern Format012fd300 D_5adab00[100]; /* derived name: the formats' words (leaf_00d6fa40.cpp) */

extern const char D_15b81ef[52]; /* derived name: the unknown format's message (path, m_asInt) */
extern const char D_15b8223[18]; /* derived name: the name of the textures that take flag 8 */

void FUN_00d6e9b0(Object00d6eeb0 *self);                          /* derived name */
int FUN_00bd8dd0(Object016b7840 *texture, Object00d6eeb0 *asset); /* derived name */

/* derived names: a texture (the type registered as Texture) loaded from the
 * bytes of a GNF file read whole (FUN_00d457d0's other arm): what it held
 * is dropped (FUN_00d6e9b0), the file's block becomes the texture's (the
 * buffer no longer owns it); a file without the magic, or with no texture
 * (dropped again), loads nothing. The first texture's registers give the
 * format word (the surface format and channel type of its second register,
 * the four channels of its fourth), looked up among the formats' words for
 * the texture's format (0 when absent: one word is known as format 0x2a,
 * any other is reported with the file's path), the width, height and depth
 * (each stored less one) and unknown4c (3 for the value 5 in bits 13 to 25
 * of its sixth register, else 1). A texture whose name holds D_15b8223
 * takes flag 8; flag 2 is set and the renderer's texture is made from it
 * (leaf_00dfa570.cpp's form), kept when FUN_00bd8dd0 takes it. Returns 1
 * once the registers were read, else 0. */
int FUN_00d6ef10(Object016b9108 *node, FileBuffer00d45610 *file) /* derived name */
{
    Object00d6eeb0 *self = static_cast<Object00d6eeb0 *>(node);
    FUN_00d6e9b0(self);
    file->owned = 0;
    self->fileData = file->data;
    self->fileSize = file->size;
    const GnfFile *gnf = reinterpret_cast<const GnfFile *>(self->fileData);
    if (gnf->magic != 0x20464e47)
        return 0;
    if (!gnf->contents.textureCount) {
        FUN_00d6e9b0(self);
        return 0;
    }
    const GnfTexture &texture = gnf->contents.textures[0];
    Format012fd300 format;
    format.asInt = 0;
    format.kind = texture.regs[1] >> 20 & 0x3f;
    format.channelType = texture.regs[1] >> 26 & 0xf;
    format.channelX = texture.regs[3] & 7;
    format.channelY = texture.regs[3] >> 3 & 7;
    format.channelZ = texture.regs[3] >> 6 & 7;
    format.channelW = texture.regs[3] >> 9 & 7;
    int index = 0;
    for (unsigned i = 0; i < 100; ++i) {
        if (D_5adab00[i].asInt == format.asInt) {
            index = i;
            break;
        }
    }
    self->format = index;
    self->width = (texture.regs[2] & 0x3fff) + 1;
    self->height = (texture.regs[2] >> 14 & 0x3fff) + 1;
    self->depth = (texture.regs[4] & 0x1fff) + 1;
    self->unknown4c = (texture.regs[5] >> 13 & 0x1fff) == 5 ? 3 : 1;
    if (!self->format) {
        if (format.asInt == 0x204404)
            self->format = 0x2a;
        else
            printf(D_15b81ef, file->path, format.asInt);
    }
    if (strstr(node->name.string(), D_15b8223))
        self->flags |= 8;
    self->flags |= 2;
    Object016b7840 *made = new Object016b7840;
    if (FUN_00bd8dd0(made, self))
        self->setObject(made);
    return 1;
}
