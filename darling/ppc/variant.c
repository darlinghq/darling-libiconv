// Copyright (C) 2026 Lubos Dolezel
//
// libcharset's locale_charset() asks os_variant_has_internal_content() whether an environment variable may
// override the codeset (an internal-build convenience). The ppc slice has no libsystem_darwin to ask, and Darling
// is not an Apple-internal build, so for the slice the answer is no, as it is for the other slices.
#include <stdbool.h>

bool darling_ppc_os_variant_has_internal_content(const char* subsystem)
{
	(void) subsystem;
	return false;
}
