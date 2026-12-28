project(libiconv)

cmake_minimum_required(VERSION 3.13)

if(COMMAND cmake_policy)
	cmake_policy(SET CMP0003 NEW)
endif(COMMAND cmake_policy)

add_definitions(-DHAVE_STDINT_H=1)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -nostdinc -D__DARWIN_UNIX03 -fPIC -w -O0 -ggdb")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -nostdlib")

add_definitions(
	-DHAVE_CONFIG_H
	-DBUILDING_DLL
	-DENABLE_RELOCATABLE
	-DIN_LIBRARY
	-DNO_XMALLOC
	-DPIC
)

include_directories(
	${CMAKE_CURRENT_SOURCE_DIR}/citrus
	${CMAKE_CURRENT_SOURCE_DIR}/libcharset
)

#
# Apple's iconv is the citrus implementation (FreeBSD's libc iconv), not GNU
# libiconv.  The paths and the per-target source lists below come from Apple's
# libiconv.xcodeproj at libiconv-115.120.2; the data files under i18n/ are the
# ones its generate-i18n.sh produces, committed in the tree, so nothing has to
# be built with mkcsmapper/mkesdb here.
#

set(ICONV_MODULE_DEFS
	_PATH_I18NMODULE="/usr/lib/i18n"
	_PATH_ESDB="/usr/share/i18n/esdb"
	_PATH_CSMAPPER="/usr/share/i18n/csmapper"
)
set(ICONV_DEFS
	${ICONV_MODULE_DEFS}
	relocate=libiconv_relocate
	set_relocation_prefix=libiconv_set_relocation_prefix
)

#
# libiconv
#

set(DYLIB_COMPAT_VERSION "7.0.0")
set(DYLIB_CURRENT_VERSION "7.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/libiconv.2.dylib")
set(iconv_SRCS
	citrus/__iconv.c
	citrus/__iconv_free_list.c
	citrus/__iconv_get_list.c
	citrus/bsd_iconv.c
	citrus/citrus_bcs.c
	citrus/citrus_bcs_strtol.c
	citrus/citrus_bcs_strtoul.c
	citrus/citrus_csmapper.c
	citrus/citrus_db.c
	citrus/citrus_db_factory.c
	citrus/citrus_db_hash.c
	citrus/citrus_esdb.c
	citrus/citrus_hash.c
	citrus/citrus_iconv.c
	citrus/citrus_lookup.c
	citrus/citrus_lookup_factory.c
	citrus/citrus_mapper.c
	citrus/citrus_memstream.c
	citrus/citrus_mmap.c
	citrus/citrus_module.c
	citrus/citrus_none.c
	citrus/citrus_pivot_factory.c
	citrus/citrus_prop.c
	citrus/citrus_stdenc.c
	citrus/iconv.c
	citrus/iconv_canonicalize.c
	citrus/iconv_close.c
	citrus/iconv_compat.c
	citrus/iconv_open.c
	citrus/iconv_open_into.c
	citrus/iconv_set_relocation_prefix.c
	citrus/iconvctl.c
	citrus/iconvlist.c
	darling/gnu_names.c
)
add_darling_library(iconv SHARED ${iconv_SRCS})
make_fat(iconv)
# citrus_iconv.c calls locale_charset() (libcharset)
target_link_libraries(iconv PRIVATE charset system)
target_compile_definitions(iconv PRIVATE BUILDING_LIBICONV ${ICONV_DEFS})
set_target_properties(iconv PROPERTIES OUTPUT_NAME "iconv.2")
InstallSymlink("libiconv.2.dylib" "${CMAKE_INSTALL_PREFIX}/libexec/darling/usr/lib/libiconv.dylib")

install(TARGETS iconv DESTINATION libexec/darling/usr/lib)

#
# libcharset
#

set(DYLIB_COMPAT_VERSION "2.0.0")
set(DYLIB_CURRENT_VERSION "2.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/libcharset.1.dylib")
add_darling_library(charset SHARED
	libcharset/libcharset.c
)
make_fat(charset)
target_link_libraries(charset PRIVATE system)
target_compile_definitions(charset PRIVATE BUILDING_LIBCHARSET)
set_target_properties(charset PROPERTIES OUTPUT_NAME "charset.1")
InstallSymlink("libcharset.1.dylib" "${CMAKE_INSTALL_PREFIX}/libexec/darling/usr/lib/libcharset.dylib")

install(TARGETS charset DESTINATION libexec/darling/usr/lib)

