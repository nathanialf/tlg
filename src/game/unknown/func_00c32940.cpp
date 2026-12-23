/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_block.h"
#include "tlg_game_debugprinter059386f8.h"
#include "tlg_game_dispatcher00c644d0.h"
#include "tlg_game_emitters05938c40.h"
#include "tlg_game_gui00c67ff0.h"
#include "tlg_game_links00c63970.h"
#include "tlg_game_loaders00d44e50.h"
#include "tlg_game_module00cb57e0.h"
#include "tlg_game_object00d317f0.h"
#include "tlg_game_object00d6eeb0.h"
#include "tlg_game_object016b86e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object013b9d70.h"
#include "tlg_game_object016b7c28.h"
#include "tlg_game_object016b7ea0.h"
#include "tlg_game_object016b8a10.h"
#include "tlg_game_object016b8b70.h"
#include "tlg_game_object016b8560.h"
#include "tlg_game_object016b9a08.h"
#include "tlg_game_object016ba058.h"
#include "tlg_game_object016baa48.h"
#include "tlg_game_object016bae90.h"
#include "tlg_game_object013bb780.h"
#include "tlg_game_playgo00d006b0.h"
#include "tlg_game_record05948710.h"
#include "tlg_game_shadercache.h"
#include "tlg_game_table00ca41c0.h"
#include "tlg_game_text0136fd80.h"
#include "tlg_game_trophies00cb5f90.h"
#include "tlg_game_value00c36880.h"

/* the six names of the resource manager's static list, the base's own strings */
extern const char D_15b6d8e[16];
extern const char D_15b6d9e[15];
extern const char D_15b6dad[15];
extern const char D_15b6dbc[14];
extern const char D_15b6dca[19];
extern const char D_15b6ddd[15];

extern Command05938c40 D_17ac7d0; /* derived name: the command "module" */
extern Command05938c40 D_17ac7f0; /* derived name: the command "particle" */
extern Command05938c40 D_17ac838; /* derived name: the resource manager's seven commands */

extern Type00503fb0 *D_593aa98; /* derived name: Material's type (leaf_00e10cd0.cpp) */
extern Type00503fb0 *D_593ab28; /* derived name: MaterialDefinition's type */
extern Type00503fb0 *D_593a048; /* derived name: ExtraMaterialData's type */
extern Type00503fb0 *D_59488e8; /* derived name: RenderViewport's type (leaf_00e10cd0.cpp) */

extern Name D_59396e0; /* derived name: the two names the manager's messages come under */
extern Name D_59396e4; /* derived name */

extern "C" int sprintf_s(char *s, size_t n, const char *format,
                         ...); /* NID verified as "sprintf_s" */

/* derived names: how the save's memory is asked for, 0x40 bytes cleared with
 * aligned 32-byte stores (0xc36325), as the two records of leaf_00d45b60.cpp:
 * the user, the bytes of the save (0x100000) and of its icon (0x1c800) */
struct alignas(32) SaveMemorySetup { /* derived name */
    u32 option;                      /* +0x0: 1 */
    int user;                        /* +0x4 */
    size_t size;                     /* +0x8 */
    size_t iconSize;                 /* +0x10 */
    u8 unknown18[0x28];
};

/* derived name: what the title proves itself to the network with; the
 * executable holds one for each region (never copied here) */
struct TitleSecret { /* derived name */
    u8 bytes[128];
};

extern const TitleSecret *const D_16b90e0[5]; /* derived name: by region */
extern const TitleSecret D_151e535;           /* derived name: any other region's */

extern "C" {
int sceSysmoduleLoadModule(u16 id);
int sceSaveDataSetupSaveDataMemory2(const SaveMemorySetup *setup, void *result);
int sceNpSetNpTitleId(const TitleId05938c40 *id, const TitleSecret *secret);
int sceNpTrophyCreateContext(int *context, int user, u32 label, u64 options);
int sceNpTrophyCreateHandle(int *handle);
}

