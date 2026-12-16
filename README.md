# darling-libiconv

## Upstream URL

https://github.com/apple-oss-distributions/libiconv/tree/libiconv-59

The tree under `libiconv/` is **GNU libiconv 1.11** as Apple shipped it in `libiconv-59`
(Apple's `iconv.h` says `_LIBICONV_VERSION 0x010B` and its `NEWS` ends at "New in 1.11").

`libiconv-64` is Apple's **last GNU-based release**, and it is byte-identical to `libiconv-59`
in every source this repository compiles — its only change is a whitespace fix inside an XML
string in `libiconv.plist`.  Everything from `libiconv-80` (2023-09-20) on is a **different
implementation**: the citrus/NetBSD `iconv` with `citrus/`, `csmapper/`, `esdb/`, `i18n/`,
`libiconv_modules/` and the `mkcsmapper`/`mkesdb` table generators.  Adopting Apple's newest
release (`libiconv-115.120.2`) is therefore a porting project, not an import, and is left to
its own round.

`CMakeLists.txt` and `darling/` are Darling's own.  The build compiles exactly three files:
`libiconv/lib/iconv.c` (into `libiconv.2.dylib`) and
`libiconv/libcharset/lib/{localcharset,relocatable}.c` (into `libcharset.1.dylib`).

What adopting Apple's newer implementation would take, measured from Apple's
`libiconv.xcodeproj` at `libiconv-115.120.2`: **34 build targets** - the `libiconv` library
(33 sources), `libcharset`, the `iconv` command line tool, and about **25 loadable
modules** (`BIG5`, `EUC`, `EUCTW`, `GBK2K`, `HZ`, `ISO2022`, `JOHAB`, `MSKanji`,
`UTF7`, `UTF8`, `UTF8MAC`, `UTF1632`, `VIQR`, `ZW`, `UES`, `DECKanji`, `DECHanyu`,
`iconv_std`, `iconv_none`, ...) that `citrus_module.c` dlopen()s by name from the
guest's `/usr/lib/i18n/`, plus the `mkcsmapper`/`mkesdb` generators that turn the 499
`csmapper/**/*.src` and 122 `esdb/**/*.src` tables into the `.cmapper`/`.esdb` data
files the library loads.  That is a porting project, not a version bump.

## Updating Source

When updating the source code, make sure to refer to the [`Updating Sources`](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) section from the Darling Docs website. Additional details (if any) can be found in [`darling/notes/UPDATE_SOURCE.md`](darling/notes/UPDATE_SOURCE.md).
