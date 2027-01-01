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

#if !defined( _EWF_TEST_TOOLS_IMAGE_H )
#define _EWF_TEST_TOOLS_IMAGE_H

#include <common.h>
#include <file_stream.h>
#include <types.h>

#include "ewf_test_libcerror.h"
#include "ewf_test_libewf.h"
#include "ewf_test_memory.h"

#if defined( __cplusplus )
extern "C" {
#endif

/* The image consists of 4 chunks of 64 sectors of 512 bytes
 */
#define EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE		32768
#define EWF_TEST_TOOLS_IMAGE_MEDIA_SIZE		( 4 * EWF_TEST_TOOLS_IMAGE_CHUNK_SIZE )

/* The digest hashes of the media data
 */
#define EWF_TEST_TOOLS_IMAGE_MD5		"c1b9a85d94768e5e0d4dfaece5c85fc3"
#define EWF_TEST_TOOLS_IMAGE_SHA1		"4f6425296f4ef6cfef00bfe92ac393c1e428d134"
#define EWF_TEST_TOOLS_IMAGE_SHA256		"1ac6d0b0b0fe93dee28d5518192298a1dc02c75db4bb1a1bc766d54ca2abe9c7"

uint8_t ewf_test_tools_image_get_byte(
         size_t offset );

int ewf_test_tools_image_open(
     libewf_handle_t *handle,
     const system_character_t *filename,
     int access_flags,
     libcerror_error_t **error );

int ewf_test_tools_image_write(
     const system_character_t *basename,
     uint8_t format,
     uint8_t set_matching_hashes,
     libcerror_error_t **error );

extern const char *ewf_test_tools_image_entries_matching;
extern const char *ewf_test_tools_image_entries_mismatching;

int ewf_test_tools_image_write_logical(
     const system_character_t *basename,
     const char *filename,
     const char *entries,
     libcerror_error_t **error );

int ewf_test_tools_image_check(
     const system_character_t *filename,
     const char *case_number,
     uint8_t check_hash_values );

int ewf_test_tools_image_corrupt(
     const char *filename );

int ewf_test_tools_image_set_input(
     const char *filename,
     const char *input );

int ewf_test_tools_image_remove(
     const char *filename );

int ewf_test_tools_image_remove_input(
     const char *filename );

#if defined( HAVE_EWF_TEST_MEMORY )

int ewf_test_tools_memory_loop(
     int (*test_function)( libcerror_error_t **error ) );

#endif /* defined( HAVE_EWF_TEST_MEMORY ) */

int ewf_test_tools_stream_contains(
     const char *filename,
     const char *string );

int ewf_test_tools_stream_contains_strings(
     const char *filename,
     const char * const *strings,
     int number_of_strings );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _EWF_TEST_TOOLS_IMAGE_H ) */
