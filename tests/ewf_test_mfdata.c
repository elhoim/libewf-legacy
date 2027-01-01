/*
 * Library multi data types test program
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

#include "ewf_test_libbfio.h"
#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_macros.h"
#include "ewf_test_memory.h"
#include "ewf_test_unused.h"

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBMFDATA )

#include "../libmfdata/libmfdata_definitions.h"
#include "../libmfdata/libmfdata_list.h"
#include "../libmfdata/libmfdata_list_element.h"
#include "../libmfdata/libmfdata_segment.h"
#include "../libmfdata/libmfdata_segment_table.h"

#define EWF_TEST_MFDATA_BASENAME	"ewf_test_mfdata_segment"

/* Sets the name of a segment file
 * Returns 1 if successful or -1 on error
 */
int ewf_test_mfdata_set_segment_name(
     intptr_t *io_handle EWF_TEST_ATTRIBUTE_UNUSED,
     libbfio_handle_t *file_io_handle,
     int segment_index,
     libcerror_error_t **error )
{
	char name[ 32 ] = EWF_TEST_MFDATA_BASENAME "0";

	EWF_TEST_UNREFERENCED_PARAMETER( io_handle )

	name[ sizeof( EWF_TEST_MFDATA_BASENAME ) - 1 ] = (char) ( '0' + segment_index );

	return( libbfio_file_set_name(
	         file_io_handle,
	         name,
	         sizeof( EWF_TEST_MFDATA_BASENAME ),
	         error ) );
}

/* Reads element data, which is not used by the tests
 * Returns -1
 */
