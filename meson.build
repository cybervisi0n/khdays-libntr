project('khdays', ['c', 'cpp'],
    version: '1.0',
    default_options: ['c_std=gnu17'],
)

fs = import('fs')
build_target = get_option('build_target')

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
# Resolve SDK entry points and aliases for labels inside shared data.
khdays_link_args += [
    '-Wl,--undefined=FX_SinCosTable_',
    '-Wl,--undefined=NNS_G3dGlbFlushP',
    '-Wl,--defsym=NNS_G3dGlbFlush=NNS_G3dGlbFlushP',
    '-Wl,--undefined=NNSi_G3dAnmBlendJnt',
    '-Wl,--defsym=func_02015df0=NNSi_G3dAnmBlendJnt',
    '-Wl,--defsym=Obj_SetField14_2=Obj_SetField14',
    '-Wl,--defsym=StackAlloc_FreeIfSetB=StackAlloc_FreeIfSet',
    '-Wl,--defsym=data_0204be08_params=data_0204be08',
    '-Wl,--defsym=data_0204be0a=data_0204be08+2',
    '-Wl,--defsym=data_0204c215=data_0204c214+1',
    '-Wl,--defsym=data_ov024_02093b20=data_ov024_02093a48+0xd8',
    '-Wl,--defsym=data_ov024_0209ba48=data_ov024_02093a48+0x8000',
    '-Wl,--defsym=GetResourceSubBlock_CHAR=NNS_G2dGetUnpackedCharacterData',
    '-Wl,--defsym=GetResourceSubBlock_CHAR2=NNS_G2dGetUnpackedCharacterData',
    '-Wl,--undefined=NNS_G2dGetUnpackedCharacterData',
    '-Wl,--defsym=gSceneCtl=data_0204bda4+4',
    '-Wl,--defsym=data_0203d210=FX_SinCosTable_',
    '-Wl,--defsym=data_0203da10=FX_SinCosTable_+0x800',
    '-Wl,--defsym=data_0203e110=FX_SinCosTable_+0xf00',
    '-Wl,--defsym=data_0203e210=FX_SinCosTable_+0x1000',
    '-Wl,--defsym=data_02040210=FX_SinCosTable_+0x3000',
]

# Overlay 105 uses its own names for the corresponding wireless SDK entry points.
foreach wm_symbol : [
    'WM_Disconnect',
    'WM_End',
    'WM_EndMP',
    'WM_EndParent',
    'WM_EndScan',
    'WM_GetAllowedChannel',
    'WM_GetDispersionBeaconPeriod',
    'WM_GetDispersionScanPeriod',
    'WM_GetLinkLevel',
    'WM_GetNextTgid',
    'WM_MeasureChannel',
    'WM_Reset',
    'WM_SetEntry',
    'WM_SetMPDataToPortEx',
    'WM_SetParentParameter',
    'WM_SetPortCallback',
    'WM_SetWEPKey',
    'WM_StartConnectEx',
    'WM_StartMP',
    'WM_StartParent',
    'WM_StartScan',
    'WMi_CheckInitialized',
    'WMi_CheckStateEx',
    'WMi_GetSystemWork',
    'WMi_InitializeEx',
]
    khdays_link_args += [
        '-Wl,--undefined=' + wm_symbol,
        '-Wl,--defsym=Ov105_' + wm_symbol + '=' + wm_symbol,
    ]
endforeach

if(build_target == 'arm')
    khdays_link_args += [
        'spec/main.lcf'
    ]
endif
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
