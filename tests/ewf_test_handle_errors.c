/*
 * Library handle error handling test program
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
#include "ewf_test_tools_image.h"
#include "ewf_test_unused.h"

/* The media data consists of 4 chunks of 16 sectors of 512 bytes
 */
#define EWF_TEST_HANDLE_ERRORS_CHUNK_SIZE	8192
#define EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE	( 4 * EWF_TEST_HANDLE_ERRORS_CHUNK_SIZE )
#define EWF_TEST_HANDLE_ERRORS_MAXIMUM_SIZE	65536

#define EWF_TEST_HANDLE_ERRORS_FILENAME		"ewf_test_handle_errors"

typedef struct ewf_test_handle_errors_io_handle ewf_test_handle_errors_io_handle_t;

struct ewf_test_handle_errors_io_handle
{
	/* The file data
	 */
	const uint8_t *data;

	/* The file data size
	 */
	size_t data_size;

	/* The current offset
	 */
	off64_t offset;

	/* Value to indicate the file is open
	 */
	int is_open;
};

#if !defined( LIBEWF_HAVE_BFIO )

LIBEWF_EXTERN \
int libewf_handle_open_file_io_pool(
     libewf_handle_t *handle,
     libbfio_pool_t *file_io_pool,
     int access_flags,
     libewf_error_t **error );

#endif /* !defined( LIBEWF_HAVE_BFIO ) */

/* The number of IO operations before one fails, or -1 to not fail
 */
int ewf_test_handle_errors_operations_before_fail = -1;

/* Value to indicate an IO operation has been made to fail
 */
int ewf_test_handle_errors_operation_failed = 0;

/* Determines if the current IO operation should fail
 * Returns 1 if the operation should fail or 0 if not
 */
int ewf_test_handle_errors_operation_fails(
     libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operations_before_fail == 0 )
	{
		ewf_test_handle_errors_operations_before_fail = -1;
		ewf_test_handle_errors_operation_failed       = 1;

		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_GENERIC,
		 "ewf_test_handle_errors: simulated IO error." );

		return( 1 );
	}
	else if( ewf_test_handle_errors_operations_before_fail > 0 )
	{
		ewf_test_handle_errors_operations_before_fail--;
	}
	return( 0 );
}

/* Frees the IO handle
 * Returns 1 if successful
 */
int ewf_test_handle_errors_io_handle_free(
     ewf_test_handle_errors_io_handle_t **io_handle,
     libcerror_error_t **error EWF_TEST_ATTRIBUTE_UNUSED )
{
	EWF_TEST_UNREFERENCED_PARAMETER( error )

	memory_free(
	 *io_handle );

	*io_handle = NULL;

	return( 1 );
}

/* Clones the IO handle, the data is shared
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_io_handle_clone(
     ewf_test_handle_errors_io_handle_t **destination_io_handle,
     ewf_test_handle_errors_io_handle_t *source_io_handle,
     libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	*destination_io_handle = memory_allocate_structure(
	                          ewf_test_handle_errors_io_handle_t );

	if( *destination_io_handle == NULL )
	{
		return( -1 );
	}
	( *destination_io_handle )->data      = source_io_handle->data;
	( *destination_io_handle )->data_size = source_io_handle->data_size;
	( *destination_io_handle )->offset    = 0;
	( *destination_io_handle )->is_open   = 0;

	return( 1 );
}

/* Opens the IO handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_io_handle_open(
     ewf_test_handle_errors_io_handle_t *io_handle,
     int access_flags EWF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error )
{
	EWF_TEST_UNREFERENCED_PARAMETER( access_flags )

	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	io_handle->is_open = 1;
	io_handle->offset  = 0;

	return( 1 );
}

/* Closes the IO handle
 * Returns 0 if successful or -1 on error
 */
int ewf_test_handle_errors_io_handle_close(
     ewf_test_handle_errors_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	io_handle->is_open = 0;

	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	return( 0 );
}

/* Reads from the IO handle
 * Returns the number of bytes read or -1 on error
 */
ssize_t ewf_test_handle_errors_io_handle_read(
         ewf_test_handle_errors_io_handle_t *io_handle,
         uint8_t *buffer,
         size_t size,
         libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	if( io_handle->offset >= (off64_t) io_handle->data_size )
	{
		return( 0 );
	}
	if( size > ( io_handle->data_size - (size_t) io_handle->offset ) )
	{
		size = io_handle->data_size - (size_t) io_handle->offset;
	}
	if( memory_copy(
	     buffer,
	     &( io_handle->data[ io_handle->offset ] ),
	     size ) == NULL )
	{
		return( -1 );
	}
	io_handle->offset += size;

	return( (ssize_t) size );
}

/* Writes to the IO handle, which is not supported
 * Returns -1
 */
