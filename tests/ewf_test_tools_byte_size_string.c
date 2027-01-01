/*
 * Tools byte_size_string functions test program
 *
 * Copyright (C) 2006-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcerror.h"
#include "ewf_test_macros.h"
#include "ewf_test_unused.h"

#include "../ewftools/byte_size_string.h"

/* Tests the byte_size_string_create function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_byte_size_string_create(
     void )
{
	system_character_t string[ 16 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 0,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "0 B" ),
	          4 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1023,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1023 B" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 KiB" ),
	          8 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1536,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.5 KiB" ),
	          8 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1500,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.5 KB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 10240,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "10 KiB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1048576,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 MiB" ),
	          8 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1073741824UL,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 GiB" ),
	          8 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1000000000000ULL,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 TB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1000000000000000ULL,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 PB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) 1000000000000000000ULL,
	          BYTE_SIZE_STRING_UNIT_MEGABYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "1.0 EB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = byte_size_string_create(
	          string,
	          16,
	          (uint64_t) UINT64_MAX,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          string,
	          _SYSTEM_STRING( "15 EiB" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = byte_size_string_create(
	          NULL,
	          16,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_create(
	          string,
	          8,
	          1024,
	          BYTE_SIZE_STRING_UNIT_MEBIBYTE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the byte_size_string_convert function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_byte_size_string_convert(
     void )
{
	libcerror_error_t *error = NULL;
	uint64_t size            = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = byte_size_string_convert(
	          _SYSTEM_STRING( "512" ),
	          3,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 512 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB" ),
	          5,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2097152 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2000000 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "3GiB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 3221225472UL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 TB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1000000000000ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 PB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1000000000000000ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 EB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1000000000000000000ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 mB" ),
	          4,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2000000 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 g" ),
	          3,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2147483648UL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 MiB\n" ),
	          6,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2097152 );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "2 t" ),
	          3,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 2199023255552ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 p" ),
	          3,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1125899906842624ULL );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 e" ),
	          3,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 size,
	 (uint64_t) 1152921504606846976ULL );

	/* Test error cases
	 */
	result = byte_size_string_convert(
	          NULL,
	          5,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 MiB" ),
	          5,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = byte_size_string_convert(
	          _SYSTEM_STRING( "1 MX" ),
	          5,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc EWF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] EWF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	EWF_TEST_UNREFERENCED_PARAMETER( argc )
	EWF_TEST_UNREFERENCED_PARAMETER( argv )

	EWF_TEST_RUN(
	 "byte_size_string_create",
	 ewf_test_tools_byte_size_string_create );

	EWF_TEST_RUN(
	 "byte_size_string_convert",
	 ewf_test_tools_byte_size_string_convert );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
