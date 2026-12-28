/*
This file is part of Darling.

Copyright (C) 2026 Lubos Dolezel

Darling is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

Darling is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

// The <iconv.h> of the Mac OS X 10.4 SDK defines iconv_open and the others as macros for names with the prefix "lib", so
// programs built with it import these names from /usr/lib/libiconv.2.dylib. Later headers don't have the macros.

#include <sys/types.h>
#include <iconv.h>

iconv_t libiconv_open(const char *to, const char *from)
{
	return iconv_open(to, from);
}

size_t libiconv(iconv_t cd, char **__restrict in, size_t *__restrict inLeft, char **__restrict out, size_t *__restrict outLeft)
{
	return iconv(cd, in, inLeft, out, outLeft);
}

int libiconv_close(iconv_t cd)
{
	return iconv_close(cd);
}

int libiconvctl(iconv_t cd, int request, void *argument)
{
	return iconvctl(cd, request, argument);
}

void libiconvlist(int (*each)(unsigned int count, const char *const *names, void *data), void *data)
{
	iconvlist(each, data);
}