ssize_t ewf_test_handle_errors_io_handle_write(
         ewf_test_handle_errors_io_handle_t *io_handle EWF_TEST_ATTRIBUTE_UNUSED,
         const uint8_t *buffer EWF_TEST_ATTRIBUTE_UNUSED,
         size_t size EWF_TEST_ATTRIBUTE_UNUSED,
         libcerror_error_t **error )
{
	EWF_TEST_UNREFERENCED_PARAMETER( io_handle )
	EWF_TEST_UNREFERENCED_PARAMETER( buffer )
	EWF_TEST_UNREFERENCED_PARAMETER( size )

	libcerror_error_set(
	 error,
	 LIBCERROR_ERROR_DOMAIN_IO,
	 LIBCERROR_IO_ERROR_WRITE_FAILED,
	 "ewf_test_handle_errors: write not supported." );

	return( -1 );
}

/* Seeks an offset in the IO handle
 * Returns the offset or -1 on error
 */
off64_t ewf_test_handle_errors_io_handle_seek_offset(
         ewf_test_handle_errors_io_handle_t *io_handle,
         off64_t offset,
         int whence,
         libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	if( whence == SEEK_CUR )
	{
		offset += io_handle->offset;
	}
	else if( whence == SEEK_END )
	{
		offset += io_handle->data_size;
	}
	if( offset < 0 )
	{
		return( -1 );
	}
	io_handle->offset = offset;

	return( offset );
}

/* Determines if the file exists
 * Returns 1
 */
int ewf_test_handle_errors_io_handle_exists(
     ewf_test_handle_errors_io_handle_t *io_handle EWF_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error EWF_TEST_ATTRIBUTE_UNUSED )
{
	EWF_TEST_UNREFERENCED_PARAMETER( io_handle )
	EWF_TEST_UNREFERENCED_PARAMETER( error )

	return( 1 );
}

/* Determines if the file is open
 * Returns 1 if open, 0 if not or -1 on error
 */
int ewf_test_handle_errors_io_handle_is_open(
     ewf_test_handle_errors_io_handle_t *io_handle,
     libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	return( io_handle->is_open );
}

/* Retrieves the file size
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_io_handle_get_size(
     ewf_test_handle_errors_io_handle_t *io_handle,
     size64_t *size,
     libcerror_error_t **error )
{
	if( ewf_test_handle_errors_operation_fails(
	     error ) != 0 )
	{
		return( -1 );
	}
	*size = (size64_t) io_handle->data_size;

	return( 1 );
}

/* Creates a pool with a single file IO handle that reads from memory
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_pool_initialize(
     libbfio_pool_t **pool,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	ewf_test_handle_errors_io_handle_t *io_handle = NULL;
	libbfio_handle_t *file_io_handle              = NULL;
	int entry                                     = 0;

	io_handle = memory_allocate_structure(
	             ewf_test_handle_errors_io_handle_t );

	if( io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "ewf_test_handle_errors: unable to create IO handle." );

		return( -1 );
	}
	io_handle->data      = data;
	io_handle->data_size = data_size;
	io_handle->offset    = 0;
	io_handle->is_open   = 0;

	if( libbfio_handle_initialize(
	     &file_io_handle,
	     (intptr_t *) io_handle,
	     (int (*)(intptr_t **, libcerror_error_t **)) ewf_test_handle_errors_io_handle_free,
	     (int (*)(intptr_t **, intptr_t *, libcerror_error_t **)) ewf_test_handle_errors_io_handle_clone,
	     (int (*)(intptr_t *, int, libcerror_error_t **)) ewf_test_handle_errors_io_handle_open,
	     (int (*)(intptr_t *, libcerror_error_t **)) ewf_test_handle_errors_io_handle_close,
	     (ssize_t (*)(intptr_t *, uint8_t *, size_t, libcerror_error_t **)) ewf_test_handle_errors_io_handle_read,
	     (ssize_t (*)(intptr_t *, const uint8_t *, size_t, libcerror_error_t **)) ewf_test_handle_errors_io_handle_write,
	     (off64_t (*)(intptr_t *, off64_t, int, libcerror_error_t **)) ewf_test_handle_errors_io_handle_seek_offset,
	     (int (*)(intptr_t *, libcerror_error_t **)) ewf_test_handle_errors_io_handle_exists,
	     (int (*)(intptr_t *, libcerror_error_t **)) ewf_test_handle_errors_io_handle_is_open,
	     (int (*)(intptr_t *, size64_t *, libcerror_error_t **)) ewf_test_handle_errors_io_handle_get_size,
	     LIBBFIO_FLAG_IO_HANDLE_MANAGED | LIBBFIO_FLAG_IO_HANDLE_CLONE_BY_FUNCTION,
	     error ) != 1 )
	{
		memory_free(
		 io_handle );

		return( -1 );
	}
	if( libbfio_pool_initialize(
	     pool,
	     0,
	     LIBBFIO_POOL_UNLIMITED_NUMBER_OF_OPEN_HANDLES,
	     error ) != 1 )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );

		return( -1 );
	}
	if( libbfio_pool_append_handle(
	     *pool,
	     &entry,
	     file_io_handle,
	     LIBBFIO_OPEN_READ,
	     error ) != 1 )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
		libbfio_pool_free(
		 pool,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Fills a buffer with the media data at a specific offset
 * The first chunk does not compress well
 */
