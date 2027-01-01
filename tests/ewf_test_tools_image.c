/*
 * Tools test image functions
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
#include "ewf_test_memory.h"
#include "ewf_test_tools_image.h"

#if defined( WINAPI )
#define EWF_TEST_TOOLS_IMAGE_NULL_DEVICE	"NUL"
#else
#define EWF_TEST_TOOLS_IMAGE_NULL_DEVICE	"/dev/null"
#endif

/* Retrieves the media data byte at a specific offset
 * The first chunk is filled with a single value, the others differ per offset
 */
uint8_t ewf_test_tools_image_get_byte(
         size_t offset )
{
	if( offset < EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE )
	{
		return( 0 );
	}
	return( (uint8_t) ( ( offset % 251 ) + ( offset / EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE ) ) );
}

/* Opens an image that consists of a single segment file
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_image_open(
     libewf_handle_t *handle,
     const system_character_t *filename,
     int access_flags,
     libcerror_error_t **error )
{
	system_character_t *filenames[ 1 ];

	filenames[ 0 ] = (system_character_t *) filename;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	return( libewf_handle_open_wide(
	         handle,
	         filenames,
	         1,
	         access_flags,
	         error ) );
#else
	return( libewf_handle_open(
	         handle,
	         filenames,
	         1,
	         access_flags,
	         error ) );
#endif
}

/* Sets the values of a handle opened for writing and writes the media data
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_image_write_handle(
     libewf_handle_t *handle,
     uint8_t format,
     uint8_t set_matching_hashes,
     libcerror_error_t **error )
{
	const char *header_values[ 12 ] = {
		"case_number", "case 1",
		"description", "description 3",
		"examiner_name", "examiner",
		"evidence_number", "evidence 2",
		"notes", "some notes",
		"acquiry_software_version", "test 1.0" };

	uint8_t md5_hash[ 16 ] = {
		0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff };

	uint8_t sha1_hash[ 20 ] = {
		0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef, 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
		0x01, 0x23, 0x45, 0x67 };

	uint8_t matching_md5_hash[ 16 ] = {
		0xc1, 0xb9, 0xa8, 0x5d, 0x94, 0x76, 0x8e, 0x5e, 0x0d, 0x4d, 0xfa, 0xec, 0xe5, 0xc8, 0x5f, 0xc3 };

	uint8_t matching_sha1_hash[ 20 ] = {
		0x4f, 0x64, 0x25, 0x29, 0x6f, 0x4e, 0xf6, 0xcf, 0xef, 0x00, 0xbf, 0xe9, 0x2a, 0xc3, 0x93, 0xc1,
		0xe4, 0x28, 0xd1, 0x34 };

	uint8_t buffer[ 4096 ];

	uint8_t *md5_hash_data  = NULL;
	uint8_t *sha1_hash_data = NULL;
	size_t buffer_index     = 0;
	size_t media_offset     = 0;
	int value_index         = 0;

	if( ( libewf_handle_set_format(
	       handle,
	       format,
	       error ) != 1 )
	 || ( libewf_handle_set_media_size(
	       handle,
	       EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	for( value_index = 0;
	     value_index < 12;
	     value_index += 2 )
	{
		if( libewf_handle_set_utf8_header_value(
		     handle,
		     (uint8_t *) header_values[ value_index ],
		     narrow_string_length(
		      header_values[ value_index ] ),
		     (uint8_t *) header_values[ value_index + 1 ],
		     narrow_string_length(
		      header_values[ value_index + 1 ] ),
		     error ) != 1 )
		{
			return( -1 );
		}
	}
	md5_hash_data  = md5_hash;
	sha1_hash_data = sha1_hash;

	if( set_matching_hashes != 0 )
	{
		md5_hash_data  = matching_md5_hash;
		sha1_hash_data = matching_sha1_hash;
	}
	if( ( libewf_handle_set_md5_hash(
	       handle,
	       md5_hash_data,
	       16,
	       error ) != 1 )
	 || ( libewf_handle_set_sha1_hash(
	       handle,
	       sha1_hash_data,
	       20,
	       error ) != 1 )
	 || ( libewf_handle_append_acquiry_error(
	       handle,
	       16,
	       8,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       0,
	       128,
	       error ) != 1 )
	 || ( libewf_handle_append_session(
	       handle,
	       128,
	       128,
	       error ) != 1 )
	 || ( libewf_handle_append_track(
	       handle,
	       0,
	       256,
	       error ) != 1 ) )
	{
		return( -1 );
	}
	while( media_offset < EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE )
	{
		for( buffer_index = 0;
		     buffer_index < 4096;
		     buffer_index++ )
		{
			buffer[ buffer_index ] = ewf_test_tools_image_get_byte(
			                          media_offset + buffer_index );
		}
		if( libewf_handle_write_buffer(
		     handle,
		     buffer,
		     4096,
		     error ) != (ssize_t) 4096 )
		{
			return( -1 );
		}
		media_offset += 4096;
	}
	if( libewf_handle_write_finalize(
	     handle,
	     error ) < 0 )
	{
		return( -1 );
	}
	return( 1 );
}

/* Writes a test image in the specified format
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_image_write(
     const system_character_t *basename,
     uint8_t format,
     uint8_t set_matching_hashes,
     libcerror_error_t **error )
{
	libewf_handle_t *handle = NULL;
	int result              = -1;

	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ewf_test_tools_image_open(
	     handle,
	     basename,
	     LIBEWF_OPEN_WRITE,
	     error ) == 1 )
	{
		result = ewf_test_tools_image_write_handle(
		          handle,
		          format,
		          set_matching_hashes,
		          error );

		if( libewf_handle_close(
		     handle,
		     NULL ) != 0 )
		{
			result = -1;
		}
	}
	if( libewf_handle_free(
	     &handle,
	     NULL ) != 1 )
	{
		result = -1;
	}
	return( result );
}

/* Determines if an image contains the media data of the test image and a specific case number
 * The stored MD5 and SHA1 hash values are only compared if check_hash_values is not 0
 * Returns 1 if the image matches or 0 if not
 */