/* derived names: a texture made one level of 8 by 8 pixels of a colour
 * (leaf_00d6f8a0.cpp), and one made of the words of an image
 * (leaf_00d6fa40.cpp) */
int FUN_00d6f8a0(Object00d6eeb0 *self, u32 colour, int format);
int FUN_00d6fc00(Object00d6eeb0 *self, int flags, unsigned width, unsigned height, unsigned count,
                 int format, const void *pixels);

extern Object016b8560 *D_5938c30; /* derived name: the electricity effect's settings in use */

Object016b9108 *FUN_00cffee0(); /* derived name: the task manager made (leaf_00cffee0.cpp) */

void FUN_00c521e0(Commands05938c40 *commands, const char *name,
                  Command05938c40 *command); /* derived name; not traced */

/* derived names, not written: the set-ups of a printer, of a gui, of the
 * world and of the emitters; the last two answer 0 when they fail */
void FUN_00c26120(Object059386f8 *printer);
void FUN_00c67530(Gui00c67ff0 *gui);
int FUN_00d8ba30(World05938c40 *world);
int FUN_00cc5b30(Emitters05938c40 *emitters);
int FUN_00ca7750(Table00ca41c0 *objects); /* leaf_00ca7750.cpp */

/* derived name, not written: the script's functions registered; 0 when it
 * fails */
int FUN_00c83870(Object016b89c8 *functions);

/* derived name: a command added to the game's commands unless one of its
 * name is there (as func_00cbb000.cpp's; in line at nine places here, the
 * first at 0xc32ab2) */
static inline void addCommand(const char *name, Command05938c40 *command)
{
    Object013b3a80 *game = D_5938c40;
    Command05938c40 *found = 0;
    if (!game->commands->find(name, &found))
        FUN_00c521e0(game->commands, name, command);
}

/* in line at the one place that makes one (0xc329d6 to 0xc32afd) */
inline Pool00cb5ce0::Pool00cb5ce0()
{
    mutex.create("mdulemgrMutex");
    addCommand("module", &D_17ac7d0);
}

/* in line at the one place that makes one (0xc334ae to 0xc3354f) */
inline Emitters05938c40::Emitters05938c40()
{
    addCommand("particle", &D_17ac7f0);
}

/* in line at the one place that makes one (0xc33812 to 0xc3397f) */
inline Dispatcher00c644d0::Dispatcher00c644d0()
    : routes(), blocks(0), freeRoutes(0), routesPerBlock(256), routeSize(sizeof(Route00c644d0)),
      routeCount(0)
{
    D_59396d0 = this;
    mutex.create("_events");
}

/* in line at the one place that makes one (0xc33990 to 0xc339e2) */
inline TitleId05938c40::TitleId05938c40() : text()
{
    snprintf(text, 12, "%s_00", D_5938c40->unknownf70->string10);
}

/* in line at the one place that calls it (0xc35bb6 to 0xc35cc4): the second
 * thread only when the first was made; 0 when one was not, the answer unread */
inline int Loader013b7c50::start()
{
    started = 0;
    event.create();
    semaphores[0].create();
    semaphores[1].create();
    for (int i = 0; i < 2; ++i) {
        Text0136fd80 name;
        name.format("ResLoader%d", i);
        threads[i] = D_5989c08->createThread(0x100000, FUN_00e95140, this, 478 + i, name.text);
        if (!threads[i])
            return 0;
    }
    return 1;
}

/* in line at the one place that calls it (0xc361c2 to 0xc36257) */
inline void ShaderCache::start()
{
    running = 1;
    if (!wake)
        sceKernelCreateSema(&wake, "ShaderCache::Compile", 0, 0, 0x7fffffff, 0);
    if (!done)
        sceKernelCreateSema(&done, "ShaderCache::Terminate", 0, 0, 0x7fffffff, 0);
    thread =
        D_5989c08->createThread(0x20000, CompileShader, this, 722, "ShaderCache::CompileShader");
}

/* derived name: a text's place in its file made its address; the address the
 * texts start at is worked out once, in front of the loop (0xc36636) */
