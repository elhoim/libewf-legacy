/*
 * Tools ewfinput functions test program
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
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_tools_image.h"
#include "ewf_test_unused.h"

#include "../ewftools/ewfinput.h"

#define EWF_TEST_TOOLS_EWFINPUT_STDIN	"ewf_test_tools_ewfinput_stdin.txt"
#define EWF_TEST_TOOLS_EWFINPUT_OUTPUT	"ewf_test_tools_ewfinput_output.txt"

typedef struct ewf_test_tools_ewfinput_value ewf_test_tools_ewfinput_value_t;

struct ewf_test_tools_ewfinput_value
{
	/* The string
	 */
	const system_character_t *string;

	/* The expected value
	 */
	int value;
};

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_ewf_format[ 12 ] = {
	{ _SYSTEM_STRING( "ewf" ), LIBEWF_FORMAT_EWF },
	{ _SYSTEM_STRING( "ftk" ), LIBEWF_FORMAT_FTK },
	{ _SYSTEM_STRING( "ewfx" ), LIBEWF_FORMAT_EWFX },
	{ _SYSTEM_STRING( "smart" ), LIBEWF_FORMAT_SMART },
	{ _SYSTEM_STRING( "linen5" ), LIBEWF_FORMAT_LINEN5 },
	{ _SYSTEM_STRING( "linen6" ), LIBEWF_FORMAT_LINEN6 },
	{ _SYSTEM_STRING( "encase1" ), LIBEWF_FORMAT_ENCASE1 },
	{ _SYSTEM_STRING( "encase2" ), LIBEWF_FORMAT_ENCASE2 },
	{ _SYSTEM_STRING( "encase3" ), LIBEWF_FORMAT_ENCASE3 },
	{ _SYSTEM_STRING( "encase4" ), LIBEWF_FORMAT_ENCASE4 },
	{ _SYSTEM_STRING( "encase5" ), LIBEWF_FORMAT_ENCASE5 },
	{ _SYSTEM_STRING( "encase6" ), LIBEWF_FORMAT_ENCASE6 } };

