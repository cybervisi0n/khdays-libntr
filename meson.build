project('khdays', ['c', 'cpp'],
    version: '1.0',
    default_options: ['c_std=gnu17'],
)

fs = import('fs')
build_target = get_option('build_target')

if build_target == 'arm' and (not meson.is_cross_build() or host_machine.cpu_family() != 'arm')
    error('Configure the Nintendo DS cross build with ./setup_build.sh arm.')
endif

############################################################
###                    INCLUDE PATHS                     ###
############################################################
khdays_includes = include_directories('include')

############################################################
###                     DEPENDENCIES                     ###
############################################################
libntr_prj = subproject('libntr',
    default_options: [
        'card_game_code=YKGP',
        'card_maker_code=GD'
    ])
libntr_dep = dependency('NitroSDK')
libntrsystem_dep = dependency('NitroSystem')
libntrwifi_dep = dependency('NitroWiFi')
libntrdwc_dep = dependency('NitroDWC')

khdays_deps = [
    libntr_dep,
    libntrsystem_dep,
    libntrwifi_dep,
    libntrdwc_dep
]

link_alias_file = files('meson/link_aliases.txt')
link_aliases = fs.read(link_alias_file[0]).strip().split('\n')
force_link_symbols = [
    'FX_SinCosTable_',
    'NNS_G3dGlbFlushP',
    'NNSi_G3dAnmBlendJnt',
    'NNS_G2dGetUnpackedCharacterData',
]
foreach alias : link_aliases
    if alias.startswith('Ov105_')
        force_link_symbols += alias.split('=')[1]
    endif
endforeach

if build_target == 'arm'
    subdir('src')

    arm_headers = []
    foreach sdk_dep : khdays_deps
        arm_headers += sdk_dep.partial_dependency(compile_args: true, includes: true, sources: true)
    endforeach

    arm9_objects = static_library('khdays_arm9',
        sources: khdays_srcs,
        c_args: ['-flag', 'force_active'],
        cpp_args: ['-flag', 'force_active'],
        include_directories: khdays_includes,
        dependencies: arm_headers,
        pic: false,
        build_by_default: false,
    )
    arm9_sdk_lcf = custom_target('arm9_sdk_lcf',
        input: files('meson/arm9.lsf') + libntr_prj.get_variable('main_lcf_template'),
        output: 'arm9-sdk.lcf',
        command: [find_program('makelcf', native: true), '@INPUT@', '@OUTPUT@'],
    )
    arm9_lcf = custom_target('arm9_lcf',
        input: link_alias_file + [arm9_sdk_lcf],
        output: 'arm9.lcf',
        command: [
            find_program('awk', native: true),
            '-v', 'force_symbols=' + ' '.join(force_link_symbols),
            'FNR == NR { aliases = aliases "    " $0 ";" ORS; next } ' +
            '/^[[:space:]]+SVC_SoftReset[[:space:]]*$/ { ' +
            'count = split(force_symbols, symbols); ' +
            'for (i = 1; i <= count; ++i) print "    " symbols[i] "," } ' +
            '/SDK_SYS_STACKSIZE_SIGN =/ { printf "%s", aliases } ' +
            '{ sub(/libsyscall[.]a/, "libsubpsyscall_arm7.a"); print }',
            '@INPUT@',
        ],
        capture: true,
    )
    arm9_sdk = 'tools/metroskrew/lib/metroskrew/sdk/ds/2.0/sp2p3'
    arm9_runtime = files(
        arm9_sdk / 'Runtime/Runtime_ARM/Runtime_NITRO/Lib/NITRO_Runtime_Ai_LE.a',
        arm9_sdk / 'msl/MSL_C/MSL_ARM/Lib/MSL_C_NITRO_Ai_LE.a',
        arm9_sdk / 'msl/MSL_C++/MSL_ARM/Lib/MSL_CPP_NITRO_Ai_LE.a',
        arm9_sdk / 'Mathlib/lib/FP_fullI_v5t_LE.a',
    )
    arm9_runtime_args = []
    foreach runtime_lib : arm9_runtime
        arm9_runtime_args += runtime_lib.full_path()
    endforeach
    arm_assembler = find_program('arm-none-eabi-as', native: true)
    arm9_payloads = []
    foreach name : ['mobiclip_deblock', 'mobiclip_fastaudio', 'mobiclip_payload']
        arm9_payloads += custom_target('arm9-' + name,
            input: 'src/overlays/system/ov024_mobiclip/data' / (name + '.s'),
            output: 'arm9-' + name + '.o',
            command: [arm_assembler, '-mcpu=arm946e-s', '-meabi=gnu', '-o', '@OUTPUT@', '@INPUT@'],
        )
    endforeach
    arm9_game_objects = arm9_objects.extract_all_objects(recursive: false)
    custom_target('arm9-match-objects',
        input: [arm9_game_objects] + arm9_payloads,
        output: 'arm9-match-objects.stamp',
        command: [find_program('touch', native: true), '@OUTPUT@'],
    )
    executable('arm9',
        sources: files('src/engine/stubs.c', 'src/engine/link_compat.c', 'src/engine/link_data.c') + arm9_payloads,
        c_args: ['-flag', 'force_active'],
        objects: arm9_game_objects,
        include_directories: khdays_includes,
        dependencies: khdays_deps,
        link_with: libntr_prj.get_variable('libsubpsyscall_arm7'),
        link_args: [
            '-proc', 'arm946e', '-nopic', '-nopid', '-interworking',
            '-m', '_start', '-deadstrip', '-nostdlib', '-maxerrors', '0',
            arm9_lcf.full_path(),
            arm9_runtime_args,
        ],
        link_depends: [arm9_lcf, arm9_runtime],
        name_suffix: 'elf',
    )
    subdir_done()
