/*
 * Library write and read round trip test program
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
#include "ewf_test_unused.h"

/* The media data consists of 9 chunks of 64 sectors of 512 bytes and 8 sectors
 */
#define EWF_TEST_ROUND_TRIP_CHUNK_SIZE		32768
#define EWF_TEST_ROUND_TRIP_MEDIA_SIZE		( ( 9 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE ) + 4096 )
#define EWF_TEST_ROUND_TRIP_SEGMENT_SIZE	100000

/* The range that is overwritten in the delta test
 */
#define EWF_TEST_ROUND_TRIP_DELTA_OFFSET	40000
#define EWF_TEST_ROUND_TRIP_DELTA_SIZE		50000

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
#define ewf_test_round_trip_glob		libewf_glob_wide
#define ewf_test_round_trip_glob_free		libewf_glob_wide_free
#define ewf_test_round_trip_open		libewf_handle_open_wide
#define ewf_test_round_trip_set_delta_filename	libewf_handle_set_delta_segment_filename_wide
#else
#define ewf_test_round_trip_glob		libewf_glob
#define ewf_test_round_trip_glob_free		libewf_glob_free
#define ewf_test_round_trip_open		libewf_handle_open
#define ewf_test_round_trip_set_delta_filename	libewf_handle_set_delta_segment_filename
#endif

typedef struct ewf_test_round_trip_image ewf_test_round_trip_image_t;

struct ewf_test_round_trip_image
{
	/* The format
	 */
	uint8_t format;

	/* The basename
	 */
	const system_character_t *basename;

	/* The first segment filename
	 */
	const system_character_t *filename;

	/* The compression level
	 */
	int8_t compression_level;

	/* The compression flags
	 */
	uint8_t compression_flags;
};

ewf_test_round_trip_image_t ewf_test_round_trip_images[ 14 ] = {
	{ LIBEWF_FORMAT_ENCASE1, _SYSTEM_STRING( "round_trip01" ), _SYSTEM_STRING( "round_trip01.E01" ), LIBEWF_COMPRESSION_NONE, 0 },
	{ LIBEWF_FORMAT_ENCASE2, _SYSTEM_STRING( "round_trip02" ), _SYSTEM_STRING( "round_trip02.E01" ), LIBEWF_COMPRESSION_FAST, 0 },
	{ LIBEWF_FORMAT_ENCASE3, _SYSTEM_STRING( "round_trip03" ), _SYSTEM_STRING( "round_trip03.E01" ), LIBEWF_COMPRESSION_BEST, 0 },
	{ LIBEWF_FORMAT_ENCASE4, _SYSTEM_STRING( "round_trip04" ), _SYSTEM_STRING( "round_trip04.E01" ), LIBEWF_COMPRESSION_NONE, LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION },
	{ LIBEWF_FORMAT_ENCASE5, _SYSTEM_STRING( "round_trip05" ), _SYSTEM_STRING( "round_trip05.E01" ), LIBEWF_COMPRESSION_FAST, 0 },
	{ LIBEWF_FORMAT_ENCASE6, _SYSTEM_STRING( "round_trip06" ), _SYSTEM_STRING( "round_trip06.E01" ), LIBEWF_COMPRESSION_NONE, 0 },
	{ LIBEWF_FORMAT_ENCASE6, _SYSTEM_STRING( "round_trip07" ), _SYSTEM_STRING( "round_trip07.E01" ), LIBEWF_COMPRESSION_BEST, 0 },
	{ LIBEWF_FORMAT_FTK, _SYSTEM_STRING( "round_trip08" ), _SYSTEM_STRING( "round_trip08.E01" ), LIBEWF_COMPRESSION_FAST, 0 },
	{ LIBEWF_FORMAT_SMART, _SYSTEM_STRING( "round_trip09" ), _SYSTEM_STRING( "round_trip09.s01" ), LIBEWF_COMPRESSION_FAST, 0 },
	{ LIBEWF_FORMAT_EWF, _SYSTEM_STRING( "round_trip10" ), _SYSTEM_STRING( "round_trip10.e01" ), LIBEWF_COMPRESSION_NONE, 0 },
	{ LIBEWF_FORMAT_LINEN5, _SYSTEM_STRING( "round_trip11" ), _SYSTEM_STRING( "round_trip11.E01" ), LIBEWF_COMPRESSION_FAST, 0 },
	{ LIBEWF_FORMAT_LINEN6, _SYSTEM_STRING( "round_trip12" ), _SYSTEM_STRING( "round_trip12.E01" ), LIBEWF_COMPRESSION_NONE, 0 },
	{ LIBEWF_FORMAT_EWFX, _SYSTEM_STRING( "round_trip13" ), _SYSTEM_STRING( "round_trip13.e01" ), LIBEWF_COMPRESSION_BEST, 0 },
	{ LIBEWF_FORMAT_EWF, _SYSTEM_STRING( "round_trip14" ), _SYSTEM_STRING( "round_trip14.e01" ), LIBEWF_COMPRESSION_BEST, LIBEWF_COMPRESS_FLAG_USE_EMPTY_BLOCK_COMPRESSION } };

