# FreeType built from the vendored sources with the port's module set and
# options (config/freetype/config: ftmodule.h, ftoption.h), as FreeType's
# docs/INSTALL.ANY describes.  Used by port/CMakeLists.txt and the oracle
# harness (tools/dll_oracle).
add_library(inspace_freetype STATIC
    src/base/ftbase.c
    src/base/ftbitmap.c
    src/base/ftdebug.c
    src/base/ftinit.c
    src/base/ftsystem.c
    src/raster/raster.c
    src/sfnt/sfnt.c
    src/truetype/truetype.c
)
# The custom config directory comes first, so its ftoption.h and
# ftmodule.h replace the stock ones.
target_include_directories(inspace_freetype SYSTEM BEFORE PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/config ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_definitions(inspace_freetype PRIVATE FT2_BUILD_LIBRARY)
set_target_properties(inspace_freetype PROPERTIES C_STANDARD 99 POSITION_INDEPENDENT_CODE ON)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(inspace_freetype PRIVATE -w)
elseif(MSVC)
    target_compile_options(inspace_freetype PRIVATE /W0)
endif()
