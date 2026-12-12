# repro: maths functions with the same bits on every platform (README.md).
# Builds alone, or inside another project with add_subdirectory.
cmake_minimum_required(VERSION 3.13)
project(repro LANGUAGES C)

# e_rem_pio2.c is not here: s_sin.c, s_cos.c and s_tan.c include it.
set(REPRO_SRC
    repro_math.c
    fdlibm/e_acos.c fdlibm/e_asin.c fdlibm/e_atan2.c fdlibm/e_exp.c fdlibm/e_log.c fdlibm/e_pow.c
    fdlibm/k_cos.c fdlibm/k_rem_pio2.c fdlibm/k_sin.c fdlibm/k_tan.c
    fdlibm/s_atan.c fdlibm/s_cos.c fdlibm/s_sin.c fdlibm/s_tan.c)

# repro_obj is for a project that puts the objects into its own library.
add_library(repro_obj OBJECT ${REPRO_SRC})
set_property(TARGET repro_obj PROPERTY POSITION_INDEPENDENT_CODE ON)
set_property(TARGET repro_obj PROPERTY C_STANDARD 99)
target_include_directories(repro_obj PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
# The same bits on every platform: no fused multiply-add, whatever the flags
# of the build around it.
if(MSVC)
  target_compile_options(repro_obj PRIVATE /fp:precise)
else()
  target_compile_options(repro_obj PRIVATE -ffp-contract=off -fno-fast-math)
endif()

add_library(repro STATIC $<TARGET_OBJECTS:repro_obj>)
target_include_directories(repro PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# Prints the hash of fixed inputs and fails if it is not the pinned value.
add_executable(repro_test test/repro_test.c)
target_link_libraries(repro_test PRIVATE repro)
if(NOT MSVC)
  target_compile_options(repro_test PRIVATE -ffp-contract=off)
  target_link_libraries(repro_test PRIVATE m)
endif()