/* Fills a buffer with the media data at a specific offset
 * Even chunks consist of a single byte value, odd chunks do not compress
 */
void ewf_test_round_trip_fill_buffer(
      uint8_t *buffer,
      size_t media_offset,
      size_t buffer_size )
{
	size_t buffer_index  = 0;
	uint32_t chunk_index = 0;
	uint32_t value       = 0;

	for( buffer_index = 0;
	     buffer_index < buffer_size;
	     buffer_index++ )
	{
		chunk_index = (uint32_t) ( ( media_offset + buffer_index ) / EWF_TEST_ROUND_TRIP_CHUNK_SIZE );

		if( ( chunk_index % 2 ) == 0 )
		{
			buffer[ buffer_index ] = (uint8_t) ( chunk_index / 4 );
		}
		else
		{
			value  = (uint32_t) ( media_offset + buffer_index ) * (uint32_t) 2654435761UL;
			value ^= value >> 15;
			value *= (uint32_t) 2246822519UL;

			buffer[ buffer_index ] = (uint8_t) ( value >> 24 );
		}
	}
}

/* Removes the segment files of an image
 */
void ewf_test_round_trip_remove(
      const system_character_t *basename,
      char extension )
{
	char filename[ 32 ];
	char narrow_basename[ 24 ];

	size_t basename_index = 0;
	int segment_number    = 0;

	while( ( basename_index < 23 )
	    && ( basename[ basename_index ] != 0 ) )
	{
		narrow_basename[ basename_index ] = (char) basename[ basename_index ];

		basename_index++;
	}
	narrow_basename[ basename_index ] = 0;

	for( segment_number = 1;
	     segment_number < 20;
	     segment_number++ )
	{
		narrow_string_snprintf(
		 filename,
		 32,
		 "%s.%c%02d",
		 narrow_basename,
		 extension,
		 segment_number );

		remove(
		 filename );
	}
}

/* The header values, the first five are stored by every format
 */
const char *ewf_test_round_trip_header_values[ 22 ] = {
	"case_number", "case 1",
	"description", "description 2",
	"examiner_name", "examiner 3",
	"evidence_number", "evidence 4",
	"notes", "notes 5",
	"acquiry_date", "Sat Jan 20 18:32:08 2007",
	"system_date", "Sun Jan 21 09:00:00 2007",
	"acquiry_operating_system", "system 6",
	"acquiry_software_version", "version 7",
	"model", "model 8",
	"serial_number", "serial 9" };

uint8_t ewf_test_round_trip_set_identifier[ 16 ] = {
	0x10, 0x21, 0x32, 0x43, 0x54, 0x65, 0x76, 0x87, 0x98, 0xa9, 0xba, 0xcb, 0xdc, 0xed, 0xfe, 0x0f };

