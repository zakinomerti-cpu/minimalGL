cmake_minimum_required(VERSION 4.3)
project(minimalGL C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(minimalGL
        main.c
        core/memallocate/memallocate.h
        core/memallocate/memallocate.c
        core/pVoidArray/pVoidArray.c
        core/pVoidArray/pVoidArray.h
        core/litecomponent/litecomp.h
        core/pVoidArray/arrtest.c
        core/hashArray/hashArray.h
)

target_compile_definitions(minimalGL PRIVATE
        $<$<CONFIG:Debug>:__DEBUG__>
        $<$<CONFIG:Release>:__RELEASE__>
)