static inline void relocate(const char *&text, size_t texts)
{
    text = reinterpret_cast<const char *>(reinterpret_cast<size_t>(text) + texts);
}

/* in line at the one place that calls it (0xc362ef to 0xc3647b) */
inline int Save05938c40::start()
{
    user = -1;
    if (sceUserServiceGetInitialUser(&user) < 0)
        return 0;
    SaveMemorySetup setup;
    memset(&setup, 0, sizeof(setup));
    setup.option = 1;
    setup.user = user;
    setup.size = 0x100000;
    setup.iconSize = 0x1c800;
    sceSaveDataSetupSaveDataMemory2(&setup, 0);
    FileSystem05938c40 *fileSystem = D_5938c40->fileSystem;
    void *file = fileSystem->open("data_trico/game/savetitle/savetitle.dat", 0);
    if (file) {
        const unsigned size = fileSystem->size(file);
        captions = static_cast<SaveCaptions *>(allocateBlock(size, 64));
        fileSystem->read(file, captions, size);
        fileSystem->close(file);
    }
    if (captions) {
        if (captions->tag != 0x4c445354 || captions->version != 1) /* "TSDL" */
            return 0;
        const size_t texts = reinterpret_cast<size_t>(&captions->languages[captions->count]);
        for (int i = 0; i < captions->count; ++i) {
            SaveCaption &caption = captions->languages[i];
            relocate(caption.title, texts);
            relocate(caption.subtitle, texts);
            relocate(caption.detail, texts);
        }
    }
    return 1;
}

/* in line at the one place that calls it (0xc364d4 to 0xc36784) */
inline int Trophies00cb5f90::start()
{
    if (sceSysmoduleLoadModule(0xad) < 0)
        return 0;
    int user;
    if (sceUserServiceGetInitialUser(&user) < 0)
        return 0;
    if (sceNpTrophyCreateContext(&context, user, 0, 0) < 0)
        return 0;
    if (sceNpTrophyCreateHandle(&handle) < 0)
        return 0;
    FileSystem05938c40 *fileSystem = D_5938c40->fileSystem;
    void *file = fileSystem->open("data_trico/game/trophy/trophy00.dat", 0);
    if (file) {
        const unsigned size = fileSystem->size(file);
        table180 = static_cast<TrophyTable00cb5f90 *>(allocateBlock(size, 64));
        fileSystem->read(file, table180, size);
        fileSystem->close(file);
    }
    if (table180 && table180->tag == 0x54445454 && table180->version == 1) { /* "TTDT" */
        const size_t names = reinterpret_cast<size_t>(&table180->trophies[table180->count]);
        for (int i = 0; i < table180->count; ++i)
            relocate(table180->trophies[i].name, names);
    }
    memset(&flags, 0, sizeof(flags));
    lock170 = new Mutex00bed400;
    lock170->create();
    lock170->lock();
    memset(queue4, -1, sizeof(queue4));
    lock170->unlock();
    if (!sema)
        sceKernelCreateSema(&sema, "sema", 0, 0, 0x7fffffff, 0);
    thread = D_5989c08->createThread(0x20000, FUN_00cb5e40, this, 700, "TrophyThread");
    queueing0 = true;
    return 1;
}

/* in line at the one place that calls it (0xc36785 to 0xc367c1) */
inline void PlayGo00d006b0::start()
{
    thread = D_5989c08->createThread(0x20000, update, this, 700, "PlayGoThread");
}

/* derived name: the electricity effect's default settings made and kept in
 * use; in line at the one place that calls it (0xc33a62 to 0xc33afb): its
 * name's slot is given up with it and shared (0xc33a92: [rsp+0x100]), where
 * a name of slot17's own body keeps one of its own (0xc3306b) */
static inline void useDefaultElectricity()
{
    D_5938c30 = Object016b8560::find(D_5945a38, Name("_default_electricity_effect_s", false));
    addReference(D_5938c30);
}

/* derived name: the resource manager's default objects made, the textures
 * under the names of the list; 0 when the links' object could not be made
 * (0xc34d84), as the other set-ups' answers; in line at the one place that
 * calls it (its answer tested at 0xc35889) */
