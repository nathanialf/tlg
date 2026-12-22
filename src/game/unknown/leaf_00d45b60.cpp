/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_block.h"
#include "tlg_game_creation.h"
#include "tlg_game_object01388080.h"
#include "tlg_libc.h"

/* The save-data memory of a user, set through the system's library
 * (sceSaveDataSetSaveDataMemory2: the import's verified NID name). The
 * records as FUN_00d45b60 lays them out; the names of their fields are
 * derived. The first and the third are cleared with aligned 32-byte stores
 * on a frame aligned for them (0xd45c33, 0xd45cb7). */
struct alignas(32) SaveMemoryBlock { /* derived name */
    void *data;                      /* +0x0 */
    size_t size;                     /* +0x8 */
    long offset;                     /* +0x10 */
    u8 unknown18[0x28];
};

struct SaveTexts { /* derived name */
    char title[0x80];
    char subtitle[0x80]; /* +0x80 */
    char detail[0x400];  /* +0x100 */
    u8 unknown500[0x30];
};

struct alignas(32) SaveMemoryRequest { /* derived name */
    int user;
    const SaveMemoryBlock *block; /* +0x8 */
    const SaveTexts *texts;       /* +0x10 */
    const void *icon;             /* +0x18 */
    u8 unknown20[0x20];
};

int sceSaveDataSetSaveDataMemory2(const SaveMemoryRequest *request);

enum {
    SAVE_DATA_BUSY = int(0x809f0016)
}; /* derived name: what the call answers while another runs */

/* derived names: the save as it is kept: its length, then its bytes */
struct SaveImage { /* derived name */
    size_t size;
    u8 bytes[0x100000 - sizeof(size_t)];
};

/* derived names: the save's texts of a language; the table of them; the
 * object at +0xf50 of the game: the table and the user the save is of */
struct SaveCaption { /* derived name */
    const char *title;
    const char *subtitle;
    const char *detail;
};

struct SaveCaptions { /* derived name */
    u8 unknown0[0x10];
    SaveCaption languages[1]; /* +0x10: one for each language */
};

struct Object05938c40_f50 { /* derived name */
    const SaveCaptions *captions;
    int user; /* +0x8 */
};

/* derived name: writes the save (0xffff8 bytes) to the user's save memory
 * with its texts in the game's language, trying again every 25 milliseconds
 * while the library is busy (called by FUN_00532bf0 and FUN_00a26280) */
void FUN_00d45b60(Object05938c40_f50 *self, const void *save)
{
    SaveImage *image = static_cast<SaveImage *>(allocateBlock(sizeof(SaveImage), 0x20));
    memset(image, 0, sizeof(SaveImage));
    image->size = sizeof image->bytes;
    memcpy(image->bytes, save, sizeof image->bytes);

    SaveMemoryBlock block = {};
    block.data = image;
    block.size = sizeof(SaveImage);
    block.offset = 0;

    SaveTexts texts = {};
    const SaveCaption &caption = self->captions->languages[D_5938c40->unknownf70->language];
    strlcpy(texts.title, caption.title, sizeof texts.title);
    strlcpy(texts.subtitle, caption.subtitle, sizeof texts.subtitle);
    strlcpy(texts.detail, caption.detail, sizeof texts.detail);

    SaveMemoryRequest request = {};
    request.user = self->user;
    request.block = &block;
    request.texts = &texts;
    request.icon = 0;
    while (sceSaveDataSetSaveDataMemory2(&request) == SAVE_DATA_BUSY)
        sleepMicroseconds(25000);
    releaseBlock(image);
}
