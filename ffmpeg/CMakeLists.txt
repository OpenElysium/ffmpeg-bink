# FFmpeg 4.4.5 (ffmpeg.org): libavutil, libavcodec and libavformat for the startup movies alone (Bink 1: the bink
# demuxer, the bink and binkaudio decoders), as configure lists them for that configuration (README.open-elysium.md),
# plain C (no assembly, no threads). A static library built into ffmpeg_bink.dll (src_main/ffmpeg_bink), which the
# engine loads when the movies start; LGPL 2.1 or later. config/<arch>/ holds configure's own output for each
# architecture (config.h, avconfig.h, ffversion.h, the component lists), ahead of the upstream folders on the include
# path. Compiled optimised in every configuration, Debug included: FFmpeg relies on the compiler dropping dead code
# (`if (ARCH_X86) ff_..._init_x86()`), and its own configure never builds MSVC at /Od. The options zlib takes beside
# (/W3, /arch:SSE2 on x86, the static runtime); configure's warning set and /utf-8; _WIN32_WINNT 0x0501 on x86, so
# nothing Windows XP lacks is called.
add_library(thirdparty_ffmpeg STATIC
  libavutil/adler32.c libavutil/aes.c libavutil/aes_ctr.c libavutil/audio_fifo.c
  libavutil/avsscanf.c libavutil/avstring.c libavutil/base64.c libavutil/blowfish.c
  libavutil/bprint.c libavutil/buffer.c libavutil/camellia.c libavutil/cast5.c
  libavutil/channel_layout.c libavutil/color_utils.c libavutil/cpu.c libavutil/crc.c
  libavutil/des.c libavutil/dict.c libavutil/display.c libavutil/dovi_meta.c
  libavutil/downmix_info.c libavutil/encryption_info.c libavutil/error.c libavutil/eval.c
  libavutil/fifo.c libavutil/file.c libavutil/file_open.c libavutil/film_grain_params.c
  libavutil/fixed_dsp.c libavutil/float_dsp.c libavutil/frame.c libavutil/hash.c
  libavutil/hdr_dynamic_metadata.c libavutil/hmac.c libavutil/hwcontext.c
  libavutil/imgutils.c libavutil/integer.c libavutil/intmath.c libavutil/lfg.c
  libavutil/lls.c libavutil/log.c libavutil/log2_tab.c
  libavutil/mastering_display_metadata.c libavutil/mathematics.c libavutil/md5.c
  libavutil/mem.c libavutil/murmur3.c libavutil/opt.c libavutil/parseutils.c
  libavutil/pixdesc.c libavutil/pixelutils.c libavutil/random_seed.c libavutil/rational.c
  libavutil/rc4.c libavutil/reverse.c libavutil/ripemd.c libavutil/samplefmt.c
  libavutil/sha.c libavutil/sha512.c libavutil/slicethread.c libavutil/spherical.c
  libavutil/stereo3d.c libavutil/tea.c libavutil/threadmessage.c libavutil/time.c
  libavutil/timecode.c libavutil/tree.c libavutil/twofish.c libavutil/tx.c
  libavutil/tx_double.c libavutil/tx_float.c libavutil/tx_int32.c libavutil/utils.c
  libavutil/video_enc_params.c libavutil/xga_font_data.c libavutil/xtea.c
  libavcodec/ac3_parser.c libavcodec/adts_parser.c libavcodec/allcodecs.c
  libavcodec/avcodec.c libavcodec/avdct.c libavcodec/avfft.c libavcodec/avpacket.c
  libavcodec/avpicture.c libavcodec/bink.c libavcodec/binkaudio.c libavcodec/binkdsp.c
  libavcodec/bitstream.c libavcodec/bitstream_filter.c libavcodec/bitstream_filters.c
  libavcodec/blockdsp.c libavcodec/bsf.c libavcodec/codec_desc.c libavcodec/codec_par.c
  libavcodec/d3d11va.c libavcodec/dct.c libavcodec/dct32_fixed.c libavcodec/dct32_float.c
  libavcodec/decode.c libavcodec/dirac.c libavcodec/dv_profile.c libavcodec/encode.c
  libavcodec/faandct.c libavcodec/faanidct.c libavcodec/fdctdsp.c
  libavcodec/fft_fixed_32.c libavcodec/fft_float.c libavcodec/fft_init_table.c
  libavcodec/file_open.c libavcodec/hpeldsp.c libavcodec/idctdsp.c
  libavcodec/imgconvert.c libavcodec/jfdctfst.c libavcodec/jfdctint.c libavcodec/jni.c
  libavcodec/jrevdct.c libavcodec/mathtables.c libavcodec/mdct_fixed_32.c
  libavcodec/mdct_float.c libavcodec/mediacodec.c libavcodec/mpeg12framerate.c
  libavcodec/null_bsf.c libavcodec/options.c libavcodec/parser.c libavcodec/parsers.c
  libavcodec/profiles.c libavcodec/qsv_api.c libavcodec/raw.c libavcodec/rdft.c
  libavcodec/simple_idct.c libavcodec/sinewin.c libavcodec/utils.c
  libavcodec/vorbis_parser.c libavcodec/wma_freqs.c libavcodec/xiph.c
  libavformat/allformats.c libavformat/avio.c libavformat/aviobuf.c libavformat/bink.c
  libavformat/dump.c libavformat/file.c libavformat/file_open.c libavformat/format.c
  libavformat/id3v1.c libavformat/id3v2.c libavformat/metadata.c libavformat/mux.c
  libavformat/options.c libavformat/os_support.c libavformat/protocols.c
  libavformat/riff.c libavformat/sdp.c libavformat/url.c libavformat/utils.c)
add_library(thirdparty::ffmpeg ALIAS thirdparty_ffmpeg)
if(ELYSIUM_X64)
  set(_ff_config x64)
else()
  set(_ff_config x86)
endif()
target_include_directories(thirdparty_ffmpeg PRIVATE config/${_ff_config} . compat/atomics/win32)
target_include_directories(thirdparty_ffmpeg INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/config/${_ff_config}"
  "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_definitions(thirdparty_ffmpeg PRIVATE HAVE_AV_CONFIG_H _ISOC99_SOURCE _USE_MATH_DEFINES
  _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS $<IF:$<BOOL:${ELYSIUM_X64}>,_WIN32_WINNT=0x0600,_WIN32_WINNT=0x0501>
  $<$<NOT:$<BOOL:${ELYSIUM_ANALYZE}>>:_USING_V110_SDK71_> NDEBUG)
target_compile_options(thirdparty_ffmpeg PRIVATE /W3 /wd4018 /wd4146 /wd4244 /wd4305 /wd4554 /wd4090 /wd4101 /utf-8
  $<$<NOT:$<BOOL:${ELYSIUM_X64}>>:/arch:SSE2> /O2 /Oy)