/* Sets the values of a handle opened for writing
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_set_values(
     libewf_handle_t *handle,
     const ewf_test_round_trip_image_t *image,
     libcerror_error_t **error )
{
	uint8_t hash[ 20 ] = {
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
		0x01, 0x23, 0x45, 0x67 };

	int value_index = 0;

	if( ( libewf_handle_set_format(
	       handle,
	       image->format,
	       error ) != 1 )
	 || ( libewf_handle_set_compression_values(
	       handle,
	       image->compression_level,
	       image->compression_flags,
	       error ) != 1 )
	 || ( libewf_handle_set_media_size(
	       handle,
	       EWF_TEST_ROUND_TRIP_MEDIA_SIZE,
	       error ) != 1 )
	 || ( libewf_handle_set_maximum_segment_size(
	       handle,
	       EWF_TEST_ROUND_TRIP_SEGMENT_SIZE,
	       error ) != 1 )
	 || ( libewf_handle_set_media_type(
	       handle,
	       LIBEWF_MEDIA_TYPE_FIXED,
	       error ) != 1 )
	 || ( libewf_handle_set_media_flags(
	       handle,
	       LIBEWF_MEDIA_FLAG_PHYSICAL,
	       error ) != 1 )
	 || ( libewf_handle_set_segment_file_set_identifier(
	       handle,
	       ewf_test_round_trip_set_identifier,
	       16,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	for( value_index = 0;
	     value_index < 22;
	     value_index += 2 )
	{
		if( libewf_handle_set_utf8_header_value(
		     handle,
		     (uint8_t *) ewf_test_round_trip_header_values[ value_index ],
		     narrow_string_length(
		      ewf_test_round_trip_header_values[ value_index ] ),
		     (uint8_t *) ewf_test_round_trip_header_values[ value_index + 1 ],
		     narrow_string_length(
		      ewf_test_round_trip_header_values[ value_index + 1 ] ),
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	if( ( libewf_handle_set_md5_hash(
	       handle,
	       hash,
	       16,
	       error ) != 1 )
	 || ( libewf_handle_set_sha1_hash(
	       handle,
	       hash,
	       20,
	       error ) != 1 )
	 || ( libewf_handle_set_utf8_hash_value(
	       handle,
	       (uint8_t *) "test",
	       4,
	       (uint8_t *) "value",
	       5,
	       error ) != 1 )
	 || ( libewf_handle_append_acquiry_error(
	       handle,
	       64,
	       8,
	       error ) != 1 )
	 || ( libewf_handle_append_acquiry_error(
	       handle,
	       200,
	       4,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       0,
	       200,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       200,
	       384,
	       error ) != 1 )
	 || ( libewf_handle_append_track(
	       handle,
	       0,
	       100,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	return( 1 );
}

/* Writes media data from a specific offset
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_write_data(
     libewf_handle_t *handle,
     size_t media_offset,
     size_t end_offset,
     libcerror_error_t **error )
{
	uint8_t buffer[ 4096 ];

	size_t write_size = 0;

	while( media_offset < end_offset )
	{
		write_size = end_offset - media_offset;

		if( write_size > 4096 )
		{
			write_size = 4096;
		}
		ewf_test_round_trip_fill_buffer(
		 buffer,
		 media_offset,
		 write_size );

		if( libewf_handle_write_buffer(
		     handle,
		     buffer,
		     write_size,
		     error ) != (ssize_t) write_size )
		{
			return( -1 );
		}
		media_offset += write_size;
	}
	return( 1 );
}

/* Writes media data using the chunk functions
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_write_chunks(
     libewf_handle_t *handle,
     libcerror_error_t **error )
{
	static uint8_t chunk_buffer[ EWF_TEST_ROUND_TRIP_CHUNK_SIZE + 4 ];
	static uint8_t compressed_buffer[ 2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE ];
	uint8_t checksum_buffer[ 4 ];

	size_t chunk_data_size        = 0;
	size_t compressed_buffer_size = 0;
	size_t media_offset           = 0;
	ssize_t process_count         = 0;
	ssize_t write_count           = 0;
	uint32_t chunk_checksum       = 0;
	int8_t is_compressed          = 0;
	int8_t write_checksum         = 0;

	while( media_offset < EWF_TEST_ROUND_TRIP_MEDIA_SIZE )
	{
		chunk_data_size = EWF_TEST_ROUND_TRIP_MEDIA_SIZE - media_offset;

		if( chunk_data_size > EWF_TEST_ROUND_TRIP_CHUNK_SIZE )
		{
			chunk_data_size = EWF_TEST_ROUND_TRIP_CHUNK_SIZE;
		}
		ewf_test_round_trip_fill_buffer(
		 chunk_buffer,
		 media_offset,
		 chunk_data_size );

		compressed_buffer_size = 2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE;

		process_count = libewf_handle_prepare_write_chunk(
		                 handle,
		                 chunk_buffer,
		                 chunk_data_size,
		                 compressed_buffer,
		                 &compressed_buffer_size,
		                 &is_compressed,
		                 &chunk_checksum,
		                 &write_checksum,
		                 error );

		if( process_count == -1 )
		{
			return( -1 );
		}
		if( is_compressed == 0 )
		{
			write_count = libewf_handle_write_chunk(
			               handle,
			               chunk_buffer,
			               chunk_data_size,
			               chunk_data_size,
			               is_compressed,
			               checksum_buffer,
			               chunk_checksum,
			               write_checksum,
			               error );
		}
		else
		{
			write_count = libewf_handle_write_chunk(
			               handle,
			               compressed_buffer,
			               compressed_buffer_size,
			               chunk_data_size,
			               is_compressed,
			               checksum_buffer,
			               chunk_checksum,
			               write_checksum,
			               error );
		}
		if( write_count <= 0 )
		{
			return( -1 );
		}
		media_offset += chunk_data_size;
	}
	return( 1 );
}

/* Opens a single file for writing
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_open_for_writing(
     libewf_handle_t **handle,
     const system_character_t *filename,
     int access_flags,
     libcerror_error_t **error )
{
	system_character_t *filenames[ 1 ];

	filenames[ 0 ] = (system_character_t *) filename;

	if( libewf_handle_initialize(
	     handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ewf_test_round_trip_open(
	     *handle,
	     filenames,
	     1,
	     access_flags,
	     error ) != 1 )
	{
		libewf_handle_free(
		 handle,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Closes and frees a handle
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_close(
     libewf_handle_t **handle,
     libcerror_error_t **error )
{
	int result = 1;

	if( libewf_handle_close(
	     *handle,
	     error ) != 0 )
	{
		result = -1;
	}
	if( libewf_handle_free(
	     handle,
	     ( result == 1 ) ? error : NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Writes an image
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_write_image(
     const ewf_test_round_trip_image_t *image,
     int use_chunk_functions,
     libcerror_error_t **error )
{
	libewf_handle_t *handle = NULL;
	int result              = 0;

	if( ewf_test_round_trip_open_for_writing(
	     &handle,
	     image->basename,
	     LIBEWF_OPEN_WRITE,
	     error ) != 1 )
	{
		return( -1 );
	}
	result = ewf_test_round_trip_set_values(
	          handle,
	          image,
	          error );

	if( result == 1 )
	{
		if( use_chunk_functions != 0 )
		{
			result = ewf_test_round_trip_write_chunks(
			          handle,
			          error );
		}
		else
		{
			result = ewf_test_round_trip_write_data(
			          handle,
			          0,
			          EWF_TEST_ROUND_TRIP_MEDIA_SIZE,
			          error );
		}
	}
	if( result == 1 )
	{
		if( libewf_handle_write_finalize(
		     handle,
		     error ) < 0 )
		{
			result = -1;
		}
	}
	if( result != 1 )
	{
		libewf_handle_close(
		 handle,
		 NULL );
		libewf_handle_free(
		 &handle,
		 NULL );

		return( -1 );
	}
	return( ewf_test_round_trip_close(
	         &handle,
	         error ) );
}

/* Determines if the media data of a handle matches the expected data
 * The delta argument indicates if the delta range has been overwritten
 * Returns 1 if equal or 0 if not
 */
