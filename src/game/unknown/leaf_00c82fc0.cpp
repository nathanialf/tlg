/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_libc.h"

/* The application content imports, reached through their PLT stubs (names
 * verified from their NIDs, tools/nid_names.py); the parameter blocks are
 * as large as the zeroing in FUN_00c82fc0 shows. */
struct SceAppContentInitParam {
    u8 reserved[0x20];
};

struct SceAppContentBootParam {
    u8 reserved[0x28];
};

extern "C" {
int sceSysmoduleLoadModule(u16 id);
int sceAppContentInitialize(const SceAppContentInitParam *initParam,
                            SceAppContentBootParam *bootParam);
int sceAppContentAppParamGetInt(u32 paramId, s32 *value);
int sceSystemServiceParamGetInt(s32 paramId, s32 *value);
}

/* the region letter of each SKU, the names of the languages and of the
 * SKUs (generated tables) */
extern const char D_151e4f4[15];
extern const char *const D_16b8890[24];
extern const char *const D_16b8950[14];

/* derived names: the application's SKU and language as the content
 * parameters give them, built by FUN_00c4fdb0 into a new 0x30-byte object:
 * the SKU flag (application parameter 1), the language the game runs in
 * (the system language where the SKU allows it, else the SKU's own; fixed
 * set when the SKU's own was taken), the names of both, and the title code
 * printed from the SKU's letter and application parameter 2; application
 * parameter 3 kept as read. */
struct AppParams00c82fc0 { /* derived name */
    AppParams00c82fc0();

    int sku;                  /* +0x0 */
    int language;             /* +0x4 */
    const char *languageName; /* +0x8 */
    const char *skuName;      /* +0x10 */
    char titleCode[16];       /* +0x18 */
    int userParam;            /* +0x28 */
    int languageFixed;        /* +0x2c */
};

// NONMATCHING: 60/122, 514 bytes against 504: the snprintf arguments' schedule (the base computes the
// number's two parts and the format's address before the region letter's load) and the language switch's
// layout (the base keeps one `languageFixed = 0` block for the four US and EU paths, the found paths
// apart, and the SKU 4 and fallback blocks before the join; here the found paths are one block and
// those blocks follow the return).
AppParams00c82fc0::AppParams00c82fc0()
{
    int system;
    int skuFlag;
    int number;
    memset(titleCode, 0, sizeof(titleCode));
    userParam = 0;
    sceSysmoduleLoadModule(0xb4);
    SceAppContentInitParam initParam;
    SceAppContentBootParam bootParam;
    memset(&initParam, 0, sizeof(initParam));
    memset(&bootParam, 0, sizeof(bootParam));
    sceAppContentInitialize(&initParam, &bootParam);
    sceAppContentAppParamGetInt(1, &skuFlag);
    sceAppContentAppParamGetInt(2, &number);
    sceAppContentAppParamGetInt(3, &userParam);
    sku = skuFlag;
    const int year = number / 10000;
    snprintf(titleCode, sizeof(titleCode) - 1, "%c20%d-%04d0", D_151e4f4[sku], year,
             number - year * 10000);
    sceSystemServiceParamGetInt(1, &system);
    switch (sku) {
    case 0:
        language = 0;
        languageFixed = 1;
        break;
    case 1:
        switch (system) {
        case 1:
        case 17:
        case 20:
        case 22:
            language = system;
            break;
        default:
            language = 1;
            break;
        }
        languageFixed = 0;
        break;
    case 2:
        switch (system) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 18:
        case 19:
        case 21:
            language = system;
            break;
        default:
            language = 18;
            break;
        }
        languageFixed = 0;
        break;
    case 3:
        language = system == 9 || system == 10 ? system : 23;
        languageFixed = 1;
        break;
    case 4:
        language = 11;
        languageFixed = 1;
        break;
    default:
        language = system;
        languageFixed = 1;
        break;
    }
    languageName = D_16b8890[language];
    skuName = D_16b8950[sku];
}
