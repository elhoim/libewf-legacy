/*
 * Tools export_handle type test program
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
#include "../ewftools/export_handle.h"
#include "../ewftools/log_handle.h"

#define EWF_TEST_TOOLS_EXPORT_HANDLE_BASENAME	"ewf_test_tools_export_handle"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_FILENAME	"ewf_test_tools_export_handle.E01"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET	"ewf_test_tools_export_handle_target"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW	"ewf_test_tools_export_handle_target.raw"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW_INFO	"ewf_test_tools_export_handle_target.raw.info"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01	"ewf_test_tools_export_handle_target.E01"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_LOWER_E01	"ewf_test_tools_export_handle_target.e01"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_S01	"ewf_test_tools_export_handle_target.s01"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT	"ewf_test_tools_export_handle_output.txt"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_STDIN	"ewf_test_tools_export_handle_stdin.txt"
#define EWF_TEST_TOOLS_EXPORT_HANDLE_LOG	"ewf_test_tools_export_handle_log.txt"

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 5;
	int test_number                 = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests = 2;
#endif

	/* Test regular cases
	 */
	result = export_handle_initialize(
	          &export_handle,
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
	 "export_handle",
	 export_handle );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	/* Test error cases
	 */
	result = export_handle_initialize(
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

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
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

	export_handle = NULL;

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test export_handle_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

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
		/* Test export_handle_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = export_handle_initialize(
		          &export_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
			 "export_handle",
			 export_handle );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = export_handle_free(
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the export_handle_set_output_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_export_handle_set_values(
     void )
{
	size32_t chunk_size            = 0;
	uint8_t buffer[ 16 ]           = { 0 };

	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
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
	 "export_handle",
	 export_handle );

	/* Test regular cases
	 */
	result = export_handle_set_output_format(
	          export_handle,
	          _SYSTEM_STRING( "raw" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "output_format",
	 (int) export_handle->output_format,
	 (int) EXPORT_HANDLE_OUTPUT_FORMAT_RAW );

	result = export_handle_set_output_format(
	          export_handle,
	          _SYSTEM_STRING( "files" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "output_format",
	 (int) export_handle->output_format,
	 (int) EXPORT_HANDLE_OUTPUT_FORMAT_FILES );

	result = export_handle_set_output_format(
	          export_handle,
	          _SYSTEM_STRING( "encase5" ),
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
	 (int) export_handle->ewf_format,
	 (int) LIBEWF_FORMAT_ENCASE5 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "output_format",
	 (int) export_handle->output_format,
	 (int) EXPORT_HANDLE_OUTPUT_FORMAT_EWF );

	result = export_handle_set_output_format(
	          export_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_compression_values(
	          export_handle,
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
	 (int) export_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_NONE );

	result = export_handle_set_compression_values(
	          export_handle,
	          _SYSTEM_STRING( "fast" ),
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
	 (int) export_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_FAST );

	result = export_handle_set_compression_values(
	          export_handle,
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
	 (int) export_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_BEST );

	result = export_handle_set_compression_values(
	          export_handle,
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
	 (int) export_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_FAST );

	result = export_handle_set_compression_values(
	          export_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_sectors_per_chunk(
	          export_handle,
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
	 (int) export_handle->sectors_per_chunk,
	 (int) 128 );

	result = export_handle_set_export_offset(
	          export_handle,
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
	 "export_offset",
	 export_handle->export_offset,
	 (uint64_t) 512 );

	result = export_handle_set_export_size(
	          export_handle,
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
	 "export_size",
	 export_handle->export_size,
	 (uint64_t) 1024 );

	result = export_handle_set_export_offset(
	          export_handle,
	          _SYSTEM_STRING( "-1" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_size(
	          export_handle,
	          _SYSTEM_STRING( "-1" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_set_export_offset(
	          export_handle,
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

	result = export_handle_set_export_size(
	          export_handle,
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

	result = export_handle_set_header_codepage(
	          export_handle,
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
	 (int) export_handle->header_codepage,
	 (int) LIBEWF_CODEPAGE_WINDOWS_1250 );

	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_EWF;
	export_handle->ewf_format    = LIBEWF_FORMAT_ENCASE6;

	result = export_handle_set_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) 2097152 );

	/* Values that are out of range are replaced by the default
	 */
	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_EWF;
	export_handle->ewf_format    = LIBEWF_FORMAT_ENCASE6;

	result = export_handle_set_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_EWF;
	export_handle->ewf_format    = LIBEWF_FORMAT_ENCASE5;

	result = export_handle_set_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_EWF;
	export_handle->ewf_format    = LIBEWF_FORMAT_ENCASE6;

	result = export_handle_set_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_RAW;
	export_handle->ewf_format    = LIBEWF_FORMAT_ENCASE6;

	result = export_handle_set_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) EWFCOMMON_DEFAULT_SEGMENT_FILE_SIZE );

	result = export_handle_set_process_buffer_size(
	          export_handle,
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
	 export_handle->process_buffer_size,
	 (size_t) 1048576 );

	result = export_handle_set_additional_digest_types(
	          export_handle,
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
	 (int) export_handle->calculate_sha1,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "calculate_sha256",
	 (int) export_handle->calculate_sha256,
	 1 );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "target" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "target_path_size",
	 export_handle->target_path_size,
	 (size_t) 7 );

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "other" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          export_handle->target_path,
	          _SYSTEM_STRING( "other" ),
	          6 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_maximum_number_of_open_handles(
	          export_handle,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = export_handle_set_output_format(
	          NULL,
	          _SYSTEM_STRING( "raw" ),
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

	result = export_handle_set_compression_values(
	          NULL,
	          _SYSTEM_STRING( "none" ),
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

	result = export_handle_set_sectors_per_chunk(
	          NULL,
	          _SYSTEM_STRING( "64" ),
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

	result = export_handle_set_export_offset(
	          NULL,
	          _SYSTEM_STRING( "0" ),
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

	result = export_handle_set_export_offset(
	          export_handle,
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

	result = export_handle_set_export_size(
	          NULL,
	          _SYSTEM_STRING( "0" ),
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

	result = export_handle_set_export_size(
	          export_handle,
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

	result = export_handle_set_header_codepage(
	          NULL,
	          _SYSTEM_STRING( "ascii" ),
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

	result = export_handle_set_maximum_segment_size(
	          NULL,
	          _SYSTEM_STRING( "2 MiB" ),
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

	result = export_handle_set_process_buffer_size(
	          NULL,
	          _SYSTEM_STRING( "1 MiB" ),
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

	result = export_handle_set_additional_digest_types(
	          NULL,
	          _SYSTEM_STRING( "sha1" ),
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

	result = export_handle_set_maximum_number_of_open_handles(
	          NULL,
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

	result = export_handle_set_string(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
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

	result = export_handle_set_string(
	          export_handle,
	          NULL,
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          NULL,
	          &( export_handle->target_path_size ),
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( "a" ),
	          &( export_handle->target_path ),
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

	result = export_handle_signal_abort(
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

	result = export_handle_open_input(
	          NULL,
	          NULL,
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

	result = export_handle_open_output(
	          NULL,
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

	result = export_handle_close(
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

	result = export_handle_initialize_integrity_hash(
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

	result = export_handle_update_integrity_hash(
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

	result = export_handle_finalize_integrity_hash(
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

	result = export_handle_input_is_corrupted(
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

	result = export_handle_get_output_chunk_size(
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

	result = export_handle_set_output_values(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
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

	result = export_handle_set_hash_value(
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

	result = export_handle_append_read_error(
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

	result = export_handle_export_input(
	          NULL,
	          0,
	          0,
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

	result = export_handle_hash_values_fprint(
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

	result = export_handle_checksum_errors_fprint(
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

	result = export_handle_swap_byte_pairs(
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

	result = export_handle_prepare_read_buffer(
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

	result = export_handle_read_buffer(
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

	result = export_handle_prepare_write_buffer(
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

	result = export_handle_write_buffer(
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

	result = export_handle_export_single_files(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          0,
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

	result = export_handle_finalize(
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

	export_handle->output_format = EXPORT_HANDLE_OUTPUT_FORMAT_FILES;

	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 (int) export_handle->abort,
	 1 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Exports the test image
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_export_handle_export_image(
     const system_character_t *output_format,
     const system_character_t *compression_values,
     const system_character_t *export_offset,
     const system_character_t *export_size,
     uint8_t use_chunk_data_functions,
     uint8_t swap_byte_pairs,
     libcerror_error_t **error )
{
	system_character_t *filenames[ 1 ];

	export_handle_t *export_handle = NULL;
	log_handle_t *log_handle       = NULL;
	int result                     = -1;

	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_FILENAME );

	if( export_handle_initialize(
	     &export_handle,
	     1,
	     use_chunk_data_functions,
	     error ) != 1 )
	{
		goto on_error;
	}
	export_handle->notify_stream = file_stream_open(
	                                EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT,
	                                "w" );

	if( export_handle->notify_stream == NULL )
	{
		goto on_error;
	}
	if( ( export_handle_set_output_format(
	       export_handle,
	       output_format,
	       error ) != 1 )
	 || ( export_handle_open_input(
	       export_handle,
	       filenames,
	       1,
	       error ) != 1 )
	 || ( export_handle_set_compression_values(
	       export_handle,
	       compression_values,
	       error ) != 1 )
	 || ( export_handle_set_export_offset(
	       export_handle,
	       export_offset,
	       error ) != 1 )
	 || ( export_handle_set_export_size(
	       export_handle,
	       export_size,
	       error ) != 1 )
	 || ( export_handle_set_additional_digest_types(
	       export_handle,
	       _SYSTEM_STRING( "sha1,sha256" ),
	       error ) == -1 ) )
	{
		goto on_error;
	}
	if( ( export_handle_open_output(
	       export_handle,
	       _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET ),
	       error ) != 1 )
	 || ( export_handle_set_output_values(
	       export_handle,
	       _SYSTEM_STRING( "test system" ),
	       _SYSTEM_STRING( "test program" ),
	       _SYSTEM_STRING( "1.2.3" ),
	       1,
	       0,
	       error ) != 1 ) )
	{
		goto on_error;
	}
	if( log_handle_initialize(
	     &log_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( log_handle_open(
	     log_handle,
	     _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_LOG ),
	     error ) != 1 )
	{
		goto on_error;
	}
	result = export_handle_export_input(
	          export_handle,
	          swap_byte_pairs,
	          0,
	          log_handle,
	          error );

	if( export_handle_close(
	     export_handle,
	     error ) != 0 )
	{
		result = -1;
	}
on_error:
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( export_handle != NULL )
	{
		if( export_handle->notify_stream != NULL )
		{
			file_stream_close(
			 export_handle->notify_stream );
		}
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( result );
}

/* Compares the data of an exported raw file with the media data of the test image
 * Returns 1 if equal or 0 if not
 */
int ewf_test_tools_export_handle_check_raw(
     const char *filename,
     size_t media_offset,
     size_t media_size,
     uint8_t swap_byte_pairs )
{
	static uint8_t data[ EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE + 1 ];

	FILE *file_stream = NULL;
	size_t data_index = 0;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              data,
	              EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE + 1 );

	file_stream_close(
	 file_stream );

	if( read_count != media_size )
	{
		return( 0 );
	}
	for( data_index = 0;
	     data_index < media_size;
	     data_index++ )
	{
		if( data[ data_index ] != ewf_test_tools_image_get_byte(
		                           media_offset + ( swap_byte_pairs != 0 ? ( data_index ^ 1 ) : data_index ) ) )
		{
			return( 0 );
		}
	}
	return( 1 );
}

/* Removes the files written by the tests
 */
void ewf_test_tools_export_handle_remove_files(
      void )
{
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_LOG );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW_INFO );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_LOWER_E01 );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_S01 );
}

typedef struct ewf_test_tools_export_handle_ewf_export ewf_test_tools_export_handle_ewf_export_t;

struct ewf_test_tools_export_handle_ewf_export
{
	/* The output format
	 */
	const system_character_t *output_format;

	/* The compression values
	 */
	const system_character_t *compression_values;

	/* The filename of the first segment file
	 */
	const system_character_t *filename;

	/* Value to indicate the chunk data functions should be used
	 */
	uint8_t use_chunk_data_functions;
};

ewf_test_tools_export_handle_ewf_export_t ewf_test_tools_export_handle_ewf_exports[ 8 ] = {
	{ _SYSTEM_STRING( "encase6" ), _SYSTEM_STRING( "none" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 ), 0 },
	{ _SYSTEM_STRING( "encase6" ), _SYSTEM_STRING( "none" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 ), 1 },
	{ _SYSTEM_STRING( "encase5" ), _SYSTEM_STRING( "best" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 ), 0 },
	{ _SYSTEM_STRING( "ftk" ), _SYSTEM_STRING( "empty-block" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 ), 0 },
	{ _SYSTEM_STRING( "smart" ), _SYSTEM_STRING( "fast" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_S01 ), 0 },
	{ _SYSTEM_STRING( "ewfx" ), _SYSTEM_STRING( "fast" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_LOWER_E01 ), 0 },
	{ _SYSTEM_STRING( "linen6" ), _SYSTEM_STRING( "none" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 ), 0 },
	{ _SYSTEM_STRING( "ewf" ), _SYSTEM_STRING( "none" ), _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_LOWER_E01 ), 0 } };

/* Tests the export_handle_export_input function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_export_handle_export_input(
     void )
{
	libcerror_error_t *error         = NULL;
	int export_index                 = 0;
	int result                       = 0;
	uint8_t swap_byte_pairs          = 0;
	uint8_t use_chunk_data_functions = 0;

	/* Initialize test
	 */
	ewf_test_tools_export_handle_remove_files();

	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_EXPORT_HANDLE_BASENAME ),
	          LIBEWF_FORMAT_ENCASE6,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test exporting to raw
	 */
	for( use_chunk_data_functions = 0;
	     use_chunk_data_functions < 2;
	     use_chunk_data_functions++ )
	{
		result = ewf_test_tools_export_handle_export_image(
		          _SYSTEM_STRING( "raw" ),
		          _SYSTEM_STRING( "none" ),
		          _SYSTEM_STRING( "0" ),
		          _SYSTEM_STRING( "131072" ),
		          use_chunk_data_functions,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_export_handle_check_raw(
		          EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW,
		          0,
		          EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE,
		          0 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_tools_stream_contains(
		          EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT,
		          "MD5 hash calculated over data:\t\t" EWF_TEST_TOOLS_IMAGE_MD5 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_tools_image_remove(
		 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW );
	}
	/* Test exporting the second chunk and a part of the third chunk to raw with and without swapped bytes
	 */
	for( swap_byte_pairs = 0;
	     swap_byte_pairs < 2;
	     swap_byte_pairs++ )
	{
		result = ewf_test_tools_export_handle_export_image(
		          _SYSTEM_STRING( "raw" ),
		          _SYSTEM_STRING( "none" ),
		          _SYSTEM_STRING( "32768" ),
		          _SYSTEM_STRING( "40960" ),
		          0,
		          swap_byte_pairs,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_export_handle_check_raw(
		          EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW,
		          32768,
		          40960,
		          swap_byte_pairs );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_tools_image_remove(
		 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_RAW );
	}
	/* Test exporting to EWF
	 */
	for( export_index = 0;
	     export_index < 8;
	     export_index++ )
	{
		result = ewf_test_tools_export_handle_export_image(
		          ewf_test_tools_export_handle_ewf_exports[ export_index ].output_format,
		          ewf_test_tools_export_handle_ewf_exports[ export_index ].compression_values,
		          _SYSTEM_STRING( "0" ),
		          _SYSTEM_STRING( "131072" ),
		          ewf_test_tools_export_handle_ewf_exports[ export_index ].use_chunk_data_functions,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_image_check(
		          ewf_test_tools_export_handle_ewf_exports[ export_index ].filename,
		          "case 1",
		          0 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_tools_image_remove(
		 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_E01 );
		ewf_test_tools_image_remove(
		 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_LOWER_E01 );
		ewf_test_tools_image_remove(
		 EWF_TEST_TOOLS_EXPORT_HANDLE_TARGET_S01 );
	}
	/* Test exporting a corrupted image
	 */
	result = ewf_test_tools_image_corrupt(
	          EWF_TEST_TOOLS_EXPORT_HANDLE_FILENAME );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_export_handle_export_image(
	          _SYSTEM_STRING( "raw" ),
	          _SYSTEM_STRING( "none" ),
	          _SYSTEM_STRING( "0" ),
	          _SYSTEM_STRING( "131072" ),
	          0,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewf_test_tools_stream_contains(
	          EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT,
	          "total number: 1" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_stream_contains(
	          EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT,
	          "64 - 127" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	ewf_test_tools_export_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	ewf_test_tools_export_handle_remove_files();

	return( 0 );
}

/* Tests the export_handle_prompt_for_compression_method function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_export_handle_prompt(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	result = export_handle_initialize(
	          &export_handle,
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
	 "export_handle",
	 export_handle );

	export_handle->notify_stream = file_stream_open(
	                                EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT,
	                                "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle->notify_stream",
	 export_handle->notify_stream );

	export_handle->input_media_size = 131072;

	result = ewf_test_tools_image_set_input(
	          EWF_TEST_TOOLS_EXPORT_HANDLE_STDIN,
	          "deflate\nbest\nencase4\n128\n2 MiB\n1024\n2048\nmy target\n\n" );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_prompt_for_compression_method(
	          export_handle,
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
	 "compression_method",
	 (int) export_handle->compression_method,
	 (int) LIBEWF_COMPRESSION_METHOD_DEFLATE );

	result = export_handle_prompt_for_compression_level(
	          export_handle,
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
	 (int) export_handle->compression_level,
	 (int) LIBEWF_COMPRESSION_BEST );

	result = export_handle_prompt_for_output_format(
	          export_handle,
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
	 (int) export_handle->ewf_format,
	 (int) LIBEWF_FORMAT_ENCASE4 );

	result = export_handle_prompt_for_sectors_per_chunk(
	          export_handle,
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
	 "sectors_per_chunk",
	 (int) export_handle->sectors_per_chunk,
	 128 );

	result = export_handle_prompt_for_maximum_segment_size(
	          export_handle,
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
	 export_handle->maximum_segment_size,
	 (uint64_t) 2097152 );

	result = export_handle_prompt_for_export_offset(
	          export_handle,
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
	 "export_offset",
	 export_handle->export_offset,
	 (uint64_t) 1024 );

	result = export_handle_prompt_for_export_size(
	          export_handle,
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
	 "export_size",
	 export_handle->export_size,
	 (uint64_t) 2048 );

	result = export_handle_prompt_for_string(
	          export_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          export_handle->target_path,
	          _SYSTEM_STRING( "my target" ),
	          10 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_prompt_for_string(
	          export_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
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
	result = export_handle_prompt_for_compression_method(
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

	result = export_handle_prompt_for_compression_level(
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

	result = export_handle_prompt_for_output_format(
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

	result = export_handle_prompt_for_sectors_per_chunk(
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

	result = export_handle_prompt_for_maximum_segment_size(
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

	result = export_handle_prompt_for_export_offset(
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

	result = export_handle_prompt_for_export_size(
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

	result = export_handle_prompt_for_string(
	          NULL,
	          _SYSTEM_STRING( "Request" ),
	          &( export_handle->target_path ),
	          &( export_handle->target_path_size ),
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

	result = export_handle_prompt_for_string(
	          export_handle,
	          _SYSTEM_STRING( "Request" ),
	          NULL,
	          &( export_handle->target_path_size ),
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

	result = export_handle_prompt_for_string(
	          export_handle,
	          _SYSTEM_STRING( "Request" ),
	          &( export_handle->target_path ),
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
	          export_handle->notify_stream );

	export_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "export_handle",
	 export_handle );

	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( export_handle != NULL )
	{
		if( ( export_handle->notify_stream != NULL )
		 && ( export_handle->notify_stream != stdout ) )
		{
			file_stream_close(
			 export_handle->notify_stream );
		}
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	ewf_test_tools_image_remove_input(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_STDIN );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_EXPORT_HANDLE_OUTPUT );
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
	 "export_handle_initialize",
	 ewf_test_tools_export_handle_initialize );

	EWF_TEST_RUN(
	 "export_handle_set_output_format",
	 ewf_test_tools_export_handle_set_values );

	EWF_TEST_RUN(
	 "export_handle_export_input",
	 ewf_test_tools_export_handle_export_input );

	EWF_TEST_RUN(
	 "export_handle_prompt_for_string",
	 ewf_test_tools_export_handle_prompt );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