static inline int makeDefaults(Member05938c40_38 *manager, const Name (&names)[6])
{
    Object00d6eeb0 *normal = static_cast<Object00d6eeb0 *>(D_5945a38->object(names[0], D_5989e80));
    FUN_00d6f8a0(normal, 0x7f000000, 0x1f);
    Object00d6eeb0 *white = static_cast<Object00d6eeb0 *>(D_5945a38->object(names[1], D_5989e80));
    FUN_00d6f8a0(white, 0xffffffff, 0x57);
    Object00d6eeb0 *black = static_cast<Object00d6eeb0 *>(D_5945a38->object(names[2], D_5989e80));
    FUN_00d6f8a0(black, 0xff000000, 0x57);
    Object00d6eeb0 *gray = static_cast<Object00d6eeb0 *>(D_5945a38->object(names[3], D_5989e80));
    FUN_00d6f8a0(gray, 0xff808080, 0x57);
    Object00d6eeb0 *nonmetal =
        static_cast<Object00d6eeb0 *>(D_5945a38->object(names[4], D_5989e80));
    FUN_00d6f8a0(nonmetal, 0xff0b0b0b, 0x57);
    Object00d6eeb0 *error = static_cast<Object00d6eeb0 *>(D_5945a38->object(names[5], D_5989e80));
    FUN_00d6f8a0(error, 0xff8080ff, 0x57);
    manager->textures.normalTexture.set(normal);
    manager->textures.whiteTexture.set(white);
    manager->textures.blackTexture.set(black);
    manager->textures.grayTexture.set(gray);
    manager->textures.nonmetalSpecular.set(nonmetal);
    manager->textures.errorTexture.set(error);

    /* the colour table that changes nothing: 64 levels of each colour, red
     * the first */
    Object00d6eeb0 *clut =
        static_cast<Object00d6eeb0 *>(D_5945a38->object(Name("_default_clut"), D_5989e80));
    const unsigned levels = 64;
    u32 *pixels = static_cast<u32 *>(allocateBlock(levels * levels * levels * sizeof(u32), 32));
    u32 *pixel = pixels;
    for (unsigned red = 0; red < levels; ++red)
        for (unsigned green = 0; green < levels; ++green)
            for (unsigned blue = 0; blue < levels; ++blue)
                *pixel++ = 0xff000000 | blue * 255 / (levels - 1) << 16 |
                           green * 255 / (levels - 1) << 8 | red * 255 / (levels - 1);
    FUN_00d6fc00(clut, 0, levels, levels, levels, 0x57, pixels);
    releaseBlock(pixels);
    manager->textures.clutTexture.set(clut);

    manager->material.set(D_5945a38->object(Name("_default_material"), D_593aa98));
    manager->colorMaterial.set(D_5945a38->object(Name("_color_material"), D_593aa98));
    static_cast<Object016b8a10 *>(manager->colorMaterial.get())->flags78 = 0;
    manager->materialDefinition.set(D_5945a38->object(Name("_default_matdef"), D_593ab28));
    static_cast<Object016b8b70 *>(manager->materialDefinition.get())->connectedToBatch = 1;
    FUN_00c99f90(static_cast<Object016b8b70 *>(manager->materialDefinition.get()));
    manager->extraMaterialData.set(D_5945a38->object(Name("_default_exmatdata"), D_593a048));
    manager->streamBuffer.set(
        static_cast<Object016baa48 *>(D_5945a38->object(Name("_null_streambuf"), D_5949608)));

    manager->links = FUN_00c63220(0x40);
    if (!manager->links)
        return 0;
    FUN_00c633b0(D_5938c40->links, D_59396e0, Name(),
                 AtomicRef0045c470<Object016bdb18>(manager->links));
    FUN_00c633b0(D_5938c40->links, D_59396e4, Name(),
                 AtomicRef0045c470<Object016bdb18>(manager->links));

    manager->textures.black3d.set(manager->texture(Name("system/textures/black_3d")));
    manager->textures.whiteCube.set(manager->texture(Name("system/textures/cubes/white_cube_128")));
    manager->textures.lightProbe.set(
        manager->texture(Name("system/textures/cubes/default_lightprobe")));
    for (int i = 0; i < 7; ++i) {
        char path[0x400];
        sprintf_s(path, sizeof(path), "system/textures/gi_dummy/sh_dummy_%02d", i);
        manager->textures.dummies.push(
            Ref00503fb0<Object016b9108>(manager->texture(Name(Name::intern(path)))));
    }
    for (int i = 0; i < 3; ++i) {
        char path[0x400];
        sprintf_s(path, sizeof(path), "system/textures/gi_dummy/index_dummy_%d", i);
        manager->textures.dummies.push(
            Ref00503fb0<Object016b9108>(manager->texture(Name(Name::intern(path)))));
    }
    return 1;
}

