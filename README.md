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

## Updating Source

When updating the source code, make sure to refer to the [`Updating Sources`](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) section from the Darling Docs website. Additional details (if any) can be found in [`darling/notes/UPDATE_SOURCE.md`](darling/notes/UPDATE_SOURCE.md).