int ewf_test_round_trip_compare_data(
     libewf_handle_t *handle,
     int delta,
     libcerror_error_t **error )
{
	static uint8_t data[ 5000 ];
	static uint8_t expected_data[ 5000 ];

	size_t data_index   = 0;
	size_t media_offset = 0;
	size_t read_size    = 0;

	if( libewf_handle_seek_offset(
	     handle,
	     0,
	     SEEK_SET,
	     error ) != 0 )
	{
		return( 0 );
	}
	while( media_offset < EWF_TEST_ROUND_TRIP_MEDIA_SIZE )
	{
		read_size = EWF_TEST_ROUND_TRIP_MEDIA_SIZE - media_offset;

		if( read_size > 5000 )
		{
			read_size = 5000;
		}
		if( libewf_handle_read_buffer(
		     handle,
		     data,
		     read_size,
		     error ) != (ssize_t) read_size )
		{
			return( 0 );
		}
		ewf_test_round_trip_fill_buffer(
		 expected_data,
		 media_offset,
		 read_size );

		if( delta != 0 )
		{
			for( data_index = 0;
			     data_index < read_size;
			     data_index++ )
			{
				if( ( ( media_offset + data_index ) >= EWF_TEST_ROUND_TRIP_DELTA_OFFSET )
				 && ( ( media_offset + data_index ) < ( EWF_TEST_ROUND_TRIP_DELTA_OFFSET + EWF_TEST_ROUND_TRIP_DELTA_SIZE ) ) )
				{
					expected_data[ data_index ] = (uint8_t) 'D';
				}
			}
		}
		if( memory_compare(
		     data,
		     expected_data,
		     read_size ) != 0 )
		{
			return( 0 );
		}
		media_offset += read_size;
	}
	return( 1 );
}