/* FUN_00c32940, slot 17 of the base's vtable (0x16c8128): the game's set-up
 * (0x3f3a bytes): its parts made one after another under the third heap,
 * then each set up; 0 at the first failure. The derived class's own slot 17
 * (FUN_00cff180) calls it and tests its answer at 0xcff6dd. */
// NONMATCHING: the whole text stands (16,214 bytes of 16,186; round 2282E) and the frame from [rsp+0x48] up is the
// base's. Left are registers and the spills under 0x48, which follow the second dummies' loop (0xc35689: the counter in
// r13d there, in ebx here); the tests of two answers that are always 1 (0xc35d09, 0xc35d33: folded by the link here);
// the scope's heap read behind the owner (0xc3299f)
int Object00c324b0::slot17()
{
    ThreadHeapScope05943280 scope(D_5943280[2].get());
    if (!modules)
        modules = new Pool00cb5ce0;
    unknown38 = new Member05938c40_38;
    printers[0] = new Object059386f8;
    printers[1] = new Object059386f8;
    guis[0] = new Gui00c67ff0;
    guis[1] = new Gui00c67ff0;
    pads[0] = new Object016b86e0(unknownf70->unknown2c, 0);
    pads[1] = new Object016b86e0(unknownf70->unknown2c, 1);
    world.set(World05938c40::find(D_5945a38, Name("_world")));
    unknowna8 = new Object00d317f0;
    functions = new Object016b89c8;
    emitters = new Emitters05938c40;
    objects = new Table00ca41c0;
    tasks = static_cast<Object016c8208 *>(FUN_00cffee0());
    unknownb8 = new Object016b7c28;
    snoopers = new Object016b9a08;
    snoopers->create();
    holderc0 = new Object00d1da30;
    unknownc8 = new Object05938c40_c8;
    links = new Dispatcher00c644d0;
    unknownf50 = new Save05938c40;
    unknownf60 = new TitleId05938c40;
    trophies = new Trophies00cb5f90;
    unknowne0 = new Object05938c40_e0;
    useDefaultElectricity();
    if (!tasks->slot5(0x1000))
        return 0;
    /* the resource manager set up, read once (0xc33b1b): the loaders and the
     * commands registered */
    Member05938c40_38 *resources = unknown38;
    FUN_00d43e50(resources, "json", 1, FUN_00d44e50);
    FUN_00d43e50(resources, "bod", 4, FUN_00d45610);
    FUN_00d43e50(resources, "gnf", 2, FUN_00d457d0);
    addCommand("load", &D_17ac838);
    addCommand("loadres", &D_17ac838);
    addCommand("save", &D_17ac838);
    addCommand("saveres", &D_17ac838);
    addCommand("saveresforce", &D_17ac838);
    addCommand("resmgr", &D_17ac838);
    addCommand("async", &D_17ac838);
    /* its six default textures by name (0xc33d91; guard 0x5948a20); the
     * list's compiler-written destructor is FUN_00d459f0 (registered at
     * 0xc33eb9), which releases the names from the last to the first */
    static const Name D_5948a30[] = {Name(D_15b6d8e), Name(D_15b6d9e), Name(D_15b6dad),
                                     Name(D_15b6dbc), Name(D_15b6dca), Name(D_15b6ddd)};
    if (!makeDefaults(resources, D_5948a30))
        return 0;

    Object016b9108 *background =
        D_5938c40->unknown38->texture(Name("system/textures/ui/viewport_bg"));
    const int width = unknowne8->width;
    const int height = unknowne8->height;
    FUN_00c36880(this, Name("vp_main"), 0, width, height, 0xff202020,
                 AtomicRef0045c470<Object016b9108>(background));
    FUN_00c26120(printers[0]);
    FUN_00c26120(printers[1]);
    FUN_00c67530(guis[0]);
    FUN_00c67530(guis[1]);
    if (!queue->slot2())
        return 0;
    /* read again behind the queue's set-up, once (0xc35b0f) */
    Member05938c40_38 *manager = unknown38;
    manager->loader = new Loader013b7c50;
    manager->loader->start();
    if (!FUN_00d8ba30(world.get()))
        return 0;
    if (unknown110.get() && !unknown110->slot5())
        return 0;
    if (!unknowna8->FUN_00d37b20())
        return 0;
    if (!FUN_00cc5b30(emitters))
        return 0;
    if (!FUN_00ca7750(objects))
        return 0;
    if (!sound->FUN_00d5fad0()) {
        delete sound;
        sound = new Object016ba8e0;
        if (!sound->FUN_00d5fad0())
            return 0;
    }
    if (!unknownb8->create())
        return 0;
    views[0] = new Object00d25a10;
    views[1] = new Object00d25a10;
    if (D_5835fb0) {
        const unsigned recordsPerFrame = 0x2000;
        D_5948758 = 0;
        for (Records05948710 *records = D_5948710; records != D_5948710 + 3; ++records) {
            records->makeRoom(recordsPerFrame);
            for (unsigned j = 0; j < recordsPerFrame; ++j)
                records->pushOwned(new Record05948710);
        }
        D_58b6240->start();
    }
    current = 0;
    unknown8c = 0;
    if (!FUN_00d273a0(views[0], 0x400000))
        return 0;
    if (!FUN_00d273a0(views[1], 0x400000))
        return 0;
    if (!FUN_00c83870(functions))
        return 0;
    if (!game->FUN_00c18d40())
        return 0;
    if (!queue->slot3())
        return 0;
    if (unknown110.get() && !unknown110->slot6())
        return 0;
    tasks->slot6();
    if (!unknownf50->start())
        return 0;
    const size_t region = D_5938c40->unknownf70->region;
    if (sceNpSetNpTitleId(unknownf60, region < 5 ? D_16b90e0[region] : &D_151e535) < 0)
        return 0;
    if (!trophies->start())
        return 0;
    chunks->start();
    unknown1cc = (unknowne8->flags6c & 0x10) || unknownf70->unknown28 == 1;
    if (!slot21())
        return 0;
    if (unknown1cc)
        unknown200 = 1;
    return 1;
}

/* derived name: set up with the mode, the sizes, the int and the reference,
 * then kept in the owner's next slot and returned; in the module the link
 * knows FUN_00d42e00 only reads the reference, so the copy's pointer is not
 * read again after it. In this file as slot17's call shows (0xc359ff): the
 * release behind it reads the count at the address formed for the raise
 * (`lea rbx, [r12+8]` at 0xc359d3, `cmp [rbx]` at 0xc35a0d), where a caller
 * that only sees the declaration reads it at the object (FUN_00d37b20) */
Value00c36880 *FUN_00c36880(Object00c324b0 *owner, const Name &name, int mode, int width,
                            int height, int unknown54, AtomicRef0045c470<Object016b9108> reference)
{
    Value00c36880 *value =
        static_cast<Value00c36880 *>(FUN_00cbc5a0(D_5945a38, D_59488e8, name, 0));
    FUN_00d42e00(value, mode, width, height, unknown54, reference);
    owner->viewports[owner->viewportCount++].set(value);
    return value;
}