int ewf_test_mfdata_read_element_data(
     intptr_t *io_handle EWF_TEST_ATTRIBUTE_UNUSED,
     libbfio_pool_t *file_io_pool EWF_TEST_ATTRIBUTE_UNUSED,
     libmfdata_list_element_t *list_element EWF_TEST_ATTRIBUTE_UNUSED,
     libfcache_cache_t *cache EWF_TEST_ATTRIBUTE_UNUSED,
     int file_io_pool_entry EWF_TEST_ATTRIBUTE_UNUSED,
     off64_t element_data_offset EWF_TEST_ATTRIBUTE_UNUSED,
     size64_t element_data_size EWF_TEST_ATTRIBUTE_UNUSED,
     uint32_t element_data_flags EWF_TEST_ATTRIBUTE_UNUSED,
     uint8_t read_flags EWF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error EWF_TEST_ATTRIBUTE_UNUSED )
{
	EWF_TEST_UNREFERENCED_PARAMETER( io_handle )
	EWF_TEST_UNREFERENCED_PARAMETER( file_io_pool )
	EWF_TEST_UNREFERENCED_PARAMETER( list_element )
	EWF_TEST_UNREFERENCED_PARAMETER( cache )
	EWF_TEST_UNREFERENCED_PARAMETER( file_io_pool_entry )
	EWF_TEST_UNREFERENCED_PARAMETER( element_data_offset )
	EWF_TEST_UNREFERENCED_PARAMETER( element_data_size )
	EWF_TEST_UNREFERENCED_PARAMETER( element_data_flags )
	EWF_TEST_UNREFERENCED_PARAMETER( read_flags )
	EWF_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

/* Tests the libmfdata_segment_set_range function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_mfdata_segment(
     void )
{
	libcerror_error_t *error            = NULL;
	libmfdata_segment_t *other_segment  = NULL;
	libmfdata_segment_t *segment        = NULL;
	size64_t segment_size               = 0;
	off64_t value_offset                = 0;
	int file_io_pool_entry              = 0;
	int result                          = 0;
	int segment_index                   = 0;
	int table_dummy[ 1 ]                = { 0 };

	/* Initialize test
	 */
	result = libmfdata_segment_initialize(
	          &segment,
	          (libmfdata_segment_table_t *) table_dummy,
	          3,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment",
	 segment );

	/* Test regular cases
	 */
	result = libmfdata_segment_set_range(
	          segment,
	          2,
	          1024,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_get_range(
	          segment,
	          &file_io_pool_entry,
	          &segment_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "file_io_pool_entry",
	 file_io_pool_entry,
	 2 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "segment_size",
	 (uint64_t) segment_size,
	 (uint64_t) 1024 );

	result = libmfdata_segment_get_segment_index(
	          segment,
	          &segment_index,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 3 );

	result = libmfdata_segment_set_segment_index(
	          segment,
	          5,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_get_segment_index(
	          segment,
	          &segment_index,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 5 );

	result = libmfdata_segment_set_value_offset(
	          segment,
	          4096,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_get_value_offset(
	          segment,
	          &value_offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "value_offset",
	 (int64_t) value_offset,
	 (int64_t) 4096 );

	/* Test error cases
	 */
	result = libmfdata_segment_initialize(
	          NULL,
	          (libmfdata_segment_table_t *) table_dummy,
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

	result = libmfdata_segment_initialize(
	          &segment,
	          (libmfdata_segment_table_t *) table_dummy,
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

	result = libmfdata_segment_initialize(
	          &other_segment,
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

	result = libmfdata_segment_get_range(
	          NULL,
	          &file_io_pool_entry,
	          &segment_size,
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

	result = libmfdata_segment_get_range(
	          segment,
	          NULL,
	          &segment_size,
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

	result = libmfdata_segment_get_range(
	          segment,
	          &file_io_pool_entry,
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

	result = libmfdata_segment_set_range(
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

	result = libmfdata_segment_get_segment_index(
	          NULL,
	          &segment_index,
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

	result = libmfdata_segment_get_segment_index(
	          segment,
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

	result = libmfdata_segment_set_segment_index(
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

	result = libmfdata_segment_get_value_offset(
	          NULL,
	          &value_offset,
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

	result = libmfdata_segment_get_value_offset(
	          segment,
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

	result = libmfdata_segment_set_value_offset(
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

	result = libmfdata_segment_free(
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

	/* Test libmfdata_segment_initialize with malloc failing
	 */
	ewf_test_malloc_attempts_before_fail = 0;

	result = libmfdata_segment_initialize(
	          &other_segment,
	          (libmfdata_segment_table_t *) table_dummy,
	          0,
	          &error );

	if( ewf_test_malloc_attempts_before_fail != -1 )
	{
		ewf_test_malloc_attempts_before_fail = -1;

	libmfdata_segment_free(
	 &other_segment,
	 NULL );
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "other_segment",
		 other_segment );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}

#if defined( OPTIMIZATION_DISABLED )

	/* Test libmfdata_segment_initialize with memset failing
	 */
	ewf_test_memset_attempts_before_fail = 0;

	result = libmfdata_segment_initialize(
	          &other_segment,
	          (libmfdata_segment_table_t *) table_dummy,
	          0,
	          &error );

	if( ewf_test_memset_attempts_before_fail != -1 )
	{
		ewf_test_memset_attempts_before_fail = -1;

	libmfdata_segment_free(
	 &other_segment,
	 NULL );
	}
	else
	{
		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "other_segment",
		 other_segment );

		EWF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = libmfdata_segment_free(
	          &segment,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "segment",
	 segment );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment != NULL )
	{
		libmfdata_segment_free(
		 &segment,
		 NULL );
	}
	if( other_segment != NULL )
	{
		libmfdata_segment_free(
		 &other_segment,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmfdata_segment_table_write_buffer function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_mfdata_segment_table_read_write(
     void )
{
	size64_t segment_sizes[ 3 ] = {
		16, 16, 8 };

	uint8_t buffer[ 64 ];
	uint8_t data[ 40 ]                      = {
		0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
		20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39 };

	libbfio_handle_t *file_io_handle         = NULL;
	libbfio_handle_t *segment_file_io_handle = NULL;
	libbfio_pool_t *file_io_pool             = NULL;
	libcerror_error_t *error                 = NULL;
	libmfdata_segment_t *segment             = NULL;
	libmfdata_segment_table_t *clone         = NULL;
	libmfdata_segment_table_t *segment_table = NULL;
	size64_t size                            = 0;
	ssize_t count                            = 0;
	off64_t offset                           = 0;
	int entry                                = 0;
	int number_of_segments                   = 0;
	int result                               = 0;
	int segment_index                        = 0;

	/* Initialize test
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_initialize(
	          &segment_table,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_set_segment_name,
	          &libmfdata_segment_table_read_segment_data,
	          &libmfdata_segment_table_write_segment_data,
	          &libmfdata_segment_table_seek_segment_offset,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test writing 40 bytes in segments of at most 16 bytes
	 */
	result = libmfdata_segment_table_set_maximum_segment_size(
	          segment_table,
	          16,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_maximum_segment_size(
	          segment_table,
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
	 (uint64_t) size,
	 (uint64_t) 16 );

	count = libmfdata_segment_table_write_buffer(
	         segment_table,
	         file_io_pool,
	         data,
	         0,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libmfdata_segment_table_write_buffer(
	         segment_table,
	         file_io_pool,
	         data,
	         40,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 40 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_number_of_segments(
	          segment_table,
	          &number_of_segments,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 3 );

	result = libmfdata_segment_table_get_value_offset(
	          segment_table,
	          &offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 40 );

	result = libbfio_pool_free(
	          &file_io_pool,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_free(
	          &segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading the segment files back
	 */
	result = libbfio_pool_initialize(
	          &file_io_pool,
	          0,
	          LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_initialize(
	          &segment_table,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_set_segment_name,
	          &libmfdata_segment_table_read_segment_data,
	          &libmfdata_segment_table_write_segment_data,
	          &libmfdata_segment_table_seek_segment_offset,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_resize(
	          segment_table,
	          3,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( segment_index = 0;
	     segment_index < 3;
	     segment_index++ )
	{
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = ewf_test_mfdata_set_segment_name(
		          NULL,
		          file_io_handle,
		          segment_index,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_pool_append_handle(
		          file_io_pool,
		          &entry,
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* The file IO handle is now managed by the pool
		 */
		file_io_handle = NULL;

		result = libbfio_pool_open(
		          file_io_pool,
		          entry,
		          LIBBFIO_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libmfdata_segment_table_set_segment_by_index(
		          segment_table,
		          segment_index,
		          entry,
		          segment_sizes[ segment_index ],
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test setting the range of a segment that was already set
	 */
	result = libmfdata_segment_table_set_segment_by_index(
	          segment_table,
	          2,
	          entry,
	          8,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_value_size(
	          segment_table,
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
	 (uint64_t) size,
	 (uint64_t) 40 );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          file_io_pool,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         file_io_pool,
	         buffer,
	         64,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 40 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          buffer,
	          data,
	          40 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         file_io_pool,
	         buffer,
	         64,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         file_io_pool,
	         buffer,
	         0,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          file_io_pool,
	          -4,
	          SEEK_END,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 36 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          file_io_pool,
	          -16,
	          SEEK_CUR,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 20 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         file_io_pool,
	         buffer,
	         4,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 4 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) buffer[ 0 ],
	 20 );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          file_io_pool,
	          100,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 100 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          segment_table,
	          0,
	          &segment_index,
	          &segment,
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
	 "segment_index",
	 segment_index,
	 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          segment_table,
	          15,
	          &segment_index,
	          &segment,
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
	 "segment_index",
	 segment_index,
	 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 15 );

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          segment_table,
	          16,
	          &segment_index,
	          &segment,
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
	 "segment_index",
	 segment_index,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 0 );

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          segment_table,
	          39,
	          &segment_index,
	          &segment,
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
	 "segment_index",
	 segment_index,
	 2 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 7 );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          file_io_pool,
	          4,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 4 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_file_io_handle(
	          segment_table,
	          file_io_pool,
	          &segment_file_io_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "segment_file_io_handle",
	 segment_file_io_handle );

	result = libmfdata_segment_table_get_segment_by_index(
	          segment_table,
	          1,
	          &segment,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_get_segment_index(
	          segment,
	          &segment_index,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 1 );

	/* Test clone
	 */
	result = libmfdata_segment_table_clone(
	          &clone,
	          segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_number_of_segments(
	          clone,
	          &number_of_segments,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 3 );

	result = libmfdata_segment_table_get_value_size(
	          clone,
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
	 (uint64_t) size,
	 (uint64_t) 40 );

	result = libmfdata_segment_table_free(
	          &clone,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_clone(
	          &clone,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "clone",
	 clone );

	/* Test append and empty
	 */
	result = libmfdata_segment_table_append_segment(
	          segment_table,
	          &segment_index,
	          0,
	          10,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "segment_index",
	 segment_index,
	 3 );

	result = libmfdata_segment_table_get_value_size(
	          segment_table,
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
	 (uint64_t) size,
	 (uint64_t) 50 );

	result = libmfdata_segment_table_empty(
	          segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_get_number_of_segments(
	          segment_table,
	          &number_of_segments,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number_of_segments",
	 number_of_segments,
	 0 );

	result = libmfdata_segment_table_free(
	          &segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_pool_free(
	          &file_io_pool,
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
	remove(
	 EWF_TEST_MFDATA_BASENAME "0" );

	remove(
	 EWF_TEST_MFDATA_BASENAME "1" );

	remove(
	 EWF_TEST_MFDATA_BASENAME "2" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( segment_table != NULL )
	{
		libmfdata_segment_table_free(
		 &segment_table,
		 NULL );
	}
	if( clone != NULL )
	{
		libmfdata_segment_table_free(
		 &clone,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_io_pool != NULL )
	{
		libbfio_pool_free(
		 &file_io_pool,
		 NULL );
	}
	remove(
	 EWF_TEST_MFDATA_BASENAME "0" );

	remove(
	 EWF_TEST_MFDATA_BASENAME "1" );

	remove(
	 EWF_TEST_MFDATA_BASENAME "2" );

	return( 0 );
}

/* Tests the error cases of the libmfdata_segment_table functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_mfdata_segment_table_errors(
     void )
{
	uint8_t buffer[ 16 ]                     = { 0 };

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libmfdata_segment_t *segment             = NULL;
	libmfdata_segment_table_t *clone         = NULL;
	libmfdata_segment_table_t *segment_table = NULL;
	size64_t size                            = 0;
	ssize_t count                            = 0;
	off64_t offset                           = 0;
	int number_of_segments                   = 0;
	int result                               = 0;
	int segment_index                        = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 2;
	int test_number                          = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests          = 2;
#endif

	/* Initialize test
	 */
	result = libmfdata_segment_table_initialize(
	          &segment_table,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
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
	result = libmfdata_segment_table_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_set_segment_name,
	          &libmfdata_segment_table_read_segment_data,
	          &libmfdata_segment_table_write_segment_data,
	          &libmfdata_segment_table_seek_segment_offset,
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

	result = libmfdata_segment_table_initialize(
	          &segment_table,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_set_segment_name,
	          &libmfdata_segment_table_read_segment_data,
	          &libmfdata_segment_table_write_segment_data,
	          &libmfdata_segment_table_seek_segment_offset,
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

	result = libmfdata_segment_table_free(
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

	result = libmfdata_segment_table_empty(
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

	result = libmfdata_segment_table_clone(
	          NULL,
	          segment_table,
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

	result = libmfdata_segment_table_clone_segments(
	          NULL,
	          segment_table,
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

	result = libmfdata_segment_table_clone_segments(
	          segment_table,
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

	result = libmfdata_segment_table_get_value_offset(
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

	result = libmfdata_segment_table_get_value_offset(
	          segment_table,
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

	result = libmfdata_segment_table_get_value_size(
	          NULL,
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

	result = libmfdata_segment_table_get_value_size(
	          segment_table,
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

	result = libmfdata_segment_table_get_maximum_segment_size(
	          NULL,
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

	result = libmfdata_segment_table_get_maximum_segment_size(
	          segment_table,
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

	result = libmfdata_segment_table_set_maximum_segment_size(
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

	result = libmfdata_segment_table_resize(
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

	result = libmfdata_segment_table_get_number_of_segments(
	          NULL,
	          &number_of_segments,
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

	result = libmfdata_segment_table_get_number_of_segments(
	          segment_table,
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

	result = libmfdata_segment_table_get_segment_by_index(
	          NULL,
	          0,
	          &segment,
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

	result = libmfdata_segment_table_set_segment_by_index(
	          NULL,
	          0,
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

	result = libmfdata_segment_table_append_segment(
	          NULL,
	          &segment_index,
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

	result = libmfdata_segment_table_append_segment(
	          segment_table,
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

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          NULL,
	          0,
	          &segment_index,
	          &segment,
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

	result = libmfdata_segment_table_get_file_io_handle(
	          NULL,
	          NULL,
	          &file_io_handle,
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

	result = libmfdata_segment_table_resize(
	          segment_table,
	          -1,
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

	result = libmfdata_segment_table_get_segment_by_index(
	          segment_table,
	          -1,
	          &segment,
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

	count = libmfdata_segment_table_read_buffer(
	         NULL,
	         NULL,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         NULL,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_write_buffer(
	         NULL,
	         NULL,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_write_buffer(
	         segment_table,
	         NULL,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          NULL,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libmfdata_segment_table_get_segment_at_value_offset(
	          segment_table,
	          0,
	          &segment_index,
	          &segment,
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

	result = libmfdata_segment_table_free(
	          &segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_segment_table_initialize(
	          &segment_table,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_set_segment_name,
	          &libmfdata_segment_table_read_segment_data,
	          &libmfdata_segment_table_write_segment_data,
	          &libmfdata_segment_table_seek_segment_offset,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         NULL,
	         NULL,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_read_buffer(
	         segment_table,
	         NULL,
	         buffer,
	         (size_t) SSIZE_MAX + 1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_write_buffer(
	         segment_table,
	         NULL,
	         NULL,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_write_buffer(
	         segment_table,
	         NULL,
	         buffer,
	         (size_t) SSIZE_MAX + 1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          NULL,
	          0,
	          88,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmfdata_segment_table_seek_offset(
	          segment_table,
	          NULL,
	          -1,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_read_segment_data(
	         NULL,
	         NULL,
	         0,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	count = libmfdata_segment_table_write_segment_data(
	         NULL,
	         NULL,
	         0,
	         buffer,
	         1,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	offset = libmfdata_segment_table_seek_segment_offset(
	          NULL,
	          NULL,
	          0,
	          0,
	          SEEK_SET,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) -1 );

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
		/* Test libmfdata_segment_table_initialize with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libmfdata_segment_table_initialize(
		          &clone,
		          NULL,
		          NULL,
		          NULL,
		          &ewf_test_mfdata_set_segment_name,
		          &libmfdata_segment_table_read_segment_data,
		          &libmfdata_segment_table_write_segment_data,
		          &libmfdata_segment_table_seek_segment_offset,
		          0,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_segment_table_free(
				 &clone,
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
			 "clone",
			 clone );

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
		/* Test libmfdata_segment_table_initialize with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libmfdata_segment_table_initialize(
		          &clone,
		          NULL,
		          NULL,
		          NULL,
		          &ewf_test_mfdata_set_segment_name,
		          &libmfdata_segment_table_read_segment_data,
		          &libmfdata_segment_table_write_segment_data,
		          &libmfdata_segment_table_seek_segment_offset,
		          0,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_segment_table_free(
				 &clone,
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
			 "clone",
			 clone );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmfdata_segment_table_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libmfdata_segment_table_clone(
		          &clone,
		          segment_table,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_segment_table_free(
				 &clone,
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
			 "clone",
			 clone );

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
		/* Test libmfdata_segment_table_clone with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libmfdata_segment_table_clone(
		          &clone,
		          segment_table,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_segment_table_free(
				 &clone,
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
			 "clone",
			 clone );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = libmfdata_segment_table_free(
	          &segment_table,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( segment_table != NULL )
	{
		libmfdata_segment_table_free(
		 &segment_table,
		 NULL );
	}
	if( clone != NULL )
	{
		libmfdata_segment_table_free(
		 &clone,
		 NULL );
	}
	return( 0 );
}

/* Tests the libmfdata_list_append_element function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_mfdata_list(
     void )
{
	libcerror_error_t *error                = NULL;
	libmfdata_list_element_t *element_clone = NULL;
	libmfdata_list_element_t *element       = NULL;
	libmfdata_list_t *clone                 = NULL;
	libmfdata_list_t *list                  = NULL;
	size64_t size                           = 0;
	size64_t value_size                     = 0;
	size_t element_offset                   = 0;
	off64_t offset                          = 0;
	uint32_t flags                          = 0;
	int element_index                       = 0;
	int file_io_pool_entry                  = 0;
	int number_of_elements                  = 0;
	int result                              = 0;

#if defined( HAVE_EWF_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 4;
	int test_number                         = 0;
#endif

#if defined( HAVE_EWF_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )
	int number_of_memset_fail_tests         = 4;
#endif

	/* Initialize test
	 */
	result = libmfdata_list_initialize(
	          &list,
	          NULL,
	          NULL,
	          NULL,
	          &ewf_test_mfdata_read_element_data,
	          NULL,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test appending elements
	 */
	result = libmfdata_list_append_element(
	          list,
	          &element_index,
	          0,
	          100,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 0 );

	result = libmfdata_list_append_element(
	          list,
	          &element_index,
	          0,
	          116,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 1 );

	result = libmfdata_list_append_element(
	          list,
	          &element_index,
	          0,
	          132,
	          16,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 2 );

	result = libmfdata_list_get_value_size(
	          list,
	          &value_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "value_size",
	 (uint64_t) value_size,
	 (uint64_t) 48 );

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          100,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 0 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 100 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 16 );

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          117,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 1 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 116 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 16 );

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          147,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 2 );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 132 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 16 );

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          99,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_get_element_by_offset(
	          list,
	          133,
	          &element_index,
	          &element,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 2 );

	result = libmfdata_list_element_get_element_index(
	          element,
	          &element_index,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 2 );

	result = libmfdata_list_get_element_index_at_value_offset(
	          list,
	          NULL,
	          NULL,
	          20,
	          &element_index,
	          &element_offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 1 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "element_offset",
	 element_offset,
	 (size_t) 4 );

	result = libmfdata_list_get_element_index_at_value_index(
	          list,
	          9,
	          4,
	          &element_index,
	          &element_offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 2 );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "element_offset",
	 element_offset,
	 (size_t) 4 );

	/* Test the element values
	 */
	result = libmfdata_list_get_element_by_index(
	          list,
	          1,
	          &element,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_set_value_offset(
	          element,
	          1234,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_get_value_offset(
	          element,
	          &offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 1234 );

	result = libmfdata_list_element_set_value_size(
	          element,
	          5678,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_get_value_size(
	          element,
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
	 (uint64_t) size,
	 (uint64_t) 5678 );

	result = libmfdata_list_element_set_element_index(
	          element,
	          7,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_get_element_index(
	          element,
	          &element_index,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 7 );

	result = libmfdata_list_element_set_element_index(
	          element,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test cloning the list and an element
	 */
	result = libmfdata_list_clone(
	          &clone,
	          list,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_get_number_of_elements(
	          clone,
	          &number_of_elements,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 3 );

	result = libmfdata_list_get_data_range_by_index(
	          clone,
	          2,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 132 );

	result = libmfdata_list_element_clone(
	          &element_clone,
	          element,
	          clone,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_get_data_range(
	          element_clone,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 116 );

	result = libmfdata_list_element_free(
	          &element_clone,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_element_clone(
	          &element_clone,
	          NULL,
	          clone,
	          1,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "element_clone",
	 element_clone );

	result = libmfdata_list_free(
	          &clone,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libmfdata_list_clone(
	          &clone,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_IS_NULL(
	 "clone",
	 clone );

	/* Test appending a group
	 */
	result = libmfdata_list_append_group(
	          list,
	          &element_index,
	          4,
	          0,
	          200,
	          64,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "element_index",
	 element_index,
	 3 );

	result = libmfdata_list_get_number_of_elements(
	          list,
	          &number_of_elements,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number_of_elements",
	 number_of_elements,
	 7 );

	/* Test error cases
	 */
	result = libmfdata_list_append_element(
	          NULL,
	          &element_index,
	          0,
	          0,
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

	result = libmfdata_list_append_element(
	          list,
	          NULL,
	          0,
	          0,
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

	result = libmfdata_list_append_group(
	          NULL,
	          &element_index,
	          1,
	          0,
	          0,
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

	result = libmfdata_list_append_group(
	          list,
	          NULL,
	          1,
	          0,
	          0,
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

	result = libmfdata_list_get_value_size(
	          NULL,
	          &value_size,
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

	result = libmfdata_list_get_value_size(
	          list,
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

	result = libmfdata_list_get_data_range_by_offset(
	          NULL,
	          0,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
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

	result = libmfdata_list_get_element_by_offset(
	          NULL,
	          0,
	          &element_index,
	          &element,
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

	result = libmfdata_list_get_element_index_at_value_offset(
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &element_index,
	          &element_offset,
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

	result = libmfdata_list_get_element_index_at_value_index(
	          NULL,
	          0,
	          1,
	          &element_index,
	          &element_offset,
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

	result = libmfdata_list_get_backup_data_range_by_index(
	          NULL,
	          0,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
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

	result = libmfdata_list_append_group(
	          list,
	          &element_index,
	          0,
	          0,
	          0,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          -1,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          0,
	          NULL,
	          &file_io_pool_entry,
	          &offset,
	          &size,
	          &flags,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          0,
	          &element_index,
	          NULL,
	          &offset,
	          &size,
	          &flags,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          0,
	          &element_index,
	          &file_io_pool_entry,
	          NULL,
	          &size,
	          &flags,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          0,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          NULL,
	          &flags,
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

	result = libmfdata_list_get_data_range_by_offset(
	          list,
	          0,
	          &element_index,
	          &file_io_pool_entry,
	          &offset,
	          &size,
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

	result = libmfdata_list_get_element_by_offset(
	          list,
	          0,
	          NULL,
	          &element,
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

	result = libmfdata_list_get_element_by_offset(
	          list,
	          0,
	          &element_index,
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

	result = libmfdata_list_get_element_index_at_value_offset(
	          list,
	          NULL,
	          NULL,
	          -1,
	          &element_index,
	          &element_offset,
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

	result = libmfdata_list_get_element_index_at_value_offset(
	          list,
	          NULL,
	          NULL,
	          0,
	          NULL,
	          &element_offset,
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

	result = libmfdata_list_get_element_index_at_value_offset(
	          list,
	          NULL,
	          NULL,
	          0,
	          &element_index,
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

	result = libmfdata_list_clone(
	          NULL,
	          list,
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

	result = libmfdata_list_element_clone(
	          NULL,
	          element,
	          list,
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

	result = libmfdata_list_element_get_value_offset(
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

	result = libmfdata_list_element_get_value_offset(
	          element,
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

	result = libmfdata_list_element_get_value_size(
	          NULL,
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

	result = libmfdata_list_element_get_value_size(
	          element,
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

	result = libmfdata_list_element_get_element_index(
	          NULL,
	          &element_index,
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

	result = libmfdata_list_element_get_element_index(
	          element,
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

	result = libmfdata_list_element_set_value_offset(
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

	result = libmfdata_list_element_set_value_size(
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

	result = libmfdata_list_element_set_element_index(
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

#if defined( HAVE_EWF_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libmfdata_list_clone with malloc failing
		 */
		ewf_test_malloc_attempts_before_fail = test_number;

		result = libmfdata_list_clone(
		          &clone,
		          list,
		          &error );

		if( ewf_test_malloc_attempts_before_fail != -1 )
		{
			ewf_test_malloc_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_list_free(
				 &clone,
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
			 "clone",
			 clone );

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
		/* Test libmfdata_list_clone with memset failing
		 */
		ewf_test_memset_attempts_before_fail = test_number;

		result = libmfdata_list_clone(
		          &clone,
		          list,
		          &error );

		if( ewf_test_memset_attempts_before_fail != -1 )
		{
			ewf_test_memset_attempts_before_fail = -1;

			if( clone != NULL )
			{
				libmfdata_list_free(
				 &clone,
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
			 "clone",
			 clone );

			EWF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

	result = libmfdata_list_free(
	          &list,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( element_clone != NULL )
	{
		libmfdata_list_element_free(
		 &element_clone,
		 NULL );
	}
	if( list != NULL )
	{
		libmfdata_list_free(
		 &list,
		 NULL );
	}
	if( clone != NULL )
	{
		libmfdata_list_free(
		 &clone,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBMFDATA ) */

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

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBMFDATA )

	EWF_TEST_RUN(
	 "libmfdata_segment_set_range",
	 ewf_test_mfdata_segment );

	EWF_TEST_RUN(
	 "libmfdata_segment_table_write_buffer",
	 ewf_test_mfdata_segment_table_read_write );

	EWF_TEST_RUN(
	 "libmfdata_segment_table_initialize",
	 ewf_test_mfdata_segment_table_errors );

	EWF_TEST_RUN(
	 "libmfdata_list_append_element",
	 ewf_test_mfdata_list );

#endif /* defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBMFDATA ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBEWF_DLL_IMPORT ) && defined( HAVE_LOCAL_LIBMFDATA )

on_error:
	return( EXIT_FAILURE );

#endif
}