/* Tests the ewfinput_determine_ewf_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_ewf_format(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t value        = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 12;
	     value_index++ )
	{
		result = ewfinput_determine_ewf_format(
		          ewf_test_tools_ewfinput_ewf_format[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_ewf_format[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = ewfinput_determine_ewf_format(
	          _SYSTEM_STRING( "abc" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_ewf_format(
	          _SYSTEM_STRING( "encase9" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_ewf_format(
	          _SYSTEM_STRING( "linen7" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_ewf_format(
	          _SYSTEM_STRING( "e" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = ewfinput_determine_ewf_format(
	          NULL,
	          &value,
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

	result = ewfinput_determine_ewf_format(
	          _SYSTEM_STRING( "ewf" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_sectors_per_chunk[ 12 ] = {
	{ _SYSTEM_STRING( "16" ), 16 },
	{ _SYSTEM_STRING( "32" ), 32 },
	{ _SYSTEM_STRING( "64" ), 64 },
	{ _SYSTEM_STRING( "128" ), 128 },
	{ _SYSTEM_STRING( "256" ), 256 },
	{ _SYSTEM_STRING( "512" ), 512 },
	{ _SYSTEM_STRING( "1024" ), 1024 },
	{ _SYSTEM_STRING( "2048" ), 2048 },
	{ _SYSTEM_STRING( "4096" ), 4096 },
	{ _SYSTEM_STRING( "8192" ), 8192 },
	{ _SYSTEM_STRING( "16384" ), 16384 },
	{ _SYSTEM_STRING( "32768" ), 32768 } };

/* Tests the ewfinput_determine_sectors_per_chunk function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_sectors_per_chunk(
     void )
{
	libcerror_error_t *error = NULL;
	uint32_t value       = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 12;
	     value_index++ )
	{
		result = ewfinput_determine_sectors_per_chunk(
		          ewf_test_tools_ewfinput_sectors_per_chunk[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_sectors_per_chunk[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = ewfinput_determine_sectors_per_chunk(
	          NULL,
	          &value,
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

	result = ewfinput_determine_sectors_per_chunk(
	          _SYSTEM_STRING( "16" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_compression_method[ 1 ] = {
	{ _SYSTEM_STRING( "deflate" ), LIBEWF_COMPRESSION_METHOD_DEFLATE } };

/* Tests the ewfinput_determine_compression_method function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_compression_method(
     void )
{
	libcerror_error_t *error = NULL;
	uint16_t value       = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 1;
	     value_index++ )
	{
		result = ewfinput_determine_compression_method(
		          ewf_test_tools_ewfinput_compression_method[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_compression_method[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = ewfinput_determine_compression_method(
	          _SYSTEM_STRING( "bzip2" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_compression_method(
	          _SYSTEM_STRING( "deflatx" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = ewfinput_determine_compression_method(
	          NULL,
	          &value,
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

	result = ewfinput_determine_compression_method(
	          _SYSTEM_STRING( "deflate" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_media_type[ 3 ] = {
	{ _SYSTEM_STRING( "fixed" ), LIBEWF_MEDIA_TYPE_FIXED },
	{ _SYSTEM_STRING( "optical" ), LIBEWF_MEDIA_TYPE_OPTICAL },
	{ _SYSTEM_STRING( "removable" ), LIBEWF_MEDIA_TYPE_REMOVABLE } };

/* Tests the ewfinput_determine_media_type function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_media_type(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t value        = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 3;
	     value_index++ )
	{
		result = ewfinput_determine_media_type(
		          ewf_test_tools_ewfinput_media_type[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_media_type[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = ewfinput_determine_media_type(
	          _SYSTEM_STRING( "fixes" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_media_type(
	          _SYSTEM_STRING( "unknown" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_media_type(
	          _SYSTEM_STRING( "opticaX" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_media_type(
	          _SYSTEM_STRING( "removablX" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = ewfinput_determine_media_type(
	          NULL,
	          &value,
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

	result = ewfinput_determine_media_type(
	          _SYSTEM_STRING( "fixed" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_header_codepage[ 13 ] = {
	{ _SYSTEM_STRING( "ascii" ), LIBEWF_CODEPAGE_ASCII },
	{ _SYSTEM_STRING( "windows-874" ), LIBEWF_CODEPAGE_WINDOWS_874 },
	{ _SYSTEM_STRING( "windows-932" ), LIBEWF_CODEPAGE_WINDOWS_932 },
	{ _SYSTEM_STRING( "windows-936" ), LIBEWF_CODEPAGE_WINDOWS_936 },
	{ _SYSTEM_STRING( "windows-1250" ), LIBEWF_CODEPAGE_WINDOWS_1250 },
	{ _SYSTEM_STRING( "windows-1251" ), LIBEWF_CODEPAGE_WINDOWS_1251 },
	{ _SYSTEM_STRING( "windows-1252" ), LIBEWF_CODEPAGE_WINDOWS_1252 },
	{ _SYSTEM_STRING( "windows-1253" ), LIBEWF_CODEPAGE_WINDOWS_1253 },
	{ _SYSTEM_STRING( "windows-1254" ), LIBEWF_CODEPAGE_WINDOWS_1254 },
	{ _SYSTEM_STRING( "windows-1255" ), LIBEWF_CODEPAGE_WINDOWS_1255 },
	{ _SYSTEM_STRING( "windows-1256" ), LIBEWF_CODEPAGE_WINDOWS_1256 },
	{ _SYSTEM_STRING( "windows-1257" ), LIBEWF_CODEPAGE_WINDOWS_1257 },
	{ _SYSTEM_STRING( "windows-1258" ), LIBEWF_CODEPAGE_WINDOWS_1258 } };

/* Tests the ewfinput_determine_header_codepage function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_header_codepage(
     void )
{
	libcerror_error_t *error = NULL;
	int value            = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 13;
	     value_index++ )
	{
		result = ewfinput_determine_header_codepage(
		          ewf_test_tools_ewfinput_header_codepage[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_header_codepage[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = ewfinput_determine_header_codepage(
	          NULL,
	          &value,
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

	result = ewfinput_determine_header_codepage(
	          _SYSTEM_STRING( "ascii" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

ewf_test_tools_ewfinput_value_t ewf_test_tools_ewfinput_yes_no[ 2 ] = {
	{ _SYSTEM_STRING( "yes" ), 1 },
	{ _SYSTEM_STRING( "no" ), 0 } };

/* Tests the ewfinput_determine_yes_no function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_yes_no(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t value        = 0;
	int result               = 0;
	int value_index          = 0;

	/* Test regular cases
	 */
	for( value_index = 0;
	     value_index < 2;
	     value_index++ )
	{
		result = ewfinput_determine_yes_no(
		          ewf_test_tools_ewfinput_yes_no[ value_index ].string,
		          &value,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "value",
		 (int) value,
		 ewf_test_tools_ewfinput_yes_no[ value_index ].value );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = ewfinput_determine_yes_no(
	          _SYSTEM_STRING( "ye" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_yes_no(
	          _SYSTEM_STRING( "nah" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_yes_no(
	          _SYSTEM_STRING( "si" ),
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = ewfinput_determine_yes_no(
	          NULL,
	          &value,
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

	result = ewfinput_determine_yes_no(
	          _SYSTEM_STRING( "yes" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the ewfinput_determine_compression_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_compression_values(
     void )
{
	libcerror_error_t *error  = NULL;
	int8_t compression_level  = 0;
	uint8_t compression_flags = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "none" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_level",
	 (int) compression_level,
	 (int) LIBEWF_COMPRESSION_NONE );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_flags",
	 (int) compression_flags,
	 (int) 0 );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "fast" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_level",
	 (int) compression_level,
	 (int) LIBEWF_COMPRESSION_FAST );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_flags",
	 (int) compression_flags,
	 (int) 0 );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "best" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_level",
	 (int) compression_level,
	 (int) LIBEWF_COMPRESSION_BEST );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_flags",
	 (int) compression_flags,
	 (int) 0 );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "empty-block" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_level",
	 (int) compression_level,
	 (int) LIBEWF_COMPRESSION_NONE );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_flags",
	 (int) compression_flags,
	 (int) LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "empty_block" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_level",
	 (int) compression_level,
	 (int) LIBEWF_COMPRESSION_NONE );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "compression_flags",
	 (int) compression_flags,
	 (int) LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "slow" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "empty+block" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "x" ),
	          &compression_level,
	          &compression_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = ewfinput_determine_compression_values(
	          NULL,
	          &compression_level,
	          &compression_flags,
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

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "none" ),
	          NULL,
	          &compression_flags,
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

	result = ewfinput_determine_compression_values(
	          _SYSTEM_STRING( "none" ),
	          &compression_level,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the ewfinput_determine_media_flags function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_determine_media_flags(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t media_flags      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	media_flags = 0;

	result = ewfinput_determine_media_flags(
	          _SYSTEM_STRING( "physical" ),
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_flags",
	 (int) media_flags,
	 (int) ( LIBEWF_MEDIA_FLAG_PHYSICAL ) );

	media_flags = LIBEWF_MEDIA_FLAG_PHYSICAL | LIBEWF_MEDIA_FLAG_FASTBLOC;

	result = ewfinput_determine_media_flags(
	          _SYSTEM_STRING( "logical" ),
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_flags",
	 (int) media_flags,
	 (int) ( LIBEWF_MEDIA_FLAG_FASTBLOC ) );

	media_flags = LIBEWF_MEDIA_FLAG_PHYSICAL;

	result = ewfinput_determine_media_flags(
	          _SYSTEM_STRING( "fastbloc" ),
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_flags",
	 (int) media_flags,
	 (int) ( LIBEWF_MEDIA_FLAG_PHYSICAL | LIBEWF_MEDIA_FLAG_FASTBLOC ) );

	media_flags = 0;

	result = ewfinput_determine_media_flags(
	          _SYSTEM_STRING( "tableau" ),
	          &media_flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_flags",
	 (int) media_flags,
	 (int) ( LIBEWF_MEDIA_FLAG_TABLEAU ) );

	/* Test error cases
	 */
	result = ewfinput_determine_media_flags(
	          NULL,
	          &media_flags,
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

	result = ewfinput_determine_media_flags(
	          _SYSTEM_STRING( "logical" ),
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the ewfinput_get_string_variable function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_get_string_variable(
     void )
{
	system_character_t string[ 32 ];

	libcerror_error_t *error = NULL;
	FILE *output_stream      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	output_stream = file_stream_open(
	                 EWF_TEST_TOOLS_EWFINPUT_OUTPUT,
	                 "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test regular cases
	 */
	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_EWFINPUT_STDIN,
	          "evidence one\n\n0123456789012345678901234567890123456789\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewfinput_get_string_variable(
	          output_stream,
	          _SYSTEM_STRING( "Case" ),
	          string,
	          32,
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
	          _SYSTEM_STRING( "evidence one" ),
	          13 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = ewfinput_get_string_variable(
	          output_stream,
	          _SYSTEM_STRING( "Case" ),
	          string,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "string[ 0 ]",
	 (int) string[ 0 ],
	 0 );

	/* Test input that does not fit in the buffer
	 */
	result = ewfinput_get_string_variable(
	          output_stream,
	          _SYSTEM_STRING( "Case" ),
	          string,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test error cases
	 */
	result = ewfinput_get_string_variable(
	          NULL,
	          _SYSTEM_STRING( "Case" ),
	          string,
	          32,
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

	result = ewfinput_get_string_variable(
	          output_stream,
	          NULL,
	          string,
	          32,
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

	result = ewfinput_get_string_variable(
	          output_stream,
	          _SYSTEM_STRING( "Case" ),
	          NULL,
	          32,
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

	result = ewfinput_get_string_variable(
	          output_stream,
	          _SYSTEM_STRING( "Case" ),
	          string,
	          (size_t) INT_MAX + 1,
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

	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	return( 0 );
}

/* Tests the ewfinput_get_size_variable function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_get_size_variable(
     void )
{
	system_character_t buffer[ 32 ];

	uint64_t value           = 0;
	libcerror_error_t *error = NULL;
	FILE *output_stream      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	output_stream = file_stream_open(
	                 EWF_TEST_TOOLS_EWFINPUT_OUTPUT,
	                 "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test regular cases, including invalid input that is asked for again
	 */
	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_EWFINPUT_STDIN,
	          "abc\n5000\n2\n200\n\n0123456789012345678901234567890123456789\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 200 );

	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 64 );

	/* Test input that does not fit in the buffer
	 */
	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          8,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test error cases
	 */
	result = ewfinput_get_size_variable(
	          NULL,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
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

	result = ewfinput_get_size_variable(
	          output_stream,
	          NULL,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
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

	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          (size_t) INT_MAX + 1,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
	          &value,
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

	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          32,
	          NULL,
	          10,
	          1000,
	          64,
	          &value,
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

	result = ewfinput_get_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          10,
	          1000,
	          64,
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

	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	return( 0 );
}

/* Tests the ewfinput_get_byte_size_variable function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_get_byte_size_variable(
     void )
{
	system_character_t buffer[ 32 ];

	uint64_t value           = 0;
	libcerror_error_t *error = NULL;
	FILE *output_stream      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	output_stream = file_stream_open(
	                 EWF_TEST_TOOLS_EWFINPUT_OUTPUT,
	                 "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test regular cases, including invalid input that is asked for again
	 */
	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_EWFINPUT_STDIN,
	          "1 XB\n5 GiB\n2 MB\n3 MiB\n\n0123456789012345678901234567890123456789\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 3145728 );

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "value",
	 value,
	 (uint64_t) 4194304 );

	/* Test input that does not fit in the buffer
	 */
	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          8,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test error cases
	 */
	result = ewfinput_get_byte_size_variable(
	          NULL,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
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

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          NULL,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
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

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          (size_t) INT_MAX + 1,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
	          &value,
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

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          32,
	          NULL,
	          2097152,
	          1073741824,
	          4194304,
	          &value,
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

	result = ewfinput_get_byte_size_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Size" ),
	          2097152,
	          1073741824,
	          4194304,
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

	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	return( 0 );
}

/* Tests the ewfinput_get_fixed_string_variable function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_ewfinput_get_fixed_string_variable(
     void )
{
	system_character_t buffer[ 32 ];

	system_character_t *value = NULL;
	libcerror_error_t *error = NULL;
	FILE *output_stream      = NULL;
	int result               = 0;

	/* Initialize test
	 */
	output_stream = file_stream_open(
	                 EWF_TEST_TOOLS_EWFINPUT_OUTPUT,
	                 "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Test regular cases, including invalid input that is asked for again
	 */
	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_EWFINPUT_STDIN,
	          "maybe\nyes\n\n0123456789012345678901234567890123456789\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INTPTR(
	 "value",
	 (intptr_t) value,
	 (intptr_t) ewfinput_yes_no[ 0 ] );

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INTPTR(
	 "value",
	 (intptr_t) value,
	 (intptr_t) ewfinput_yes_no[ 1 ] );

	/* Test input that does not fit in the buffer
	 */
	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          8,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	/* Test error cases
	 */
	result = ewfinput_get_fixed_string_variable(
	          NULL,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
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

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          NULL,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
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

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          (size_t) INT_MAX + 1,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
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

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          32,
	          NULL,
	          ewfinput_yes_no,
	          2,
	          1,
	          &value,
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

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          2,
	          &value,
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

	result = ewfinput_get_fixed_string_variable(
	          output_stream,
	          buffer,
	          32,
	          _SYSTEM_STRING( "Answer" ),
	          ewfinput_yes_no,
	          2,
	          1,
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

	/* Clean up
	 */
	result = file_stream_close(
	          output_stream );

	output_stream = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EWFINPUT_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EWFINPUT_OUTPUT );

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
	 "ewfinput_determine_ewf_format",
	 ewf_test_tools_ewfinput_determine_ewf_format );

	EWF_TEST_RUN(
	 "ewfinput_determine_sectors_per_chunk",
	 ewf_test_tools_ewfinput_determine_sectors_per_chunk );

	EWF_TEST_RUN(
	 "ewfinput_determine_compression_method",
	 ewf_test_tools_ewfinput_determine_compression_method );

	EWF_TEST_RUN(
	 "ewfinput_determine_media_type",
	 ewf_test_tools_ewfinput_determine_media_type );

	EWF_TEST_RUN(
	 "ewfinput_determine_header_codepage",
	 ewf_test_tools_ewfinput_determine_header_codepage );

	EWF_TEST_RUN(
	 "ewfinput_determine_yes_no",
	 ewf_test_tools_ewfinput_determine_yes_no );

	EWF_TEST_RUN(
	 "ewfinput_determine_compression_values",
	 ewf_test_tools_ewfinput_determine_compression_values );

	EWF_TEST_RUN(
	 "ewfinput_determine_media_flags",
	 ewf_test_tools_ewfinput_determine_media_flags );

	EWF_TEST_RUN(
	 "ewfinput_get_string_variable",
	 ewf_test_tools_ewfinput_get_string_variable );

	EWF_TEST_RUN(
	 "ewfinput_get_size_variable",
	 ewf_test_tools_ewfinput_get_size_variable );

	EWF_TEST_RUN(
	 "ewfinput_get_byte_size_variable",
	 ewf_test_tools_ewfinput_get_byte_size_variable );

	EWF_TEST_RUN(
	 "ewfinput_get_fixed_string_variable",
	 ewf_test_tools_ewfinput_get_fixed_string_variable );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
