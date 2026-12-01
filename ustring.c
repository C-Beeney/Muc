/*---------------------------------------------------------------------------|
|                                                                            |
|   Copyright 2026 Connor R Beeney                                           |
|                                                                            |
|   Licensed under the Apache License, Version 2.0 (the "License");          |
|   you may not use this file except in compliance with the License.         |
|   You may obtain a copy of the License at                                  |
|                                                                            |
|       http://www.apache.org/licenses/LICENSE-2.0                           |
|                                                                            |
|   Unless required by applicable law or agreed to in writing, software      |
|   distributed under the License is distributed on an "AS IS" BASIS,        |
|   WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied. |
|   See the License for the specific language governing permissions and      |
|   limitations under the License.                                           |
|                                                                            |
|---------------------------------------------------------------------------*/

#include <ustring.h>
#include <uassert.h>

/**
 * @return The number of bytes between bstr and the next null byte.
 */
umax
strlen(
	const u8 bstr[]
) {
	umax len = 0;

	assert(null != bstr);

	while ('\0' != bstr[len]) {
		assert(len < UMAX_MAX);
		len += 1;
	}

	return len;
}

/**
 * @brief compare two null-terminated byte-strings.
 * 
 * @return OK if equal, else !OK
 */
enum status
streq(
	const u8 bstr0[],
	const u8 bstr1[]
) {
	umax idx = 0;

	assert(bstr0);
	assert(bstr1);

	while ('\0' != bstr0[idx] && bstr0[idx] == bstr1[idx]) {
		++idx;
	}
	
	return bstr0[idx] == bstr1[idx] ? OK : !OK;
}

/* TODO: My own impl. */
u8*
itoa(
    smax i  ,
    u8  *arr
) {
    smax idx = 0;
    smax start = 0;
    smax end;
    u8 *base = arr;

    umax u;
    if (i < 0) {
        *arr++ = '-';
        u = (umax)(-(umax)i);
    } else {
        u = (umax)i;
    }

    if (u == 0) {
        arr[idx++] = '0';
        arr[idx] = 0;
        return base;
    }

    while (u > 0) {
        arr[idx++] = (u8)('0' + (u % 10));
        u /= 10;
    }

    arr[idx] = 0;

    end = idx - 1;

    while (start < end) {
        u8 tmp = arr[start];
        arr[start] = arr[end];
        arr[end] = tmp;
        start++;
        end--;
    }

    return base;
}
