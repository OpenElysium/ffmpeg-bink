/* ffmpeg_bink.dll has no code of its own: ffmpeg_bink.def exports FFmpeg's functions from the static library built
   in ffmpeg/. This file only gives the Visual Studio generators an object, without which they skip the link. */
typedef int ffmpeg_bink_no_code;