void ewf_test_handle_errors_fill_buffer(
      uint8_t *buffer )
{
	size_t buffer_index = 0;
	uint32_t value      = 0;

	for( buffer_index = 0;
	     buffer_index < EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE;
	     buffer_index++ )
	{
		if( buffer_index < 256 )
		{
			value  = (uint32_t) buffer_index * (uint32_t) 2654435761UL;
			value ^= value >> 15;

			buffer[ buffer_index ] = (uint8_t) value;
		}
		else
		{
			buffer[ buffer_index ] = (uint8_t) ( buffer_index / EWF_TEST_HANDLE_ERRORS_CHUNK_SIZE );
		}
	}
}

/* Writes a test image
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_write_image(
     uint8_t format,
     int8_t compression_level,
     libcerror_error_t **error )
{
	static uint8_t media_data[ EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ];

	const char *filenames[ 1 ] = { EWF_TEST_HANDLE_ERRORS_FILENAME };

	uint8_t hash[ 20 ]         = {
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
		0x01, 0x23, 0x45, 0x67 };

	libewf_handle_t *handle    = NULL;
	ssize_t write_count        = 0;
	int result                 = -1;

	ewf_test_handle_errors_fill_buffer(
	 media_data );

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ( libewf_handle_open(
	       handle,
	       (char * const *) filenames,
	       1,
	       LIBEWF_OPEN_WRITE,
	       error ) != 1 )
	 || ( libewf_handle_set_format(
	       handle,
	       format,
	       error ) != 1 )
	 || ( libewf_handle_set_sectors_per_chunk(
	       handle,
	       16,
	       error ) != 1 )
	 || ( libewf_handle_set_compression_values(
	       handle,
	       compression_level,
	       0,
	       error ) != 1 )
	 || ( libewf_handle_set_media_size(
	       handle,
	       EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE,
	       error ) != 1 )
	 || ( libewf_handle_set_utf8_header_value(
	       handle,
	       (uint8_t *) "case_number",
	       11,
	       (uint8_t *) "case",
	       4,
	       error ) != 1 )
	 || ( libewf_handle_set_md5_hash(
	       handle,
	       hash,
	       16,
	       error ) != 1 )
	 || ( libewf_handle_set_sha1_hash(
	       handle,
	       hash,
	       20,
	       error ) != 1 )
	 || ( libewf_handle_append_acquiry_error(
	       handle,
	       8,
	       4,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       0,
	       32,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       32,
	       32,
	       error ) != 1 ) )
	{
		goto on_error;
	}
	write_count = libewf_handle_write_buffer(
	               handle,
	               media_data,
	               EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE,
	               error );

	if( write_count != (ssize_t) EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE )
	{
		goto on_error;
	}
	if( libewf_handle_write_finalize(
	     handle,
	     error ) < 0 )
	{
		goto on_error;
	}
	if( libewf_handle_close(
	     handle,
	     error ) != 0 )
	{
		goto on_error;
	}
	result = 1;

on_error:
	libewf_handle_close(
	 handle,
	 NULL );
	libewf_handle_free(
	 &handle,
	 NULL );

	return( result );
}

/* Loads the first segment file of the test image into memory and removes it
 * Returns the size of the file or 0 on error
 */
size_t ewf_test_handle_errors_load_image(
        const char *filename,
        uint8_t *data )
{
	FILE *file_stream = NULL;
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
	              EWF_TEST_HANDLE_ERRORS_MAXIMUM_SIZE );

	file_stream_close(
	 file_stream );

	remove(
	 filename );

	return( read_count );
}

/* Opens an image from memory and reads its values and media data
 * Simulated IO errors are disabled after the image was opened
 * Returns 1 if the values and media data are as written, 0 if the image was reported as corrupted
 * or to have checksum errors, -1 on error or -2 if they differ without being reported
 */
