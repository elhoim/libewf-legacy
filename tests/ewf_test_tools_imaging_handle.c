/*
 * Tools imaging_handle type test program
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
#include "ewf_test_tools_image.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../ewftools/ewfcommon.h"
#include "../ewftools/imaging_handle.h"
#include "../ewftools/storage_media_buffer.h"

#define EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET	"ewf_test_tools_imaging_handle_target"
#define EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY	"ewf_test_tools_imaging_handle_secondary"
#define EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01	"ewf_test_tools_imaging_handle_target.E01"
#define EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY_E01	"ewf_test_tools_imaging_handle_secondary.E01"
#define EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT	"ewf_test_tools_imaging_handle_output.txt"
#define EWF_TEST_TOOLS_IMAGING_HANDLE_STDIN	"ewf_test_tools_imaging_handle_stdin.txt"

/* Tests the imaging_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_imaging_handle_initialize(
     void )
{
	imaging_handle_t *imaging_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 3;
	int test_number                  = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests  = 2;
#endif

	/* Test regular cases
	 */
	result = imaging_handle_initialize(
	          &imaging_handle,
	          1,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "imaging_handle",
	 imaging_handle );

	result = imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	/* Test error cases
	 */
	result = imaging_handle_initialize(
	          NULL,
	          1,
	          0,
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

	imaging_handle = (imaging_handle_t *) 0x12345678UL;

	result = imaging_handle_initialize(
	          &imaging_handle,
	          1,
	          0,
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

	imaging_handle = NULL;

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test imaging_handle_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = imaging_handle_initialize(
		          &imaging_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( imaging_handle != NULL )
			{
				imaging_handle_free(
				 &imaging_handle,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "imaging_handle",
			 imaging_handle );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test imaging_handle_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = imaging_handle_initialize(
		          &imaging_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( imaging_handle != NULL )
			{
				imaging_handle_free(
				 &imaging_handle,
				 NULL );
			}
		}
		else
		{
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "imaging_handle",
			 imaging_handle );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = imaging_handle_free(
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
	if( imaging_handle != NULL )
	{
		imaging_handle_free(
		 &imaging_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the imaging_handle_set_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_imaging_handle_set_values(
     void )
{
	size32_t chunk_size              = 0;
	uint8_t buffer[ 16 ]             = { 0 };
	off64_t offset                   = 0;

	imaging_handle_t *imaging_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	result = imaging_handle_initialize(
	          &imaging_handle,
	          1,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "imaging_handle",
	 imaging_handle );

	/* Test regular cases
	 */
	result = imaging_handle_set_format(
	          imaging_handle,
	          _SYSTEM_STRING( "encase4" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "ewf_format",
	 (int) imaging_handle->ewf_format,
	 (int) LIBEWF_FORMAT_ENCASE4 );

	result = imaging_handle_set_format(
	          imaging_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_set_compression_values(
	          imaging_handle,
	          _SYSTEM_STRING( "none" ),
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
	 (int) imaging_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_NONE );

	result = imaging_handle_set_compression_values(
	          imaging_handle,
	          _SYSTEM_STRING( "deflate:best" ),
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
	 (int) imaging_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_BEST );

	result = imaging_handle_set_compression_values(
	          imaging_handle,
	          _SYSTEM_STRING( "other:fast" ),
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
	 (int) imaging_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_FAST );

	result = imaging_handle_set_compression_values(
	          imaging_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_set_media_type(
	          imaging_handle,
	          _SYSTEM_STRING( "fixed" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_type",
	 (int) imaging_handle->media_type,
	 (int) LIBEWF_MEDIA_TYPE_FIXED );

	result = imaging_handle_set_media_type(
	          imaging_handle,
	          _SYSTEM_STRING( "removable" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_type",
	 (int) imaging_handle->media_type,
	 (int) LIBEWF_MEDIA_TYPE_REMOVABLE );

	result = imaging_handle_set_media_type(
	          imaging_handle,
	          _SYSTEM_STRING( "optical" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_type",
	 (int) imaging_handle->media_type,
	 (int) LIBEWF_MEDIA_TYPE_OPTICAL );

	result = imaging_handle_set_media_type(
	          imaging_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	imaging_handle->media_flags = 0;

	result = imaging_handle_set_media_flags(
	          imaging_handle,
	          _SYSTEM_STRING( "physical" ),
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
	 (int) imaging_handle->media_flags,
	 (int) LIBEWF_MEDIA_FLAG_PHYSICAL );

	result = imaging_handle_set_media_flags(
	          imaging_handle,
	          _SYSTEM_STRING( "logical" ),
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
	 (int) imaging_handle->media_flags,
	 (int) 0 );

	result = imaging_handle_set_sectors_per_chunk(
	          imaging_handle,
	          _SYSTEM_STRING( "128" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "sectors_per_chunk",
	 (int) imaging_handle->sectors_per_chunk,
	 (int) 128 );

	result = imaging_handle_set_header_codepage(
	          imaging_handle,
	          _SYSTEM_STRING( "windows-1250" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "header_codepage",
	 (int) imaging_handle->header_codepage,
	 (int) LIBEWF_CODEPAGE_WINDOWS_1250 );

	result = imaging_handle_set_acquiry_offset(
	          imaging_handle,
	          _SYSTEM_STRING( "512" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "acquiry_offset",
	 (uint64_t) imaging_handle->acquiry_offset,
	 (uint64_t) 512 );

	result = imaging_handle_set_acquiry_size(
	          imaging_handle,
	          _SYSTEM_STRING( "1024" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "acquiry_size",
	 (uint64_t) imaging_handle->acquiry_size,
	 (uint64_t) 1024 );

	result = imaging_handle_set_acquiry_offset(
	          imaging_handle,
	          _SYSTEM_STRING( "-1" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_set_acquiry_size(
	          imaging_handle,
	          _SYSTEM_STRING( "-1" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_set_acquiry_offset(
	          imaging_handle,
	          _SYSTEM_STRING( "x" ),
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

	result = imaging_handle_set_acquiry_size(
	          imaging_handle,
	          _SYSTEM_STRING( "x" ),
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

	imaging_handle->ewf_format = LIBEWF_FORMAT_ENCASE6;

	result = imaging_handle_set_maximum_segment_size(
	          imaging_handle,
	          _SYSTEM_STRING( "2 MiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) imaging_handle->maximum_segment_size,
	 (uint64_t) 2097152 );

	imaging_handle->ewf_format = LIBEWF_FORMAT_ENCASE6;

	result = imaging_handle_set_maximum_segment_size(
	          imaging_handle,
	          _SYSTEM_STRING( "1 MB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) imaging_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	imaging_handle->ewf_format = LIBEWF_FORMAT_ENCASE5;

	result = imaging_handle_set_maximum_segment_size(
	          imaging_handle,
	          _SYSTEM_STRING( "3 GiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) imaging_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	imaging_handle->ewf_format = LIBEWF_FORMAT_ENCASE6;

	result = imaging_handle_set_maximum_segment_size(
	          imaging_handle,
	          _SYSTEM_STRING( "8 EiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) imaging_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	result = imaging_handle_set_process_buffer_size(
	          imaging_handle,
	          _SYSTEM_STRING( "1 MiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "process_buffer_size",
	 imaging_handle->process_buffer_size,
	 (size_t) 1048576 );

	result = imaging_handle_set_bytes_per_sector(
	          imaging_handle,
	          _SYSTEM_STRING( "2 MiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "bytes_per_sector",
	 (uint64_t) imaging_handle->bytes_per_sector,
	 (uint64_t) 2097152 );

	result = imaging_handle_set_bytes_per_sector(
	          imaging_handle,
	          _SYSTEM_STRING( "8 GiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_set_sector_error_granularity(
	          imaging_handle,
	          _SYSTEM_STRING( "32" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "sector_error_granularity",
	 (uint64_t) imaging_handle->sector_error_granularity,
	 (uint64_t) 32 );

	result = imaging_handle_set_sector_error_granularity(
	          imaging_handle,
	          _SYSTEM_STRING( "2 MiB" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "sector_error_granularity",
	 (uint64_t) imaging_handle->sector_error_granularity,
	 (uint64_t) 128 );

	result = imaging_handle_set_additional_digest_types(
	          imaging_handle,
	          _SYSTEM_STRING( "sha1,sha256" ),
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "calculate_sha1",
	 (int) imaging_handle->calculate_sha1,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "calculate_sha256",
	 (int) imaging_handle->calculate_sha256,
	 1 );

	result = imaging_handle_set_string(
	          imaging_handle,
	          _SYSTEM_STRING( "first" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          imaging_handle->notes,
	          _SYSTEM_STRING( "first" ),
	          6 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = imaging_handle_set_string(
	          imaging_handle,
	          _SYSTEM_STRING( "second" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          imaging_handle->notes,
	          _SYSTEM_STRING( "second" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = imaging_handle_set_format(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_compression_values(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_media_type(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_media_flags(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_sectors_per_chunk(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_header_codepage(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_acquiry_offset(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_acquiry_offset(
	          imaging_handle,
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

	result = imaging_handle_set_acquiry_size(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_acquiry_size(
	          imaging_handle,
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

	result = imaging_handle_set_maximum_segment_size(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_process_buffer_size(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_bytes_per_sector(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_sector_error_granularity(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_additional_digest_types(
	          NULL,
	          _SYSTEM_STRING( "1" ),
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

	result = imaging_handle_set_string(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_set_string(
	          imaging_handle,
	          NULL,
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_set_string(
	          imaging_handle,
	          _SYSTEM_STRING( "a" ),
	          NULL,
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_set_string(
	          imaging_handle,
	          _SYSTEM_STRING( "a" ),
	          &( imaging_handle->notes ),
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

	result = imaging_handle_signal_abort(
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

	result = imaging_handle_open_output(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          0,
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

	result = imaging_handle_open_secondary_output(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          0,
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

	result = imaging_handle_close(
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

	result = imaging_handle_initialize_integrity_hash(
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

	result = imaging_handle_update_integrity_hash(
	          NULL,
	          buffer,
	          16,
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

	result = imaging_handle_finalize_integrity_hash(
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

	result = imaging_handle_get_chunk_size(
	          NULL,
	          &chunk_size,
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

	result = imaging_handle_get_output_values(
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

	result = imaging_handle_set_output_values(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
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

	result = imaging_handle_set_header_value(
	          NULL,
	          (uint8_t *) "notes",
	          5,
	          _SYSTEM_STRING( "a" ),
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

	result = imaging_handle_set_hash_value(
	          NULL,
	          "MD5",
	          3,
	          _SYSTEM_STRING( "a" ),
	          1,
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

	result = imaging_handle_append_read_error(
	          NULL,
	          0,
	          512,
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

	result = imaging_handle_append_session(
	          NULL,
	          0,
	          1,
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

	result = imaging_handle_append_track(
	          NULL,
	          0,
	          1,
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

	result = imaging_handle_finalize(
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

	result = imaging_handle_print_parameters(
	          NULL,
	          0,
	          0,
	          0,
	          0,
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

	result = imaging_handle_print_hashes(
	          NULL,
	          stdout,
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

	result = imaging_handle_swap_byte_pairs(
	          NULL,
	          NULL,
	          16,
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

	result = imaging_handle_prepare_read_buffer(
	          NULL,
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

	result = imaging_handle_read_buffer(
	          NULL,
	          NULL,
	          16,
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

	result = imaging_handle_prepare_write_buffer(
	          NULL,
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

	result = imaging_handle_write_buffer(
	          NULL,
	          NULL,
	          16,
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

	result = imaging_handle_seek_offset(
	          NULL,
	          0,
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

	result = imaging_handle_get_offset(
	          NULL,
	          &offset,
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

	result = imaging_handle_get_header_value(
	          NULL,
	          (uint8_t *) "notes",
	          5,
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_open_output(
	          imaging_handle,
	          NULL,
	          0,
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

	result = imaging_handle_print_hashes(
	          imaging_handle,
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

	result = imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( imaging_handle != NULL )
	{
		imaging_handle_free(
		 &imaging_handle,
		 NULL );
	}
	return( 0 );
}

/* Writes the media data of the test image using the imaging handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_imaging_handle_write_data(
     imaging_handle_t *imaging_handle,
     size_t media_offset,
     size_t end_offset,
     libcerror_error_t **error )
{
	storage_media_buffer_t *storage_media_buffer = NULL;
	uint8_t *data                                = NULL;
	size_t data_index                            = 0;
	size_t data_size                             = 0;
	size_t read_size                             = 0;
	ssize_t process_count                        = 0;
	int result                                   = -1;
	uint8_t mode                                 = STORAGE_MEDIA_BUFFER_MODE_BUFFERED;

	if( imaging_handle->use_chunk_data_functions != 0 )
	{
		mode = STORAGE_MEDIA_BUFFER_MODE_CHUNK_DATA;
	}
	if( storage_media_buffer_initialize(
	     &storage_media_buffer,
	     mode,
	     EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE,
	     error ) != 1 )
	{
		return( -1 );
	}
	while( media_offset < end_offset )
	{
		read_size = end_offset - media_offset;

		if( read_size > EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE )
		{
			read_size = EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE;
		}
		for( data_index = 0;
		     data_index < read_size;
		     data_index++ )
		{
			storage_media_buffer->raw_buffer[ data_index ] = ewf_test_tools_image_get_byte(
			                                                  media_offset + data_index );
		}
		storage_media_buffer->raw_buffer_data_size = read_size;

		process_count = imaging_handle_prepare_write_buffer(
		                 imaging_handle,
		                 storage_media_buffer,
		                 error );

		if( process_count != (ssize_t) read_size )
		{
			goto on_error;
		}
		if( storage_media_buffer_get_data(
		     storage_media_buffer,
		     &data,
		     &data_size,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( imaging_handle_update_integrity_hash(
		     imaging_handle,
		     data,
		     data_size,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( imaging_handle_write_buffer(
		     imaging_handle,
		     storage_media_buffer,
		     (size_t) process_count,
		     error ) <= 0 )
		{
			goto on_error;
		}
		media_offset += read_size;
	}
	result = 1;

on_error:
	storage_media_buffer_free(
	 &storage_media_buffer,
	 NULL );

	return( result );
}

/* Determines if the read error of an image matches the one appended by the tests
 * Returns 1 if the read error matches or 0 if not
 */
int ewf_test_tools_imaging_handle_check_read_error(
     const system_character_t *filename )
{
	libewf_handle_t *handle    = NULL;
	uint64_t number_of_sectors = 0;
	uint64_t start_sector      = 0;
	int result                 = 0;

	if( libewf_handle_initialize(
	     &handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( ( ewf_test_tools_image_open(
	       handle,
	       filename,
	       LIBEWF_OPEN_READ,
	       NULL ) == 1 )
	 && ( libewf_handle_get_acquiry_error(
	       handle,
	       0,
	       &start_sector,
	       &number_of_sectors,
	       NULL ) == 1 )
	 && ( start_sector == 1 )
	 && ( number_of_sectors == 2 ) )
	{
		result = 1;
	}
	libewf_handle_close(
	 handle,
	 NULL );
	libewf_handle_free(
	 &handle,
	 NULL );

	return( result );
}

/* Creates an imaging handle that is ready to write the media data of the test image
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_imaging_handle_open_target(
     imaging_handle_t **imaging_handle,
     uint8_t use_chunk_data_functions,
     const system_character_t *compression_values,
     libcerror_error_t **error )
{
	if( imaging_handle_initialize(
	     imaging_handle,
	     1,
	     use_chunk_data_functions,
	     error ) != 1 )
	{
		return( -1 );
	}
	( *imaging_handle )->input_media_size = EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE;
	( *imaging_handle )->acquiry_size     = EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE;

	( *imaging_handle )->notify_stream = file_stream_open(
	                                      EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT,
	                                      "w" );

	if( ( *imaging_handle )->notify_stream == NULL )
	{
		return( -1 );
	}
	if( ( imaging_handle_set_additional_digest_types(
	       *imaging_handle,
	       _SYSTEM_STRING( "sha1,sha256" ),
	       error ) == -1 )
	 || ( imaging_handle_set_compression_values(
	       *imaging_handle,
	       compression_values,
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "case 7" ),
	       &( ( *imaging_handle )->case_number ),
	       &( ( *imaging_handle )->case_number_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "description 8" ),
	       &( ( *imaging_handle )->description ),
	       &( ( *imaging_handle )->description_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "evidence 9" ),
	       &( ( *imaging_handle )->evidence_number ),
	       &( ( *imaging_handle )->evidence_number_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "examiner 10" ),
	       &( ( *imaging_handle )->examiner_name ),
	       &( ( *imaging_handle )->examiner_name_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "notes 11" ),
	       &( ( *imaging_handle )->notes ),
	       &( ( *imaging_handle )->notes_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "target" ),
	       &( ( *imaging_handle )->target_filename ),
	       &( ( *imaging_handle )->target_filename_size ),
	       error ) != 1 )
	 || ( imaging_handle_set_string(
	       *imaging_handle,
	       _SYSTEM_STRING( "secondary" ),
	       &( ( *imaging_handle )->secondary_target_filename ),
	       &( ( *imaging_handle )->secondary_target_filename_size ),
	       error ) != 1 )
	 || ( imaging_handle_print_parameters(
	       *imaging_handle,
	       0,
	       2,
	       1,
	       0,
	       error ) != 1 )
	 || ( imaging_handle_open_output(
	       *imaging_handle,
	       _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET ),
	       0,
	       error ) != 1 )
	 || ( imaging_handle_open_secondary_output(
	       *imaging_handle,
	       _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY ),
	       0,
	       error ) != 1 )
	 || ( imaging_handle_set_output_values(
	       *imaging_handle,
	       _SYSTEM_STRING( "program" ),
	       _SYSTEM_STRING( "version" ),
	       _SYSTEM_STRING( "model" ),
	       _SYSTEM_STRING( "serial" ),
	       error ) != 1 )
	 || ( imaging_handle_initialize_integrity_hash(
	       *imaging_handle,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Closes the notify stream and frees an imaging handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_imaging_handle_free(
     imaging_handle_t **imaging_handle,
     libcerror_error_t **error )
{
	if( ( ( *imaging_handle )->notify_stream != NULL )
	 && ( ( *imaging_handle )->notify_stream != stdout ) )
	{
		file_stream_close(
		 ( *imaging_handle )->notify_stream );

		( *imaging_handle )->notify_stream = stdout;
	}
	return( imaging_handle_free(
	         imaging_handle,
	         error ) );
}

/* Removes the files written by the tests
 */
void ewf_test_tools_imaging_handle_remove_files(
      void )
{
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01 );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET ".E02" );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET ".E03" );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY_E01 );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT );
}

/* Tests the imaging_handle_write_buffer function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_imaging_handle_write_buffer(
     uint8_t use_chunk_data_functions,
     const system_character_t *compression_values )
{
	const char *output_strings[ 6 ] = {
		EWF_TEST_TOOLS_IMAGE_SHA1,
		EWF_TEST_TOOLS_IMAGE_SHA256,
		"case 7",
		"description 8",
		"evidence 9",
		"examiner 10" };

	imaging_handle_t *imaging_handle = NULL;
	libcerror_error_t *error         = NULL;
	size32_t chunk_size              = 0;
	ssize_t write_count              = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = ewf_test_tools_imaging_handle_open_target(
	          &imaging_handle,
	          use_chunk_data_functions,
	          compression_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = imaging_handle_get_chunk_size(
	          imaging_handle,
	          &chunk_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "chunk_size",
	 chunk_size,
	 (uint32_t) EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE );

	result = ewf_test_tools_imaging_handle_write_data(
	          imaging_handle,
	          0,
	          EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_finalize_integrity_hash(
	          imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_append_read_error(
	          imaging_handle,
	          512,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_append_session(
	          imaging_handle,
	          0,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_append_track(
	          imaging_handle,
	          0,
	          256,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	write_count = imaging_handle_finalize(
	               imaging_handle,
	               &error );

	EWF_TEST_ASSERT_NOT_EQUAL_SSIZE(
	 "write_count",
	 write_count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_print_hashes(
	          imaging_handle,
	          imaging_handle->notify_stream,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_close(
	          imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewf_test_tools_imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	result = ewf_test_tools_stream_contains(
	          EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT,
	          "MD5 hash calculated over data:\t\t" EWF_TEST_TOOLS_IMAGE_MD5 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_stream_contains_strings(
	          EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT,
	          output_strings,
	          6 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_image_check(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01 ),
	          "case 7",
	          1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_image_check(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY_E01 ),
	          "case 7",
	          1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_imaging_handle_check_read_error(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01 ) );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_imaging_handle_check_read_error(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_SECONDARY_E01 ) );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	ewf_test_tools_imaging_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( imaging_handle != NULL )
	{
		ewf_test_tools_imaging_handle_free(
		 &imaging_handle,
		 NULL );
	}
	ewf_test_tools_imaging_handle_remove_files();

	return( 0 );
}

/* Tests the imaging_handle_open_output function with resume
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_imaging_handle_resume(
     void )
{
	imaging_handle_t *imaging_handle = NULL;
	libcerror_error_t *error         = NULL;
	off64_t offset                   = 0;
	int result                       = 0;

	/* Initialize test, the write is not finalized
	 */
	result = ewf_test_tools_imaging_handle_open_target(
	          &imaging_handle,
	          0,
	          _SYSTEM_STRING( "none" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* A segment file of this size contains a single chunk, only chunks of completed segment files are resumed
	 */
	result = libewf_handle_set_maximum_segment_size(
	          imaging_handle->output_handle,
	          50000,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewf_test_tools_imaging_handle_write_data(
	          imaging_handle,
	          0,
	          3 * EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_close(
	          imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewf_test_tools_imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	/* Test resuming the acquiry
	 */
	result = imaging_handle_initialize(
	          &imaging_handle,
	          1,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "imaging_handle",
	 imaging_handle );

	result = imaging_handle_open_output(
	          imaging_handle,
	          _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01 ),
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_get_output_values(
	          imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          imaging_handle->case_number,
	          _SYSTEM_STRING( "case 7" ),
	          7 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = system_string_compare(
	          imaging_handle->notes,
	          _SYSTEM_STRING( "notes 11" ),
	          9 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "bytes_per_sector",
	 (uint64_t) imaging_handle->bytes_per_sector,
	 (uint64_t) 512 );

	result = imaging_handle_get_offset(
	          imaging_handle,
	          &offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "offset % chunk_size",
	 (int) ( offset % EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE ),
	 0 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "offset",
	 (int) offset,
	 0 );

	EWF_TEST_ASSERT_LESS_THAN_INT(
	 "offset",
	 (int) offset,
	 ( 3 * EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE ) + 1 );

	offset = imaging_handle_seek_offset(
	          imaging_handle,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	ewf_test_tools_imaging_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( imaging_handle != NULL )
	{
		ewf_test_tools_imaging_handle_free(
		 &imaging_handle,
		 NULL );
	}
	ewf_test_tools_imaging_handle_remove_files();

	return( 0 );
}

/* Tests the imaging_handle_prompt_for_string function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_imaging_handle_prompt(
     void )
{
	imaging_handle_t *imaging_handle = NULL;
	libcerror_error_t *error         = NULL;
	int result                       = 0;

	result = imaging_handle_initialize(
	          &imaging_handle,
	          1,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "imaging_handle",
	 imaging_handle );

	imaging_handle->notify_stream = file_stream_open(
	                                 EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT,
	                                 "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "imaging_handle->notify_stream",
	 imaging_handle->notify_stream );

	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_IMAGING_HANDLE_STDIN,
	          "deflate\nbest\nencase4\noptical\nlogical\n1024\n128\n32\n2 MiB\n1024\n2048\nmy notes\n\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	imaging_handle->input_media_size = 131072;
	imaging_handle->bytes_per_sector = 512;

	result = imaging_handle_prompt_for_compression_method(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = imaging_handle_prompt_for_compression_level(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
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
	 (int) imaging_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_BEST );

	result = imaging_handle_prompt_for_format(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "ewf_format",
	 (int) imaging_handle->ewf_format,
	 (int) LIBEWF_FORMAT_ENCASE4 );

	result = imaging_handle_prompt_for_media_type(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "media_type",
	 (int) imaging_handle->media_type,
	 (int) LIBEWF_MEDIA_TYPE_OPTICAL );

	result = imaging_handle_prompt_for_media_flags(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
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
	 (int) ( imaging_handle->media_flags & LIBEWF_MEDIA_FLAG_PHYSICAL ),
	 0 );

	result = imaging_handle_prompt_for_bytes_per_sector(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "bytes_per_sector",
	 (uint64_t) imaging_handle->bytes_per_sector,
	 (uint64_t) 1024 );

	result = imaging_handle_prompt_for_sectors_per_chunk(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "sectors_per_chunk",
	 (uint64_t) imaging_handle->sectors_per_chunk,
	 (uint64_t) 128 );

	result = imaging_handle_prompt_for_sector_error_granularity(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "sector_error_granularity",
	 (uint64_t) imaging_handle->sector_error_granularity,
	 (uint64_t) 32 );

	result = imaging_handle_prompt_for_maximum_segment_size(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "maximum_segment_size",
	 (uint64_t) imaging_handle->maximum_segment_size,
	 (uint64_t) 2097152 );

	result = imaging_handle_prompt_for_acquiry_offset(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "acquiry_offset",
	 (uint64_t) imaging_handle->acquiry_offset,
	 (uint64_t) 1024 );

	result = imaging_handle_prompt_for_acquiry_size(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "acquiry_size",
	 (uint64_t) imaging_handle->acquiry_size,
	 (uint64_t) 2048 );

	result = imaging_handle_prompt_for_string(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          imaging_handle->notes,
	          _SYSTEM_STRING( "my notes" ),
	          9 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = imaging_handle_prompt_for_string(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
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
	result = imaging_handle_prompt_for_compression_method(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_compression_level(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_format(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_media_type(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_media_flags(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_bytes_per_sector(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_sectors_per_chunk(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_sector_error_granularity(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_maximum_segment_size(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_acquiry_offset(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_acquiry_size(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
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

	result = imaging_handle_prompt_for_string(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
	          &( imaging_handle->notes ),
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_prompt_for_string(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          NULL,
	          &( imaging_handle->notes_size ),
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

	result = imaging_handle_prompt_for_string(
	          imaging_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( imaging_handle->notes ),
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

	result = file_stream_close(
	          imaging_handle->notify_stream );

	imaging_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = imaging_handle_free(
	          &imaging_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "imaging_handle",
	 imaging_handle );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( imaging_handle != NULL )
	{
		ewf_test_tools_imaging_handle_free(
		 &imaging_handle,
		 NULL );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT );
	return( 0 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Acquires the media data of the test image
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_imaging_handle_acquire(
     libcerror_error_t **error )
{
	imaging_handle_t *imaging_handle = NULL;
	int result                       = -1;

	if( imaging_handle_initialize(
	     &imaging_handle,
	     0,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	imaging_handle->input_media_size = EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE;
	imaging_handle->acquiry_size     = EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE;
	imaging_handle->notify_stream    = file_stream_open(
	                                    EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT,
	                                    "w" );

	if( imaging_handle->notify_stream != NULL )
	{
		if( ( imaging_handle_set_string(
		       imaging_handle,
		       _SYSTEM_STRING( "case" ),
		       &( imaging_handle->case_number ),
		       &( imaging_handle->case_number_size ),
		       error ) == 1 )
		 && ( imaging_handle_open_output(
		       imaging_handle,
		       _SYSTEM_STRING( EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET ),
		       0,
		       error ) == 1 )
		 && ( imaging_handle_set_output_values(
		       imaging_handle,
		       _SYSTEM_STRING( "program" ),
		       _SYSTEM_STRING( "version" ),
		       _SYSTEM_STRING( "model" ),
		       _SYSTEM_STRING( "serial" ),
		       error ) == 1 )
		 && ( imaging_handle_initialize_integrity_hash(
		       imaging_handle,
		       error ) == 1 )
		 && ( ewf_test_tools_imaging_handle_write_data(
		       imaging_handle,
		       0,
		       EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE,
		       error ) == 1 )
		 && ( imaging_handle_finalize_integrity_hash(
		       imaging_handle,
		       error ) == 1 )
		 && ( imaging_handle_finalize(
		       imaging_handle,
		       error ) != -1 )
		 && ( imaging_handle_print_hashes(
		       imaging_handle,
		       imaging_handle->notify_stream,
		       error ) == 1 )
		 && ( imaging_handle_close(
		       imaging_handle,
		       error ) == 0 ) )
		{
			result = 1;
		}
		file_stream_close(
		 imaging_handle->notify_stream );
	}
	imaging_handle_free(
	 &imaging_handle,
	 NULL );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_TARGET_E01 );

	return( result );
}

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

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
	 "imaging_handle_initialize",
	 ewf_test_tools_imaging_handle_initialize );

	EWF_TEST_RUN(
	 "imaging_handle_set_format",
	 ewf_test_tools_imaging_handle_set_values );

	EWF_TEST_RUN_WITH_ARGS(
	 "imaging_handle_write_buffer",
	 ewf_test_tools_imaging_handle_write_buffer,
	 0,
	 _SYSTEM_STRING( "fast" ) );

	EWF_TEST_RUN_WITH_ARGS(
	 "imaging_handle_write_buffer with chunk data functions",
	 ewf_test_tools_imaging_handle_write_buffer,
	 1,
	 _SYSTEM_STRING( "none" ) );

	EWF_TEST_RUN(
	 "imaging_handle_open_output",
	 ewf_test_tools_imaging_handle_resume );

	EWF_TEST_RUN(
	 "imaging_handle_prompt_for_string",
	 ewf_test_tools_imaging_handle_prompt );

#if defined( HAVE_EWF_TEST_MEMORY )

	EWF_TEST_RUN_WITH_ARGS(
	 "imaging_handle_write_buffer with failing memory functions",
	 ewf_test_tools_memory_loop,
	 ewf_test_tools_imaging_handle_acquire );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_IMAGING_HANDLE_OUTPUT );

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