endif

if(build_target == 'win64')
    ws2_32_lib = meson.get_compiler('c').find_library('ws2_32')
    ws2_32_dep = declare_dependency(dependencies: [ws2_32_lib])
    khdays_deps += ws2_32_dep
endif

if(build_target == 'prospero')
    subdir('prospero')
endif

############################################################
###                      LINK ARGS                       ###
############################################################
khdays_link_args = []
khdays_libs = []
# Resolve SDK entry points and labels inside shared data.
foreach symbol : force_link_symbols
    khdays_link_args += '-Wl,--undefined=' + symbol
endforeach
foreach alias : link_aliases
    khdays_link_args += '-Wl,--defsym=' + alias
endforeach

if(build_target == 'prospero')
khdays_link_args += [
    '-nostartfiles',
    '-T' + meson.global_source_root() + '/' + 'prospero/ps5-elf.ld',
    '-e',
    '_start',
    '-Wl,--version-script=' + meson.global_source_root() + '/' + 'prospero/ps5-app-symbols.map',
    '-pthread'
]

khdays_libs += prospero_crt_lib
endif

############################################################
###                     ARM9 BINARY                      ###
############################################################
subdir('src')

main_exe = executable('main',
    sources: khdays_srcs,
    include_directories: khdays_includes,
    dependencies: khdays_deps,
    link_args: khdays_link_args,
    link_with: khdays_libs,
    native: (build_target == 'linux' or build_target == 'win64')
)

if(build_target == 'prospero')
############################################################
###                  PROSPERO AUTHORING                  ###
############################################################
eboot_elf = custom_target(
    'eboot.elf',
    output: 'eboot.elf',
    depends: [
        main_exe, 
        sce_agc_lib, 
        sce_agc_driver_lib
    ],
    command: [
        ps5_native_tool_exe,
        'link',
        '--in',
        main_exe,
        '--out',
        '@OUTPUT@',
        '--stub-dir',
        meson.global_source_root() + '/prospero-deps/ps5-payload-sdk/target/lib',
        '--stub',
        sce_agc_lib,
        '--stub',
        sce_agc_driver_lib,
        '--module-sdk',
        '0x02000009',
        '--companion_sdk',
        '0x08050001',
        '--file-name',
        'eboot.elf'
    ]
)

# Sign eboot.elf to eboot.bin
eboot_bin = custom_target(
    'eboot.bin',
    output: 'eboot.bin',
    depends: [eboot_elf],
    command: [ ps5_native_tool_exe, 
               'self',
               '--sign',
               '--in',
               eboot_elf,
               '--out',
               '@OUTPUT@' ]
)

# Generate libc.prx stub (required by PS5 loader)
libc_prx = custom_target(
    'libc.prx',
    output: 'libc.prx',
    depends: [libc_elf],
    command: [ ps5_native_tool_exe, 
               'self',
               '--sign',
               '--in',
               libc_elf,
               '--out',
               '@OUTPUT@' ]
)

# Build the app folder
build_app_folder_sh = files('scripts/build_ps5_folder.sh')
sce_sys_source = meson.project_source_root() + '/prospero/sce_sys'
app_folder = custom_target(
    'PPSA94600',
    output: 'PPSA94600',
    build_by_default: true,
    depends: [libc_prx, eboot_bin],
    command: [
        build_app_folder_sh,
        meson.project_source_root(),
        eboot_bin,
        libc_prx,
        sce_sys_source,
        '@OUTPUT@'
    ]
)
endif # build_target == 'prospero'