int ewf_test_handle_errors_read_image(
     const uint8_t *data,
     size_t data_size,
     int read_media_data,
     libcerror_error_t **error )
{
	static uint8_t expected_data[ EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ];
	static uint8_t media_data[ EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ];
	uint8_t string[ 64 ];

	libbfio_pool_t *pool               = NULL;
	libewf_handle_t *handle            = NULL;
	size64_t media_size                = 0;
	ssize_t read_count                 = 0;
	uint32_t number_of_checksum_errors = 0;
	int is_corrupted                   = 0;
	int result                         = -1;

	ewf_test_handle_errors_fill_buffer(
	 expected_data );

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ewf_test_handle_errors_pool_initialize(
	     &pool,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_open_file_io_pool(
	     handle,
	     pool,
	     LIBEWF_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	ewf_test_handle_errors_operations_before_fail = -1;

	if( libewf_handle_get_media_size(
	     handle,
	     &media_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_get_utf8_header_value(
	     handle,
	     (uint8_t *) "case_number",
	     11,
	     string,
	     64,
	     error ) == -1 )
	{
		goto on_error;
	}
	if( libewf_handle_get_utf8_hash_value(
	     handle,
	     (uint8_t *) "MD5",
	     3,
	     string,
	     64,
	     error ) == -1 )
	{
		goto on_error;
	}
	is_corrupted = libewf_handle_segment_files_corrupted(
	                handle,
	                error );

	if( is_corrupted == -1 )
	{
		goto on_error;
	}
	if( ( read_media_data != 0 )
	 && ( is_corrupted == 0 ) )
	{
		read_count = libewf_handle_read_buffer(
		              handle,
		              media_data,
		              EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE,
		              error );

		if( read_count < 0 )
		{
			goto on_error;
		}
	}
	if( libewf_handle_get_number_of_checksum_errors(
	     handle,
	     &number_of_checksum_errors,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ( is_corrupted != 0 )
	 || ( number_of_checksum_errors != 0 ) )
	{
		result = 0;
	}
	else if( media_size != EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE )
	{
		result = -2;
	}
	else if( read_media_data == 0 )
	{
		result = 1;
	}
	else if( ( read_count == (ssize_t) EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE )
	      && ( memory_compare(
	            media_data,
	            expected_data,
	            EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ) == 0 ) )
	{
		result = 1;
	}
	else
	{
		result = -2;
	}
	if( libewf_handle_close(
	     handle,
	     error ) != 0 )
	{
		result = -1;
	}
on_error:
	if( handle != NULL )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( pool != NULL )
	{
		libbfio_pool_close_all(
		 pool,
		 NULL );
		libbfio_pool_free(
		 &pool,
		 NULL );
	}
	return( result );
}

typedef struct ewf_test_handle_errors_image ewf_test_handle_errors_image_t;

struct ewf_test_handle_errors_image
{
	/* The format
	 */
	uint8_t format;

	/* The compression level
	 */
	int8_t compression_level;

	/* The filename of the first segment file
	 */
	const char *filename;
};

ewf_test_handle_errors_image_t ewf_test_handle_errors_images[ 12 ] = {
	{ LIBEWF_FORMAT_ENCASE6, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_ENCASE1, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_ENCASE5, LIBEWF_COMPRESSION_NONE, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_FTK, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_SMART, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".s01" },
	{ LIBEWF_FORMAT_EWFX, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".e01" },
	{ LIBEWF_FORMAT_LINEN6, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_ENCASE2, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_ENCASE3, LIBEWF_COMPRESSION_FAST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_ENCASE4, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_LINEN5, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" },
	{ LIBEWF_FORMAT_EWF, LIBEWF_COMPRESSION_BEST, EWF_TEST_HANDLE_ERRORS_FILENAME ".e01" } };

static uint8_t ewf_test_handle_errors_data[ EWF_TEST_HANDLE_ERRORS_MAXIMUM_SIZE ];
#if defined( HAVE_EWF_TEST_MEMORY )
static size_t ewf_test_handle_errors_data_size = 0;
#endif

/* Writes one of the test images and loads it into memory
 * Returns the size of the file or 0 on error
 */
size_t ewf_test_handle_errors_create_image(
        int image_index,
        libcerror_error_t **error )
{
	if( ewf_test_handle_errors_write_image(
	     ewf_test_handle_errors_images[ image_index ].format,
	     ewf_test_handle_errors_images[ image_index ].compression_level,
	     error ) != 1 )
	{
		return( 0 );
	}
	return( ewf_test_handle_errors_load_image(
	         ewf_test_handle_errors_images[ image_index ].filename,
	         ewf_test_handle_errors_data ) );
}

/* Tests opening and reading images with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_io(
     void )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int image_index          = 0;
	int number_of_errors     = 0;
	int operation_index      = 0;
	int result               = 0;
	int triggered            = 0;

	for( image_index = 0;
	     image_index < 12;
	     image_index++ )
	{
		/* Initialize test
		 */
		data_size = ewf_test_handle_errors_create_image(
		             image_index,
		             &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "data_size",
		 (int) data_size,
		 0 );

		number_of_errors = 0;

		/* Test with every IO operation failing once
		 */
		for( operation_index = 0;
		     operation_index < 10000;
		     operation_index++ )
		{
			ewf_test_handle_errors_operations_before_fail = operation_index;
			ewf_test_handle_errors_operation_failed       = 0;

			result = ewf_test_handle_errors_read_image(
			          ewf_test_handle_errors_data,
			          data_size,
			          1,
			          &error );

			triggered = ewf_test_handle_errors_operation_failed;

			ewf_test_handle_errors_operations_before_fail = -1;

			if( result == -1 )
			{
				EWF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );

				number_of_errors++;
			}
			else
			{
				EWF_TEST_ASSERT_NOT_EQUAL_INT(
				 "result",
				 result,
				 -2 );

				EWF_TEST_ASSERT_IS_NULL(
				 "error",
				 error );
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

		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_errors",
		 number_of_errors,
		 5 );
	}
	return( 1 );

on_error:
	ewf_test_handle_errors_operations_before_fail = -1;

	fprintf(
	 stdout,
	 "Failed for image: %d operation: %d\n",
	 image_index,
	 operation_index );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests opening and reading damaged and truncated images
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_damaged(
     void )
{
	libcerror_error_t *error = NULL;
	size_t data_offset       = 0;
	size_t data_size         = 0;
	int image_index          = 0;
	int number_of_detections = 0;
	int result               = 0;

	for( image_index = 0;
	     image_index < 12;
	     image_index++ )
	{
		/* Initialize test
		 */
		data_size = ewf_test_handle_errors_create_image(
		             image_index,
		             &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "data_size",
		 (int) data_size,
		 0 );

		result = ewf_test_handle_errors_read_image(
		          ewf_test_handle_errors_data,
		          data_size,
		          1,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		number_of_detections = 0;

		/* Test opening with every byte of the file changed once, damage is either reported
		 * or does not change the media size
		 */
		for( data_offset = 0;
		     data_offset < data_size;
		     data_offset++ )
		{
			ewf_test_handle_errors_data[ data_offset ] ^= 0xff;

			result = ewf_test_handle_errors_read_image(
			          ewf_test_handle_errors_data,
			          data_size,
			          0,
			          &error );

			ewf_test_handle_errors_data[ data_offset ] ^= 0xff;

			EWF_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -2 );

			if( result != 1 )
			{
				number_of_detections++;
			}
			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "number_of_detections",
		 number_of_detections,
		 100 );

		/* Test with the file truncated
		 */
		for( data_offset = 0;
		     data_offset < ( data_size - 76 );
		     data_offset += 13 )
		{
			result = ewf_test_handle_errors_read_image(
			          ewf_test_handle_errors_data,
			          data_offset,
			          0,
			          &error );

			EWF_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_NOT_EQUAL_INT(
			 "result",
			 result,
			 -2 );

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "Failed for image: %d offset: %d\n",
	 image_index,
	 (int) data_offset );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Tests writing, opening and reading images with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_memory(
     int write )
{
	int *counters[ 4 ] = {
		&ewf_test_malloc_attempts_before_fail,
		&ewf_test_memset_attempts_before_fail,
		&ewf_test_memcpy_attempts_before_fail,
		&ewf_test_realloc_attempts_before_fail };

	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int attempt_index        = 0;
	int counter_index        = 0;
	int image_index          = 0;
	int result               = 0;
	int triggered            = 0;

	for( image_index = 0;
	     image_index < 12;
	     image_index++ )
	{
		data_size = ewf_test_handle_errors_create_image(
		             image_index,
		             &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "data_size",
		 (int) data_size,
		 0 );

		for( counter_index = 0;
		     counter_index < 4;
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
			     attempt_index < 20000;
			     attempt_index++ )
			{
				*( counters[ counter_index ] ) = attempt_index;

				if( write != 0 )
				{
					result = ewf_test_handle_errors_write_image(
					          ewf_test_handle_errors_images[ image_index ].format,
					          ewf_test_handle_errors_images[ image_index ].compression_level,
					          &error );
				}
				else
				{
					result = ewf_test_handle_errors_read_image(
					          ewf_test_handle_errors_data,
					          data_size,
					          1,
					          &error );
				}
				triggered = ( *( counters[ counter_index ] ) == -1 );

				*( counters[ counter_index ] ) = -1;

				if( write != 0 )
				{
					remove(
					 ewf_test_handle_errors_images[ image_index ].filename );
				}
				if( triggered == 0 )
				{
					EWF_TEST_ASSERT_EQUAL_INT(
					 "result",
					 result,
					 1 );
				}
				else if( result == -1 )
				{
					EWF_TEST_ASSERT_IS_NOT_NULL(
					 "error",
					 error );
				}
				EWF_TEST_ASSERT_NOT_EQUAL_INT(
				 "result",
				 result,
				 -2 );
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
		}
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "Failed for image: %d counter: %d attempt: %d\n",
	 image_index,
	 counter_index,
	 attempt_index );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Opens a segment file, overwrites media data, which is written to a delta segment file,
 * or resumes an unfinished write
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_write_existing(
     const char *filename,
     int access_flags,
     libcerror_error_t **error )
{
	static uint8_t data[ EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ];

	const char *filenames[ 1 ];

	libewf_handle_t *handle = NULL;
	off64_t offset          = 0;
	size_t write_size       = 0;
	int result              = -1;

	filenames[ 0 ] = filename;

	ewf_test_handle_errors_fill_buffer(
	 data );

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libewf_handle_open(
	     handle,
	     (char * const *) filenames,
	     1,
	     access_flags,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( access_flags == LIBEWF_OPEN_READ_WRITE )
	{
		if( libewf_handle_set_delta_segment_filename(
		     handle,
		     EWF_TEST_HANDLE_ERRORS_FILENAME "_delta",
		     narrow_string_length(
		      EWF_TEST_HANDLE_ERRORS_FILENAME "_delta" ),
		     error ) != 1 )
		{
			goto on_error;
		}
		/* Write the same chunk twice
		 */
		if( ( libewf_handle_write_random(
		       handle,
		       data,
		       10000,
		       100,
		       error ) != 10000 )
		 || ( libewf_handle_write_random(
		       handle,
		       data,
		       100,
		       200,
		       error ) != 100 ) )
		{
			goto on_error;
		}
	}
	else
	{
		if( libewf_handle_get_offset(
		     handle,
		     &offset,
		     error ) != 1 )
		{
			goto on_error;
		}
		write_size = EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE - (size_t) offset;

		if( libewf_handle_write_buffer(
		     handle,
		     &( data[ offset ] ),
		     write_size,
		     error ) != (ssize_t) write_size )
		{
			goto on_error;
		}
		if( libewf_handle_write_finalize(
		     handle,
		     error ) < 0 )
		{
			goto on_error;
		}
	}
	if( libewf_handle_close(
	     handle,
	     error ) != 0 )
	{
		goto on_error;
	}
	result = 1;

on_error:
	libewf_handle_close(
	 handle,
	 NULL );
	libewf_handle_free(
	 &handle,
	 NULL );

	return( result );
}

/* Writes a segment file of which the write has not been finished
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_write_unfinished(
     libcerror_error_t **error )
{
	static uint8_t data[ EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE ];

	const char *filenames[ 1 ] = { EWF_TEST_HANDLE_ERRORS_FILENAME };

	libewf_handle_t *handle    = NULL;
	int result                 = -1;

	ewf_test_handle_errors_fill_buffer(
	 data );

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ( libewf_handle_open(
	       handle,
	       (char * const *) filenames,
	       1,
	       LIBEWF_OPEN_WRITE,
	       error ) == 1 )
	 && ( libewf_handle_set_sectors_per_chunk(
	       handle,
	       16,
	       error ) == 1 )
	 && ( libewf_handle_set_media_size(
	       handle,
	       EWF_TEST_HANDLE_ERRORS_MEDIA_SIZE,
	       error ) == 1 )
	 && ( libewf_handle_write_buffer(
	       handle,
	       data,
	       3 * EWF_TEST_HANDLE_ERRORS_CHUNK_SIZE,
	       error ) == ( 3 * EWF_TEST_HANDLE_ERRORS_CHUNK_SIZE ) )
	 && ( libewf_handle_close(
	       handle,
	       error ) == 0 ) )
	{
		result = 1;
	}
	libewf_handle_free(
	 &handle,
	 NULL );

	return( result );
}

/* Tests delta and resumed writes with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_memory_existing(
     int access_flags )
{
	int *counters[ 4 ] = {
		&ewf_test_malloc_attempts_before_fail,
		&ewf_test_memset_attempts_before_fail,
		&ewf_test_memcpy_attempts_before_fail,
		&ewf_test_realloc_attempts_before_fail };

	libcerror_error_t *error = NULL;
	int attempt_index        = 0;
	int counter_index        = 0;
	int result               = 0;
	int triggered            = 0;

	for( counter_index = 0;
	     counter_index < 4;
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
		     attempt_index < 20000;
		     attempt_index++ )
		{
			/* Initialize test
			 */
			if( access_flags == LIBEWF_OPEN_READ_WRITE )
			{
				result = ewf_test_handle_errors_write_image(
				          LIBEWF_FORMAT_ENCASE6,
				          LIBEWF_COMPRESSION_NONE,
				          &error );
			}
			else
			{
				result = ewf_test_handle_errors_write_unfinished(
				          &error );
			}
			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( counters[ counter_index ] ) = attempt_index;

			result = ewf_test_handle_errors_write_existing(
			          EWF_TEST_HANDLE_ERRORS_FILENAME ".E01",
			          access_flags,
			          &error );

			triggered = ( *( counters[ counter_index ] ) == -1 );

			*( counters[ counter_index ] ) = -1;

			remove(
			 EWF_TEST_HANDLE_ERRORS_FILENAME ".E01" );
			remove(
			 EWF_TEST_HANDLE_ERRORS_FILENAME "_delta.d01" );

			if( triggered == 0 )
			{
				EWF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );
			}
			else if( result == -1 )
			{
				EWF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );
			}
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
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "Failed for counter: %d attempt: %d\n",
	 counter_index,
	 attempt_index );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

/* Reads the values and data of a file entry and its sub file entries
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_read_file_entry(
     libewf_file_entry_t *file_entry,
     libcerror_error_t **error )
{
	uint8_t data[ 512 ];
	uint8_t string[ 64 ];

	libewf_file_entry_t *sub_file_entry = NULL;
	size64_t size                       = 0;
	size_t name_size                    = 0;
	off64_t offset                      = 0;
	uint32_t value_32bit                = 0;
	uint8_t type                        = 0;
	int number_of_sub_file_entries      = 0;
	int result                          = 1;
	int sub_file_entry_index            = 0;

	if( ( libewf_file_entry_get_type(
	       file_entry,
	       &type,
	       error ) != 1 )
	 || ( libewf_file_entry_get_flags(
	       file_entry,
	       &value_32bit,
	       error ) != 1 )
	 || ( libewf_file_entry_get_utf8_name_size(
	       file_entry,
	       &name_size,
	       error ) != 1 )
	 || ( libewf_file_entry_get_size(
	       file_entry,
	       &size,
	       error ) != 1 )
	 || ( libewf_file_entry_get_media_data_offset(
	       file_entry,
	       &offset,
	       error ) != 1 )
	 || ( libewf_file_entry_get_creation_time(
	       file_entry,
	       &value_32bit,
	       error ) != 1 )
	 || ( libewf_file_entry_get_utf8_hash_value_md5(
	       file_entry,
	       string,
	       64,
	       error ) == -1 ) )
	{
		return( -1 );
	}
	if( ( name_size <= 64 )
	 && ( name_size > 0 ) )
	{
		if( libewf_file_entry_get_utf8_name(
		     file_entry,
		     string,
		     64,
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( ( type == (uint8_t) 'f' )
	 || ( size > 0 ) )
	{
		if( libewf_file_entry_read_random(
		     file_entry,
		     data,
		     ( size > 512 ) ? 512 : (size_t) size,
		     0,
		     error ) < 0 )
		{
			return( -1 );
		}
	}
	if( libewf_file_entry_get_number_of_sub_file_entries(
	     file_entry,
	     &number_of_sub_file_entries,
	     error ) != 1 )
	{
		return( -1 );
	}
	for( sub_file_entry_index = 0;
	     sub_file_entry_index < number_of_sub_file_entries;
	     sub_file_entry_index++ )
	{
		if( libewf_file_entry_get_sub_file_entry(
		     file_entry,
		     sub_file_entry_index,
		     &sub_file_entry,
		     error ) != 1 )
		{
			return( -1 );
		}
		result = ewf_test_handle_errors_read_file_entry(
		          sub_file_entry,
		          error );

		if( libewf_file_entry_free(
		     &sub_file_entry,
		     ( result == 1 ) ? error : NULL ) != 1 )
		{
			result = -1;
		}
		if( result != 1 )
		{
			break;
		}
	}
	return( result );
}

/* Opens a logical evidence image from memory and reads its file entries
 * Returns 1 if successful, 0 if the image has no file entries or -1 on error
 */
int ewf_test_handle_errors_read_logical_image(
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error )
{
	libbfio_pool_t *pool                 = NULL;
	libewf_file_entry_t *root_file_entry = NULL;
	libewf_handle_t *handle              = NULL;
	int result                           = -1;

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( ewf_test_handle_errors_pool_initialize(
	     &pool,
	     data,
	     data_size,
	     error ) != 1 )
	{
		goto on_error;
	}
	if( libewf_handle_open_file_io_pool(
	     handle,
	     pool,
	     LIBEWF_OPEN_READ,
	     error ) != 1 )
	{
		goto on_error;
	}
	ewf_test_handle_errors_operations_before_fail = -1;

	result = libewf_handle_get_root_file_entry(
	          handle,
	          &root_file_entry,
	          error );

	if( result != 1 )
	{
		goto on_error;
	}
	result = ewf_test_handle_errors_read_file_entry(
	          root_file_entry,
	          error );

on_error:
	if( root_file_entry != NULL )
	{
		libewf_file_entry_free(
		 &root_file_entry,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	if( pool != NULL )
	{
		libbfio_pool_close_all(
		 pool,
		 NULL );
		libbfio_pool_free(
		 &pool,
		 NULL );
	}
	return( result );
}

/* Writes a logical evidence image and loads it into memory
 * Returns the size of the file or 0 on error
 */
size_t ewf_test_handle_errors_create_logical_image(
        const char *entries,
        libcerror_error_t **error )
{
	if( ewf_test_tools_image_write_logical(
	     _SYSTEM_STRING( EWF_TEST_HANDLE_ERRORS_FILENAME ),
	     EWF_TEST_HANDLE_ERRORS_FILENAME ".E01",
	     entries,
	     error ) != 1 )
	{
		return( 0 );
	}
	return( ewf_test_handle_errors_load_image(
	         EWF_TEST_HANDLE_ERRORS_FILENAME ".E01",
	         ewf_test_handle_errors_data ) );
}

/* Tests reading logical evidence images with IO errors and with damaged file entries
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_logical(
     void )
{
	static char entries[ 2048 ];
	const char replacements[ 5 ] = { '\t', '\n', ' ', 'z', '9' };

	libcerror_error_t *error     = NULL;
	size_t data_size             = 0;
	size_t entries_length        = 0;
	size_t entries_index         = 0;
	int operation_index          = 0;
	int replacement_index        = 0;
	int number_of_errors         = 0;
	int result                   = 0;
	int triggered                = 0;

	/* Initialize test
	 */
	data_size = ewf_test_handle_errors_create_logical_image(
	             ewf_test_tools_image_entries_matching,
	             &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "data_size",
	 (int) data_size,
	 0 );

	/* Test with every IO operation failing once
	 */
	for( operation_index = 0;
	     operation_index < 10000;
	     operation_index++ )
	{
		ewf_test_handle_errors_operations_before_fail = operation_index;
		ewf_test_handle_errors_operation_failed       = 0;

		result = ewf_test_handle_errors_read_logical_image(
		          ewf_test_handle_errors_data,
		          data_size,
		          &error );

		triggered = ewf_test_handle_errors_operation_failed;

		ewf_test_handle_errors_operations_before_fail = -1;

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

	/* Test with characters of the file entries replaced
	 */
	entries_length = narrow_string_length(
	                  ewf_test_tools_image_entries_matching );

	for( entries_index = 0;
	     entries_index < entries_length;
	     entries_index++ )
	{
		for( replacement_index = 0;
		     replacement_index < 5;
		     replacement_index++ )
		{
			narrow_string_copy(
			 entries,
			 ewf_test_tools_image_entries_matching,
			 entries_length + 1 );

			entries[ entries_index ] = replacements[ replacement_index ];

			data_size = ewf_test_handle_errors_create_logical_image(
			             entries,
			             &error );

			EWF_TEST_ASSERT_NOT_EQUAL_INT(
			 "data_size",
			 (int) data_size,
			 0 );

			result = ewf_test_handle_errors_read_logical_image(
			          ewf_test_handle_errors_data,
			          data_size,
			          &error );

			if( result == -1 )
			{
				EWF_TEST_ASSERT_IS_NOT_NULL(
				 "error",
				 error );

				libcerror_error_free(
				 &error );

				number_of_errors++;
			}
		}
	}
	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "number_of_errors",
	 number_of_errors,
	 50 );

	return( 1 );

on_error:
	ewf_test_handle_errors_operations_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Reads the logical evidence image in memory
 * Returns 1 if successful or -1 on error
 */
int ewf_test_handle_errors_read_loaded_logical_image(
     libcerror_error_t **error )
{
	return( ewf_test_handle_errors_read_logical_image(
	         ewf_test_handle_errors_data,
	         ewf_test_handle_errors_data_size,
	         error ) );
}

/* Tests reading a logical evidence image with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int ewf_test_handle_errors_logical_memory(
     void )
{
	libcerror_error_t *error = NULL;

	ewf_test_handle_errors_data_size = ewf_test_handle_errors_create_logical_image(
	                                    ewf_test_tools_image_entries_matching,
	                                    &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "data_size",
	 (int) ewf_test_handle_errors_data_size,
	 0 );

	return( ewf_test_tools_memory_loop(
	         ewf_test_handle_errors_read_loaded_logical_image ) );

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

#if !defined( LIBEWF_DLL_IMPORT )

	EWF_TEST_RUN(
	 "libewf_handle_open_file_io_pool with IO errors",
	 ewf_test_handle_errors_io );

	EWF_TEST_RUN(
	 "libewf_handle_open_file_io_pool with damaged data",
	 ewf_test_handle_errors_damaged );

	EWF_TEST_RUN(
	 "libewf_handle_get_root_file_entry with errors",
	 ewf_test_handle_errors_logical );

#if defined( HAVE_EWF_TEST_MEMORY )

	EWF_TEST_RUN(
	 "libewf_handle_get_root_file_entry with failing memory functions",
	 ewf_test_handle_errors_logical_memory );

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_read_buffer with failing memory functions",
	 ewf_test_handle_errors_memory,
	 0 );

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_write_buffer with failing memory functions",
	 ewf_test_handle_errors_memory,
	 1 );

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_write_random with failing memory functions",
	 ewf_test_handle_errors_memory_existing,
	 LIBEWF_OPEN_READ_WRITE );

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_open with resume with failing memory functions",
	 ewf_test_handle_errors_memory_existing,
	 LIBEWF_OPEN_WRITE_RESUME );

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

#endif /* !defined( LIBEWF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if !defined( LIBEWF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
