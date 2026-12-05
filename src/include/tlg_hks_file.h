/* src/include/tlg_hks_file.h: the script VM's files as its io library and
 * its heap writer use them: the handle, its box and the opening of a file
 * under the host's root (FUN_00dd2650, FUN_00de8760). derived names
 * throughout. */
#ifndef TLG_HKS_FILE_H
#define TLG_HKS_FILE_H

#include "tlg_hks.h"
#include "tlg_libc.h"
#include "tlg_types.h"

/* derived names: snprintf as the VM's library has it (leaf_00d95b60.cpp;
 * the size its callers pass is not used) and the VM's default allocation
 * function (leaf_00d95b00.cpp) */
int FUN_00d95b60(char *buffer, size_t size, const char *format, ...);
void *FUN_00d95b00(void *, void *block, size_t oldSize, size_t newSize);

/* derived names: the script's file handle (as leaf_00de9a00.cpp names it):
 * the stream and the allocation function, with its user data, that made the
 * 0x18-byte handle (called with the handle, its size and 0 to free it); and
 * the userdata of a file, its handle and its kind (0 a file io.open made, 2
 * a standard stream) */
struct FileHandle00de9a50 /* derived name */
{
    FILE *file;                                                              /* +0x0 */
    void *(*allocate)(void *user, void *block, size_t size, size_t newSize); /* +0x8 */
    void *user;                                                              /* +0x10 */
};

struct FileBox00de9a00 /* derived name */
{
    FileHandle00de9a50 *handle; /* +0x0 */
    int kind;                   /* +0x8 */
};

/* derived name: a script file opened: a relative name taken under
 * "/hostapp/" (its separators written in place), the stream kept in a
 * handle made through the allocation function given (the VM's default
 * without one); null when the file does not open. Inlined into its callers
 * (FUN_00dd2650, FUN_00de8760); no copy of it is in the executable */
inline FileHandle00de9a50 *openFile(void *(*allocate)(void *, void *, size_t, size_t), void *user,
                                    const char *name, const char *mode)
{
    char path[1024];
    const char *file = name;
    if (*name != '/') {
        FUN_00d95b60(path, sizeof(path), "/hostapp/%s", name);
        char *p = path;
        if (*p) {
            do {
                if (*p == '/')
                    *p = '/';
            } while (*++p);
        }
        file = path;
    }
    FILE *stream = fopen(file, mode);
    if (!stream)
        return 0;
    if (!allocate)
        allocate = FUN_00d95b00;
    FileHandle00de9a50 *handle =
        static_cast<FileHandle00de9a50 *>(allocate(user, 0, 0, sizeof(FileHandle00de9a50)));
    if (handle) {
        handle->allocate = allocate;
        handle->user = user;
    }
    handle->file = stream;
    return handle;
}

#endif
