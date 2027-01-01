/*
 * Library header_values type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_libfvalue.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#include "../libewf/libewf_header_values.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

/* Tests the libewf_header_values_initialize function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_initialize(
     void )
{
	libcerror_error_t *error         = NULL;
	libfvalue_table_t *header_values = NULL;
	int result                       = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests  = 3;
	int test_number                  = 0;
#endif

	/* Test regular cases
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_values_initialize(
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

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libewf_header_values_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libewf_header_values_initialize(
		          &header_values,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( header_values != NULL )
			{
				libfvalue_table_free(
				 &header_values,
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
			 "header_values",
			 header_values );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_values_set_value_by_index function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_set_value_by_index(
     void )
{
	uint8_t identifier[ 16 ] = {
		't', 'e', 's', 't', '_', 'i', 'd', 'e', 'n', 't', 'i', 'f', 'i', 'e', 'r', 0 };

	libcerror_error_t *error          = NULL;
	libfvalue_table_t *header_values  = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_header_values_set_value_by_index(
	          header_values,
	          LIBEWF_HEADER_VALUES_INDEX_CASE_NUMBER,
	          identifier,
	          15,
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
	result = libewf_header_values_set_value_by_index(
	          header_values,
	          LIBEWF_HEADER_VALUES_INDEX_CASE_NUMBER,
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

	result = libewf_header_values_set_value_by_index(
	          NULL,
	          LIBEWF_HEADER_VALUES_INDEX_CASE_NUMBER,
	          identifier,
	          15,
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

	result = libewf_header_values_set_value_by_index(
	          header_values,
	          LIBEWF_HEADER_VALUES_DEFAULT_AMOUNT,
	          identifier,
	          15,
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
	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_values_copy function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_copy(
     void )
{
	libcerror_error_t *error              = NULL;
	libfvalue_table_t *destination_values = NULL;
	libfvalue_table_t *source_values      = NULL;
	int result                            = 0;

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &destination_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "destination_values",
	 destination_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_values_initialize(
	          &source_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "source_values",
	 source_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libewf_header_values_copy(
	          destination_values,
	          source_values,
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
	result = libewf_header_values_copy(
	          NULL,
	          source_values,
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

	result = libewf_header_values_copy(
	          destination_values,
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
	result = libfvalue_table_free(
	          &source_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "source_values",
	 source_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &destination_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "destination_values",
	 destination_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( destination_values != NULL )
	{
		libfvalue_table_free(
		 &destination_values,
		 NULL );
	}
	if( source_values != NULL )
	{
		libfvalue_table_free(
		 &source_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_values_generate_header_ewf function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_generate_header_ewf(
     void )
{
	libcerror_error_t *error         = NULL;
	libfvalue_table_t *header_values = NULL;
	uint8_t *header                  = NULL;
	size_t header_size               = 0;
	time_t timestamp                 = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_values_generate_header_ewf(
	          NULL,
	          timestamp,
	          0,
	          &header,
	          &header_size,
	          LIBEWF_CODEPAGE_ASCII,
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

	/* Test regular cases
	 */
	result = libewf_header_values_generate_header_ewf(
	          header_values,
	          timestamp,
	          0,
	          &header,
	          &header_size,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header",
	 header );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "header_size",
	 (int) header_size,
	 0 );

	memory_free(
	 header );

	header = NULL;

	/* Clean up
	 */
	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header != NULL )
	{
		memory_free(
		 header );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_values_parse_header function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_parse_header(
     void )
{
	libcerror_error_t *error                = NULL;
	libfvalue_table_t *header_values        = NULL;
	libfvalue_table_t *parsed_header_values = NULL;
	uint8_t *header                         = NULL;
	size_t header_size                      = 0;
	time_t timestamp                        = 0;
	uint8_t format                          = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_values_parse_header(
	          header_values,
	          NULL,
	          0,
	          LIBEWF_CODEPAGE_ASCII,
	          &format,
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

	/* Test regular cases
	 */
	result = libewf_header_values_generate_header_ewf(
	          header_values,
	          timestamp,
	          0,
	          &header,
	          &header_size,
	          LIBEWF_CODEPAGE_ASCII,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header",
	 header );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "header_size",
	 (int) header_size,
	 0 );

	result = libewf_header_values_initialize(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parsed_header_values",
	 parsed_header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_values_parse_header(
	          parsed_header_values,
	          header,
	          header_size,
	          LIBEWF_CODEPAGE_ASCII,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	memory_free(
	 header );

	header = NULL;

	result = libfvalue_table_free(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "parsed_header_values",
	 parsed_header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header != NULL )
	{
		memory_free(
		 header );
	}
	if( parsed_header_values != NULL )
	{
		libfvalue_table_free(
		 &parsed_header_values,
		 NULL );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_header_values_parse_header2 function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_parse_header2(
     void )
{
	libcerror_error_t *error                = NULL;
	libfvalue_table_t *header_values        = NULL;
	libfvalue_table_t *parsed_header_values = NULL;
	uint8_t *header2                        = NULL;
	size_t header2_size                     = 0;
	time_t timestamp                        = 0;
	uint8_t format                          = 0;
	int result                              = 0;

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libewf_header_values_parse_header2(
	          header_values,
	          NULL,
	          0,
	          &format,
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

	/* Test regular cases
	 */
	result = libewf_header_values_generate_header2(
	          header_values,
	          LIBEWF_FORMAT_ENCASE4,
	          timestamp,
	          0,
	          &header2,
	          &header2_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "header2",
	 header2 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "header2_size",
	 (int) header2_size,
	 0 );

	result = libewf_header_values_initialize(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "parsed_header_values",
	 parsed_header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_header_values_parse_header2(
	          parsed_header_values,
	          header2,
	          header2_size,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	memory_free(
	 header2 );

	header2 = NULL;

	result = libfvalue_table_free(
	          &parsed_header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "parsed_header_values",
	 parsed_header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "header_values",
	 header_values );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( header2 != NULL )
	{
		memory_free(
		 header2 );
	}
	if( parsed_header_values != NULL )
	{
		libfvalue_table_free(
		 &parsed_header_values,
		 NULL );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests the libewf_generate_date_header_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_generate_date_header_value(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *date_time_values_string    = NULL;
	size_t date_time_values_string_size = 0;
	time_t timestamp                    = 0;
	int result                          = 0;

	/* Test regular cases
	 */
	result = libewf_generate_date_header_value(
	          timestamp,
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "date_time_values_string",
	 date_time_values_string );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "date_time_values_string_size",
	 date_time_values_string_size,
	 (size_t) 20 );

	memory_free(
	 date_time_values_string );

	date_time_values_string      = NULL;
	date_time_values_string_size = 0;

	/* Test error cases
	 */
	result = libewf_generate_date_header_value(
	          timestamp,
	          NULL,
	          &date_time_values_string_size,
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

	date_time_values_string = (uint8_t *) 0x12345678UL;

	result = libewf_generate_date_header_value(
	          timestamp,
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	date_time_values_string = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_generate_date_header_value(
	          timestamp,
	          &date_time_values_string,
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
	if( date_time_values_string != NULL )
	{
		memory_free(
		 date_time_values_string );
	}
	return( 0 );
}

/* Tests the libewf_convert_date_header_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_convert_date_header_value(
     void )
{
	uint8_t header_value[ 21 ] = {
		'0', '2', '0', '2', '3', ' ', '0', '1', ' ', '1', '5', ' ', '1', '0', ' ', '3', '0', ' ', '4', '5', 0 };

	libcerror_error_t *error                = NULL;
	size_t date_time_values_string_size      = 0;
	uint8_t *date_time_values_string          = NULL;
	int result                               = 0;

	/* Test error cases
	 */
	result = libewf_convert_date_header_value(
	          NULL,
	          0,
	          &date_time_values_string,
	          &date_time_values_string_size,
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

	result = libewf_convert_date_header_value(
	          header_value,
	          sizeof( header_value ),
	          NULL,
	          &date_time_values_string_size,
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

	result = libewf_convert_date_header_value(
	          header_value,
	          sizeof( header_value ),
	          &date_time_values_string,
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

	/* Test libewf_convert_date_header_value with unsupported number of values
	 */
	result = libewf_convert_date_header_value(
	          (uint8_t *) "1 2 3",
	          5,
	          &date_time_values_string,
	          &date_time_values_string_size,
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

	/* Test regular cases
	 */
	result = libewf_convert_date_header_value(
	          header_value,
	          sizeof( header_value ),
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "date_time_values_string",
	 date_time_values_string );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "date_time_values_string_size",
	 date_time_values_string_size,
	 (size_t) 20 );

	memory_free(
	 date_time_values_string );

	date_time_values_string      = NULL;
	date_time_values_string_size = 0;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( date_time_values_string != NULL )
	{
		memory_free(
		 date_time_values_string );
	}
	return( 0 );
}

/* Tests the libewf_generate_date_header2_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_generate_date_header2_value(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *date_time_values_string    = NULL;
	size_t date_time_values_string_size = 0;
	time_t timestamp                    = 0;
	int result                          = 0;

	/* Test regular cases
	 */
	result = libewf_generate_date_header2_value(
	          timestamp,
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "date_time_values_string",
	 date_time_values_string );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "date_time_values_string_size",
	 (int) date_time_values_string_size,
	 0 );

	memory_free(
	 date_time_values_string );

	date_time_values_string      = NULL;
	date_time_values_string_size = 0;

	/* Test error cases
	 */
	result = libewf_generate_date_header2_value(
	          timestamp,
	          NULL,
	          &date_time_values_string_size,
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

	date_time_values_string = (uint8_t *) 0x12345678UL;

	result = libewf_generate_date_header2_value(
	          timestamp,
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	date_time_values_string = NULL;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_generate_date_header2_value(
	          timestamp,
	          &date_time_values_string,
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
	if( date_time_values_string != NULL )
	{
		memory_free(
		 date_time_values_string );
	}
	return( 0 );
}

/* Tests the libewf_convert_date_header2_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_convert_date_header2_value(
     void )
{
	uint8_t header_value[ 11 ] = {
		'1', '7', '0', '0', '0', '0', '0', '0', '0', '0', '0' };

	libcerror_error_t *error                = NULL;
	size_t date_time_values_string_size      = 0;
	uint8_t *date_time_values_string          = NULL;
	int result                               = 0;

	/* Test error cases
	 */
	result = libewf_convert_date_header2_value(
	          NULL,
	          0,
	          &date_time_values_string,
	          &date_time_values_string_size,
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

	result = libewf_convert_date_header2_value(
	          header_value,
	          sizeof( header_value ),
	          NULL,
	          &date_time_values_string_size,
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

	result = libewf_convert_date_header2_value(
	          header_value,
	          sizeof( header_value ),
	          &date_time_values_string,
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

	/* Test regular cases
	 */
	result = libewf_convert_date_header2_value(
	          header_value,
	          sizeof( header_value ),
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "date_time_values_string",
	 date_time_values_string );

	memory_free(
	 date_time_values_string );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( date_time_values_string != NULL )
	{
		memory_free(
		 date_time_values_string );
	}
	return( 0 );
}

/* Tests the libewf_convert_date_xheader_value function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_convert_date_xheader_value(
     void )
{
	libcerror_error_t *error            = NULL;
	uint8_t *date_time_values_string    = NULL;
	size_t date_time_values_string_size = 0;
	int result                          = 0;

	/* Test error cases
	 */
	result = libewf_convert_date_xheader_value(
	          NULL,
	          0,
	          &date_time_values_string,
	          &date_time_values_string_size,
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

	/* Test value not present
	 */
	result = libewf_convert_date_xheader_value(
	          (uint8_t *) "1 2 3",
	          5,
	          &date_time_values_string,
	          &date_time_values_string_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( date_time_values_string != NULL )
	{
		memory_free(
		 date_time_values_string );
	}
	return( 0 );
}

/* A header that contains a value for every type that is supported
 */
const char *ewf_test_header_values_all_types =
	"1\nmain\n"
	"c\tn\ta\te\tt\tav\tov\tm\tu\tp\tr\tmd\tsn\tl\tpid\tdc\text\n"
	"case 1\tevidence 2\tdescription 3\texaminer 4\tnotes 5\tversion 6\tsystem 7\t2007 1 20 18 32 8\t2007 2 21 19 33 9\t0\tf\tmodel 8\tserial 9\tlabel 10\t11\t12\t1 2 3 4 5\n\n";

typedef int (*ewf_test_header_values_generate_function_t)(
              libfvalue_table_t *header_values,
              time_t timestamp,
              int8_t compression_level,
              uint8_t **header,
              size_t *header_size,
              int codepage,
              libcerror_error_t **error );

/* Generates a header of a specific type
 * Returns 1 if successful or -1 on error
 */
int ewf_test_header_values_generate(
     libfvalue_table_t *header_values,
     int type,
     uint8_t **header,
     size_t *header_size,
     libcerror_error_t **error )
{
	ewf_test_header_values_generate_function_t functions[ 6 ] = {
		&libewf_header_values_generate_header_ewf,
		&libewf_header_values_generate_header_encase1,
		&libewf_header_values_generate_header_ftk,
		&libewf_header_values_generate_header_encase2,
		&libewf_header_values_generate_header_encase4,
		&libewf_header_values_generate_header_ewfx };

	uint8_t linen_formats[ 2 ] = {
		LIBEWF_FORMAT_LINEN5,
		LIBEWF_FORMAT_LINEN6 };

	uint8_t header2_formats[ 3 ] = {
		LIBEWF_FORMAT_ENCASE4,
		LIBEWF_FORMAT_ENCASE5,
		LIBEWF_FORMAT_ENCASE6 };

	if( ( type == 6 )
	 || ( type == 7 ) )
	{
		return( libewf_header_values_generate_header_linen(
		         header_values,
		         linen_formats[ type - 6 ],
		         (time_t) 1170000000,
		         LIBEWF_COMPRESSION_NONE,
		         header,
		         header_size,
		         LIBEWF_CODEPAGE_ASCII,
		         error ) );
	}
	else if( ( type >= 8 )
	      && ( type <= 10 ) )
	{
		return( libewf_header_values_generate_header2(
		         header_values,
		         header2_formats[ type - 8 ],
		         (time_t) 1170000000,
		         LIBEWF_COMPRESSION_BEST,
		         header,
		         header_size,
		         error ) );
	}
	else if( type == 11 )
	{
		return( libewf_header_values_generate_xheader(
		         header_values,
		         (time_t) 1170000000,
		         header,
		         header_size,
		         error ) );
	}
	return( functions[ type ](
	         header_values,
	         (time_t) 1170000000,
	         LIBEWF_COMPRESSION_FAST,
	         header,
	         header_size,
	         LIBEWF_CODEPAGE_ASCII,
	         error ) );
}

/* Generates a header of a specific type, parses it into new header values and compares the values that are stored in every type
 * Returns 1 if successful, 0 if the values do not match or -1 on error
 */
int ewf_test_header_values_round_trip(
     libfvalue_table_t *header_values,
     int type,
     libcerror_error_t **error )
{
	const char *expected_values[ 10 ] = {
		"case_number", "case 1",
		"description", "description 3",
		"examiner_name", "examiner 4",
		"evidence_number", "evidence 2",
		"notes", "notes 5" };

	uint8_t string[ 32 ];

	libfvalue_table_t *parsed_values = NULL;
	libfvalue_table_t *copied_values = NULL;
	libfvalue_value_t *value         = NULL;
	uint8_t *header                  = NULL;
	size_t header_size               = 0;
	uint8_t format                   = 0;
	int result                       = -1;
	int value_index                  = 0;

	if( ewf_test_header_values_generate(
	     header_values,
	     type,
	     &header,
	     &header_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_header_values_initialize(
	     &parsed_values,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ( type >= 8 )
	 && ( type <= 10 ) )
	{
		result = libewf_header_values_parse_header2(
		          parsed_values,
		          header,
		          header_size,
		          &format,
		          error );
	}
	else if( type == 11 )
	{
		result = libewf_header_values_parse_xheader(
		          parsed_values,
		          header,
		          header_size,
		          error );
	}
	else
	{
		result = libewf_header_values_parse_header(
		          parsed_values,
		          header,
		          header_size,
		          LIBEWF_CODEPAGE_ASCII,
		          &format,
		          error );
	}
	if( result != 1 )
	{
		result = -1;

		goto on_error;
	}
	result = -1;

	if( libewf_header_values_initialize(
	     &copied_values,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_header_values_copy(
	     copied_values,
	     parsed_values,
	     error ) != 1 )
	{
		goto on_error;
	}
	for( value_index = 0;
	     value_index < 10;
	     value_index += 2 )
	{
		if( libfvalue_table_get_value_by_identifier(
		     copied_values,
		     (uint8_t *) expected_values[ value_index ],
		     narrow_string_length(
		      expected_values[ value_index ] ) + 1,
		     &value,
		     0,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( libfvalue_value_copy_to_utf8_string(
		     value,
		     0,
		     string,
		     32,
		     error ) != 1 )
		{
			goto on_error;
		}
		if( narrow_string_compare(
		     (char *) string,
		     expected_values[ value_index + 1 ],
		     narrow_string_length(
		      expected_values[ value_index + 1 ] ) + 1 ) != 0 )
		{
			result = 0;

			goto on_error;
		}
	}
	result = 1;

on_error:
	if( copied_values != NULL )
	{
		libfvalue_table_free(
		 &copied_values,
		 NULL );
	}
	if( parsed_values != NULL )
	{
		libfvalue_table_free(
		 &parsed_values,
		 NULL );
	}
	if( header != NULL )
	{
		memory_free(
		 header );
	}
	return( result );
}

/* Tests generating and parsing the headers of all types
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_generate_and_parse(
     void )
{
	libcerror_error_t *error         = NULL;
	libfvalue_table_t *header_values = NULL;
	uint8_t format                   = 0;
	int result                       = 0;
	int type                         = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int *counters[ 3 ]               = {
		&ewf_test_malloc_attempts_before_fail,
		&ewf_test_memset_attempts_before_fail,
		&ewf_test_realloc_attempts_before_fail };

	int attempt_index                = 0;
	int counter_index                = 0;
	int triggered                    = 0;
#endif

	/* Initialize test
	 */
	result = libewf_header_values_initialize(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_header_values_parse_utf8_header_string(
	          header_values,
	          (uint8_t *) ewf_test_header_values_all_types,
	          narrow_string_length(
	           ewf_test_header_values_all_types ) + 1,
	          1,
	          &format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	for( type = 0;
	     type < 12;
	     type++ )
	{
		result = ewf_test_header_values_round_trip(
		          header_values,
		          type,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

#if defined( HAVE_EWF_TEST_MEMORY )

		/* Test with every memory function call failing once
		 */
		for( counter_index = 0;
		     counter_index < 3;
		     counter_index++ )
		{
#if !defined( OPTIMIZATION_DISABLED )

			/* Only failing malloc is reliable when optimization is enabled
			 */
			if( counter_index > 0 )
			{
				break;
			}
#endif
			for( attempt_index = 0;
			     attempt_index < 10000;
			     attempt_index++ )
			{
				*( counters[ counter_index ] ) = attempt_index;

				result = ewf_test_header_values_round_trip(
				          header_values,
				          type,
				          &error );

				triggered = ( *( counters[ counter_index ] ) == -1 );

				*( counters[ counter_index ] ) = -1;

				if( error != NULL )
				{
					libcerror_error_free(
					 &error );
				}
				if( triggered == 0 )
				{
					break;
				}
			}
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */
	}
	/* Clean up
	 */
	result = libfvalue_table_free(
	          &header_values,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	if( header_values != NULL )
	{
		libfvalue_table_free(
		 &header_values,
		 NULL );
	}
	return( 0 );
}

/* Tests converting generated date values of every month
 * Returns 1 if successful or 0 if not
 */
int ewf_test_header_values_date_values_round_trip(
     void )
{
	const char *year_and_month[ 12 ]        = {
		"2007 01 ", "2007 02 ", "2007 03 ", "2007 04 ", "2007 05 ", "2007 06 ",
		"2007 07 ", "2007 08 ", "2007 09 ", "2007 10 ", "2007 11 ", "2007 12 " };

	libcerror_error_t *error                = NULL;
	uint8_t *converted_string               = NULL;
	uint8_t *date_string                    = NULL;
	size_t converted_string_size            = 0;
	size_t date_string_size                 = 0;
	time_t timestamp                        = 0;
	int month                               = 0;
	int result                              = 0;

	/* The timestamps are in the middle of the months of 2007
	 */
	for( month = 0;
	     month < 12;
	     month++ )
	{
		timestamp = (time_t) 1168862400 + ( month * 2629800 );

		result = libewf_generate_date_header_value(
		          timestamp,
		          &date_string,
		          &date_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The size of the generated string includes unused space
		 */
		result = libewf_convert_date_header_value(
		          date_string,
		          narrow_string_length(
		           (char *) date_string ) + 1,
		          &converted_string,
		          &converted_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "strstr",
		 strstr(
		  (char *) converted_string,
		  year_and_month[ month ] ) );

		memory_free(
		 converted_string );

		converted_string = NULL;

		memory_free(
		 date_string );

		date_string = NULL;

		result = libewf_generate_date_header2_value(
		          timestamp,
		          &date_string,
		          &date_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_convert_date_header2_value(
		          date_string,
		          date_string_size,
		          &converted_string,
		          &converted_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "strstr",
		 strstr(
		  (char *) converted_string,
		  year_and_month[ month ] ) );

		memory_free(
		 converted_string );

		converted_string = NULL;

		memory_free(
		 date_string );

		date_string = NULL;

		result = libewf_generate_date_xheader_value(
		          timestamp,
		          &date_string,
		          &date_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libewf_convert_date_xheader_value(
		          date_string,
		          date_string_size - 1,
		          &converted_string,
		          &converted_string_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "strstr",
		 strstr(
		  (char *) converted_string,
		  year_and_month[ month ] ) );

		memory_free(
		 converted_string );

		converted_string = NULL;

		memory_free(
		 date_string );

		date_string = NULL;

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	if( converted_string != NULL )
	{
		memory_free(
		 converted_string );
	}
	if( date_string != NULL )
	{
		memory_free(
		 date_string );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "libewf_header_values_initialize",
	 ewf_test_header_values_initialize );

	EWF_TEST_RUN(
	 "libewf_header_values_set_value_by_index",
	 ewf_test_header_values_set_value_by_index );

	EWF_TEST_RUN(
	 "libewf_header_values_copy",
	 ewf_test_header_values_copy );

	EWF_TEST_RUN(
	 "libewf_header_values_generate_header_ewf",
	 ewf_test_header_values_generate_header_ewf );

	EWF_TEST_RUN(
	 "libewf_header_values_parse_header",
	 ewf_test_header_values_parse_header );

	EWF_TEST_RUN(
	 "libewf_header_values_parse_header2",
	 ewf_test_header_values_parse_header2 );

	EWF_TEST_RUN(
	 "libewf_generate_date_header_value",
	 ewf_test_header_values_generate_date_header_value );

	EWF_TEST_RUN(
	 "libewf_convert_date_header_value",
	 ewf_test_header_values_convert_date_header_value );

	EWF_TEST_RUN(
	 "libewf_generate_date_header2_value",
	 ewf_test_header_values_generate_date_header2_value );

	EWF_TEST_RUN(
	 "libewf_convert_date_header2_value",
	 ewf_test_header_values_convert_date_header2_value );

	EWF_TEST_RUN(
	 "libewf_convert_date_xheader_value",
	 ewf_test_header_values_convert_date_xheader_value );

	EWF_TEST_RUN(
	 "libewf_header_values_generate_header",
	 ewf_test_header_values_generate_and_parse );

	EWF_TEST_RUN(
	 "libewf_generate_date_header_value of every month",
	 ewf_test_header_values_date_values_round_trip );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
