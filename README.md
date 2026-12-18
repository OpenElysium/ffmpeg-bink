# ffmpeg-bink

The source of `ffmpeg_bink.dll`, the FFmpeg library [Open Elysium](https://github.com/OpenElysium/open-elysium-issues)
ships to play *Vampire: The Masquerade – Bloodlines*' startup movies (Bink 1).

- **`ffmpeg/`**: FFmpeg **4.4.5** (`https://ffmpeg.org/releases/ffmpeg-4.4.5.tar.xz`): the `libavutil`, `libavcodec`
  and `libavformat` files the Bink demuxer and the Bink video and audio decoders need, unchanged, and configure's
  output for x86 and x64 (`ffmpeg/config/`). `ffmpeg/README.open-elysium.md` gives the configure line, the one
  change to the generated files (`HAVE_BCRYPT 0`) and every file's sha256.
- **`ffmpeg_bink.def`**: the functions the DLL exports, which the game's movie player calls by name.
- **`CMakeLists.txt`**: builds the DLL.

## Licence

FFmpeg is licensed under the GNU Lesser General Public License version 2.1 or later: `ffmpeg/COPYING.LGPLv2.1`,
`ffmpeg/LICENSE.md`. The build files here are under the same licence.

## Replacing the DLL

You may replace the `ffmpeg_bink.dll` of a release with one built from this source, or from FFmpeg's own, as long as
it exports the functions in `ffmpeg_bink.def`. x86 goes in the game's `Bin/`, x64 in `Bin/x64/`.

```
cmake -S . -B build -A Win32      (x64: -A x64)
cmake --build build --config Release
```

The release's x86 DLL is built with Visual Studio 2017's v141 toolset and the Windows 7.1A SDK, so that it runs on
Windows XP (`-T v141_xp`); a newer toolset builds a DLL that runs on Windows 7 and later.
