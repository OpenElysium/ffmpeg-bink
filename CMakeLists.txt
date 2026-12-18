# ffmpeg_bink.dll, built on its own: FFmpeg 4.4.5's libavutil, libavcodec and libavformat with only the Bink demuxer
# and the Bink video and audio decoders (ffmpeg/, unchanged from what Open Elysium ships), exporting the functions
# ffmpeg_bink.def lists. Build it to replace the ffmpeg_bink.dll a release of Open Elysium ships (Bin/ for x86,
# Bin/x64/ for x64). MSVC only: ffmpeg/config/ holds configure's output for the msvc toolchain.
cmake_minimum_required(VERSION 3.15)
project(ffmpeg_bink C)

if(NOT MSVC)
  message(FATAL_ERROR "ffmpeg_bink builds with MSVC: ffmpeg/config/ is configure's output for --toolchain=msvc")
endif()

# ffmpeg/CMakeLists.txt is the file Open Elysium builds from; these are the two switches its build gives it.
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(ELYSIUM_X64 ON)
else()
  set(ELYSIUM_X64 OFF)
endif()
set(ELYSIUM_ANALYZE OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")   # the static runtime, as the shipped DLL

add_subdirectory(ffmpeg)

add_library(ffmpeg_bink SHARED ffmpeg_bink.c ffmpeg_bink.def)
set_target_properties(ffmpeg_bink PROPERTIES LINKER_LANGUAGE C)
target_link_libraries(ffmpeg_bink PRIVATE thirdparty::ffmpeg kernel32 user32 ole32)
target_link_options(ffmpeg_bink PRIVATE /incremental:no /opt:noref)
if(NOT ELYSIUM_X64)
  # Windows XP, as the shipped x86 DLL (needs a toolset that still targets it, such as v141_xp).
  target_link_options(ffmpeg_bink PRIVATE /subsystem:windows,5.01)
endif()