#
# the iconv(1) tool
#

add_darling_executable(iconv_tool
	iconv/iconv.c
)
# add_darling_executable already links system, and uses the plain signature
target_link_libraries(iconv_tool iconv)
set_target_properties(iconv_tool PROPERTIES OUTPUT_NAME "iconv")

install(TARGETS iconv_tool DESTINATION libexec/darling/usr/bin)

#
# the loadable encoding modules
#
# citrus_module.c looks these up as "lib<NAME>.dylib" in /usr/lib/i18n
# (_PATH_I18NMODULE), which is I18NMODULE_MAJOR 5.
#

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libBIG5.dylib")
add_darling_library(libiconv_module_BIG5 SHARED
	libiconv_modules/BIG5/citrus_big5.c
)
make_fat(libiconv_module_BIG5)
target_include_directories(libiconv_module_BIG5 PRIVATE libiconv_modules/BIG5)
target_compile_definitions(libiconv_module_BIG5 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_BIG5 PRIVATE iconv system)
set_target_properties(libiconv_module_BIG5 PROPERTIES OUTPUT_NAME "BIG5")

install(TARGETS libiconv_module_BIG5 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libDECHanyu.dylib")
add_darling_library(libiconv_module_DECHanyu SHARED
	libiconv_modules/DECHanyu/citrus_dechanyu.c
)
make_fat(libiconv_module_DECHanyu)
target_include_directories(libiconv_module_DECHanyu PRIVATE libiconv_modules/DECHanyu)
target_compile_definitions(libiconv_module_DECHanyu PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_DECHanyu PRIVATE iconv system)
set_target_properties(libiconv_module_DECHanyu PROPERTIES OUTPUT_NAME "DECHanyu")

install(TARGETS libiconv_module_DECHanyu DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libDECKanji.dylib")
add_darling_library(libiconv_module_DECKanji SHARED
	libiconv_modules/DECKanji/citrus_deckanji.c
)
make_fat(libiconv_module_DECKanji)
target_include_directories(libiconv_module_DECKanji PRIVATE libiconv_modules/DECKanji)
target_compile_definitions(libiconv_module_DECKanji PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_DECKanji PRIVATE iconv system)
set_target_properties(libiconv_module_DECKanji PROPERTIES OUTPUT_NAME "DECKanji")

install(TARGETS libiconv_module_DECKanji DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libEUC.dylib")
add_darling_library(libiconv_module_EUC SHARED
	libiconv_modules/EUC/citrus_euc.c
)
make_fat(libiconv_module_EUC)
target_include_directories(libiconv_module_EUC PRIVATE libiconv_modules/EUC)
target_compile_definitions(libiconv_module_EUC PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_EUC PRIVATE iconv system)
set_target_properties(libiconv_module_EUC PROPERTIES OUTPUT_NAME "EUC")

install(TARGETS libiconv_module_EUC DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libEUCTW.dylib")
add_darling_library(libiconv_module_EUCTW SHARED
	libiconv_modules/EUCTW/citrus_euctw.c
)
make_fat(libiconv_module_EUCTW)
target_include_directories(libiconv_module_EUCTW PRIVATE libiconv_modules/EUCTW)
target_compile_definitions(libiconv_module_EUCTW PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_EUCTW PRIVATE iconv system)
set_target_properties(libiconv_module_EUCTW PROPERTIES OUTPUT_NAME "EUCTW")

install(TARGETS libiconv_module_EUCTW DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libGBK2K.dylib")
add_darling_library(libiconv_module_GBK2K SHARED
	libiconv_modules/GBK2K/citrus_gbk2k.c
)
make_fat(libiconv_module_GBK2K)
target_include_directories(libiconv_module_GBK2K PRIVATE libiconv_modules/GBK2K)
target_compile_definitions(libiconv_module_GBK2K PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_GBK2K PRIVATE iconv system)
set_target_properties(libiconv_module_GBK2K PROPERTIES OUTPUT_NAME "GBK2K")

install(TARGETS libiconv_module_GBK2K DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libHZ.dylib")
add_darling_library(libiconv_module_HZ SHARED
	libiconv_modules/HZ/citrus_hz.c
)
make_fat(libiconv_module_HZ)
target_include_directories(libiconv_module_HZ PRIVATE libiconv_modules/HZ)
target_compile_definitions(libiconv_module_HZ PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_HZ PRIVATE iconv system)
set_target_properties(libiconv_module_HZ PROPERTIES OUTPUT_NAME "HZ")

install(TARGETS libiconv_module_HZ DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libISO2022.dylib")
add_darling_library(libiconv_module_ISO2022 SHARED
	libiconv_modules/ISO2022/citrus_iso2022.c
)
make_fat(libiconv_module_ISO2022)
target_include_directories(libiconv_module_ISO2022 PRIVATE libiconv_modules/ISO2022)
target_compile_definitions(libiconv_module_ISO2022 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_ISO2022 PRIVATE iconv system)
set_target_properties(libiconv_module_ISO2022 PROPERTIES OUTPUT_NAME "ISO2022")

install(TARGETS libiconv_module_ISO2022 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libJOHAB.dylib")
add_darling_library(libiconv_module_JOHAB SHARED
	libiconv_modules/JOHAB/citrus_johab.c
)
make_fat(libiconv_module_JOHAB)
target_include_directories(libiconv_module_JOHAB PRIVATE libiconv_modules/JOHAB)
target_compile_definitions(libiconv_module_JOHAB PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_JOHAB PRIVATE iconv system)
set_target_properties(libiconv_module_JOHAB PROPERTIES OUTPUT_NAME "JOHAB")

install(TARGETS libiconv_module_JOHAB DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libMSKanji.dylib")
add_darling_library(libiconv_module_MSKanji SHARED
	libiconv_modules/MSKanji/citrus_mskanji.c
)
make_fat(libiconv_module_MSKanji)
target_include_directories(libiconv_module_MSKanji PRIVATE libiconv_modules/MSKanji)
target_compile_definitions(libiconv_module_MSKanji PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_MSKanji PRIVATE iconv system)
set_target_properties(libiconv_module_MSKanji PROPERTIES OUTPUT_NAME "MSKanji")

install(TARGETS libiconv_module_MSKanji DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libUES.dylib")
add_darling_library(libiconv_module_UES SHARED
	libiconv_modules/UES/citrus_ues.c
)
make_fat(libiconv_module_UES)
target_include_directories(libiconv_module_UES PRIVATE libiconv_modules/UES)
target_compile_definitions(libiconv_module_UES PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_UES PRIVATE iconv system)
set_target_properties(libiconv_module_UES PROPERTIES OUTPUT_NAME "UES")

install(TARGETS libiconv_module_UES DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libUTF1632.dylib")
add_darling_library(libiconv_module_UTF1632 SHARED
	libiconv_modules/UTF1632/citrus_utf1632.c
)
make_fat(libiconv_module_UTF1632)
target_include_directories(libiconv_module_UTF1632 PRIVATE libiconv_modules/UTF1632)
target_compile_definitions(libiconv_module_UTF1632 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_UTF1632 PRIVATE iconv system)
set_target_properties(libiconv_module_UTF1632 PROPERTIES OUTPUT_NAME "UTF1632")

install(TARGETS libiconv_module_UTF1632 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libUTF7.dylib")
add_darling_library(libiconv_module_UTF7 SHARED
	libiconv_modules/UTF7/citrus_utf7.c
)
make_fat(libiconv_module_UTF7)
target_include_directories(libiconv_module_UTF7 PRIVATE libiconv_modules/UTF7)
target_compile_definitions(libiconv_module_UTF7 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_UTF7 PRIVATE iconv system)
set_target_properties(libiconv_module_UTF7 PROPERTIES OUTPUT_NAME "UTF7")

install(TARGETS libiconv_module_UTF7 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libUTF8.dylib")
add_darling_library(libiconv_module_UTF8 SHARED
	libiconv_modules/UTF8/citrus_utf8.c
)
make_fat(libiconv_module_UTF8)
target_include_directories(libiconv_module_UTF8 PRIVATE libiconv_modules/UTF8)
target_compile_definitions(libiconv_module_UTF8 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_UTF8 PRIVATE iconv system)
set_target_properties(libiconv_module_UTF8 PROPERTIES OUTPUT_NAME "UTF8")

install(TARGETS libiconv_module_UTF8 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libUTF8MAC.dylib")
add_darling_library(libiconv_module_UTF8MAC SHARED
	libiconv_modules/UTF8MAC/citrus_utf8mac.c
)
make_fat(libiconv_module_UTF8MAC)
target_include_directories(libiconv_module_UTF8MAC PRIVATE libiconv_modules/UTF8MAC libiconv_modules/UTF8)
target_compile_definitions(libiconv_module_UTF8MAC PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_UTF8MAC PRIVATE iconv system)
set_target_properties(libiconv_module_UTF8MAC PROPERTIES OUTPUT_NAME "UTF8MAC")

install(TARGETS libiconv_module_UTF8MAC DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libVIQR.dylib")
add_darling_library(libiconv_module_VIQR SHARED
	libiconv_modules/VIQR/citrus_viqr.c
)
make_fat(libiconv_module_VIQR)
target_include_directories(libiconv_module_VIQR PRIVATE libiconv_modules/VIQR)
target_compile_definitions(libiconv_module_VIQR PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_VIQR PRIVATE iconv system)
set_target_properties(libiconv_module_VIQR PROPERTIES OUTPUT_NAME "VIQR")

install(TARGETS libiconv_module_VIQR DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libZW.dylib")
add_darling_library(libiconv_module_ZW SHARED
	libiconv_modules/ZW/citrus_zw.c
)
make_fat(libiconv_module_ZW)
target_include_directories(libiconv_module_ZW PRIVATE libiconv_modules/ZW)
target_compile_definitions(libiconv_module_ZW PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_ZW PRIVATE iconv system)
set_target_properties(libiconv_module_ZW PROPERTIES OUTPUT_NAME "ZW")

install(TARGETS libiconv_module_ZW DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libiconv_none.dylib")
add_darling_library(libiconv_module_iconv_none SHARED
	libiconv_modules/iconv_none/citrus_iconv_none.c
)
make_fat(libiconv_module_iconv_none)
target_include_directories(libiconv_module_iconv_none PRIVATE libiconv_modules/iconv_none)
target_compile_definitions(libiconv_module_iconv_none PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_iconv_none PRIVATE iconv system)
set_target_properties(libiconv_module_iconv_none PROPERTIES OUTPUT_NAME "iconv_none")

install(TARGETS libiconv_module_iconv_none DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libiconv_std.dylib")
add_darling_library(libiconv_module_iconv_std SHARED
	libiconv_modules/iconv_std/citrus_iconv_std.c
)
make_fat(libiconv_module_iconv_std)
target_include_directories(libiconv_module_iconv_std PRIVATE libiconv_modules/iconv_std)
target_compile_definitions(libiconv_module_iconv_std PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_iconv_std PRIVATE iconv system)
set_target_properties(libiconv_module_iconv_std PROPERTIES OUTPUT_NAME "iconv_std")

install(TARGETS libiconv_module_iconv_std DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_646.dylib")
add_darling_library(libiconv_module_mapper_646 SHARED
	libiconv_modules/mapper_646/citrus_mapper_646.c
)
make_fat(libiconv_module_mapper_646)
target_include_directories(libiconv_module_mapper_646 PRIVATE libiconv_modules/mapper_646)
target_compile_definitions(libiconv_module_mapper_646 PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_646 PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_646 PROPERTIES OUTPUT_NAME "mapper_646")

install(TARGETS libiconv_module_mapper_646 DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_none.dylib")
add_darling_library(libiconv_module_mapper_none SHARED
	libiconv_modules/mapper_none/citrus_mapper_none.c
)
make_fat(libiconv_module_mapper_none)
target_include_directories(libiconv_module_mapper_none PRIVATE libiconv_modules/mapper_none)
target_compile_definitions(libiconv_module_mapper_none PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_none PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_none PROPERTIES OUTPUT_NAME "mapper_none")

install(TARGETS libiconv_module_mapper_none DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_serial.dylib")
add_darling_library(libiconv_module_mapper_serial SHARED
	libiconv_modules/mapper_serial/citrus_mapper_serial.c
)
make_fat(libiconv_module_mapper_serial)
target_include_directories(libiconv_module_mapper_serial PRIVATE libiconv_modules/mapper_serial)
target_compile_definitions(libiconv_module_mapper_serial PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_serial PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_serial PROPERTIES OUTPUT_NAME "mapper_serial")

install(TARGETS libiconv_module_mapper_serial DESTINATION libexec/darling/usr/lib/i18n)

# Apple builds libmapper_parallel.dylib from the same source file as libmapper_serial.dylib
set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_parallel.dylib")
add_darling_library(libiconv_module_mapper_parallel SHARED
	libiconv_modules/mapper_serial/citrus_mapper_serial.c
)
make_fat(libiconv_module_mapper_parallel)
target_include_directories(libiconv_module_mapper_parallel PRIVATE libiconv_modules/mapper_serial)
target_compile_definitions(libiconv_module_mapper_parallel PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_parallel PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_parallel PROPERTIES OUTPUT_NAME "mapper_parallel")

install(TARGETS libiconv_module_mapper_parallel DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_std.dylib")
add_darling_library(libiconv_module_mapper_std SHARED
	libiconv_modules/mapper_std/citrus_mapper_std.c
)
make_fat(libiconv_module_mapper_std)
target_include_directories(libiconv_module_mapper_std PRIVATE libiconv_modules/mapper_std)
target_compile_definitions(libiconv_module_mapper_std PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_std PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_std PROPERTIES OUTPUT_NAME "mapper_std")

install(TARGETS libiconv_module_mapper_std DESTINATION libexec/darling/usr/lib/i18n)

set(DYLIB_COMPAT_VERSION "5.0.0")
set(DYLIB_CURRENT_VERSION "5.0.0")
set(DYLIB_INSTALL_NAME "/usr/lib/i18n/libmapper_zone.dylib")
add_darling_library(libiconv_module_mapper_zone SHARED
	libiconv_modules/mapper_zone/citrus_mapper_zone.c
)
make_fat(libiconv_module_mapper_zone)
target_include_directories(libiconv_module_mapper_zone PRIVATE libiconv_modules/mapper_zone)
target_compile_definitions(libiconv_module_mapper_zone PRIVATE ${ICONV_MODULE_DEFS})
target_link_libraries(libiconv_module_mapper_zone PRIVATE iconv system)
set_target_properties(libiconv_module_mapper_zone PROPERTIES OUTPUT_NAME "mapper_zone")

install(TARGETS libiconv_module_mapper_zone DESTINATION libexec/darling/usr/lib/i18n)

#
# The ppc slice (opt-in, see cmake/darling_ppc.cmake): the libstdc++ of the slice depends on libiconv, and
# the modules are what iconv_open() loads for everything but the "none" encodings.
#
if (DARLING_PPC)
	set(iconv_ppc_includes ${CMAKE_CURRENT_SOURCE_DIR}/citrus ${CMAKE_CURRENT_SOURCE_DIR}/libcharset)
	set(iconv_ppc_definitions -DHAVE_STDINT_H=1 -DHAVE_CONFIG_H -DBUILDING_DLL -DENABLE_RELOCATABLE -DIN_LIBRARY -DNO_XMALLOC -DPIC
		"-Davailability(...)="
		"-D_PATH_I18NMODULE=\"/usr/lib/i18n\"" "-D_PATH_ESDB=\"/usr/share/i18n/esdb\"" "-D_PATH_CSMAPPER=\"/usr/share/i18n/csmapper\"")
	set(iconv_ppc_libraries system_kernel system_c system_malloc system_pthread platform system_dyld)
	darling_ppc_library(charset
		# The slice has no libsystem_darwin: locale_charset()'s internal-content check is answered by darling/ppc/variant.c
		SOURCES libcharset/libcharset.c darling/ppc/variant.c
		DEFINITIONS ${iconv_ppc_definitions} -DBUILDING_LIBCHARSET
			-Dos_variant_has_internal_content=darling_ppc_os_variant_has_internal_content
		INCLUDE_DIRECTORIES ${iconv_ppc_includes}
		OUTPUT_NAME libcharset.1.dylib
		INSTALL_NAME /usr/lib/libcharset.1.dylib
		COMPATIBILITY_VERSION 2.0.0
		CURRENT_VERSION 2.0.0
		LIBRARIES ${iconv_ppc_libraries}
		STATIC_LIBGCC)
	darling_ppc_merge(charset charset)
	darling_ppc_library(iconv
		SOURCES ${iconv_SRCS}
		DEFINITIONS ${iconv_ppc_definitions} -DBUILDING_LIBICONV -Drelocate=libiconv_relocate -Dset_relocation_prefix=libiconv_set_relocation_prefix
		INCLUDE_DIRECTORIES ${iconv_ppc_includes}
		OUTPUT_NAME libiconv.2.dylib
		INSTALL_NAME /usr/lib/libiconv.2.dylib
		COMPATIBILITY_VERSION 7.0.0
		CURRENT_VERSION 7.0.0
		LIBRARIES ${iconv_ppc_libraries} charset
		STATIC_LIBGCC)
	darling_ppc_merge(iconv iconv)

	function(iconv_ppc_module module source library)
		darling_ppc_library(libiconv_module_${module}
			SOURCES ${source}
			DEFINITIONS ${iconv_ppc_definitions}
			INCLUDE_DIRECTORIES ${iconv_ppc_includes} ${CMAKE_CURRENT_SOURCE_DIR}/libiconv_modules/${module}
				${CMAKE_CURRENT_SOURCE_DIR}/libiconv_modules/UTF8
			OUTPUT_NAME ${library}
			INSTALL_NAME /usr/lib/i18n/${library}
			COMPATIBILITY_VERSION 5.0.0
			CURRENT_VERSION 5.0.0
			LIBRARIES ${iconv_ppc_libraries} iconv
			STATIC_LIBGCC)
		darling_ppc_merge(libiconv_module_${module} libiconv_module_${module})
	endfunction()
	iconv_ppc_module(BIG5 libiconv_modules/BIG5/citrus_big5.c libBIG5.dylib)
	iconv_ppc_module(DECHanyu libiconv_modules/DECHanyu/citrus_dechanyu.c libDECHanyu.dylib)
	iconv_ppc_module(DECKanji libiconv_modules/DECKanji/citrus_deckanji.c libDECKanji.dylib)
	iconv_ppc_module(EUC libiconv_modules/EUC/citrus_euc.c libEUC.dylib)
	iconv_ppc_module(EUCTW libiconv_modules/EUCTW/citrus_euctw.c libEUCTW.dylib)
	iconv_ppc_module(GBK2K libiconv_modules/GBK2K/citrus_gbk2k.c libGBK2K.dylib)
	iconv_ppc_module(HZ libiconv_modules/HZ/citrus_hz.c libHZ.dylib)
	iconv_ppc_module(ISO2022 libiconv_modules/ISO2022/citrus_iso2022.c libISO2022.dylib)
	iconv_ppc_module(JOHAB libiconv_modules/JOHAB/citrus_johab.c libJOHAB.dylib)
	iconv_ppc_module(MSKanji libiconv_modules/MSKanji/citrus_mskanji.c libMSKanji.dylib)
	iconv_ppc_module(UES libiconv_modules/UES/citrus_ues.c libUES.dylib)
	iconv_ppc_module(UTF1632 libiconv_modules/UTF1632/citrus_utf1632.c libUTF1632.dylib)
	iconv_ppc_module(UTF7 libiconv_modules/UTF7/citrus_utf7.c libUTF7.dylib)
	iconv_ppc_module(UTF8 libiconv_modules/UTF8/citrus_utf8.c libUTF8.dylib)
	iconv_ppc_module(UTF8MAC libiconv_modules/UTF8MAC/citrus_utf8mac.c libUTF8MAC.dylib)
	iconv_ppc_module(VIQR libiconv_modules/VIQR/citrus_viqr.c libVIQR.dylib)
	iconv_ppc_module(ZW libiconv_modules/ZW/citrus_zw.c libZW.dylib)
	iconv_ppc_module(iconv_none libiconv_modules/iconv_none/citrus_iconv_none.c libiconv_none.dylib)
	iconv_ppc_module(iconv_std libiconv_modules/iconv_std/citrus_iconv_std.c libiconv_std.dylib)
	iconv_ppc_module(mapper_646 libiconv_modules/mapper_646/citrus_mapper_646.c libmapper_646.dylib)
	iconv_ppc_module(mapper_none libiconv_modules/mapper_none/citrus_mapper_none.c libmapper_none.dylib)
	iconv_ppc_module(mapper_serial libiconv_modules/mapper_serial/citrus_mapper_serial.c libmapper_serial.dylib)
	iconv_ppc_module(mapper_parallel libiconv_modules/mapper_serial/citrus_mapper_serial.c libmapper_parallel.dylib)
	iconv_ppc_module(mapper_std libiconv_modules/mapper_std/citrus_mapper_std.c libmapper_std.dylib)
	iconv_ppc_module(mapper_zone libiconv_modules/mapper_zone/citrus_mapper_zone.c libmapper_zone.dylib)
endif ()

#
# the conversion tables
#

install(DIRECTORY i18n/csmapper/ DESTINATION libexec/darling/usr/share/i18n/csmapper)
install(DIRECTORY i18n/esdb/ DESTINATION libexec/darling/usr/share/i18n/esdb)

#
# mans
#

install(FILES citrus/iconv.3 DESTINATION libexec/darling/usr/share/man/man3)
install(FILES mkcsmapper/mkcsmapper.1 mkesdb/mkesdb.1 DESTINATION libexec/darling/usr/share/man/man1)
