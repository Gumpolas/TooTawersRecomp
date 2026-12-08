# The SDL2 the PC builds use, on Android: its headers (vendored) and our own implementation of the part of it the
# runtime calls (twotowers/android/sdl_android.c: EGL, input, AAudio on the NativeActivity).
if(NOT TARGET SDL2::SDL2)
  add_library(SDL2::SDL2 INTERFACE IMPORTED)
  set_target_properties(SDL2::SDL2 PROPERTIES
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_CURRENT_LIST_DIR}/../../../xboxrecomp-0.12.0/src/third_party/SDL2/include"
    INTERFACE_LINK_LIBRARIES "tt_sdl_android")
endif()
set(SDL2_FOUND TRUE)
