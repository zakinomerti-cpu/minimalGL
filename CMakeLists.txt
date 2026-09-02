cmake_minimum_required(VERSION 4.3)
project(minimalGL C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(minimalGL
        main.c
        core/pVoidArray/pVoidArray.c
        core/pVoidArray/pVoidArray.h
        core/memallocate/memallocate.c
        core/win32/mystdlib.c
        core/renderer/mesh/vertex.c
        core/renderer/mesh/mesh.c
        core/litecomponent/litecomp.h
        core/renderer/shader.c
        #core/pVoidArray/arrtest.c
        core/hashArray/hashArray.h
        core/window/window.c
)

target_link_libraries(minimalGL PRIVATE gdi32 opengl32)

target_compile_definitions(minimalGL PRIVATE
        $<$<CONFIG:Debug>:__DEBUG__>
        $<$<CONFIG:Release>:__RELEASE__>
)

target_compile_options(minimalGL PRIVATE
        -fno-stack-protector
        -fno-asynchronous-unwind-tables
        -fno-unwind-tables
        -fno-ident
        -ffunction-sections
        -fdata-sections

        -Wall
        -Wextra
        -Wpedantic
)

target_link_options(minimalGL PRIVATE
        -nostdlib
        "LINKER:--entry=app_entry"
        "LINKER:--subsystem,windows"
)

target_link_libraries(minimalGL PRIVATE
        kernel32
        user32
        gdi32
        opengl32
)