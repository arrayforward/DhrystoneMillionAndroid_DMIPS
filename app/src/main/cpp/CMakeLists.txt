cmake_minimum_required(VERSION 3.22.1)

project("dhrystone_benchmark")

add_library(dhrystone_benchmark SHARED
    dhry_1.c
    dhry_jni.c
)

target_include_directories(dhrystone_benchmark PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(${ANDROID_ABI} STREQUAL "armeabi-v7a")
    target_compile_options(dhrystone_benchmark PRIVATE
        -mfpu=neon
        -mfloat-abi=softfp
        -ftree-vectorize
    )
elseif(${ANDROID_ABI} STREQUAL "arm64-v8a")
    target_compile_options(dhrystone_benchmark PRIVATE
        -ftree-vectorize
    )
endif()

target_link_libraries(dhrystone_benchmark
    android
    log
)
