# FFmpeg in Open Elysium

Third-party source from [FFmpeg](https://ffmpeg.org), release **4.4.5**: the tarball
`https://ffmpeg.org/releases/ffmpeg-4.4.5.tar.xz` (sha256
`f9514e0d3515aee5a271283df71636e1d1ff7274b15853bcd84e144be416ab07`), its signature checked against the FFmpeg release
signing key `FCF986EA15E6E293A5644F10B4322F04D67658D8`. Licence: LGPL version 2.1 or later (`LICENSE.md`,
`COPYING.LGPLv2.1`). `README.md` is upstream's own; this file is Open Elysium's record of the folder.

The folder builds `ffmpeg_bink.dll` (src_main/ffmpeg_bink), which the engine loads when it plays the startup movies
(Bink 1) and frees after: a separate DLL, so a player can replace it with one built from FFmpeg's own source. The
folder is laid out to be exported as it is (upstream's files, `config/`, `CMakeLists.txt`, this record).

**What is here.** Only what the startup movies need. FFmpeg's `configure` was run once per architecture with

```
--toolchain=msvc --target-os=win32 --arch=x86 (and x64) --disable-everything --disable-programs --disable-doc
--disable-avdevice --disable-swscale --disable-swresample --disable-postproc --disable-avfilter --disable-network
--disable-pthreads --disable-w32threads --disable-os2threads --disable-asm --disable-debug --disable-iconv
--disable-zlib --disable-bzlib --disable-lzma --disable-schannel --disable-sdl2 --disable-mediafoundation
--disable-d3d11va --disable-dxva2 --enable-decoder=bink,binkaudio_rdft,binkaudio_dct --enable-demuxer=bink
--enable-protocol=file
```

(x86 with the v141 toolset and the Windows 7.1A SDK, x64 with the current MSVC and Windows SDK; 4.4's configure has no
`--disable-bcrypt`). The `.c` files are the objects its `libavutil`, `libavcodec` and `libavformat` Makefiles list for
that configuration (`CMakeLists.txt`); the headers are the ones those files include. Plain C: no assembly, no threads.
The upstream files are copied unchanged; never edit them.

**Generated files** are kept apart, in `config/x86/` and `config/x64/`, which the include path puts ahead of the
upstream folders: `config.h`, `libavutil/avconfig.h` and the `*_list.c` component lists as `configure` wrote them, and
`libavutil/ffversion.h` as `ffbuild/version.sh` writes it at build time. The one change: `HAVE_BCRYPT 0` in both
`config.h` (bcrypt.dll is Vista and later; `libavutil/random_seed.c` falls back to its own seed, which the Bink
decoders never use). The x86 build compiles with `_WIN32_WINNT=0x0501`, so nothing Windows XP lacks is called; the
build's XP import test checks it.

The table lists every file: its FFmpeg version; where it comes from (`upstream`: the tarball, unchanged; `configure`:
the configure run above; `Open Elysium`: the build file); its sha256.

| File | Version | Source | sha256 |
|---|---|---|---|
| `CMakeLists.txt` | 4.4.5 | Open Elysium | `2e9e16628199123aca2047be66118177d989e2ad71713b56ebac733aa0479c5e` |
| `compat/atomics/win32/stdatomic.h` | 4.4.5 | upstream | `c866fae46697346e74d3f9f362fe9ed6467d756b8f92bb47a8d78e6373a8b1e6` |
| `compat/va_copy.h` | 4.4.5 | upstream | `8d639b4a61c4b3108c76494d79621cfbb40283bbe8951930fb7c76bc75bb1952` |
| `config/x64/config.h` | 4.4.5 | configure, `HAVE_BCRYPT` 0 | `ac90e8025231fd91bd18b8f2ff0bae900f59af0182d7675a3b20ee9052fc482f` |
| `config/x64/libavcodec/bsf_list.c` | 4.4.5 | configure | `351492456783da252ba67b284ea7d2d2ff94539a54c8fd24c10f551de9282133` |
| `config/x64/libavcodec/codec_list.c` | 4.4.5 | configure | `aa4906c0980bedc049491c0a4bdd02b00c8d48ac63e1a660db5ffc7bcaadc9c4` |
| `config/x64/libavcodec/parser_list.c` | 4.4.5 | configure | `39be1236ec420ae8eec44f5b1d13ae681f83a596fa460056498a23320a132b6c` |
| `config/x64/libavformat/demuxer_list.c` | 4.4.5 | configure | `db53b9ca2605ea88c707583add0b321397ab279633cff55e740e838d904325fe` |
| `config/x64/libavformat/muxer_list.c` | 4.4.5 | configure | `4c5f3df77a6f18a739571693f4e3ea48ed9b0c41cd8ec56c25327dbe4af87f00` |
| `config/x64/libavformat/protocol_list.c` | 4.4.5 | configure | `894897a88d6f838f7f5896b7ddbf27bd564bd7ac1093c24703763d5ecf179914` |
| `config/x64/libavutil/avconfig.h` | 4.4.5 | configure, `HAVE_BCRYPT` 0 | `6d78a911a2128e926262114c9904209209674e3bc1a18c208c850ecbfc3393ec` |
| `config/x64/libavutil/ffversion.h` | 4.4.5 | written by hand as `ffbuild/version.sh` writes it | `7dcec551d7c81c1a7c13306136453eafd19a1d8c41899ba1e9eeffa91aaa676a` |
| `config/x86/config.h` | 4.4.5 | configure, `HAVE_BCRYPT` 0 | `2daa0694f10013c9509f6fe66641908f8c4b5ca61e6ed2dce84afef90b82e904` |
| `config/x86/libavcodec/bsf_list.c` | 4.4.5 | configure | `351492456783da252ba67b284ea7d2d2ff94539a54c8fd24c10f551de9282133` |
| `config/x86/libavcodec/codec_list.c` | 4.4.5 | configure | `aa4906c0980bedc049491c0a4bdd02b00c8d48ac63e1a660db5ffc7bcaadc9c4` |
| `config/x86/libavcodec/parser_list.c` | 4.4.5 | configure | `39be1236ec420ae8eec44f5b1d13ae681f83a596fa460056498a23320a132b6c` |
| `config/x86/libavformat/demuxer_list.c` | 4.4.5 | configure | `db53b9ca2605ea88c707583add0b321397ab279633cff55e740e838d904325fe` |
| `config/x86/libavformat/muxer_list.c` | 4.4.5 | configure | `4c5f3df77a6f18a739571693f4e3ea48ed9b0c41cd8ec56c25327dbe4af87f00` |
| `config/x86/libavformat/protocol_list.c` | 4.4.5 | configure | `894897a88d6f838f7f5896b7ddbf27bd564bd7ac1093c24703763d5ecf179914` |
| `config/x86/libavutil/avconfig.h` | 4.4.5 | configure, `HAVE_BCRYPT` 0 | `6d78a911a2128e926262114c9904209209674e3bc1a18c208c850ecbfc3393ec` |
| `config/x86/libavutil/ffversion.h` | 4.4.5 | written by hand as `ffbuild/version.sh` writes it | `7dcec551d7c81c1a7c13306136453eafd19a1d8c41899ba1e9eeffa91aaa676a` |
| `COPYING.LGPLv2.1` | 4.4.5 | upstream | `b634ab5640e258563c536e658cad87080553df6f34f62269a21d554844e58bfe` |
| `CREDITS` | 4.4.5 | upstream | `28ecc96d495fa5ad48c76739a8f8d2c8980548d7a171585a6eb3f27a9ac8e4a2` |
| `libavcodec/aac_ac3_parser.h` | 4.4.5 | upstream | `0f2fbd1e9715da8030a6b7db36481e63c69deed29909c8e3d9aaa12330e9953b` |
| `libavcodec/ac3.h` | 4.4.5 | upstream | `6b82e43f257fbfe32e5e3481db6c9aaf6527872be9fdcdb5e6944e891dfdf85e` |
| `libavcodec/ac3_parser.c` | 4.4.5 | upstream | `7144acb46511941168d16c22e28f25976a875ed943214b5a3008556c0069c719` |
| `libavcodec/ac3_parser.h` | 4.4.5 | upstream | `200c6d2e96975196e8ba5f5716223dc9dda999d51578dabce2fca93175a05252` |
| `libavcodec/ac3_parser_internal.h` | 4.4.5 | upstream | `e872ecdc2f08bf5688e18e13d0901f799b151e381a4a7651916488fed19c25f5` |
| `libavcodec/ac3tab.h` | 4.4.5 | upstream | `9ae6a6330af86fef5c0cf4067aad68be8ddd1048fc5bd6db006f54e987e7157c` |
| `libavcodec/adts_header.h` | 4.4.5 | upstream | `5d1a3de6126f3d0124f48f68998cbc0c3ceebe3a317df86fc3ea9a7edad88929` |
| `libavcodec/adts_parser.c` | 4.4.5 | upstream | `38ea123ae57cdcb1a63f1d61f5e6ffd849dc98cf8eca43f78d06ab07fbd6c33b` |
| `libavcodec/adts_parser.h` | 4.4.5 | upstream | `d466583a8dc1260b015e588adbe3abd45f3f8ca0e43722f3088b472e80492a15` |
| `libavcodec/allcodecs.c` | 4.4.5 | upstream | `666945350a0613f8a9ee9ed8b8166005f8aabe00c3ac1c7a805b4ab834d33182` |
| `libavcodec/avcodec.c` | 4.4.5 | upstream | `d351dba35fc6a4e32e2bf5840d035995385562caa8d21909e49962c18bc40491` |
| `libavcodec/avcodec.h` | 4.4.5 | upstream | `5d6fa1c75cfeedc632cd7c1aaded5fb863fb77d0211b7de621784701e1c51127` |
| `libavcodec/avdct.c` | 4.4.5 | upstream | `6a0ff1baed821dd6e58217c13ed5bed40217174d394d77b87074a7fb10961e59` |
| `libavcodec/avdct.h` | 4.4.5 | upstream | `7c125edc1985ec078f99abb1c9044c4fc76b06a03eb02c026cb968fb9d41fcca` |
| `libavcodec/avfft.c` | 4.4.5 | upstream | `2d6eb33c2e09fab973cf6769da70529824be1ebc6c3578ab1b8122cd987dc3b3` |
| `libavcodec/avfft.h` | 4.4.5 | upstream | `a0918d3d682f40bd65bbdc60ad0cdca08675a0067cd3e92581342b045fb0cc78` |
| `libavcodec/avpacket.c` | 4.4.5 | upstream | `12195d6c084b9c9fb92550b05c8f9adbfdb30a6a74194625a9e1020b70b28d30` |
| `libavcodec/avpicture.c` | 4.4.5 | upstream | `e72b63b75ae36f7943b46f76c2cdf587c4515b7f01a505aa91dc717d4a25d513` |
| `libavcodec/bink.c` | 4.4.5 | upstream | `b42290e5037333bc0a3f613ae6f0410dbf77a0de8269cf64caf3c4ae50df2c12` |
| `libavcodec/binkaudio.c` | 4.4.5 | upstream | `b0e483602e303fee57f8fd18e3f263e9edfdb1263729d1e6c984ac83e1cc2683` |
| `libavcodec/binkdata.h` | 4.4.5 | upstream | `e549d4f3df3debd0de047593db32ce9d671de210475c76aefd1a741b815b4080` |
| `libavcodec/binkdsp.c` | 4.4.5 | upstream | `cf214f2b4f271edd0aa96d5491dd873bd680e38bf2692d659e7ac71f7c2e6bb9` |
| `libavcodec/binkdsp.h` | 4.4.5 | upstream | `6a127a08535f1c979b86a6844c44d221ed251660c7ad2ce0623cdd992415f710` |
| `libavcodec/bit_depth_template.c` | 4.4.5 | upstream | `6f7a2b7effab0e160bb3e23ff95d919f484d6fa9308869db1366720766a5f539` |
| `libavcodec/bitstream.c` | 4.4.5 | upstream | `e238284823fa0a29c5ef00fca47ce36cf6148bbae0a971d24fe29583e2bba3c2` |
| `libavcodec/bitstream_filter.c` | 4.4.5 | upstream | `6fe5fa7308233a3f50a38668f005ef26ab8d05e919f15ec89e866bc29faaf9c3` |
| `libavcodec/bitstream_filters.c` | 4.4.5 | upstream | `316cde454ca93c04df1d8b0db1a6f25b3a0c2a480106390245bef113944e153b` |
| `libavcodec/blockdsp.c` | 4.4.5 | upstream | `55a8981955300c7675b9eefcd124565e467d3795fb11c8f315311bc71f0f6f50` |
| `libavcodec/blockdsp.h` | 4.4.5 | upstream | `1be15c1183746437d54f3925679d9195395747d8649a0d01a9c18bf3e5492d47` |
| `libavcodec/bsf.c` | 4.4.5 | upstream | `fa9cc17664d3c8018cb133b074ef71c5ab8a85f932c823a6f44025c31a84d5dd` |
| `libavcodec/bsf.h` | 4.4.5 | upstream | `2c96dfd906ba9dc831e07de4dc041a75827f6d8a87f0228f099dd8eac1245e29` |
| `libavcodec/bsf_internal.h` | 4.4.5 | upstream | `d23bcd6c8ae3b48a2e84fbfccdb82a63ae5f48ed55d18e862efd2eede37a5658` |
| `libavcodec/bytestream.h` | 4.4.5 | upstream | `df4d5322def1da52d1ae586a68ec4f24ea91c8abadd29adafc7abd8483e6138d` |
| `libavcodec/codec.h` | 4.4.5 | upstream | `37d3882fc87d791a07f45a24051928746edf2bd9a658f6250c442e8a7c8edc8c` |
| `libavcodec/codec_desc.c` | 4.4.5 | upstream | `a739e25be12cdfbd87db9d77cc434a63fbb497bbefdff8282fa2add3e93d8e4c` |
| `libavcodec/codec_desc.h` | 4.4.5 | upstream | `30027aa432ae4ec3c10805850c9ba6880cf78b0e6c7f4e9198f6844481f3338b` |
| `libavcodec/codec_id.h` | 4.4.5 | upstream | `0243b38abc2286f9f284e940a2ebe9ac24a3693a4e7d9a530cb05078c23e4236` |
| `libavcodec/codec_par.c` | 4.4.5 | upstream | `9b4a2cfd206b9738636c09f784fa4628ca00cf8bb8436ba122a6ce3c7aab5e5e` |
| `libavcodec/codec_par.h` | 4.4.5 | upstream | `164e5e5a12b28b5e58bf81546ea0c1f55acde461bf18509d654b04f3cd8d17ca` |
| `libavcodec/d3d11va.c` | 4.4.5 | upstream | `0b74f2c54c4aa3130859e51d0f7e6bebd54c012206eae5d886a38a622857cfee` |
| `libavcodec/dct.c` | 4.4.5 | upstream | `26aaec2a5e7a246344a112a717b583f390077d905dd0a09780bb867ea6452dbd` |
| `libavcodec/dct.h` | 4.4.5 | upstream | `70ddeaa4331efff41be9d5046f9524de82c734ff617ef597ae8407be62311d08` |
| `libavcodec/dct32.h` | 4.4.5 | upstream | `282ca07d9ca29a4391bfcb47ad84db8f33075083592201243856c89006da7968` |
| `libavcodec/dct32_fixed.c` | 4.4.5 | upstream | `fb95211daf8c173efacee8aca1e07f7e8262f038a2a65fea26b1797284e97157` |
| `libavcodec/dct32_float.c` | 4.4.5 | upstream | `24f8efdd4344ff128ea7e90b2e6c4eff18610171b8607ce1039109dce80df032` |
| `libavcodec/dct32_template.c` | 4.4.5 | upstream | `84ceb14e823e5838fe2c5059b505cca972c84c97963488899c601ff16e2917be` |
| `libavcodec/decode.c` | 4.4.5 | upstream | `ea20df220055380d8175135f33e553b02ce1195a015772b50e96fd20968a71cb` |
| `libavcodec/decode.h` | 4.4.5 | upstream | `c7d2955122a76c7ee3c7b59fcf19f88eb125959f9a8e763d38699c4f1252c36d` |
| `libavcodec/dirac.c` | 4.4.5 | upstream | `4246d7c681d5ddfee2bfc1a434fb35518323d3b59595be4746b01c358e538c25` |
| `libavcodec/dirac.h` | 4.4.5 | upstream | `b248987f650dd7a110c942ad67351dc920e115248c54532b29381c4c64be9905` |
| `libavcodec/dv_profile.c` | 4.4.5 | upstream | `8e699ed2db8fff610be638bf92b64553df75d17b48db08538261c546b0df536b` |
| `libavcodec/dv_profile.h` | 4.4.5 | upstream | `efedccc613db41c8d5a68bf9c1b81ab8b0e13137ac85f5f7e75f0a08381fea75` |
| `libavcodec/dv_profile_internal.h` | 4.4.5 | upstream | `d204d5dc5f3c947fd21eda8719a3ea1ca794aa5548f1b925bf739b374b707126` |
| `libavcodec/encode.c` | 4.4.5 | upstream | `162c303e60305066fbd361b971795c4efd851553ec0e67784f1ce5bebfc56b18` |
| `libavcodec/encode.h` | 4.4.5 | upstream | `ea3196cec5b0a0e0650cd58d47aa0e24c164b23c30ab0013ac730cb8f5360950` |
| `libavcodec/error_resilience.h` | 4.4.5 | upstream | `1ba76ba7517272b5249d860d0fe188967a63aa5f7275ecce9868cb37fa98c839` |
| `libavcodec/faandct.c` | 4.4.5 | upstream | `e828779ec0e4fec86a6b4075658e8c72aeb466411e5961c6d900d65379f2a60b` |
| `libavcodec/faandct.h` | 4.4.5 | upstream | `73306e42dc110ebf0ab9245fe4e8f533e8e951dc75575ed0453173929d0dfb94` |
| `libavcodec/faanidct.c` | 4.4.5 | upstream | `8c742c1009351387cccd7977e6029bad8beee6bb67274d73ad307e306a97c346` |
| `libavcodec/faanidct.h` | 4.4.5 | upstream | `cffa35dab859c771be695fba2f88fcb6c5c5962bde4d255cb5f3c5c33d71484f` |
| `libavcodec/fdctdsp.c` | 4.4.5 | upstream | `527682856f7928e40291f4e8870d9f616c78daabf8308ee74314d4891275d428` |
| `libavcodec/fdctdsp.h` | 4.4.5 | upstream | `5743af2889e8fb6696957c8e62ef21ae5aab4efaae9fb3f0fbddcd868a2b0a04` |
| `libavcodec/fft-internal.h` | 4.4.5 | upstream | `ff0673b9b6e3c0e732bedf1c86ac636fc2d99235f3f32251cf357fe6f3fc3622` |
| `libavcodec/fft.h` | 4.4.5 | upstream | `f007c0b9bbcf1596024709208fec04e57c9b7a01f39b31905733e7e4929d037e` |
| `libavcodec/fft_fixed_32.c` | 4.4.5 | upstream | `5e665b57cf8e55c3ce6d6d40cde42228ef88c6fff150a104660c4f66ff87cb7d` |
| `libavcodec/fft_float.c` | 4.4.5 | upstream | `ee94cc8ddaa1de264bcefc355d7274ddf424008a32bcb001c2404fc08936d747` |
| `libavcodec/fft_init_table.c` | 4.4.5 | upstream | `3a0b71ba81a2465914eeb0e91fca2abec6e780247ca16461c4ab5d12c38651de` |
| `libavcodec/fft_table.h` | 4.4.5 | upstream | `9816802db26b5ce796ef0a457ea447daf8a2e1672292d9c9bb36292413955d70` |
| `libavcodec/fft_template.c` | 4.4.5 | upstream | `40e8b88aa3a1c2a7190b43acafee1ab79b5c5e62db365f8d0725730c33999229` |
| `libavcodec/file_open.c` | 4.4.5 | upstream | `f6e1292047dac07bdd7657d0689e3a22e51cc6b923772328bce34c7c1b981029` |
| `libavcodec/frame_thread_encoder.h` | 4.4.5 | upstream | `34f1f6a837edbea94c763ec963231e44ebdd8527e3cbad8db32d665caf271994` |
| `libavcodec/get_bits.h` | 4.4.5 | upstream | `e3c5067c886a3a8bcabb0a1e0a2289dbb413644fe5e0de0a6cd85bd4741a927f` |
| `libavcodec/golomb.h` | 4.4.5 | upstream | `11bd31e104e9fb2a9497fff132f6129e0b353a457cfb96f082edfb2559fb3dda` |
| `libavcodec/h263dsp.h` | 4.4.5 | upstream | `06b2b95f862da3d87bf22f2c5469a89925e22eaa36ba6558d2e983296f14c229` |
| `libavcodec/h264chroma.h` | 4.4.5 | upstream | `ffe95451dc7a4f4950230a426f40584326aa78f934022ef7c87ef2a24e44e39a` |
| `libavcodec/hpel_template.c` | 4.4.5 | upstream | `f8e36ec2aab6dc86c675007775f717af7bccca1680168ddd63d81208c7227a62` |
| `libavcodec/hpeldsp.c` | 4.4.5 | upstream | `674ecc78e78eddc9a3e7f09df48f1e9a7b9f885b1be230a563652d4adbe7d6f0` |
| `libavcodec/hpeldsp.h` | 4.4.5 | upstream | `6362b3adc52c97259c24f08c1fd050c9826f5986461875c1833f3e248ab464ef` |
| `libavcodec/hwaccels.h` | 4.4.5 | upstream | `03c4935696ca69343e8f5d1b62aae8db4e2dae9e26ed1a5662457292fcbd51bc` |
| `libavcodec/hwconfig.h` | 4.4.5 | upstream | `d68cf13e200923ee3e0bb19023f89281309d995bb615c8cf96562489babd94bc` |
| `libavcodec/idctdsp.c` | 4.4.5 | upstream | `fdeaf7624e6d6e58f32b1e567610017b5ac5a9320946c4e8c95543198cf0f3d4` |
| `libavcodec/idctdsp.h` | 4.4.5 | upstream | `d1ccae5428680fabca8fa61a7f42504e21ec7839244093a01f8ec33003b44511` |
| `libavcodec/imgconvert.c` | 4.4.5 | upstream | `681a35dc6123bc017df13b49bae4218b675b0d88bc69273653f46944ecc44ac8` |
| `libavcodec/internal.h` | 4.4.5 | upstream | `c36706e2ecdbea9a06d758060ee418720274c3433370ad890efbf1073e631746` |
| `libavcodec/jfdctfst.c` | 4.4.5 | upstream | `765705418b16cf4ccf0fb4f6250974227c14804278225277029a1a1e4fd20749` |
| `libavcodec/jfdctint.c` | 4.4.5 | upstream | `f139ac01408d860fd062019543f14d526c3823fac8bfe34d98fe61b5eede8629` |
| `libavcodec/jfdctint_template.c` | 4.4.5 | upstream | `62c925d6dfbdc8b77c73861f3b650033c6010527288a007cc3b4b39b55c60eab` |
| `libavcodec/jni.c` | 4.4.5 | upstream | `c66946dd0d29c7076263a9cbf1d652fddfcdace5fdcffe642d7ff839afa7d439` |
| `libavcodec/jni.h` | 4.4.5 | upstream | `18ca8eae5bce081b4eef1b1f61a62aefed1d4e6e3cde41487c81fb96ee709e51` |
| `libavcodec/jrevdct.c` | 4.4.5 | upstream | `95721841d8fc5602b5c1fe58121649d470a6bc1e3d4d6ced739b1443170bc1f2` |
| `libavcodec/mathops.h` | 4.4.5 | upstream | `576fb9c5d57651010acfe43c4fd4d2ae88fc4ebde8b755d0b37391ca0332c047` |
| `libavcodec/mathtables.c` | 4.4.5 | upstream | `ebc88fd76c3c31ab651d4e1cf88cc823374ca781e4db05a84b9e114fa950fc03` |
| `libavcodec/mdct_fixed_32.c` | 4.4.5 | upstream | `34aca293f030059e410aa06d185b2c539dae020ed351974d035a0863e07a1491` |
| `libavcodec/mdct_float.c` | 4.4.5 | upstream | `6a74cda2e33b3dbbb34df8ed6b20866710d8a821ef9a70529c8b15c5e5ff5c85` |
| `libavcodec/mdct_template.c` | 4.4.5 | upstream | `ffbc9d04c45b9c553e41f079691f3726a5715c25a7245608f12d4652343a078c` |
| `libavcodec/me_cmp.h` | 4.4.5 | upstream | `4b8940a15ecdf0a1f724bb5518a26bf2062fdf853527a774d0e27a9aa6b96a26` |
| `libavcodec/mediacodec.c` | 4.4.5 | upstream | `83de3ed62618da0bd664c00080e8669b23c3ab39731ba6dfbb772e1d66cb7dfc` |
| `libavcodec/mediacodec.h` | 4.4.5 | upstream | `0047c6e4a1c3a42160c1677ec76db3ff953ef62d3aaf2cd87c3a79eb73780bb7` |
| `libavcodec/motion_est.h` | 4.4.5 | upstream | `2a406760ff3a02041e46af0b76dd10de550c363090e39ae04362546ecaed1e78` |
| `libavcodec/mpeg12.h` | 4.4.5 | upstream | `e32689b9802a13ab8ddef43dbeaa2b1fa1c94b5b03a0ce25ae81b34d320b258d` |
| `libavcodec/mpeg12data.h` | 4.4.5 | upstream | `266fdb248af726c773d81773c427a51e29624d28ab9eb54bc6737e53ca92eecb` |
| `libavcodec/mpeg12framerate.c` | 4.4.5 | upstream | `3ff63c91cc77e9ae7d40d0aab4ade809874bb614b18adf1a69b0079001bea7d1` |
| `libavcodec/mpeg12vlc.h` | 4.4.5 | upstream | `00dc912a01bf55b0581acbcc3bfd1b03bbfa070b44d608c53ad3278c5c4988f6` |
| `libavcodec/mpeg4audio.h` | 4.4.5 | upstream | `f177782f156cb8e261a0f5bf0bc93ba7f2f348d443bb0aabed6e7dde5360f540` |
| `libavcodec/mpegpicture.h` | 4.4.5 | upstream | `eb4d882e5fd2443c517a5d322464d6171c8839661540d9bfe80abb60fe6888ff` |
| `libavcodec/mpegutils.h` | 4.4.5 | upstream | `5bd08cbcfd2a8ff37fa9a18803b0cb731cca328b25502049f349df5a891ff4d5` |
| `libavcodec/mpegvideo.h` | 4.4.5 | upstream | `ecbaf3a8bb7167778d7b2a67aacddb138c26636610bdb40eda6618eee1a88938` |
| `libavcodec/mpegvideodata.h` | 4.4.5 | upstream | `67b6c120f9f6cb95e3faada8598aa949f7bc88ee567a84da70fa06772acc1275` |
| `libavcodec/mpegvideodsp.h` | 4.4.5 | upstream | `8774d88b74e4eb2d0d8ae4eaab0d5b5dba8fb2bfa0080cfa56ce7d74cd7e9201` |
| `libavcodec/mpegvideoencdsp.h` | 4.4.5 | upstream | `4b4b10be086c944cf6e1f3e996f4492ad6a994982bba8b19c0c8978d1c313317` |
| `libavcodec/null_bsf.c` | 4.4.5 | upstream | `f17d7a48712900aa92c762eb2b3f6bf0e5d5a563198150313040a15c9ae3e8d6` |
| `libavcodec/options.c` | 4.4.5 | upstream | `bd9eaaf28cdb35fa638444825b3a9bc6fe16bc344448588481097b73779bb579` |
| `libavcodec/options_table.h` | 4.4.5 | upstream | `ef90277889a057904c2165c2db81b319a127b58a6037997621b813f269e22b4c` |
| `libavcodec/packet.h` | 4.4.5 | upstream | `4926222a572c3596b7a80189d9c607c7398319e3889566bd09e7658b0d20bc29` |
| `libavcodec/packet_internal.h` | 4.4.5 | upstream | `d1410709a05b1c71e546e89e86555438df9efc6b9337e1ab2554adab0c21a2c9` |
| `libavcodec/parser.c` | 4.4.5 | upstream | `e35ef300e70d48c528b5100a615be494ceab30ef9f36ecc4786a5bda5f37bc3b` |
| `libavcodec/parser.h` | 4.4.5 | upstream | `714cab9aeb24333f0e904f2baf428dbc2ed741490359ba6256a94af89a128c2a` |
| `libavcodec/parsers.c` | 4.4.5 | upstream | `7dbe2a0a9cce91b8f8ac6c32bebf6a01963cf8eb24e9dc0a267249c99a12dc53` |
| `libavcodec/pel_template.c` | 4.4.5 | upstream | `f4c25c4647379361b674bdd1bfe57387b46ac43305da587f33e65b2f93ab83c5` |
| `libavcodec/pixblockdsp.h` | 4.4.5 | upstream | `b7fef3ac5ea27e6808fb419160b822910de616540a19f7f9461828059f1b4ac6` |
| `libavcodec/pixels.h` | 4.4.5 | upstream | `d803e529fce9aa7b401098f90cf0e4375d26ce903167cc164fdffa44020cbc2e` |
| `libavcodec/png.h` | 4.4.5 | upstream | `8afeeb8e9fcdc7b080f239b7ec2182b9cf03313a987361be0a54b3d6d1a3c999` |
| `libavcodec/pngdsp.h` | 4.4.5 | upstream | `235a03e104767dd9ee35da3c117f131f1244a3517964d98b0b51b777f55d082d` |
| `libavcodec/profiles.c` | 4.4.5 | upstream | `cf98eaaec0c6f57be5770fa285755dbe96c15e53545709620b515db22713073d` |
| `libavcodec/profiles.h` | 4.4.5 | upstream | `c2c5c6c10517ece69dab2ba59a1d134c5f12ce1d8d82ed577aefc07035df9e03` |
| `libavcodec/put_bits.h` | 4.4.5 | upstream | `b24808cee11711da6c119c43bc71b03d3458d1d07be238128d264a5f244c18ab` |
| `libavcodec/qpeldsp.h` | 4.4.5 | upstream | `a3902205126d676b57700dac88c58ab53ecaa518e0cc89280ddaf5fb17a48604` |
| `libavcodec/qsv_api.c` | 4.4.5 | upstream | `802bd34ea4020e370a9c83e0b6ff615822853bfc18613cd2400abbf430118672` |
| `libavcodec/ratecontrol.h` | 4.4.5 | upstream | `4402dd0590037219f3e6a0baef3dafb3fb1cf90a6c14c0cecb919e491a6581e4` |
| `libavcodec/raw.c` | 4.4.5 | upstream | `c865ed415fabf927c11c6586dcae4d8b11a9bdadf98c5d0cb3ba567854280167` |
| `libavcodec/raw.h` | 4.4.5 | upstream | `39d14d66e40cb1edd888b66891d082fe79568475c792cc387db382945fef2025` |
| `libavcodec/rdft.c` | 4.4.5 | upstream | `2e362b7b266fca9f05e4d9280823e85de215ef77c59d12d975034b8e18cfa2af` |
| `libavcodec/rdft.h` | 4.4.5 | upstream | `441d75e101d419a6c4b315c03152fa03b650e4e64c04cd874ed6ee4aa589e2c8` |
| `libavcodec/rl.h` | 4.4.5 | upstream | `bfed6410c0b07f404fcc0de97826453216bfabb35cb70f8dbb920c76361d4138` |
| `libavcodec/rnd_avg.h` | 4.4.5 | upstream | `f72b4128db5851fe62ab72acb9203ffa333b3fe5ef563ff787698b5f504e91b1` |
| `libavcodec/simple_idct.c` | 4.4.5 | upstream | `68d33332d98689082ea215c860a2a6c088b807255f20fcbe28d73cf385a72afd` |
| `libavcodec/simple_idct.h` | 4.4.5 | upstream | `fcfdd224b3d6d70b67e56caad9b18763cb4d3d9ede84b613cc6cb987995b9b1c` |
| `libavcodec/simple_idct_template.c` | 4.4.5 | upstream | `092d1b0973e329b0b0aaae634e7cf2f5e97c06aaca2ce98450298ae185c3a14b` |
| `libavcodec/sinewin.c` | 4.4.5 | upstream | `515494ac041df33d492da0ed3e0cd99d7953db608106141c33a3f46bf44c6101` |
| `libavcodec/sinewin.h` | 4.4.5 | upstream | `b486c555871a4d098500ed0f389dff5f5cb07c17df8c70c8c155b5bd3f15f5f9` |
| `libavcodec/sinewin_tablegen.h` | 4.4.5 | upstream | `a2defd94fb60f2c6b838e51219afedf6a0991f393fccae6dd9d205a60b5c78de` |
| `libavcodec/thread.h` | 4.4.5 | upstream | `31b41c991a379a69657bef741a1f0c647ebe83d5e072b3bf755317539c58c69f` |
| `libavcodec/utils.c` | 4.4.5 | upstream | `4c23bcb0f0c71acd11c6b1473cc29875d2c2bf8eab510a6068768c359ecc94b0` |
| `libavcodec/version.h` | 4.4.5 | upstream | `59da10d0543d7e4a4a11cccfc592335e24c1a94774cbedbd74968e6e1395cf40` |
| `libavcodec/videodsp.h` | 4.4.5 | upstream | `ab81880d630bbe3ef8dbe4a2e15b2ee16635db37001fe5a09897ab8a3ff78460` |
| `libavcodec/vlc.h` | 4.4.5 | upstream | `94e1e4cd2472cd13a6d636da6f63650535d479fb7901267ecce75b57b5c0f754` |
| `libavcodec/vorbis_parser.c` | 4.4.5 | upstream | `10d0507b9bb858deee65262682791e47b8389438c618d18dfdc5ff1177d2e991` |
| `libavcodec/vorbis_parser.h` | 4.4.5 | upstream | `57077b2e1d28d42636cab0f69e4b92b1ad64ac2eaa2843c270a6afaf308a76ae` |
| `libavcodec/vorbis_parser_internal.h` | 4.4.5 | upstream | `d0491c5edfe57f672e791b47cf742f3b77d1b6cdff800757c050a90504ed09a9` |
| `libavcodec/wma_freqs.c` | 4.4.5 | upstream | `c8992e806736dd708015c2121bf1773e4c4bbf3201840cbdf7f6c5f3754ee46c` |
| `libavcodec/wma_freqs.h` | 4.4.5 | upstream | `aeef407a065e961f18176fb17918c403f69686e6eb84d717bd688b1511789a56` |
| `libavcodec/xiph.c` | 4.4.5 | upstream | `2c2af38a73ea409367e2362db208edc15462630fd9f8a46ea7166c6900fc3bd3` |
| `libavcodec/xiph.h` | 4.4.5 | upstream | `da1f9413a925725198bd61e4c3c2790cf31d0bc2dccd6c4a86643631b52a11ed` |
| `libavcodec/xvididct.h` | 4.4.5 | upstream | `5e0d36dc0361dd496243d7511a4881445c4d6505247f2d96ba7b39d5ca6576b3` |
| `libavformat/allformats.c` | 4.4.5 | upstream | `9dfdb1d6355e0cea87d5381d2b0a1a5aa9bb58e90cc62ba019cad1fea2bb679f` |
| `libavformat/avc.h` | 4.4.5 | upstream | `e2a9ba390724803bd8dac03423d62053fe89918c8c6303df967405e852aef53f` |
| `libavformat/avformat.h` | 4.4.5 | upstream | `adc2b5157f88002147db415eb92179a8e8ff120b5207d18d389ec58713b689e1` |
| `libavformat/avio.c` | 4.4.5 | upstream | `a711a08724950094b4c957824ce8cc1329b492964e533f59e9bb0d257f905441` |
| `libavformat/avio.h` | 4.4.5 | upstream | `7d5d7c7a52a0e1f304c4e72d0e4429319e5749aecbb4ae3b5b315d83dde49715` |
| `libavformat/avio_internal.h` | 4.4.5 | upstream | `f36af9aa99eacd86d4000740cdb72fc0d7bfbfea1c84bf30f9190f98edbf51ab` |
| `libavformat/aviobuf.c` | 4.4.5 | upstream | `99b06598b31865b18f14763363ab4aab377dfd7a7ba9f507ade50521a67e3031` |
| `libavformat/bink.c` | 4.4.5 | upstream | `89b01de288d283a747be81574af0e8736d0e690a908a50341bbcbe6cc6c5efef` |
| `libavformat/dump.c` | 4.4.5 | upstream | `c84c0caed9c69d25a601c2c54c183c96f543fef9eb0664545b7076b7c16a64f3` |
| `libavformat/file.c` | 4.4.5 | upstream | `4ac7b66e76d02691fcd632acaf2520f53b3ffce8640f06da8f0e8ee4017e3385` |
| `libavformat/file_open.c` | 4.4.5 | upstream | `f6e1292047dac07bdd7657d0689e3a22e51cc6b923772328bce34c7c1b981029` |
| `libavformat/format.c` | 4.4.5 | upstream | `5e5742723041dd62f1ef97dd2995e261276202e18201e06b7c97024410ab2a7b` |
| `libavformat/hevc.h` | 4.4.5 | upstream | `0de10e2e5f6952e052df870d50cf13505de903d99a16febcf1f271f2939472b5` |
| `libavformat/id3v1.c` | 4.4.5 | upstream | `81f064bd706a9396c33d2ab8b2da6189449599c22bd12d453eb6edef3cf155b0` |
| `libavformat/id3v1.h` | 4.4.5 | upstream | `490fefe92ce7a4576770f28000a6035423dda874c960ce05275234f816c7574c` |
| `libavformat/id3v2.c` | 4.4.5 | upstream | `868f3a608700efe3c741bd6c5e34e1eb99136bbf4bcda2adcfb24f7140305a05` |
| `libavformat/id3v2.h` | 4.4.5 | upstream | `e2d009a4a59f59c6b6dd3b086647048c363b035de4f2d1257c30671e40c81a58` |
| `libavformat/internal.h` | 4.4.5 | upstream | `245afb0912854e6cd4dd82d357ac95da6b74deb20e45b3f048277dbe375e0bd5` |
| `libavformat/metadata.c` | 4.4.5 | upstream | `fec87c5be5f8c4360a0eb91d12d0aa31b2f82c1efcfd4ab335ff86cd4c04028b` |
| `libavformat/metadata.h` | 4.4.5 | upstream | `a6d1b669e79565759237244e8cc8bf1f44a9fb5e14589bfa99a39aa830b8bbec` |
| `libavformat/mux.c` | 4.4.5 | upstream | `ae36e2468049ae2f0e3f7e5a657640fd7531d4cf389090668ad1ecaff7fe8046` |
| `libavformat/options.c` | 4.4.5 | upstream | `29a3b318eb8a248735c764e5183aabf7060ffb1daa81d7f52063ade97cd44916` |
| `libavformat/options_table.h` | 4.4.5 | upstream | `b0060f2212bc08eb192f970561f55528639cd95c7090f4854635f1f40081a63d` |
| `libavformat/os_support.c` | 4.4.5 | upstream | `d2204a6ba65ee2977332bc217ea33caa1990f72381760a7db7abf09983795358` |
| `libavformat/os_support.h` | 4.4.5 | upstream | `bd809bf2977e9be1e1c950b27297527f362350d545b558ade543fb45ba43b3b0` |
| `libavformat/protocols.c` | 4.4.5 | upstream | `1d22daacdb8d2c30cce7ea9f3cfc0c0bb2e4ecdfdbe34a09f5971f51bc7470ae` |
| `libavformat/rdt.h` | 4.4.5 | upstream | `a082f9467a606fa6eb58e207348f0236db635897783e3b0eb676f1e79327cfbd` |
| `libavformat/riff.c` | 4.4.5 | upstream | `3aba3e94adc1fb3128d8127562585d160266ad6e2529061c1afc9b602a70792b` |
| `libavformat/riff.h` | 4.4.5 | upstream | `1b58595894a9373c7acf7de77cca0d3094967cb157a08f7acb6a98027c870e4c` |
| `libavformat/rtp.h` | 4.4.5 | upstream | `3c8faed6686f92ab91d3d68c6954d4c907e510d323da6b33e3aea5c50a0387f3` |
| `libavformat/rtpdec.h` | 4.4.5 | upstream | `82b628677ef5650832bfaeccb8259769e2ab97cd720d39200fa06aa7ef6e7315` |
| `libavformat/sdp.c` | 4.4.5 | upstream | `35ce624cb63c80c88dfdb860f55b548d275fe71c2da1b2a1762941d47e3ea52f` |
| `libavformat/srtp.h` | 4.4.5 | upstream | `26321849dc0557e00786ae985547a520150a93312b3ebb014149d2ea0e987f41` |
| `libavformat/url.c` | 4.4.5 | upstream | `ac9bb5c576eba8da2c3a6c0e33f3f601c641c106c39f1ed06e02ff6d3d1b1493` |
| `libavformat/url.h` | 4.4.5 | upstream | `35bf3d052ed0e11c54eb2358cfa8d58694c08d228c667a56196a33a30f27c598` |
| `libavformat/utils.c` | 4.4.5 | upstream | `9ba3af386d687a1245b51f6a9e7286f0a36417463ad8db5701f33f6ac84c0585` |
| `libavformat/version.h` | 4.4.5 | upstream | `3406a75cb37cd52d9b6cef0b1da21d392bfb80a2db1c8d81c4f87635fb55d883` |
| `libavutil/adler32.c` | 4.4.5 | upstream | `f2e9f66b1ba9b2f61ee9d54ae57611fbf693e8d686a72515733fa5a03b9f063a` |
| `libavutil/adler32.h` | 4.4.5 | upstream | `2f10f872a345b73aa46f34f1c4edaaeb2112fad089cef96bf6dab6f869ca30e2` |
| `libavutil/aes.c` | 4.4.5 | upstream | `41a700564f73e65476de139eaa87f896f88137798c400cf64987e129724e9cbf` |
| `libavutil/aes.h` | 4.4.5 | upstream | `36644cefd472da0aa2f88871ded8949ec91eb4ec252fd7d25e5d94c4db229139` |
| `libavutil/aes_ctr.c` | 4.4.5 | upstream | `512630caf0bb808a244d62666f162d4e0207d230bad9edea08c5628187e9a066` |
| `libavutil/aes_ctr.h` | 4.4.5 | upstream | `3687d7cc50d48d3c74c7bd4cdb4ea89b5d947fdb9d5e66e7eacef656a41cec3a` |
| `libavutil/aes_internal.h` | 4.4.5 | upstream | `8920bbc5ab2d388f4188693fc6d4475a5919eb3666bf144b16f937d83051b99b` |
| `libavutil/attributes.h` | 4.4.5 | upstream | `5579591da44aa6d523ae4211d157abb503075ea818e49a8dc4e31c5933f79a58` |
| `libavutil/audio_fifo.c` | 4.4.5 | upstream | `2b39cf2ccc7fb1851aade7e36709bc7dd3ce75d7d44ae30b9456b420c87c7d0e` |
| `libavutil/audio_fifo.h` | 4.4.5 | upstream | `a11be7a6e84da1f82e2c771faffe4d20ba79d11299ee32fe8667d005c305dd2e` |
| `libavutil/avassert.h` | 4.4.5 | upstream | `a067aceabf8c8998393bbd7ab3c3949e041948c6e9672dc22295b975a177c634` |
| `libavutil/avsscanf.c` | 4.4.5 | upstream | `4776340fc0882f3ea2b242e592631a01cc2466209d1c2b22be4dc6856875dfd6` |
| `libavutil/avstring.c` | 4.4.5 | upstream | `fe6c51a156d3000e9ff4d16f547eddcd4fcdb445fbc908f2897b98e5b5016a71` |
| `libavutil/avstring.h` | 4.4.5 | upstream | `34d277cbf6e5031150edcac9566a8925c79b1c79d36fd35503ba98c39163eb19` |
| `libavutil/avutil.h` | 4.4.5 | upstream | `5d868e4d3340fccd511662b67eb4e28febd23e4eb28466d57a7e277228d53baf` |
| `libavutil/base64.c` | 4.4.5 | upstream | `04a0143025e1b038e02c90e83e37f339ab4814f1ad56cc1b7a1454f3d1aca246` |
| `libavutil/base64.h` | 4.4.5 | upstream | `81ac13d23f3744fe85ea2651ce903e201cd55fc63fcdd899d2cfe5560d50ef3d` |
| `libavutil/blowfish.c` | 4.4.5 | upstream | `896d100a9000a08d02b6bf15a0f9ef863cc64e3f115e9af439220a9816e8f48d` |
| `libavutil/blowfish.h` | 4.4.5 | upstream | `b955a63c60c8b3be0203ec6c3973f9084d848cf884fe56cd56088301aeef7992` |
| `libavutil/bprint.c` | 4.4.5 | upstream | `3f287775db19cf82eff1f3be22f9f23b7eab7b53ae3b5e0bf140c10d4de584a6` |
| `libavutil/bprint.h` | 4.4.5 | upstream | `c4040dabbc4310b612834e6884f73119850704431a320e9b157275fca99b7066` |
| `libavutil/bswap.h` | 4.4.5 | upstream | `7d6432122fcb3a261f037a4323738301a5a6b50ebe80940749a9c9704a56bc3c` |
| `libavutil/buffer.c` | 4.4.5 | upstream | `9a8105fc1b3c1f0feafea68d4ba809e473a0cc5afae5e6db35aea6441b009713` |
| `libavutil/buffer.h` | 4.4.5 | upstream | `6fd37a6f260bae80015a07cbf2e418a929dd4cfd0d8d39f69f96047f8521cc2f` |
| `libavutil/buffer_internal.h` | 4.4.5 | upstream | `b149937296c7aa3319988c525b3a1f092ca81455c0b416d4cc528b67819e4de8` |
| `libavutil/camellia.c` | 4.4.5 | upstream | `a4530170aa16fb816deb8cab73c8034ed7f6e8ba9c6f4ebcc7eadbcf1121ab5f` |
| `libavutil/camellia.h` | 4.4.5 | upstream | `78e8569378757df3f33b5217b2b3bcace1abd970e56e97fa9855e22c86a13822` |
| `libavutil/cast5.c` | 4.4.5 | upstream | `ba4bc64fe2bda4309c79d97ab059ad43eb2df239cc50523d2e4536571f9fae26` |
| `libavutil/cast5.h` | 4.4.5 | upstream | `05b2e13aecaa0adbb470081a689f45baffb8e03a71997c31f37a22ea4e383a60` |
| `libavutil/channel_layout.c` | 4.4.5 | upstream | `653a68b1433d5fe2caf6a4db826a5aacea8c73a3a9acbce93d67e4e1ef2f6177` |
| `libavutil/channel_layout.h` | 4.4.5 | upstream | `f59ee84455dc0b37d61ebb225123f5311cd5fd1161a62f120aab9c31d2b64c0d` |
| `libavutil/color_utils.c` | 4.4.5 | upstream | `a9ea2b67d43bde6b49066a24dbac40e35ca88d7daccec67da32e9f71fbeea8df` |
| `libavutil/color_utils.h` | 4.4.5 | upstream | `8138fec240abadc2aa316ff091b0b29f883ff0fef9780db57d702e44693aabdb` |
| `libavutil/colorspace.h` | 4.4.5 | upstream | `fd5b99c2b5a8dff0ff012ca249e1ce5f81c2e645fb96358b2cb1360a2e4e89a8` |
| `libavutil/common.h` | 4.4.5 | upstream | `9a229b2ef3c930961062a40807c6c689e250128a32dcb569c29ddc8fa5be002a` |
| `libavutil/cpu.c` | 4.4.5 | upstream | `9f5c4f5afb73716b923bf9be130a9f4d77fe16dd2125e73cd9dc7340756168c3` |
| `libavutil/cpu.h` | 4.4.5 | upstream | `a994aae78e15b62be62f10e6a393ee694eb07dfdd37c6fbd5f19e703114480b4` |
| `libavutil/cpu_internal.h` | 4.4.5 | upstream | `f8fe3bcd3bd995ff607350005afa178e8d88fb9abcefcd2ddccb166ddc4c49fe` |
| `libavutil/crc.c` | 4.4.5 | upstream | `a024641adfa729aec6a29111edd85275da2da37cc0d4f6263ea44794deb8bf34` |
| `libavutil/crc.h` | 4.4.5 | upstream | `8c9d577abb491f244c1f2c2d46b5bb25a216ea4b3826f2b3d727f956edf0a155` |
| `libavutil/des.c` | 4.4.5 | upstream | `85e901906391bd5c27ddcd233f81639d7d6bf15717fcc86cbf80a7989e577eef` |
| `libavutil/des.h` | 4.4.5 | upstream | `aff467bd102466db2f73ba2fa9c652a02b7c80daa5d7906c8dfa2dee9448d469` |
| `libavutil/dict.c` | 4.4.5 | upstream | `a55ecec218c3580bf316c8b1da2d0dd148948484dc474b598afddd4e93cab1de` |
| `libavutil/dict.h` | 4.4.5 | upstream | `b8f3d9d4f4e59c77fede23eef817e5821608151f86cd8dfffb4b81c877d973c8` |
| `libavutil/display.c` | 4.4.5 | upstream | `480c11c6af8c98529ddb85b40d1a2167602b44f721ca8876d42c990f3f88878e` |
| `libavutil/display.h` | 4.4.5 | upstream | `c1f7f1151190de1e96fe998e245aae498e8f776f658ac3e566b24fc56de43866` |
| `libavutil/dovi_meta.c` | 4.4.5 | upstream | `b2cd72435bc602f07696f68264ac045987312b91877c7861ea262aa5b50ad13b` |
| `libavutil/dovi_meta.h` | 4.4.5 | upstream | `fea1246ff049fe55c80dbf4fc149736640c9ecb3f750ce13dac748ddb41482d0` |
| `libavutil/downmix_info.c` | 4.4.5 | upstream | `05766fbae2a0e326e7f51de8f3d27386a2a1f0bd26800b93653ccfb809c7cd0a` |
| `libavutil/downmix_info.h` | 4.4.5 | upstream | `2fc23ad8f0750d82fcd6aa3b653998e2ea9721f9d1664df7b6cb80e93d7fa3aa` |
| `libavutil/dynarray.h` | 4.4.5 | upstream | `d94e00c37b220c230b23322a9e1fe24d092eda6ef2353953009727652dd1ee51` |
| `libavutil/encryption_info.c` | 4.4.5 | upstream | `ea139899818357c4ca458aa2117e17663b1413b1c0b0cadc2bf11f244d0c5e95` |
| `libavutil/encryption_info.h` | 4.4.5 | upstream | `ccc3a4a889b8a3c5aaf37b9fb2407bcdf23a065487c7cba718518a517c463b18` |
| `libavutil/error.c` | 4.4.5 | upstream | `9a69dfa81739da5fd8fa1f6fc86be68e334c20ad65738e8ec45857631234c638` |
| `libavutil/error.h` | 4.4.5 | upstream | `cd530a990c8949e867f05e08e4de07c2df170d435707a73679fe5fe53bb3389e` |
| `libavutil/eval.c` | 4.4.5 | upstream | `3a6d376394916414454c129a0b425f812a089c881a492a7265265d44b6d5078a` |
| `libavutil/eval.h` | 4.4.5 | upstream | `3b720c39b0ce8bb2342d8b224c4bc20d8e07e20de73d4292b1f6d279ba1da300` |
| `libavutil/ffmath.h` | 4.4.5 | upstream | `522d6f0b024ebd05a1f4868439a5513321b45b54e1cae387b430da2acefe66ff` |
| `libavutil/fifo.c` | 4.4.5 | upstream | `8149bc0e2df81c461c8f009c8a1350d0ad74d3cdaa19cfec9f87c885807828db` |
| `libavutil/fifo.h` | 4.4.5 | upstream | `d8837e2675b3e4380e60857e94150713e612ea34f3da1868515d7449f05f1fbc` |
| `libavutil/file.c` | 4.4.5 | upstream | `8089ca8c7ba8d6abfb87086f9ca0881f696359907f4a6766d6b18d9aba9eda36` |
| `libavutil/file.h` | 4.4.5 | upstream | `2041d9df9579033df30b93d0a9d7eff2d7c8b684026d8741abca62f386646fc8` |
| `libavutil/file_open.c` | 4.4.5 | upstream | `027d376141f1bfb89058fd3b175d9c8035b8621b870f4f918e1a7cf91a3dccc8` |
| `libavutil/film_grain_params.c` | 4.4.5 | upstream | `253f4de314d55896a496272cd164c60f4c36a92f8fa88d6061d8d484cb18dad8` |
| `libavutil/film_grain_params.h` | 4.4.5 | upstream | `ba6431a0d3aab51fd732b31e14ed86fa10d255ffa7204491226a0640fe0da89c` |
| `libavutil/fixed_dsp.c` | 4.4.5 | upstream | `44178033501d235de45e59e7b76d4d4d5ef11ae8498fe0b706ab601e4e1b7d57` |
| `libavutil/fixed_dsp.h` | 4.4.5 | upstream | `b449690c6f70b287fcb708949f1bb2b9ba11743a09e45bd87ce0bcfb33b1f1bf` |
| `libavutil/float_dsp.c` | 4.4.5 | upstream | `1ad28eb6c1b831a2d0752fea83957ac66aea96c7ba5c8c707a773ab150cf5670` |
| `libavutil/float_dsp.h` | 4.4.5 | upstream | `9d69f6dc6d186dd124228398cb7dd7facb4aa2856c6b4e6cdb9fbdd1121510d1` |
| `libavutil/frame.c` | 4.4.5 | upstream | `482fba759585cd00b60e622ce2349346b8f081a999d85d59935abe5f78b23238` |
| `libavutil/frame.h` | 4.4.5 | upstream | `67632470cbcf8b413f84323bd9393f728c6ee83e0dd03537ebe813114ef898de` |
| `libavutil/hash.c` | 4.4.5 | upstream | `0ce2d13d8249d8029d75e60d74073aa0646994befcb978517817ee404e2c4fcd` |
| `libavutil/hash.h` | 4.4.5 | upstream | `f02d1014a9f16380a99c19acf42fe7fe67d61ba410b0aab113f32eee1ac7b7dd` |
| `libavutil/hdr_dynamic_metadata.c` | 4.4.5 | upstream | `03324eee700ae77c9ade30049ac3014d268bfb464aa6650dc4cffac266eb20f3` |
| `libavutil/hdr_dynamic_metadata.h` | 4.4.5 | upstream | `9a6ff1740d7c46575e19ac812615522001d44d47617e0e55e1515f2367dfa10d` |
| `libavutil/hmac.c` | 4.4.5 | upstream | `c5f359761c73e98532f3749dc0b1650d576fe9d117fcb4863d4259735ac73fad` |
| `libavutil/hmac.h` | 4.4.5 | upstream | `47dcbfb72349596901070b2ed57facf1e02efd9fc91e8633f93a392ede671e2e` |
| `libavutil/hwcontext.c` | 4.4.5 | upstream | `b198a4e0a8ecc6a80941947f31184897f60fd8e8d9d39f8ab6eff7c85fa12017` |
| `libavutil/hwcontext.h` | 4.4.5 | upstream | `3c16d0ae1d7c52e82c6cdef20c530d10f401b56d16462339aa9256ea7aee2bee` |
| `libavutil/hwcontext_internal.h` | 4.4.5 | upstream | `a782131b0b457110601cb671dff934b7365cf5ccd9e496559fcf32c553c66852` |
| `libavutil/imgutils.c` | 4.4.5 | upstream | `827eea0af0c1d3c285b566e7474f522ec67184695e7ad175b834d2d7c5520d31` |
| `libavutil/imgutils.h` | 4.4.5 | upstream | `cdadd7eb61a9594ffc19ef5f43899370c359cbe2aa32ffd7e5333cd80cf01284` |
| `libavutil/imgutils_internal.h` | 4.4.5 | upstream | `5a802569b1d673bb44593170be3ad1cd52c36b9f010906a2a3d62125645bc3b3` |
| `libavutil/integer.c` | 4.4.5 | upstream | `c2f9f5c49a3744017b4ce3dbcefa97423333f44509d19cb4a581b6db3f0ecdc7` |
| `libavutil/integer.h` | 4.4.5 | upstream | `e8bb9d8ff3b96c7d811afd813807671cb931db7516df8a6704b27017e1616ead` |
| `libavutil/internal.h` | 4.4.5 | upstream | `151ab64199c4108d1a70b5234ae786f1aecce18036daa3d8ac744f188740f132` |
| `libavutil/intfloat.h` | 4.4.5 | upstream | `3a29e4eebc8c269cfd867b96de91d8231773d392c12a8820e46eaba96d2b4ca1` |
| `libavutil/intmath.c` | 4.4.5 | upstream | `14c8372ee5347436f753eab76f25578e44f0631ee038ecac9c587700120ac9c2` |
| `libavutil/intmath.h` | 4.4.5 | upstream | `905900f0d1f87ed265d2ff3db42fd9083212cd936f8d15bd384a2c4a03e46957` |
| `libavutil/intreadwrite.h` | 4.4.5 | upstream | `61f5c70a02b95624756cc191c0c9d1c232219d37c051b4f33d662dfd33233958` |
| `libavutil/lfg.c` | 4.4.5 | upstream | `3e2be41ae4ebe652ca9f1e6dbe64e99290acc00e0801f20331f1ed8831085a04` |
| `libavutil/lfg.h` | 4.4.5 | upstream | `e2b65dc748b82ac20d298809cb1f839a4532b59b8acc78a64f0f9f80348ad516` |
| `libavutil/libm.h` | 4.4.5 | upstream | `152e0a524cb4fa68831ddbe6ef1dc08e8a71cc87775d25f264a49eb991680da1` |
| `libavutil/lls.c` | 4.4.5 | upstream | `1ee61c5d2ea40488b0f0b3dd47b1f14f13d8ecabf7b20fc458ad8b9ea1168725` |
| `libavutil/lls.h` | 4.4.5 | upstream | `71ecc081af068ce6718d1edf77c0c0eb7aa19b6de58007c8d08aadb75261776e` |
| `libavutil/log.c` | 4.4.5 | upstream | `16d6768591dbea6976ab2bbc62c114fd8c12b8130f021eba3a3ea51b877d5291` |
| `libavutil/log.h` | 4.4.5 | upstream | `a2de7f9915057670e0e9a48326107072d0ded1e3c7d41f29103ea06f9d0f1274` |
| `libavutil/log2_tab.c` | 4.4.5 | upstream | `825d10534b8851fa86761b28b06bec0a854c264c23cbcc144f4086ce5992781c` |
| `libavutil/macros.h` | 4.4.5 | upstream | `7fd8514cbe4b6ef025b0f5cc3b752e2c3940e22f4945cf6e6372653b6e3d2bca` |
| `libavutil/mastering_display_metadata.c` | 4.4.5 | upstream | `6d64938c0fa3a4e61e9bca825a95e846649abf8759bf3bbeec6954fe898e92b2` |
| `libavutil/mastering_display_metadata.h` | 4.4.5 | upstream | `9d5743a42306ac0158e26248a1281ae8be9ebfeb02e67f14e0e6ae770a543a65` |
| `libavutil/mathematics.c` | 4.4.5 | upstream | `fced0cd35aa4aea3858958e0c550bdc9eb0fd9933de628f83fd6d2e52c224260` |
| `libavutil/mathematics.h` | 4.4.5 | upstream | `acc8d41bb9429b66c1d261380f3fdbf53959696a03cce34d516300379ebd46fa` |
| `libavutil/md5.c` | 4.4.5 | upstream | `4878a2f167b9ce830606c5ff740cf04b6a4bdaf9304b16822aace56559b186b4` |
| `libavutil/md5.h` | 4.4.5 | upstream | `435edd1b3c07f8afb9f73c0a80b362a8cf439049ae3aba55b106edb055aac10d` |
| `libavutil/mem.c` | 4.4.5 | upstream | `7e965f7aa29f393243b18df96a2031ea7f34e2f397d6326e15e31dc3cf29c076` |
| `libavutil/mem.h` | 4.4.5 | upstream | `2627c3903b04c29ade0d9d015edced178cb05e22e04b38aed6fc74aa58229d57` |
| `libavutil/mem_internal.h` | 4.4.5 | upstream | `f31a7c033140ed88d4736242162e22c9065ce9bb7a078c3351bb5ba9f9868fd7` |
| `libavutil/murmur3.c` | 4.4.5 | upstream | `8a64e358451cd7342fc200b2186db928aac3a9ba9d6f2f4cac15c67d51233c78` |
| `libavutil/murmur3.h` | 4.4.5 | upstream | `4145a1bfc16b71816b977372d348283ad69f5ff59042d7fc811fd3c3a27b577b` |
| `libavutil/opt.c` | 4.4.5 | upstream | `06164df87d9498d09237ac30762ed52d0ea44c2ba022d473ade7dd85172132e6` |
| `libavutil/opt.h` | 4.4.5 | upstream | `97039a530c44143d9191955366b031a181192e9f09f4d8bb494a2dbe6f46104b` |
| `libavutil/parseutils.c` | 4.4.5 | upstream | `ca53f46824d623705bdcc16277bb45e3698633e01d852d7bf9ac6d42f333c98a` |
| `libavutil/parseutils.h` | 4.4.5 | upstream | `dafb4321ecbd52930d3900d8d22b2d1714b0375622aeea4acfdf8a0a4b6ee03b` |
| `libavutil/pixdesc.c` | 4.4.5 | upstream | `315489469db2727ac7d63a0c1353de78ac5eff1ce7b93b72fa7244063922640f` |
| `libavutil/pixdesc.h` | 4.4.5 | upstream | `2350ac3098c911c6ee3c6049ad4b46b8217f1773b0ece363a88be738e1932c03` |
| `libavutil/pixelutils.c` | 4.4.5 | upstream | `ccc166c9fc257b5d2b47c6b675ed88815adff243de2c775c865fe618a45bb33a` |
| `libavutil/pixelutils.h` | 4.4.5 | upstream | `c011fc734af1dc54ee933456b15f84ecee65cfe1a24ee16f90b41e4ed98e55c1` |
| `libavutil/pixfmt.h` | 4.4.5 | upstream | `108cca4aca94a89cb04c1e9542f71ec03b27ffd305e478827159d6dfb9b105e3` |
| `libavutil/qsort.h` | 4.4.5 | upstream | `8b533441dbd78070ac2441ec965315c5328386c4716982c554353a8e56e4df8d` |
| `libavutil/random_seed.c` | 4.4.5 | upstream | `9916eff0ee88225e1ce42e61c4d6af1411e67f946ac99e51fde349804b82aafb` |
| `libavutil/random_seed.h` | 4.4.5 | upstream | `78b238cd2dacd863879052ca3b1405c314aab220f63b076602f10bf321974ac5` |
| `libavutil/rational.c` | 4.4.5 | upstream | `f8d344ff41ed9ed6275b970de2b938d6ad47dcdf11b657dd79984677553886ca` |
| `libavutil/rational.h` | 4.4.5 | upstream | `e93be0a8ca65b6b0a2c40384fa4ec9e92141136f9be6dad13b506b912379b578` |
| `libavutil/rc4.c` | 4.4.5 | upstream | `4c70916e5fd9eeac69471716c33ab7286fa85562e888d6fa1faea7b304ac7d4a` |
| `libavutil/rc4.h` | 4.4.5 | upstream | `74610fdb46f20ba5dac1edd1da2f2d6d837ac4c5746aa9efb16c9c147f39ffe8` |
| `libavutil/replaygain.h` | 4.4.5 | upstream | `4ec82edbdc4e5493fba3cae6a27566f0f15d1399ccf16e25073ffd50ba8187ea` |
| `libavutil/reverse.c` | 4.4.5 | upstream | `1e7908e98aab981c801d6b016a1417d505c998ec8e91a8e1bace6b44a8813c85` |
| `libavutil/reverse.h` | 4.4.5 | upstream | `7021f8d31b74233859d159ef8108ebe19d2e5e30c2025a728f23009e3233cc9e` |
| `libavutil/ripemd.c` | 4.4.5 | upstream | `967d61e832babafc077c24d3a530c77c7d125cf991b490c2c04d466c743d1be9` |
| `libavutil/ripemd.h` | 4.4.5 | upstream | `79ec000004203c65fc3e6257e7189c4b79c73a1bd22f2e7de1ad348a8d19033b` |
| `libavutil/samplefmt.c` | 4.4.5 | upstream | `4398cfbf2dcc96161af33fa4b8aa5d74054c4ee32b08e08e9b5d739b5973201a` |
| `libavutil/samplefmt.h` | 4.4.5 | upstream | `e92c47e4aedb439ccb630e46e80ef884c848ca2b7baeb64b1050802312751e0d` |
| `libavutil/sha.c` | 4.4.5 | upstream | `5eeccdc66851c312c9d7945358570f55d96e954c6cb9c940f20278d3236bf632` |
| `libavutil/sha.h` | 4.4.5 | upstream | `7ae6876df76d49be52b7257a6bcc03406bb44946a302588774ce11aed25b3bff` |
| `libavutil/sha512.c` | 4.4.5 | upstream | `5b9c1a703a1607f8179a5dab77c6dd25093aee7350d683cc316ea7de92dedb9c` |
| `libavutil/sha512.h` | 4.4.5 | upstream | `1f3c46f73d81df4bf5724c0892cf8ef9bbfe93a408c5719c14f044c59744e7e9` |
| `libavutil/slicethread.c` | 4.4.5 | upstream | `b85daf291945ede4f1e2064d2b7438c10244f8eb00562b2f172434bfdc80b568` |
| `libavutil/slicethread.h` | 4.4.5 | upstream | `790fbd5e84ca486fc26e420203d90a0a6ca113dc1b0dab052aa9fd4310962611` |
| `libavutil/spherical.c` | 4.4.5 | upstream | `e00b38d9c76b90f84d0a7e676e016511dfec0b7004e71688aa9bd155c65a97aa` |
| `libavutil/spherical.h` | 4.4.5 | upstream | `e8e02f113e48665bbe3fd610617b4ac0dc945fffca78d50fa81bd22e725e5576` |
| `libavutil/stereo3d.c` | 4.4.5 | upstream | `a7a0ab4b51b56811b724458975056c0ff6d6271479c1b6226d03046677c59f6c` |
| `libavutil/stereo3d.h` | 4.4.5 | upstream | `1b841852957b05963deefaee454c5adef1a58e049bbca3cce4888dc3c09b7359` |
| `libavutil/tea.c` | 4.4.5 | upstream | `1f907e2edb8807feab43762b695428d2249ec2eb62755fddc0baf7d895bfe492` |
| `libavutil/tea.h` | 4.4.5 | upstream | `3c1e93c566630bb4eeedad3ef3c8719bd6050081ac1c764b1fde81aba4969076` |
| `libavutil/thread.h` | 4.4.5 | upstream | `49f19796bdd659700724a0f0df1e841ed68f5efea2d086f25748ccbe9ca6a42e` |
| `libavutil/threadmessage.c` | 4.4.5 | upstream | `3b163e1457ea772a382c05a8e07f8c41db41954ae68c3c62ba54fada5c26d3e2` |
| `libavutil/threadmessage.h` | 4.4.5 | upstream | `9bb242d7adc48662b947726843108aff7c34547d7a4a0d0e6f58f54a00fc4c9f` |
| `libavutil/time.c` | 4.4.5 | upstream | `e433f3f7563a94bd4cc661532de45de4096bea74775380ee2b9cd591a7728a86` |
| `libavutil/time.h` | 4.4.5 | upstream | `40e11fa242e0585996753affb054443e78be25919b7c3063042d0aaff1656760` |
| `libavutil/time_internal.h` | 4.4.5 | upstream | `a67628259c30eb05cb0c167f145dc7c31fafeaa5ba85da994645ea791f7bdb58` |
| `libavutil/timecode.c` | 4.4.5 | upstream | `0f05fb7f9716758c5ad58d722f5b9e48dfe52491013efc61072a7872ff3b4a25` |
| `libavutil/timecode.h` | 4.4.5 | upstream | `afd0a634b1abcb282c694ae6c43f0412fe2ccb37fb3f08433af33779ea9e572e` |
| `libavutil/timer.h` | 4.4.5 | upstream | `6166677f38856c4dfe3c5d74e42bc5a02d4eddf819a9b4cdbf1cafb3a0b14480` |
| `libavutil/timestamp.h` | 4.4.5 | upstream | `c4753df37c8b0e63e99042007d5836b954ce825913642c57cc7c58b4a52d0273` |
| `libavutil/tree.c` | 4.4.5 | upstream | `75912374c61a037c2742df18778106387dc4a0abbe0394e84bcdf11d8688c838` |
| `libavutil/tree.h` | 4.4.5 | upstream | `fb371063da19c9052aba46b24ac62b1b9dfaed7911bf7408d3ae6916a6e9dbc4` |
| `libavutil/twofish.c` | 4.4.5 | upstream | `a3d328b0204256818c5afd9d6c47001bc0dce2b19a0b6c15644d724621b2ffb2` |
| `libavutil/twofish.h` | 4.4.5 | upstream | `f6823a45af3a076bcf3f3f3361f1fa6b7aa0ee85a75ca0e8480b9b27b4532189` |
| `libavutil/tx.c` | 4.4.5 | upstream | `c143d5b62270a18f3413b189c0233f0ccd46f0342f47f996208496681d14207d` |
| `libavutil/tx.h` | 4.4.5 | upstream | `cd1207f8a5cd401e41e312d23d506e2a2e964646e2a6d7284decf25dfe85e577` |
| `libavutil/tx_double.c` | 4.4.5 | upstream | `b206489bfc9ed4adf832915ccd97ccdf19214dee39500ddd6a23a8c7916e8f65` |
| `libavutil/tx_float.c` | 4.4.5 | upstream | `52f854b317d0e4fc8360332a0b1a478af6adb1c8a5a0bd4c6c6af880106ce75c` |
| `libavutil/tx_int32.c` | 4.4.5 | upstream | `8f42ddaf87afba8e92d8a232bcdb0c48ab7978a9ec18d8325c24e9034103b4b3` |
| `libavutil/tx_priv.h` | 4.4.5 | upstream | `c0c8dc4d740e2f85a1e62f9a5769626c56439df0fa09ee91663be5c1f49344db` |
| `libavutil/tx_template.c` | 4.4.5 | upstream | `838deaf87cd263d057ec5f8f858e1770178345cc46d5ea692f988d7e7710fde5` |
| `libavutil/utils.c` | 4.4.5 | upstream | `7d3626eda58fd8c24f1eb0926abf5e6b068d72d83dc42a444b39dce0081074d1` |
| `libavutil/version.h` | 4.4.5 | upstream | `a39e6a9b5c3169f712e0e70ebbf096ca22e78f332a62948ee1d1e0af9c2d6a91` |
| `libavutil/video_enc_params.c` | 4.4.5 | upstream | `da051f7a32a736c33fb7f821985027d051709b936f8fea157d7bade14f0f4ec2` |
| `libavutil/video_enc_params.h` | 4.4.5 | upstream | `da9981247f7839abc4f0d117fe3bb547350cd2985dc17e3984d80258ebc73d60` |
| `libavutil/wchar_filename.h` | 4.4.5 | upstream | `89c6008bfe423418096514756d680860da95ece68fa683b17115e7a2d0655ba2` |
| `libavutil/xga_font_data.c` | 4.4.5 | upstream | `c3ae820e5049fb9b897d93d745e210a5526dba06c432baddc4f4cefb57f888f8` |
| `libavutil/xga_font_data.h` | 4.4.5 | upstream | `7121bbd4062c6480ce5d830267cb4bec0b5c9eff549834c49f51d06c85255921` |
| `libavutil/xtea.c` | 4.4.5 | upstream | `1a317ab7b8e2933b414ed79c9266036d9d371a1e4750f2b9d2dcde56aa14b8ec` |
| `libavutil/xtea.h` | 4.4.5 | upstream | `2eb91f780cc4ad86095e4ebbce453475d40f4e9b8737d52bdf20a068dfafcdf0` |
| `LICENSE.md` | 4.4.5 | upstream | `cb48bf09a11f5fb576cddb0431c8f5ed0a60157a9ec942adffc13907cbe083f2` |
| `README.md` | 4.4.5 | upstream | `23acb64dd26d33cd86abb0813de8956e49df569c5d7e1768310732b3cc23998e` |
