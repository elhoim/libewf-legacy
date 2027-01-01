/*
 * Tools info_handle type test program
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

#include "../ewftools/info_handle.h"

#define EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT	"ewf_test_tools_info_handle_output.txt"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int test_number                 = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests = 1;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	result = info_handle_free(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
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

	info_handle = NULL;

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = info_handle_free(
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_set_values function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_set_values(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	/* Test regular cases
	 */
	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "dfxml" ),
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
	 (int) info_handle->output_format,
	 (int) INFO_HANDLE_OUTPUT_FORMAT_DFXML );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "text" ),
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
	 (int) info_handle->output_format,
	 (int) INFO_HANDLE_OUTPUT_FORMAT_TEXT );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "x" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "xx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxxxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "dm" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "date_format",
	 (int) info_handle->date_format,
	 (int) LIBEWF_DATE_FORMAT_DAYMONTH );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "md" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "date_format",
	 (int) info_handle->date_format,
	 (int) LIBEWF_DATE_FORMAT_MONTHDAY );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "iso8601" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "date_format",
	 (int) info_handle->date_format,
	 (int) LIBEWF_DATE_FORMAT_ISO8601 );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "ctime" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "date_format",
	 (int) info_handle->date_format,
	 (int) LIBEWF_DATE_FORMAT_CTIME );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "x" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "xx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_date_format(
	          info_handle,
	          _SYSTEM_STRING( "xxxxxxx" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_header_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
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
	 info_handle->header_codepage,
	 LIBEWF_CODEPAGE_WINDOWS_1252 );

	result = info_handle_set_maximum_number_of_open_handles(
	          info_handle,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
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
	result = info_handle_set_output_format(
	          NULL,
	          _SYSTEM_STRING( "text" ),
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

	result = info_handle_set_date_format(
	          NULL,
	          _SYSTEM_STRING( "dm" ),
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

	result = info_handle_set_header_codepage(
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

	result = info_handle_set_maximum_number_of_open_handles(
	          NULL,
	          4,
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

	result = info_handle_signal_abort(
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
	result = info_handle_free(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Closes the notify stream and frees an info handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_info_handle_free(
     info_handle_t **info_handle,
     libcerror_error_t **error )
{
	if( ( ( *info_handle )->notify_stream != NULL )
	 && ( ( *info_handle )->notify_stream != stdout ) )
	{
		file_stream_close(
		 ( *info_handle )->notify_stream );

		( *info_handle )->notify_stream = stdout;
	}
	return( info_handle_free(
	         info_handle,
	         error ) );
}

/* Prints a section with a value of every type
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_info_handle_print_section(
     info_handle_t *info_handle,
     libcerror_error_t **error )
{
	if( ( info_handle_dfxml_header_fprint(
	       info_handle,
	       error ) != 1 )
	 || ( info_handle_section_header_fprint(
	       info_handle,
	       "section",
	       "Section title",
	       error ) != 1 )
	 || ( info_handle_section_value_string_fprint(
	       info_handle,
	       "acquiry_date",
	       12,
	       "acquiry_date",
	       12,
	       _SYSTEM_STRING( "value0" ),
	       error ) != 1 )
	 || ( info_handle_section_value_string_fprint(
	       info_handle,
	       "acquiry_software",
	       16,
	       "acquiry_software",
	       16,
	       _SYSTEM_STRING( "value1" ),
	       error ) != 1 )
	 || ( info_handle_section_value_string_fprint(
	       info_handle,
	       "acquiry_operating_system",
	       24,
	       "acquiry_operating_system",
	       24,
	       _SYSTEM_STRING( "value2" ),
	       error ) != 1 )
	 || ( info_handle_section_value_string_fprint(
	       info_handle,
	       "acquiry_software_version",
	       24,
	       "acquiry_software_version",
	       24,
	       _SYSTEM_STRING( "value3" ),
	       error ) != 1 )
	 || ( info_handle_section_value_32bit_fprint(
	       info_handle,
	       "small",
	       "Small",
	       5,
	       4294967295UL,
	       error ) != 1 )
	 || ( info_handle_section_value_64bit_fprint(
	       info_handle,
	       "large",
	       "Large",
	       5,
	       UINT64_MAX,
	       error ) != 1 )
	 || ( info_handle_section_value_size_fprint(
	       info_handle,
	       "size",
	       "Size",
	       4,
	       1048576,
	       error ) != 1 )
	 || ( info_handle_section_value_boolean_fprint(
	       info_handle,
	       "on",
	       "On",
	       2,
	       1,
	       error ) != 1 )
	 || ( info_handle_section_value_boolean_fprint(
	       info_handle,
	       "off",
	       "Off",
	       3,
	       0,
	       error ) != 1 )
	 || ( info_handle_section_footer_fprint(
	       info_handle,
	       "section",
	       error ) != 1 )
	 || ( info_handle_dfxml_footer_fprint(
	       info_handle,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Tests the info_handle_section_fprint functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_section_fprint(
     void )
{
	const char *dfxml_strings[ 16 ] = {
		"<ewfobjects version=\"0.1\">",
		"<program>ewfinfo</program>",
		"<build_environment>",
		"<execution_environment>",
		"\t\t<section>\n",
		"<acquisition_date>value0</acquisition_date>",
		"<acquisition_software>value1</acquisition_software>",
		"<acquisition_system>value2</acquisition_system>",
		"<acquisition_version>value3</acquisition_version>",
		"<small>4294967295</small>",
		"<large>18446744073709551615</large>",
		"<size>1048576</size>",
		"<on>yes</on>",
		"<off>no</off>",
		"\t\t</section>\n",
		"</ewfobjects>" };

	const char *text_strings[ 10 ] = {
		"Section title\n",
		"\tacquiry_date:\t\tvalue0\n",
		"\tacquiry_software:\tvalue1\n",
		"\tacquiry_operating_system:value2\n",
		"\tacquiry_software_version:value3\n",
		"\tSmall:\t\t\t4294967295\n",
		"\tLarge:\t\t\t18446744073709551615\n",
		"\tSize:\t\t\t1.0 MiB (1048576 bytes)\n",
		"\tOn:\t\t\tyes\n",
		"\tOff:\t\t\tno\n" };

	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	/* Test text output
	 */
	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "text" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = file_stream_open(
	                              EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
	                              "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle->notify_stream",
	 info_handle->notify_stream );

	result = ewf_test_tools_info_handle_print_section(
	          info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          info_handle->notify_stream );

	info_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = ewf_test_tools_stream_contains_strings(
	          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
	          text_strings,
	          10 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test DFXML output
	 */
	result = info_handle_set_output_format(
	          info_handle,
	          _SYSTEM_STRING( "dfxml" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = file_stream_open(
	                              EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
	                              "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle->notify_stream",
	 info_handle->notify_stream );

	result = ewf_test_tools_info_handle_print_section(
	          info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          info_handle->notify_stream );

	info_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = ewf_test_tools_stream_contains_strings(
	          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
	          dfxml_strings,
	          16 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = info_handle_section_header_fprint(
	          NULL,
	          "a",
	          "a",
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

	result = info_handle_section_footer_fprint(
	          NULL,
	          "a",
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

	result = info_handle_section_value_string_fprint(
	          NULL,
	          "a",
	          1,
	          "a",
	          1,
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

	result = info_handle_section_value_32bit_fprint(
	          NULL,
	          "a",
	          "a",
	          1,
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

	result = info_handle_section_value_64bit_fprint(
	          NULL,
	          "a",
	          "a",
	          1,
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

	result = info_handle_section_value_size_fprint(
	          NULL,
	          "a",
	          "a",
	          1,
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

	result = info_handle_section_value_boolean_fprint(
	          NULL,
	          "a",
	          "a",
	          1,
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

	result = info_handle_dfxml_header_fprint(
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

	result = info_handle_dfxml_footer_fprint(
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
	result = info_handle_free(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		ewf_test_tools_info_handle_free(
		 &info_handle,
		 NULL );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT );

	return( 0 );
}

typedef struct ewf_test_tools_info_handle_format ewf_test_tools_info_handle_format_t;

struct ewf_test_tools_info_handle_format
{
	/* The format
	 */
	uint8_t format;

	/* The filename of the first segment file
	 */
	const system_character_t *filename;

	/* The narrow filename of the first segment file
	 */
	const char *narrow_filename;

	/* The expected file format description
	 */
	const char *description;

	/* Value to indicate the format stores the acquiry errors
	 */
	uint8_t has_acquiry_errors;

	/* Value to indicate the format stores the sessions
	 */
	uint8_t has_sessions;
};

ewf_test_tools_info_handle_format_t ewf_test_tools_info_handle_formats[ 12 ] = {
	{ LIBEWF_FORMAT_ENCASE6,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase6.E01" ),
	  "ewf_test_tools_info_handle_encase6.E01",
	  "EnCase 6",
	  1, 1 },
	{ LIBEWF_FORMAT_ENCASE1,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase1.E01" ),
	  "ewf_test_tools_info_handle_encase1.E01",
	  "EnCase 1",
	  0, 0 },
	{ LIBEWF_FORMAT_ENCASE2,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase2.E01" ),
	  "ewf_test_tools_info_handle_encase2.E01",
	  NULL,
	  0, 0 },
	{ LIBEWF_FORMAT_ENCASE3,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase3.E01" ),
	  "ewf_test_tools_info_handle_encase3.E01",
	  NULL,
	  1, 0 },
	{ LIBEWF_FORMAT_ENCASE4,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase4.E01" ),
	  "ewf_test_tools_info_handle_encase4.E01",
	  "EnCase 4",
	  1, 0 },
	{ LIBEWF_FORMAT_ENCASE5,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_encase5.E01" ),
	  "ewf_test_tools_info_handle_encase5.E01",
	  "EnCase 5",
	  1, 1 },
	{ LIBEWF_FORMAT_FTK,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_ftk.E01" ),
	  "ewf_test_tools_info_handle_ftk.E01",
	  "FTK Imager",
	  0, 0 },
	{ LIBEWF_FORMAT_SMART,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_smart.s01" ),
	  "ewf_test_tools_info_handle_smart.s01",
	  NULL,
	  0, 0 },
	{ LIBEWF_FORMAT_EWF,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_ewf.e01" ),
	  "ewf_test_tools_info_handle_ewf.e01",
	  NULL,
	  0, 0 },
	{ LIBEWF_FORMAT_LINEN5,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_linen5.E01" ),
	  "ewf_test_tools_info_handle_linen5.E01",
	  "linen 5",
	  1, 1 },
	{ LIBEWF_FORMAT_LINEN6,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_linen6.E01" ),
	  "ewf_test_tools_info_handle_linen6.E01",
	  "linen 6",
	  1, 1 },
	{ LIBEWF_FORMAT_EWFX,
	  _SYSTEM_STRING( "ewf_test_tools_info_handle_ewfx.e01" ),
	  "ewf_test_tools_info_handle_ewfx.e01",
	  NULL,
	  1, 1 } };

/* Tests printing the information of images of the different formats
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_input_fprint(
     const system_character_t *output_format )
{
	const char *dfxml_strings[ 6 ] = {
		"<case_number>case 1</case_number>",
		"<examiner_name>examiner</examiner_name>",
		"<hashdigest type=\"md5\" coding=\"base16\">00112233445566778899aabbccddeeff</hashdigest>",
		"<media_size>131072</media_size>",
		"<bytes_per_sector>512</bytes_per_sector>",
		"<image_filenames>" };

	const char *text_strings[ 8 ] = {
		"case 1",
		"examiner",
		"evidence 2",
		"some notes",
		"\tMD5:\t\t\t00112233445566778899aabbccddeeff\n",
		"\tMedia size:\t\t128 KiB (131072 bytes)\n",
		"\tBytes per sector:\t512\n",
		"\tNumber of sectors:\t256\n" };

	system_character_t basename[ 64 ];
	system_character_t *filenames[ 1 ];

	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int format_index           = 0;
	int result                 = 0;

	for( format_index = 0;
	     format_index < 12;
	     format_index++ )
	{
		system_string_copy(
		 basename,
		 ewf_test_tools_info_handle_formats[ format_index ].filename,
		 system_string_length(
		  ewf_test_tools_info_handle_formats[ format_index ].filename ) - 4 );

		basename[ system_string_length( ewf_test_tools_info_handle_formats[ format_index ].filename ) - 4 ] = 0;

		filenames[ 0 ] = (system_character_t *) ewf_test_tools_info_handle_formats[ format_index ].filename;

		/* Write the test image
		 */
		result = ewf_test_tools_image_write(
		          basename,
		          ewf_test_tools_info_handle_formats[ format_index ].format,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Initialize test
		 */
		result = info_handle_initialize(
		          &info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "info_handle",
		 info_handle );

		result = info_handle_set_output_format(
		          info_handle,
		          output_format,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		info_handle->notify_stream = file_stream_open(
		                              EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
		                              "w" );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "info_handle->notify_stream",
		 info_handle->notify_stream );

		result = info_handle_open_input(
		          info_handle,
		          filenames,
		          1,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_header_values_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_media_information_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_hash_values_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_acquiry_errors_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_sessions_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_tracks_fprint(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close(
		          info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = file_stream_close(
		          info_handle->notify_stream );

		info_handle->notify_stream = stdout;

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Not every written format can be told apart when read
		 */
		if( ewf_test_tools_info_handle_formats[ format_index ].description != NULL )
		{
			result = ewf_test_tools_stream_contains(
			          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
			          ewf_test_tools_info_handle_formats[ format_index ].description );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}

		if( output_format[ 0 ] == (system_character_t) 't' )
		{
			result = ewf_test_tools_stream_contains_strings(
			          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
			          text_strings,
			          8 );
		}
		else
		{
			result = ewf_test_tools_stream_contains_strings(
			          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
			          dfxml_strings,
			          6 );
		}
		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( ewf_test_tools_info_handle_formats[ format_index ].has_acquiry_errors != 0 )
		{
			if( output_format[ 0 ] == (system_character_t) 't' )
			{
				result = ewf_test_tools_stream_contains(
				          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
				          "\tat sector(s): 16 - 23 number: 8\n" );
			}
			else
			{
				result = ewf_test_tools_stream_contains(
				          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
				          "<run image_offset=\"8192\" len=\"4096\"/>" );
			}
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		if( ewf_test_tools_info_handle_formats[ format_index ].has_sessions != 0 )
		{
			if( output_format[ 0 ] == (system_character_t) 't' )
			{
				result = ewf_test_tools_stream_contains(
				          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
				          "\tat sector(s): 0 - 255 number: 256\n" );
			}
			else
			{
				result = ewf_test_tools_stream_contains(
				          EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
				          "<run image_offset=\"0\" len=\"131072\"/>" );
			}
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		/* Clean up
		 */
		result = info_handle_free(
		          &info_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		EWF_TEST_ASSERT_IS_NULL(
		 "info_handle",
		 info_handle );

		result = ewf_test_tools_image_remove(
		          ewf_test_tools_info_handle_formats[ format_index ].narrow_filename );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		ewf_test_tools_info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( format_index < 12 )
	{
		ewf_test_tools_image_remove(
		 ewf_test_tools_info_handle_formats[ format_index ].narrow_filename );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT );

	return( 0 );
}

/* Tests the info_handle_open_input function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_open_input(
     void )
{
	system_character_t *filenames[ 1 ];

	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	/* Test error cases
	 */
	filenames[ 0 ] = _SYSTEM_STRING( "ewf_test_tools_info_handle_missing.E01" );

	result = info_handle_open_input(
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

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_open_input(
	          info_handle,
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

	result = info_handle_header_values_fprint(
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

	result = info_handle_media_information_fprint(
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

	result = info_handle_hash_values_fprint(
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

	result = info_handle_acquiry_errors_fprint(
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

	result = info_handle_sessions_fprint(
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

	result = info_handle_tracks_fprint(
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

	result = info_handle_close(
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

	result = info_handle_header_value_password_fprint(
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

	result = info_handle_header_value_compression_level_fprint(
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

	result = info_handle_header_value_extents_fprint(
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

	result = info_handle_single_files_fprint(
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

	result = info_handle_header_value_fprint(
	          NULL,
	          "notes",
	          5,
	          "Notes",
	          5,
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

	result = info_handle_hash_value_fprint(
	          NULL,
	          "MD5",
	          3,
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

	result = info_handle_file_entry_fprint(
	          NULL,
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

	/* Clean up
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Opens the test image and prints its information
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_info_handle_print_image(
     libcerror_error_t **error )
{
	system_character_t *filenames[ 1 ];

	info_handle_t *info_handle = NULL;
	int result                 = -1;

	filenames[ 0 ] = _SYSTEM_STRING( "ewf_test_tools_info_handle_memory.E01" );

	if( info_handle_initialize(
	     &info_handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	info_handle->notify_stream = file_stream_open(
	                              EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT,
	                              "w" );

	if( info_handle->notify_stream != NULL )
	{
		if( ( info_handle_open_input(
		       info_handle,
		       filenames,
		       1,
		       error ) == 1 )
		 && ( info_handle_header_values_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_media_information_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_hash_values_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_acquiry_errors_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_sessions_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_tracks_fprint(
		       info_handle,
		       error ) == 1 )
		 && ( info_handle_close(
		       info_handle,
		       error ) == 0 ) )
		{
			result = 1;
		}
		file_stream_close(
		 info_handle->notify_stream );
	}
	info_handle_free(
	 &info_handle,
	 NULL );

	return( result );
}

/* Writes the image used by the memory tests
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_info_handle_write_memory_image(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = ewf_test_tools_image_write(
	          _SYSTEM_STRING( "ewf_test_tools_info_handle_memory" ),
	          LIBEWF_FORMAT_ENCASE6,
	          0,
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
	 "info_handle_initialize",
	 ewf_test_tools_info_handle_initialize );

	EWF_TEST_RUN(
	 "info_handle_set_output_format",
	 ewf_test_tools_info_handle_set_values );

	EWF_TEST_RUN(
	 "info_handle_section_value_string_fprint",
	 ewf_test_tools_info_handle_section_fprint );

	EWF_TEST_RUN(
	 "info_handle_open_input",
	 ewf_test_tools_info_handle_open_input );

	EWF_TEST_RUN_WITH_ARGS(
	 "info_handle_open_input with text output",
	 ewf_test_tools_info_handle_input_fprint,
	 _SYSTEM_STRING( "text" ) );

	EWF_TEST_RUN_WITH_ARGS(
	 "info_handle_open_input with DFXML output",
	 ewf_test_tools_info_handle_input_fprint,
	 _SYSTEM_STRING( "dfxml" ) );

#if defined( HAVE_EWF_TEST_MEMORY )

	EWF_TEST_RUN(
	 "initialize memory tests",
	 ewf_test_tools_info_handle_write_memory_image );

	EWF_TEST_RUN_WITH_ARGS(
	 "info_handle_open_input with failing memory functions",
	 ewf_test_tools_memory_loop,
	 ewf_test_tools_info_handle_print_image );
	ewf_test_tools_image_remove(
	 "ewf_test_tools_info_handle_memory.E01" );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_INFO_HANDLE_OUTPUT );

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
