/* The DS table at 0x0204185c contains the nine default filesystem handlers.
 * libntr exposes the dispatch table and keeps the individual handlers private.
 */
#include <nitro.h>

typedef FSResult (*FsCommandHandler)(FSFile *);

extern const FsCommandHandler fsi_default_command[];

#define FS_COMMAND_WRAPPER(name, command) \
    static FSResult name(FSFile *file) { return fsi_default_command[command](file); }

FS_COMMAND_WRAPPER(ReadFile, FS_COMMAND_READFILE)
FS_COMMAND_WRAPPER(WriteFile, FS_COMMAND_WRITEFILE)
FS_COMMAND_WRAPPER(SeekDir, FS_COMMAND_SEEKDIR)
FS_COMMAND_WRAPPER(ReadDir, FS_COMMAND_READDIR)
FS_COMMAND_WRAPPER(FindPath, FS_COMMAND_FINDPATH)
FS_COMMAND_WRAPPER(GetPath, FS_COMMAND_GETPATH)
FS_COMMAND_WRAPPER(OpenFileFast, FS_COMMAND_OPENFILEFAST)
FS_COMMAND_WRAPPER(OpenFileDirect, FS_COMMAND_OPENFILEDIRECT)
FS_COMMAND_WRAPPER(CloseFile, FS_COMMAND_CLOSEFILE)

#undef FS_COMMAND_WRAPPER

const FsCommandHandler data_0204185c[] = {
    ReadFile, WriteFile, SeekDir, ReadDir, FindPath, GetPath,
    OpenFileFast, OpenFileDirect, CloseFile,
};
