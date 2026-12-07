/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

#include "tlg_game_block.h"
#include "tlg_game_buffer00d650e0.h"
#include "tlg_game_jsbuffer.h"
#include "tlg_game_jsunknown.h"
#include "tlg_game_name.h"
#include "tlg_game_string01331840.h"

/* derived names: the file system the game reads through (+0x28 of the
 * game; leaf_00d45610.cpp's FileSystem00d45610): whether a file is there,
 * a file opened and closed by its handle, its size, a seek and a read */
class FileSystem00d44b30 /* derived name */
{
  public:
    virtual void slot0();                                       /* not traced */
    virtual void slot1();                                       /* not traced */
    virtual void slot2();                                       /* not traced */
    virtual void *open(const char *path, int mode);             /* slot 3, derived name */
    virtual void close(void *file);                             /* slot 4, derived name */
    virtual void slot5();                                       /* not traced */
    virtual int exists(const char *path);                       /* slot 6, derived name */
    virtual u64 size(void *file);                               /* slot 7, derived name */
    virtual void slot8();                                       /* not traced */
    virtual void slot9();                                       /* not traced */
    virtual void slot10();                                      /* not traced */
    virtual void slot11();                                      /* not traced */
    virtual void slot12();                                      /* not traced */
    virtual void seek(void *file, int offset);                  /* slot 13, derived name */
    virtual void read(void *file, void *buffer, unsigned size); /* slot 14, derived name */
};

/* derived names: the game's record at +0xe8: the name of the data's
 * directory at +0x94 */
struct Record00d44b30 { /* derived name */
    u8 unknown0[0x94];
    Name directory; /* +0x94 */
};

struct Object05938c40 { /* derived name */
    u8 unknown0[0x28];
    FileSystem00d44b30 *fileSystem; /* +0x28 */
    u8 unknown30[0xe8 - 0x30];
    Record00d44b30 *unknownE8; /* +0xe8 */
};

extern Object05938c40 *D_5938c40;

/* derived names: the device's CreateBuffer (as leaf_00df9930.cpp declares
 * it) and the description of the buffer, laid out as D3D11's */
struct Device012ff2f0; /* derived name */

struct BufferDesc012ff2f0 {       /* derived name */
    unsigned ByteWidth;           /* +0x0: from the assert string */
    unsigned Usage;               /* +0x4 */
    unsigned BindFlags;           /* +0x8 */
    unsigned CPUAccessFlags;      /* +0xc */
    unsigned MiscFlags;           /* +0x10 */
    unsigned StructureByteStride; /* +0x14 */
};

void FUN_012ff2f0(Device012ff2f0 *device, const BufferDesc012ff2f0 *pDesc, const void *initialData,
                  JsUnknown **buffer); /* derived name */

struct Object05835fb0 { /* derived name */
    u8 unknown0[0x2c8];
    Device012ff2f0 *unknown2c8; /* +0x2c8 */
};

extern Object05835fb0 *D_5835fb0;

static const u32 kDataMagic = 0x54414443; /* derived name: "CDAT" */

/* derived names: the header of a buffer's file: its magic "CDAT", the
 * buffer's flags (the usage in bits 0 and 1, the bind flags from bit 2,
 * the CPU's access from bit 10, the misc flags from bit 12), the stride of
 * an element and the bytes that follow */
struct DataHeader00d44b30 { /* derived name */

    DataHeader00d44b30() : magic(kDataMagic), flags(0), stride(0), size(0) {}

    u32 magic;  /* +0x0 */
    u32 flags;  /* +0x4 */
    u32 stride; /* +0x8 */
    u32 size;   /* +0xc */
};

/* derived names: a file's bytes as loaded: a block (the buffer it is
 * derived from, its header in the base's tail padding), the header read
 * from the file, and the buffer made from it */