int ewf_test_tools_image_check(
     const system_character_t *filename,
     const char *case_number,
     uint8_t check_hash_values )
{
	uint8_t data[ 4096 ];
	uint8_t value[ 64 ];

	libewf_handle_t *handle = NULL;
	size64_t media_size     = 0;
	size_t data_index       = 0;
	size_t media_offset     = 0;
	int result              = 0;

	if( libewf_handle_initialize(
	     &handle,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	if( ewf_test_tools_image_open(
	     handle,
	     filename,
	     LIBEWF_OPEN_READ,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( ( libewf_handle_get_media_size(
	       handle,
	       &media_size,
	       NULL ) != 1 )
	 || ( media_size != EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE ) )
	{
		goto on_error;
	}
	if( ( libewf_handle_get_utf8_header_value(
	       handle,
	       (uint8_t *) "case_number",
	       11,
	       value,
	       64,
	       NULL ) != 1 )
	 || ( narrow_string_compare(
	       (char *) value,
	       case_number,
	       narrow_string_length(
	        case_number ) + 1 ) != 0 ) )
	{
		goto on_error;
	}
	if( check_hash_values != 0 )
	{
		if( ( libewf_handle_get_utf8_hash_value(
		       handle,
		       (uint8_t *) "MD5",
		       3,
		       value,
		       64,
		       NULL ) != 1 )
		 || ( narrow_string_compare(
		       (char *) value,
		       EWF_TEST_TOOLS_IMAGE_MD5,
		       33 ) != 0 )
		 || ( libewf_handle_get_utf8_hash_value(
		       handle,
		       (uint8_t *) "SHA1",
		       4,
		       value,
		       64,
		       NULL ) != 1 )
		 || ( narrow_string_compare(
		       (char *) value,
		       EWF_TEST_TOOLS_IMAGE_SHA1,
		       41 ) != 0 ) )
		{
			goto on_error;
		}
	}
	while( media_offset < EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE )
	{
		if( libewf_handle_read_buffer(
		     handle,
		     data,
		     4096,
		     NULL ) != (ssize_t) 4096 )
		{
			goto on_error;
		}
		for( data_index = 0;
		     data_index < 4096;
		     data_index++ )
		{
			if( data[ data_index ] != ewf_test_tools_image_get_byte(
			                           media_offset + data_index ) )
			{
				goto on_error;
			}
		}
		media_offset += 4096;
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

/* Corrupts a file by changing a byte of the media data of the second chunk
 * The test image is stored uncompressed
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_image_corrupt(
     const char *filename )
{
	uint8_t pattern[ 16 ];
	static uint8_t data[ 200000 ];

	FILE *file_stream    = NULL;
	size_t data_index    = 0;
	size_t pattern_index = 0;
	size_t read_count    = 0;

	for( pattern_index = 0;
	     pattern_index < 16;
	     pattern_index++ )
	{
		pattern[ pattern_index ] = ewf_test_tools_image_get_byte(
		                            EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE + pattern_index );
	}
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
	              200000 );

	file_stream_close(
	 file_stream );

	for( data_index = 0;
	     data_index + 16 <= read_count;
	     data_index++ )
	{
		if( memory_compare(
		     &( data[ data_index ] ),
		     pattern,
		     16 ) == 0 )
		{
			break;
		}
	}
	if( data_index + 16 > read_count )
	{
		return( 0 );
	}
	data[ data_index + 4 ] ^= 0xff;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	data_index = file_stream_write(
	              file_stream,
	              data,
	              read_count );

	file_stream_close(
	 file_stream );

	return( data_index == read_count );
}

/* The single files entries of the logical evidence test images
 * In the first the stored digest hashes match the data, in the second they do not
 */
const char *ewf_test_tools_image_entries_matching =
	"5\n"
	"rec\n"
	"tb\n"
	"8192\n"
	"\n"
	"entry\n"
	"1\t1\n"
	"mid\tls\tbe\tid\tcr\tac\twr\tmo\tha\tsha\tp\tn\n"
	"26\t2\n"
	"A0\t0\t\t1\t100\t200\t300\t400\t\t\t1\tLogicalEntries\n"
	"26\t0\n"
	"A1\t1000\t1 0 3e8\t2\t1100\t1200\t1300\t1400\ta24f1e3ef66950e1327f210e3997ba2c\tc9c960a0b925474fab83942cc27d504fc24ac37b\t\tfile one.txt\n"
	"26\t1\n"
	"A2\t0\t\t3\t2100\t2200\t2300\t2400\t\t\t1\tdirectory\n"
	"26\t0\n"
	"A3\t5000\t1 3e8 1388\t4\t3100\t3200\t3300\t3400\t6face9193a3a6d152fd46b67a37d9ac3\t663ebb465c5ab690e40abf205e78180c61174cc9\t\tfile2.bin\n"
	"\n"
	"\n";

const char *ewf_test_tools_image_entries_mismatching =
	"5\n"
	"rec\n"
	"tb\n"
	"8192\n"
	"\n"
	"entry\n"
	"1\t1\n"
	"mid\tls\tbe\tid\tcr\tac\twr\tmo\tha\tsha\tp\tn\n"
	"26\t2\n"
	"A0\t0\t\t1\t100\t200\t300\t400\t\t\t1\tLogicalEntries\n"
	"26\t0\n"
	"A1\t1000\t1 0 3e8\t2\t1100\t1200\t1300\t1400\t0123456789abcdef0123456789abcdef\t0123456789abcdef0123456789abcdef01234567\t\tfile one.txt\n"
	"26\t1\n"
	"A2\t0\t\t3\t2100\t2200\t2300\t2400\t\t\t1\tdirectory\n"
	"26\t0\n"
	"A3\t5000\t1 3e8 1388\t4\t3100\t3200\t3300\t3400\t0123456789abcdef0123456789abcdef\t0123456789abcdef0123456789abcdef01234567\t\tfile2.bin\n"
	"\n"
	"\n";

/* Calculates the Adler-32 checksum of data
 */
uint32_t ewf_test_tools_image_adler32(
          const uint8_t *data,
          size_t data_size )
{
	size_t data_index = 0;
	uint32_t lower    = 1;
	uint32_t upper    = 0;

	for( data_index = 0;
	     data_index < data_size;
	     data_index++ )
	{
		lower = ( lower + data[ data_index ] ) % 65521;
		upper = ( upper + lower ) % 65521;
	}
	return( ( upper << 16 ) | lower );
}

/* Copies an unsigned integer value in little-endian byte order
 */
void ewf_test_tools_image_copy_value(
      uint8_t *data,
      uint64_t value,
      size_t value_size )
{
	size_t byte_index = 0;

	for( byte_index = 0;
	     byte_index < value_size;
	     byte_index++ )
	{
		data[ byte_index ] = (uint8_t) ( value >> ( 8 * byte_index ) );
	}
}

/* Writes a section start descriptor
 */
void ewf_test_tools_image_set_section(
      uint8_t *data,
      const char *type,
      uint64_t next_offset,
      uint64_t size )
{
	size_t data_index = 0;

	for( data_index = 0;
	     data_index < 76;
	     data_index++ )
	{
		data[ data_index ] = 0;
	}
	for( data_index = 0;
	     type[ data_index ] != 0;
	     data_index++ )
	{
		data[ data_index ] = (uint8_t) type[ data_index ];
	}
	ewf_test_tools_image_copy_value(
	 &( data[ 16 ] ),
	 next_offset,
	 8 );

	ewf_test_tools_image_copy_value(
	 &( data[ 24 ] ),
	 size,
	 8 );

	ewf_test_tools_image_copy_value(
	 &( data[ 72 ] ),
	 ewf_test_tools_image_adler32(
	  data,
	  72 ),
	 4 );
}

/* Turns an image into a logical evidence image by inserting an ltree section before the done section
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_image_insert_ltree(
     const char *filename,
     const char *entries )
{
	static uint8_t data[ 65536 ];

	FILE *file_stream   = NULL;
	size_t data_index   = 0;
	size_t done_offset  = 0;
	size_t entries_size = 0;
	size_t file_size    = 0;
	size_t ltree_size   = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_READ );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	file_size = file_stream_read(
	             file_stream,
	             data,
	             32768 );

	file_stream_close(
	 file_stream );

	entries_size = 2 * narrow_string_length(
	                    entries );

	ltree_size = 76 + 48 + entries_size;

	if( ( file_size < 76 )
	 || ( file_size >= 32768 )
	 || ( ( file_size + ltree_size ) > 65536 ) )
	{
		return( 0 );
	}
	done_offset = file_size - 76;

	data[ 0 ] = (uint8_t) 'L';
	data[ 1 ] = (uint8_t) 'V';
	data[ 2 ] = (uint8_t) 'F';

	ewf_test_tools_image_set_section(
	 &( data[ done_offset ] ),
	 "ltree",
	 done_offset + ltree_size,
	 ltree_size );

	for( data_index = done_offset + 76;
	     data_index < ( done_offset + ltree_size );
	     data_index++ )
	{
		data[ data_index ] = 0;
	}
	ewf_test_tools_image_copy_value(
	 &( data[ done_offset + 76 + 16 ] ),
	 entries_size,
	 4 );

	for( data_index = 0;
	     data_index < ( entries_size / 2 );
	     data_index++ )
	{
		data[ done_offset + 76 + 48 + ( 2 * data_index ) ] = (uint8_t) entries[ data_index ];
	}
	ewf_test_tools_image_set_section(
	 &( data[ done_offset + ltree_size ] ),
	 "done",
	 done_offset + ltree_size,
	 76 );

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	data_index = file_stream_write(
	              file_stream,
	              data,
	              file_size + ltree_size );

	file_stream_close(
	 file_stream );

	return( data_index == ( file_size + ltree_size ) );
}

/* Writes a logical evidence test image of 8192 bytes of media data
 * The filename is the basename with the extension .E01
 * Returns 1 if successful or -1 on error
 */
int ewf_test_tools_image_write_logical(
     const system_character_t *basename,
     const char *filename,
     const char *entries,
     libcerror_error_t **error )
{
	uint8_t buffer[ 8192 ];

	libewf_handle_t *handle = NULL;
	size_t buffer_index     = 0;
	int result              = -1;

	for( buffer_index = 0;
	     buffer_index < 8192;
	     buffer_index++ )
	{
		buffer[ buffer_index ] = (uint8_t) ( buffer_index % 251 );
	}
	if( libewf_handle_initialize(
	     &handle,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( ewf_test_tools_image_open(
	     handle,
	     basename,
	     LIBEWF_OPEN_WRITE,
	     error ) == 1 )
	{
		if( ( libewf_handle_set_media_size(
		       handle,
		       8192,
		       error ) == 1 )
		 && ( libewf_handle_write_buffer(
		       handle,
		       buffer,
		       8192,
		       error ) == 8192 )
		 && ( libewf_handle_write_finalize(
		       handle,
		       error ) >= 0 )
		 && ( libewf_handle_close(
		       handle,
		       error ) == 0 ) )
		{
			result = 1;
		}
	}
	libewf_handle_free(
	 &handle,
	 NULL );

	if( ( result == 1 )
	 && ( ewf_test_tools_image_insert_ltree(
	       filename,
	       entries ) != 1 ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_WRITE_FAILED,
		 "ewf_test_tools_image_write_logical: unable to insert ltree section." );

		result = -1;
	}
	return( result );
}

/* Redirects stdin to a file that contains the input
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_image_set_input(
     const char *filename,
     const char *input )
{
	FILE *file_stream  = NULL;
	size_t input_size  = 0;
	size_t write_count = 0;

	input_size = narrow_string_length(
	              input );

	file_stream = file_stream_open(
	               filename,
	               "w" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	write_count = file_stream_write(
	               file_stream,
	               input,
	               input_size );

	file_stream_close(
	 file_stream );

	if( write_count != input_size )
	{
		return( 0 );
	}
	if( freopen(
	     filename,
	     "r",
	     stdin ) == NULL )
	{
		return( 0 );
	}
	return( 1 );
}

/* Removes a file
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_image_remove(
     const char *filename )
{
	return( remove(
	         filename ) == 0 );
}

/* Redirects stdin to the null device and removes the file that contains the input
 * An open file cannot be removed on Windows
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_image_remove_input(
     const char *filename )
{
	if( freopen(
	     EWF_TEST_TOOLS_IMAGE_NULL_DEVICE,
	     "r",
	     stdin ) == NULL )
	{
		return( 0 );
	}
	return( ewf_test_tools_image_remove(
	         filename ) );
}

/* Determines if a text file contains a string
 * Returns 1 if the file contains the string or 0 if not
 */
int ewf_test_tools_stream_contains(
     const char *filename,
     const char *string )
{
	static char data[ 65536 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;

	file_stream = file_stream_open(
	               filename,
	               "r" );

	if( file_stream == NULL )
	{
		return( 0 );
	}
	read_count = file_stream_read(
	              file_stream,
	              data,
	              65535 );

	data[ read_count ] = 0;

	file_stream_close(
	 file_stream );

	if( strstr(
	     data,
	     string ) == NULL )
	{
		fprintf(
		 stdout,
		 "Missing string: %s\n",
		 string );

		return( 0 );
	}
	return( 1 );
}

/* Determines if a text file contains all strings
 * Returns 1 if the file contains the strings or 0 if not
 */
int ewf_test_tools_stream_contains_strings(
     const char *filename,
     const char * const *strings,
     int number_of_strings )
{
	int string_index = 0;

	for( string_index = 0;
	     string_index < number_of_strings;
	     string_index++ )
	{
		if( ewf_test_tools_stream_contains(
		     filename,
		     strings[ string_index ] ) != 1 )
		{
			return( 0 );
		}
	}
	return( 1 );
}

#if defined( HAVE_EWF_TEST_MEMORY )

/* Runs a function with every memory function call failing once
 * The function returns 1 if successful
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_memory_loop(
     int (*test_function)( libcerror_error_t **error ) )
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
			*( counters[ counter_index ] ) = attempt_index;

			result = test_function(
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
		/* The function succeeds when no memory function fails
		 */
		if( result != 1 )
		{
			fprintf(
			 stdout,
			 "Failed for counter: %d attempt: %d with result: %d\n",
			 counter_index,
			 attempt_index,
			 result );

			return( 0 );
		}
	}
	return( 1 );
}

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */
