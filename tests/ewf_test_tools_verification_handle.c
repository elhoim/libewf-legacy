/*
 * Tools verification_handle type test program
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

#include "../ewftools/log_handle.h"
#include "../ewftools/verification_handle.h"

#define EWF_TEST_TOOLS_VERIFICATION_HANDLE_BASENAME	"ewf_test_tools_verification_handle"
#define EWF_TEST_TOOLS_VERIFICATION_HANDLE_FILENAME	"ewf_test_tools_verification_handle.E01"
#define EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT	"ewf_test_tools_verification_handle_output.txt"
#define EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG		"ewf_test_tools_verification_handle_log.txt"

/* Tests the verification_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_initialize(
     void )
{
	verification_handle_t *verification_handle = NULL;
	libcerror_error_t *error                   = NULL;
	int result                                 = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests            = 4;
	int test_number                            = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests            = 1;
#endif

	/* Test regular cases
	 */
	result = verification_handle_initialize(
	          &verification_handle,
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
	 "verification_handle",
	 verification_handle );

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "verification_handle",
	 verification_handle );

	/* Test error cases
	 */
	result = verification_handle_initialize(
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

	verification_handle = (verification_handle_t *) 0x12345678UL;

	result = verification_handle_initialize(
	          &verification_handle,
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

	verification_handle = NULL;

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test verification_handle_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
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
			 "verification_handle",
			 verification_handle );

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
		/* Test verification_handle_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = verification_handle_initialize(
		          &verification_handle,
		          1,
		          0,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( verification_handle != NULL )
			{
				verification_handle_free(
				 &verification_handle,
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
			 "verification_handle",
			 verification_handle );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = verification_handle_free(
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
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the verification_handle_set_format function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_set_values(
     void )
{
	verification_handle_t *verification_handle = NULL;
	libcerror_error_t *error                   = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	result = verification_handle_initialize(
	          &verification_handle,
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
	 "verification_handle",
	 verification_handle );

	/* Test regular cases
	 */
	result = verification_handle_set_format(
	          verification_handle,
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
	 "input_format",
	 (int) verification_handle->input_format,
	 (int) 'f' );

	result = verification_handle_set_format(
	          verification_handle,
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
	 "input_format",
	 (int) verification_handle->input_format,
	 (int) 'r' );

	result = verification_handle_set_format(
	          verification_handle,
	          _SYSTEM_STRING( "x" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_set_format(
	          verification_handle,
	          _SYSTEM_STRING( "abc" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_set_format(
	          verification_handle,
	          _SYSTEM_STRING( "abcde" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_set_header_codepage(
	          verification_handle,
	          _SYSTEM_STRING( "windows-1251" ),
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
	 (int) verification_handle->header_codepage,
	 (int) LIBEWF_CODEPAGE_WINDOWS_1251 );

	result = verification_handle_set_process_buffer_size(
	          verification_handle,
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
	 verification_handle->process_buffer_size,
	 (size_t) 1048576 );

	/* The input handle has not been opened yet
	 */
	result = verification_handle_set_zero_chunk_on_error(
	          verification_handle,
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

	result = verification_handle_set_maximum_number_of_open_handles(
	          verification_handle,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_signal_abort(
	          verification_handle,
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
	 (int) verification_handle->abort,
	 1 );

	/* Test error cases
	 */
	result = verification_handle_set_format(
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

	result = verification_handle_set_header_codepage(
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

	result = verification_handle_set_process_buffer_size(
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

	result = verification_handle_set_zero_chunk_on_error(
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

	result = verification_handle_set_maximum_number_of_open_handles(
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

	result = verification_handle_signal_abort(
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

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "verification_handle",
	 verification_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

typedef struct ewf_test_tools_verification_handle_digest_type ewf_test_tools_verification_handle_digest_type_t;

struct ewf_test_tools_verification_handle_digest_type
{
	/* The string
	 */
	const system_character_t *string;

	/* The expected value of calculate SHA1
	 */
	int calculate_sha1;

	/* The expected value of calculate SHA256
	 */
	int calculate_sha256;
};

ewf_test_tools_verification_handle_digest_type_t ewf_test_tools_verification_handle_digest_types[ 17 ] = {
	{ _SYSTEM_STRING( "sha1" ), 1, 0 },
	{ _SYSTEM_STRING( "SHA1" ), 1, 0 },
	{ _SYSTEM_STRING( "sha-1" ), 1, 0 },
	{ _SYSTEM_STRING( "sha_1" ), 1, 0 },
	{ _SYSTEM_STRING( "SHA-1" ), 1, 0 },
	{ _SYSTEM_STRING( "SHA_1" ), 1, 0 },
	{ _SYSTEM_STRING( "sha256" ), 0, 1 },
	{ _SYSTEM_STRING( "SHA256" ), 0, 1 },
	{ _SYSTEM_STRING( "sha-256" ), 0, 1 },
	{ _SYSTEM_STRING( "sha_256" ), 0, 1 },
	{ _SYSTEM_STRING( "SHA-256" ), 0, 1 },
	{ _SYSTEM_STRING( "SHA_256" ), 0, 1 },
	{ _SYSTEM_STRING( "sha2" ), 0, 0 },
	{ _SYSTEM_STRING( "sha-2x" ), 0, 0 },
	{ _SYSTEM_STRING( "sha255" ), 0, 0 },
	{ _SYSTEM_STRING( "sha-255" ), 0, 0 },
	{ _SYSTEM_STRING( "md5" ), 0, 0 } };

/* Tests the verification_handle_set_additional_digest_types function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_set_additional_digest_types(
     void )
{
	verification_handle_t *verification_handle = NULL;
	libcerror_error_t *error                   = NULL;
	int result                                 = 0;
	int type_index                             = 0;

	/* Test regular cases, types that are not supported are ignored
	 */
	for( type_index = 0;
	     type_index < 17;
	     type_index++ )
	{
		result = verification_handle_initialize(
		          &verification_handle,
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

		result = verification_handle_set_additional_digest_types(
		          verification_handle,
		          ewf_test_tools_verification_handle_digest_types[ type_index ].string,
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
		 (int) verification_handle->calculate_sha1,
		 ewf_test_tools_verification_handle_digest_types[ type_index ].calculate_sha1 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "calculate_sha256",
		 (int) verification_handle->calculate_sha256,
		 ewf_test_tools_verification_handle_digest_types[ type_index ].calculate_sha256 );

		result = verification_handle_free(
		          &verification_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = verification_handle_set_additional_digest_types(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

/* Verifies the test image
 * If calculate_digest_hashes is 1 MD5, SHA1 and SHA256 are calculated, if 2 only MD5
 * Returns the result of verification_handle_verify_input or -2 on error
 */
int ewf_test_tools_verification_handle_verify_image(
     uint8_t use_chunk_data_functions,
     uint8_t calculate_digest_hashes,
     libcerror_error_t **error )
{
	system_character_t *filenames[ 1 ];

	log_handle_t *log_handle                   = NULL;
	verification_handle_t *verification_handle = NULL;
	int result                                 = -2;

	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_FILENAME );

	if( verification_handle_initialize(
	     &verification_handle,
	     calculate_digest_hashes != 0,
	     use_chunk_data_functions,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( calculate_digest_hashes == 1 )
	{
		if( verification_handle_set_additional_digest_types(
		     verification_handle,
		     _SYSTEM_STRING( "sha1,sha256" ),
		     error ) == -1 )
		{
			goto on_error;
		}
	}
	verification_handle->notify_stream = file_stream_open(
	                                      EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT,
	                                      "w" );

	if( verification_handle->notify_stream == NULL )
	{
		goto on_error;
	}
	if( log_handle_initialize(
	     &log_handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG );

	if( log_handle_open(
	     log_handle,
	     _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG ),
	     error ) != 1 )
	{
		goto on_error;
	}
	if( verification_handle_open_input(
	     verification_handle,
	     filenames,
	     1,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( verification_handle_set_zero_chunk_on_error(
	     verification_handle,
	     1,
	     error ) != 1 )
	{
		goto on_error;
	}
	result = verification_handle_verify_input(
	          verification_handle,
	          1,
	          log_handle,
	          error );

	if( verification_handle_close(
	     verification_handle,
	     error ) != 0 )
	{
		result = -2;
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
	if( verification_handle != NULL )
	{
		if( verification_handle->notify_stream != NULL )
		{
			file_stream_close(
			 verification_handle->notify_stream );
		}
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( result );
}

/* Removes the files written by the tests
 */
void ewf_test_tools_verification_handle_remove_files(
      void )
{
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_VERIFICATION_HANDLE_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG );
}

/* Tests the verification_handle_verify_input function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_verify_input(
     void )
{
	const char *hash_strings[ 4 ] = {
		"MD5 hash calculated over data:\t\t" EWF_TEST_TOOLS_IMAGE_MD5,
		"SHA1 hash calculated over data:\t\t" EWF_TEST_TOOLS_IMAGE_SHA1,
		EWF_TEST_TOOLS_IMAGE_SHA256,
		"stored in file:\t\t" EWF_TEST_TOOLS_IMAGE_MD5 };

	const char *checksum_error_strings[ 3 ] = {
		"Sector validation errors:",
		"total number: 1\n",
		"at sector(s): 64 - 127 (number: 64)" };

	libcerror_error_t *error         = NULL;
	int result                       = 0;
	uint8_t use_chunk_data_functions = 0;

	/* Test an image of which the stored digest hashes match
	 */
	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_BASENAME ),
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

	for( use_chunk_data_functions = 0;
	     use_chunk_data_functions < 2;
	     use_chunk_data_functions++ )
	{
		result = ewf_test_tools_verification_handle_verify_image(
		          use_chunk_data_functions,
		          1,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_stream_contains_strings(
		          EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT,
		          hash_strings,
		          4 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_tools_stream_contains_strings(
		          EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG,
		          hash_strings,
		          4 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Test an image of which the stored digest hashes do not match
	 */
	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_BASENAME ),
	          LIBEWF_FORMAT_ENCASE6,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( use_chunk_data_functions = 0;
	     use_chunk_data_functions < 2;
	     use_chunk_data_functions++ )
	{
		result = ewf_test_tools_verification_handle_verify_image(
		          use_chunk_data_functions,
		          1,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_stream_contains(
		          EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT,
		          "00112233445566778899aabbccddeeff" );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test without calculating the digest hashes
		 */
		result = ewf_test_tools_verification_handle_verify_image(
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

		/* Test with only the MD5 digest hash
		 */
		result = ewf_test_tools_verification_handle_verify_image(
		          use_chunk_data_functions,
		          2,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test an image with a corrupted chunk
	 */
	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_BASENAME ),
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

	result = ewf_test_tools_image_corrupt(
	          EWF_TEST_TOOLS_VERIFICATION_HANDLE_FILENAME );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( use_chunk_data_functions = 0;
	     use_chunk_data_functions < 2;
	     use_chunk_data_functions++ )
	{
		result = ewf_test_tools_verification_handle_verify_image(
		          use_chunk_data_functions,
		          1,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_tools_stream_contains_strings(
		          EWF_TEST_TOOLS_VERIFICATION_HANDLE_OUTPUT,
		          checksum_error_strings,
		          3 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_tools_stream_contains_strings(
		          EWF_TEST_TOOLS_VERIFICATION_HANDLE_LOG,
		          checksum_error_strings,
		          3 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Clean up
	 */
	ewf_test_tools_verification_handle_remove_files();

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	ewf_test_tools_verification_handle_remove_files();

	return( 0 );
}

/* Tests the verification_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_open_input(
     void )
{
	system_character_t *filenames[ 1 ];
	uint8_t buffer[ 16 ]                       = { 0 };

	verification_handle_t *verification_handle = NULL;
	libcerror_error_t *error                   = NULL;
	int result                                 = 0;

	result = verification_handle_initialize(
	          &verification_handle,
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
	 "verification_handle",
	 verification_handle );

	filenames[ 0 ] = _SYSTEM_STRING( "ewf_test_tools_verification_handle_missing.E01" );

	/* Test error cases
	 */
	result = verification_handle_open_input(
	          NULL,
	          filenames,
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

	result = verification_handle_open_input(
	          verification_handle,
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

	result = verification_handle_open_input(
	          verification_handle,
	          filenames,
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

	result = verification_handle_open_input(
	          verification_handle,
	          filenames,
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

	result = verification_handle_close(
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

	result = verification_handle_verify_input(
	          NULL,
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

	result = verification_handle_verify_single_files(
	          NULL,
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

	result = verification_handle_initialize_integrity_hash(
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

	result = verification_handle_update_integrity_hash(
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

	result = verification_handle_finalize_integrity_hash(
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

	result = verification_handle_get_integrity_hash_from_input(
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

	result = verification_handle_append_read_error(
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

	result = verification_handle_hash_values_fprint(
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

	result = verification_handle_additional_hash_values_fprint(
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

	result = verification_handle_checksum_errors_fprint(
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

	result = verification_handle_verify_file_entry(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "" ),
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

	result = verification_handle_verify_sub_file_entries(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "" ),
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

	result = verification_handle_get_integrity_hash_from_file_entry(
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

	result = verification_handle_update_integrity_hash(
	          verification_handle,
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

	result = verification_handle_update_integrity_hash(
	          verification_handle,
	          buffer,
	          (size_t) SSIZE_MAX + 1,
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

	result = verification_handle_hash_values_fprint(
	          verification_handle,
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

	result = verification_handle_additional_hash_values_fprint(
	          verification_handle,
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

	result = verification_handle_checksum_errors_fprint(
	          verification_handle,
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

	result = verification_handle_prepare_read_buffer(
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

	result = verification_handle_prepare_read_buffer(
	          verification_handle,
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

	result = verification_handle_read_buffer(
	          NULL,
	          NULL,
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

	result = verification_handle_read_buffer(
	          verification_handle,
	          NULL,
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

	result = verification_handle_free(
	          &verification_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "verification_handle",
	 verification_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Writes the image used by the memory tests
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_verification_handle_write_memory_image(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_VERIFICATION_HANDLE_BASENAME ),
	          LIBEWF_FORMAT_ENCASE6,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Verifies the test image using the buffered functions
 * Returns the result of ewf_test_tools_verification_handle_verify_image
 */
int ewf_test_tools_verification_handle_verify_buffered(
     libcerror_error_t **error )
{
	return( ewf_test_tools_verification_handle_verify_image(
	         0,
	         0,
	         error ) );
}

/* Verifies the test image using the chunk functions
 * Returns the result of ewf_test_tools_verification_handle_verify_image
 */
int ewf_test_tools_verification_handle_verify_chunk(
     libcerror_error_t **error )
{
	return( ewf_test_tools_verification_handle_verify_image(
	         1,
	         0,
	         error ) );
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
	 "verification_handle_initialize",
	 ewf_test_tools_verification_handle_initialize );

	EWF_TEST_RUN(
	 "verification_handle_set_format",
	 ewf_test_tools_verification_handle_set_values );

	EWF_TEST_RUN(
	 "verification_handle_set_additional_digest_types",
	 ewf_test_tools_verification_handle_set_additional_digest_types );

	EWF_TEST_RUN(
	 "verification_handle_verify_input",
	 ewf_test_tools_verification_handle_verify_input );

	EWF_TEST_RUN(
	 "verification_handle_open_input",
	 ewf_test_tools_verification_handle_open_input );

#if defined( HAVE_EWF_TEST_MEMORY )

	EWF_TEST_RUN(
	 "initialize memory tests",
	 ewf_test_tools_verification_handle_write_memory_image );

	EWF_TEST_RUN_WITH_ARGS(
	 "verification_handle_verify_input with failing memory functions",
	 ewf_test_tools_memory_loop,
	 ewf_test_tools_verification_handle_verify_buffered );

	EWF_TEST_RUN_WITH_ARGS(
	 "verification_handle_verify_input using chunk data with failing memory functions",
	 ewf_test_tools_memory_loop,
	 ewf_test_tools_verification_handle_verify_chunk );
	ewf_test_tools_verification_handle_remove_files();

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
