/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <new>

#include "tlg_game_creation.h"
#include "tlg_game_object016bac50.h"
#include "tlg_libc.h"

/* derived name: the type of Object016bac50 (FurBuffer) */
extern Type00503fb0 *D_598a588;

/* derived name: the name of the last fur buffer made, with "_99" after it
 * (leaf_00d85980.cpp makes the next object's name of it) */
extern char D_593a310[];

/* derived name: the creator of Object016bac50 (FurBuffer), of FUN_002188b0's signature (the
 * first argument is not used): the object's 0x4a0 bytes are allocated, the creation lock taken,
 * the type left for Object016b9108's constructor and the object constructed in place by its own
 * constructor, out of line (0xd81800) */
Object016b9108 *FUN_00d7f450(void *, const Name &name)
{
    void *memory = operator new(sizeof(Object016bac50));
    D_59458a4.lock();
    D_59458a8 = D_598a588;
    return new (memory) Object016bac50(name);
}

/* "FurBuffer"'s constructor (0xd81800): the shaders' constants cleared, then
 * the path its fur is saved under: the buffer's name with "_99" after it, its
 * "/assets/" made "/objects/" and "/savegame/" put before the file's own
 * name */
Object016bac50::Object016bac50(const Name &name) : Object016d15b0(name), bufferFlags(0)
{
    memset(&constants, 0, sizeof(constants));
    memset(&colors, 0, sizeof(colors));
    constants.unknownf0 = constants.unknownf4 = 0xf0ef0e;
    colors.unknown0.set(0.13f, 0.08f, 0.01f, 1.0f);
    colors.unknown20.set(0.4f, 0.0f, 0.0f, 1.0f);

    char text[0x400];
    char path[0x400];
    writeTwoDigits(text, 99);
    strcpy(D_593a310, this->name.string());
    strcat(D_593a310, "_");
    strcat(D_593a310, text);
    strcpy(path, D_593a310);
    if (char *assets = strstr(path, "/assets/")) {
        strcpy(text, assets + strlen("/assets/"));
        strcpy(assets, "/objects/");
        strcat(assets, text);
    }
    char *file = path;
    while (char *slash = strchr(file, '/'))
        file = slash + 1;
    strcpy(file, "/savegame/");
    const char *base = D_593a310;
    while (const char *slash = strchr(base, '/'))
        base = slash + 1;
    strcat(file, base);
    savePath = Name(Name::intern(path));
    unknown460[0] = unknown460[1] = 0;
    unknown468 = 0;
}