/* Globs the segment files of an image and opens them
 * Returns 1 if successful or -1 on error
 */
int ewf_test_round_trip_open_image(
     libewf_handle_t **handle,
     const system_character_t *filename,
     int access_flags,
     libcerror_error_t **error )
{
	system_character_t **filenames = NULL;
	int number_of_filenames        = 0;
	int result                     = -1;

	if( ewf_test_round_trip_glob(
	     filename,
	     system_string_length(
	      filename ),
	     LIBEWF_FORMAT_UNKNOWN,
	     &filenames,
	     &number_of_filenames,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libewf_handle_initialize(
	     handle,
	     error ) == 1 )
	{
		result = ewf_test_round_trip_open(
		          *handle,
		          filenames,
		          number_of_filenames,
		          access_flags,
		          error );

		if( result != 1 )
		{
			libewf_handle_free(
			 handle,
			 NULL );
		}
	}
	ewf_test_round_trip_glob_free(
	 filenames,
	 number_of_filenames,
	 NULL );

	return( result );
}

/* Tests writing and reading back the images
 * Returns 1 if successful or 0 if not
 */
int ewf_test_round_trip_images_read(
     int use_chunk_functions )
{
	static uint8_t chunk_buffer[ 2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE ];
	static uint8_t data[ 2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE ];
	static uint8_t expected_data[ EWF_TEST_ROUND_TRIP_CHUNK_SIZE ];
	uint8_t checksum_buffer[ 4 ];
	uint8_t set_identifier[ 16 ];
	uint8_t string[ 64 ];

	libcerror_error_t *error     = NULL;
	libewf_handle_t *handle      = NULL;
	uint8_t *chunk_data          = NULL;
	size64_t media_size          = 0;
	size_t uncompressed_size     = 0;
	ssize_t process_count        = 0;
	ssize_t read_count           = 0;
	uint64_t number_of_sectors   = 0;
	uint64_t start_sector        = 0;
	uint32_t chunk_checksum      = 0;
	uint32_t number_of_errors    = 0;
	uint32_t number_of_sessions  = 0;
	uint32_t number_of_tracks    = 0;
	int8_t compression_level     = 0;
	int8_t is_compressed         = 0;
	int8_t read_checksum         = 0;
	uint8_t compression_flags    = 0;
	uint8_t format               = 0;
	int image_index              = 0;
	int result                   = 0;
	int value_index              = 0;

	for( image_index = 0;
	     image_index < 14;
	     image_index++ )
	{
		/* Initialize test
		 */
		result = ewf_test_round_trip_write_image(
		          &( ewf_test_round_trip_images[ image_index ] ),
		          use_chunk_functions,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_round_trip_open_image(
		          &handle,
		          ewf_test_round_trip_images[ image_index ].filename,
		          LIBEWF_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test regular cases
		 */
		result = libewf_handle_get_media_size(
		          handle,
		          &media_size,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_EQUAL_UINT64(
		 "media_size",
		 (uint64_t) media_size,
		 (uint64_t) EWF_TEST_ROUND_TRIP_MEDIA_SIZE );

		result = ewf_test_round_trip_compare_data(
		          handle,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		for( value_index = 0;
		     value_index < 10;
		     value_index += 2 )
		{
			result = libewf_handle_get_utf8_header_value(
			          handle,
			          (uint8_t *) ewf_test_round_trip_header_values[ value_index ],
			          narrow_string_length(
			           ewf_test_round_trip_header_values[ value_index ] ),
			          string,
			          64,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = narrow_string_compare(
			          (char *) string,
			          ewf_test_round_trip_header_values[ value_index + 1 ],
			          narrow_string_length(
			           ewf_test_round_trip_header_values[ value_index + 1 ] ) + 1 );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		result = libewf_handle_get_utf8_hash_value(
		          handle,
		          (uint8_t *) "MD5",
		          3,
		          string,
		          64,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = narrow_string_compare(
		          (char *) string,
		          "00112233445566778899aabbccddeeff",
		          33 );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libewf_handle_get_number_of_acquiry_errors(
		          handle,
		          &number_of_errors,
		          &error );

		EWF_TEST_ASSERT_NOT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		/* The original EWF, SMART and FTK formats do not store all values
		 */
		format = ewf_test_round_trip_images[ image_index ].format;

		if( ( format == LIBEWF_FORMAT_ENCASE5 )
		 || ( format == LIBEWF_FORMAT_ENCASE6 ) )
		{
			EWF_TEST_ASSERT_EQUAL_UINT32(
			 "number_of_errors",
			 number_of_errors,
			 (uint32_t) 2 );

			result = libewf_handle_get_acquiry_error(
			          handle,
			          1,
			          &start_sector,
			          &number_of_sectors,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "start_sector",
			 start_sector,
			 (uint64_t) 200 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "number_of_sectors",
			 number_of_sectors,
			 (uint64_t) 4 );

			result = libewf_handle_get_number_of_sessions(
			          handle,
			          &number_of_sessions,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT32(
			 "number_of_sessions",
			 number_of_sessions,
			 (uint32_t) 2 );

			result = libewf_handle_get_session(
			          handle,
			          1,
			          &start_sector,
			          &number_of_sectors,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "start_sector",
			 start_sector,
			 (uint64_t) 200 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "number_of_sectors",
			 number_of_sectors,
			 (uint64_t) 384 );

			result = libewf_handle_get_session(
			          handle,
			          0,
			          &start_sector,
			          &number_of_sectors,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "start_sector",
			 start_sector,
			 (uint64_t) 0 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "number_of_sectors",
			 number_of_sectors,
			 (uint64_t) 200 );

			/* The format does not store the size of a track
			 */
			result = libewf_handle_get_number_of_tracks(
			          handle,
			          &number_of_tracks,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT32(
			 "number_of_tracks",
			 number_of_tracks,
			 (uint32_t) 1 );

			result = libewf_handle_get_track(
			          handle,
			          0,
			          &start_sector,
			          &number_of_sectors,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_EQUAL_UINT64(
			 "start_sector",
			 start_sector,
			 (uint64_t) 0 );

			result = libewf_handle_get_segment_file_set_identifier(
			          handle,
			          set_identifier,
			          16,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = memory_compare(
			          set_identifier,
			          ewf_test_round_trip_set_identifier,
			          16 );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = libewf_handle_get_compression_values(
			          handle,
			          &compression_level,
			          &compression_flags,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
		/* Test reading the second chunk and preparing it
		 */
		result = (int) libewf_handle_seek_offset(
		                handle,
		                EWF_TEST_ROUND_TRIP_CHUNK_SIZE,
		                SEEK_SET,
		                &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 EWF_TEST_ROUND_TRIP_CHUNK_SIZE );

		read_count = libewf_handle_read_chunk(
		              handle,
		              chunk_buffer,
		              2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE,
		              &is_compressed,
		              checksum_buffer,
		              &chunk_checksum,
		              &read_checksum,
		              &error );

		EWF_TEST_ASSERT_GREATER_THAN_INT(
		 "read_count",
		 (int) read_count,
		 0 );

		uncompressed_size = 2 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE;

		process_count = libewf_handle_prepare_read_chunk(
		                 handle,
		                 chunk_buffer,
		                 (size_t) read_count,
		                 data,
		                 &uncompressed_size,
		                 is_compressed,
		                 chunk_checksum,
		                 read_checksum,
		                 &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "process_count",
		 (int) process_count,
		 EWF_TEST_ROUND_TRIP_CHUNK_SIZE );

		ewf_test_round_trip_fill_buffer(
		 expected_data,
		 EWF_TEST_ROUND_TRIP_CHUNK_SIZE,
		 EWF_TEST_ROUND_TRIP_CHUNK_SIZE );

		chunk_data = chunk_buffer;

		if( is_compressed != 0 )
		{
			chunk_data = data;
		}
		result = memory_compare(
		          chunk_data,
		          expected_data,
		          EWF_TEST_ROUND_TRIP_CHUNK_SIZE );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* Clean up
		 */
		result = ewf_test_round_trip_close(
		          &handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		EWF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		ewf_test_round_trip_remove(
		 ewf_test_round_trip_images[ image_index ].basename,
		 (char) ewf_test_round_trip_images[ image_index ].filename[ system_string_length( ewf_test_round_trip_images[ image_index ].filename ) - 3 ] );
	}
	return( 1 );

on_error:
	fprintf(
	 stdout,
	 "Failed for image: %d\n",
	 image_index );

	if( error != NULL )
	{
		libcerror_error_backtrace_fprint(
		 error,
		 stdout );
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests overwriting data of an image, which is stored in delta segment files
 * Returns 1 if successful or 0 if not
 */
int ewf_test_round_trip_delta(
     void )
{
	static uint8_t delta_data[ EWF_TEST_ROUND_TRIP_DELTA_SIZE ];

	libcerror_error_t *error = NULL;
	libewf_handle_t *handle  = NULL;
	void *memset_result      = NULL;
	ssize_t write_count      = 0;
	int image_index          = 0;
	int pass                 = 0;
	int result               = 0;

	/* Initialize test
	 */
	memset_result = memory_set(
	                 delta_data,
	                 'D',
	                 EWF_TEST_ROUND_TRIP_DELTA_SIZE );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	/* Test with an EnCase 6 image with and without compression
	 */
	for( image_index = 5;
	     image_index < 7;
	     image_index++ )
	{
		result = ewf_test_round_trip_write_image(
		          &( ewf_test_round_trip_images[ image_index ] ),
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test writing the delta chunks, the second time they are overwritten
		 */
		for( pass = 0;
		     pass < 2;
		     pass++ )
		{
			result = ewf_test_round_trip_open_image(
			          &handle,
			          ewf_test_round_trip_images[ image_index ].filename,
			          LIBEWF_OPEN_READ_WRITE,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = ewf_test_round_trip_set_delta_filename(
			          handle,
			          _SYSTEM_STRING( "round_trip_delta" ),
			          16,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			write_count = libewf_handle_write_random(
			               handle,
			               delta_data,
			               EWF_TEST_ROUND_TRIP_DELTA_SIZE,
			               EWF_TEST_ROUND_TRIP_DELTA_OFFSET,
			               &error );

			EWF_TEST_ASSERT_EQUAL_SSIZE(
			 "write_count",
			 write_count,
			 (ssize_t) EWF_TEST_ROUND_TRIP_DELTA_SIZE );

			result = ewf_test_round_trip_compare_data(
			          handle,
			          1,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = ewf_test_round_trip_close(
			          &handle,
			          &error );

			EWF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			EWF_TEST_ASSERT_IS_NULL(
			 "error",
			 error );
		}
		/* Test that the original segment files were not changed
		 */
		result = ewf_test_round_trip_open_image(
		          &handle,
		          ewf_test_round_trip_images[ image_index ].filename,
		          LIBEWF_OPEN_READ,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_round_trip_compare_data(
		          handle,
		          0,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = ewf_test_round_trip_close(
		          &handle,
		          &error );

		EWF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		ewf_test_round_trip_remove(
		 ewf_test_round_trip_images[ image_index ].basename,
		 'E' );
		ewf_test_round_trip_remove(
		 _SYSTEM_STRING( "round_trip_delta" ),
		 'd' );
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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	return( 0 );
}

/* Tests resuming an interrupted write
 * Returns 1 if successful or 0 if not
 */
int ewf_test_round_trip_resume(
     void )
{
	libcerror_error_t *error = NULL;
	libewf_handle_t *handle  = NULL;
	off64_t offset           = 0;
	int image_index          = 5;
	int result               = 0;

	/* Initialize test, the write is not finalized
	 */
	result = ewf_test_round_trip_open_for_writing(
	          &handle,
	          ewf_test_round_trip_images[ image_index ].basename,
	          LIBEWF_OPEN_WRITE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_round_trip_set_values(
	          handle,
	          &( ewf_test_round_trip_images[ image_index ] ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_round_trip_write_data(
	          handle,
	          0,
	          6 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_round_trip_close(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test resuming the write
	 */
	result = ewf_test_round_trip_open_image(
	          &handle,
	          ewf_test_round_trip_images[ image_index ].filename,
	          LIBEWF_OPEN_WRITE_RESUME,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libewf_handle_get_offset(
	          handle,
	          &offset,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The offset is at a chunk boundary of the data that was written
	 */
	EWF_TEST_ASSERT_EQUAL_INT(
	 "offset % chunk_size",
	 (int) ( offset % EWF_TEST_ROUND_TRIP_CHUNK_SIZE ),
	 0 );

	EWF_TEST_ASSERT_GREATER_THAN_INT(
	 "offset",
	 (int) offset,
	 0 );

	EWF_TEST_ASSERT_LESS_THAN_INT(
	 "offset",
	 (int) offset,
	 ( 6 * EWF_TEST_ROUND_TRIP_CHUNK_SIZE ) + 1 );

	result = ewf_test_round_trip_write_data(
	          handle,
	          (size_t) offset,
	          EWF_TEST_ROUND_TRIP_MEDIA_SIZE,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = (int) libewf_handle_write_finalize(
	                handle,
	                &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = ewf_test_round_trip_close(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_round_trip_open_image(
	          &handle,
	          ewf_test_round_trip_images[ image_index ].filename,
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_round_trip_compare_data(
	          handle,
	          0,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	result = ewf_test_round_trip_close(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ewf_test_round_trip_remove(
	 ewf_test_round_trip_images[ image_index ].basename,
	 'E' );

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
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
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

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_write_buffer and libewf_handle_read_buffer",
	 ewf_test_round_trip_images_read,
	 0 );

	EWF_TEST_RUN_WITH_ARGS(
	 "libewf_handle_write_chunk and libewf_handle_read_chunk",
	 ewf_test_round_trip_images_read,
	 1 );

	EWF_TEST_RUN(
	 "libewf_handle_write_random with delta segment files",
	 ewf_test_round_trip_delta );

	EWF_TEST_RUN(
	 "libewf_handle_open with resume",
	 ewf_test_round_trip_resume );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
