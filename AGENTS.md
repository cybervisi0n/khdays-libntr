Your task is to continue uncommenting files in src/engine/meson.build and get these files to compile. Work on one file at a time and write the completed file name in BUILT_FILES.md. Disregard linker errors for now, the goal is to just get everything compiling in src/engine

When modifying the files, if you see extern declarations starting with any of the following:
 * OS_
 * FX_
 * MTX_
 * GX_
 * G3_
 * MI_
 * PXI_
 * CARD_
 * FS_
 * VEC_
 
These are SDK functions, include the relevant header from libntr and remove the extern declaration. If you can't find the function in libntr leave a note about it and make a stub in src/engine/stubs.c. Put declaration in include/stubs.h and include "stubs.h" in the target file.

If an extern declaration starts with NNS_ this is a function in libntrsystem, include the relevant header from libntrsystem and remove the extern declaration.

Compile using ./drun.sh meson compile -C build_linux