struct FileData00d44b30 : Buffer00d650e0 { /* derived name */
    DataHeader00d44b30 header;             /* +0x14 */
    u8 unknown24[0x4];                     /* +0x24 */
    JsUnknown *buffer;                     /* +0x28 */
};

void FUN_00c24d20(Buffer00d650e0 *self, unsigned size, unsigned alignment); /* derived name */

/* derived names: a buffer made from a file's header with the bytes that
 * follow it, its description from the header's flags (an index buffer's
 * bytes rounded up to 4, the last short cleared when they were not) */
static inline void makeBuffer(FileData00d44b30 *data, void *file, const DataHeader00d44b30 &header)
{
    data->count = header.size;
    data->header = header;
    BufferDesc012ff2f0 desc;
    desc.ByteWidth = header.size;
    desc.Usage = header.flags & 3;
    desc.BindFlags = header.flags >> 2 & 0xff;
    desc.CPUAccessFlags = header.flags << 6 & 0x30000;
    desc.MiscFlags = (header.flags >> 12 & 0xfff) | 0x40000;
    desc.StructureByteStride = header.stride;
    bool whole = true;
    if (desc.BindFlags & 2) {
        desc.ByteWidth = (header.size + 3) & ~3u;
        whole = header.size == desc.ByteWidth;
    }
    JsUnknown *buffer;
    FUN_012ff2f0(D_5835fb0->unknown2c8, &desc, 0, &buffer);
    JsBuffer *made = static_cast<JsBuffer *>(buffer);
    D_5938c40->fileSystem->read(file, made->memory(), header.size);
    if (!whole)
        static_cast<u16 *>(made->memory())[desc.ByteWidth / 2 - 1] = 0;
    data->buffer = buffer;
}

/* derived names: the file "<data directory>/<name>.<extension>" loaded
 * into the data when it holds nothing, with the thread's heap the table's
 * fourth unless it is the third: a file headed "CDAT" whose flags make a
 * buffer has its bytes read into a buffer made with them (an index
 * buffer's bytes rounded up to 4, the last short cleared when they were
 * not); any other's bytes read into the data's block. */
// NONMATCHING: 77/184, 788/789 bytes single-unit (4 compiles; the thread heap's TLS reads are the
// module's initial-exec form): the frame (makeBuffer's locals first), the header's stores, the arms and the
// size's 64-bit join are the base's; residual: the header's flags join the arms as the 64-bit word read
// with the magic and are shifted after (`shr rdx, 0x20`), the base shifts in each arm (0xd44c78) and
// extracts the description's fields with bextr from the 32-bit flags
void FUN_00d44b30(const char *name, const char *extension,
                  FileData00d44b30 *data) /* derived name */
{
    if (data->count != 0)
        return;
    Owner05943280 *saved = D_16dc090;
    if (!saved) {
        saved = D_5943280[0];
        D_16dc090 = saved;
    }
    if (saved->index != 2)
        D_16dc090 = D_5943280[3];
    FileSystem00d44b30 *fileSystem = D_5938c40->fileSystem;
    String01331840 path;
    FUN_01331840(&path, "%s/%s.%s", D_17ac870[D_5938c40->unknownE8->directory.index].string0, name,
                 extension);
    if (fileSystem->exists(path.text)) {
        void *file = fileSystem->open(path.text, 0);
        DataHeader00d44b30 header;
        fileSystem->read(file, &header, sizeof(header));
        unsigned size;
        if (header.magic == kDataMagic) {
            size = header.size;
        } else {
            fileSystem->seek(file, 0);
            size = fileSystem->size(file);
        }
        if (header.magic == kDataMagic && header.size && header.flags >= 0xc0000000 &&
            (header.flags & 0x3fc)) {
            makeBuffer(data, file, header);
        } else {
            FUN_00c24d20(data, size, 16);
        }
        fileSystem->read(file, data->block, size);
        fileSystem->close(file);
    }
    D_16dc090 = saved;
}
