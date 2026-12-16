cmake_minimum_required(VERSION 4.4)
project(bootmgr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

add_executable(bootmgr main.cpp
        privilege/privilege.cpp
        shared.h
        boot_set/boot_fm.cpp
        privilege/privilege.h
        boot_set/boot_set.h
        boot_set/boot_adv.cpp
        boot_set/boot_select.cpp
        boot_set/boot_sec.cpp
        adv_editor/adv_editor.h
        adv_editor/adv_bcd.cpp
        adv_editor/adv_uefi.cpp
        core/boot_list.cpp
        core/boot_list.h
        core/toolkits.cpp
        core/toolkits.h
)

set_target_properties(bootmgr PROPERTIES VS_GLOBAL_GenerateManifest OFF)
target_link_options(bootmgr PRIVATE "/MANIFEST:NO")
add_custom_command(TARGET bootmgr POST_BUILD
        COMMAND "${CMAKE_MT}"
        -manifest "${CMAKE_CURRENT_SOURCE_DIR}/app.manifest.xml"
        "-outputresource:$<TARGET_FILE:bootmgr>;#1"
        COMMENT "Embedding application manifest"
        VERBATIM
)