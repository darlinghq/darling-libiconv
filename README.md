# darling-libiconv

## Upstream URL

https://github.com/apple-oss-distributions/libiconv/tree/libiconv-59

The tree is Apple's **`libiconv-115.120.2`** (2026-06-05), Apple's newest release.  It is the
**citrus** implementation - FreeBSD's libc `iconv`, which Apple adopted at `libiconv-80`
(2023-09-20) - in place of the GNU libiconv 1.11 this repository used to vendor, so this is a
different code base rather than a newer revision:

* `citrus/` is the library (33 sources) and `libiconv_modules/` the 24 loadable encoding
  modules, which `citrus_module.c` dlopen()s as `lib<NAME>.dylib` from `/usr/lib/i18n`.
* `libcharset/` is `libcharset.1.dylib`, `iconv/` is the `iconv(1)` tool.
* `csmapper/` and `esdb/` are the table sources and `mkcsmapper/`, `mkesdb/` their compilers,
  but the **generated tables are committed** under `i18n/` (423 `.mps`, 242 `.esdb`, 27
  `.646`, `mapper.dir.db`, `charset.pivot.pvdb`, `esdb.*.db`), so the build does not run the
  compilers.
* `CMakeLists.txt` and `darling/include/` are Darling's own; the three headers there are the
  ones the superproject's SDK exposes as `<iconv.h>`, `<libcharset.h>` and
  `<localcharset.h>`, and they forward to Apple's.

`citrus/iconv.h` keeps `_LIBICONV_VERSION` at `0x010B` and exports `_libiconv_version`, so the
version the SDK reports is unchanged from the GNU library it replaces.

## Updating Source

When updating the source code, make sure to refer to the [`Updating Sources`](https://docs.darlinghq.org/contributing/updating-sources/index.html#updating-sources) section from the Darling Docs website. Additional details (if any) can be found in [`darling/notes/UPDATE_SOURCE.md`](darling/notes/UPDATE_SOURCE.md).
