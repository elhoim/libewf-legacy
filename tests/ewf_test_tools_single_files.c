/*
 * Tools single files test program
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
#include "ewf_test_unused.h"

#include "../ewftools/ewftools_libcpath.h"
#include "../ewftools/export_handle.h"
#include "../ewftools/info_handle.h"
#include "../ewftools/mount_file_entry.h"
#include "../ewftools/mount_handle.h"
#include "../ewftools/verification_handle.h"

#if defined( WINAPI )
#include <direct.h>
#elif defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#define EWF_TEST_TOOLS_SINGLE_FILES_BASENAME	"ewf_test_tools_single_files"
#define EWF_TEST_TOOLS_SINGLE_FILES_FILENAME	"ewf_test_tools_single_files.E01"
#define EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT	"ewf_test_tools_single_files_output.txt"
#define EWF_TEST_TOOLS_SINGLE_FILES_EXPORT	"ewf_test_tools_single_files_export"

/* The expected output of the information of the single files
 */
const char *ewf_test_tools_single_files_text_strings[ 4 ] = {
	"\tLogicalEntries\n",
	"\t file one.txt\n",
	"\t directory\n",
	"\t  file2.bin\n" };

const char *ewf_test_tools_single_files_dfxml_strings[ 4 ] = {
	"<file_entry name=\"LogicalEntries\"",
	"<file_entry name=\"file one.txt\"",
	"<file_entry name=\"directory\"",
	"<file_entry name=\"file2.bin\"" };

/* Tests the info_handle_single_files_fprint function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_info_handle(
     const system_character_t *output_format,
     const char * const *strings,
     int number_of_strings )
{
	system_character_t *filenames[ 1 ];

	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Initialize test
	 */
	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	result = ewf_test_tools_image_write_logical(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_BASENAME ),
	          EWF_TEST_TOOLS_SINGLE_FILES_FILENAME,
	          ewf_test_tools_image_entries_matching,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	result = info_handle_set_output_format(
	          info_handle,
	          output_format,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	info_handle->notify_stream = file_stream_open(
	                              EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT,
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

	/* Test regular cases
	 */
	result = info_handle_single_files_fprint(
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

	result = ewf_test_tools_stream_contains_strings(
	          EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT,
	          strings,
	          number_of_strings );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		if( ( info_handle->notify_stream != NULL )
		 && ( info_handle->notify_stream != stdout ) )
		{
			file_stream_close(
			 info_handle->notify_stream );
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

	return( 0 );
}

/* Tests the verification_handle_verify_single_files function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_verification_handle(
     const char *entries,
     int expected_result )
{
	const char *strings[ 4 ] = {
		"file one.txt",
		"file2.bin",
		"a24f1e3ef66950e1327f210e3997ba2c",
		"6face9193a3a6d152fd46b67a37d9ac3" };

	system_character_t *filenames[ 1 ];

	verification_handle_t *verification_handle = NULL;
	libcerror_error_t *error                   = NULL;
	int result                                 = 0;

	/* Initialize test
	 */
	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	result = ewf_test_tools_image_write_logical(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_BASENAME ),
	          EWF_TEST_TOOLS_SINGLE_FILES_FILENAME,
	          entries,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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
	          _SYSTEM_STRING( "sha1" ),
	          &error );

	EWF_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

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

	verification_handle->notify_stream = file_stream_open(
	                                      EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT,
	                                      "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "verification_handle->notify_stream",
	 verification_handle->notify_stream );

	result = verification_handle_open_input(
	          verification_handle,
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

	/* Test regular cases
	 */
	result = verification_handle_verify_single_files(
	          verification_handle,
	          1,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = verification_handle_close(
	          verification_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          verification_handle->notify_stream );

	verification_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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

	result = ewf_test_tools_stream_contains_strings(
	          EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT,
	          strings,
	          4 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Clean up
	 */
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( verification_handle != NULL )
	{
		if( ( verification_handle->notify_stream != NULL )
		 && ( verification_handle->notify_stream != stdout ) )
		{
			file_stream_close(
			 verification_handle->notify_stream );
		}
		verification_handle_free(
		 &verification_handle,
		 NULL );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

	return( 0 );
}

/* Checks that a file contains a range of the media data and removes it
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_check_file(
     const char *filename,
     size_t media_offset,
     size_t size )
{
	uint8_t data[ 8192 ];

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
	              8192 );

	file_stream_close(
	 file_stream );

	if( read_count != size )
	{
		return( 0 );
	}
	for( data_index = 0;
	     data_index < size;
	     data_index++ )
	{
		if( data[ data_index ] != (uint8_t) ( ( media_offset + data_index ) % 251 ) )
		{
			return( 0 );
		}
	}
	return( ewf_test_tools_image_remove(
	         filename ) );
}

/* Removes a directory
 */
void ewf_test_tools_single_files_remove_directory(
      const char *path )
{
#if defined( WINAPI )
	_rmdir(
	 path );
#else
	rmdir(
	 path );
#endif
}

/* Removes the files and directories of an export
 */
void ewf_test_tools_single_files_remove_export(
      void )
{
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries/directory/file2.bin" );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries/file one.txt" );

	ewf_test_tools_single_files_remove_directory(
	 EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries/directory" );
	ewf_test_tools_single_files_remove_directory(
	 EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries" );
	ewf_test_tools_single_files_remove_directory(
	 EWF_TEST_TOOLS_SINGLE_FILES_EXPORT );
}

/* Tests the export_handle_export_single_files function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_export_handle(
     void )
{
	system_character_t *filenames[ 1 ];

	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = ewf_test_tools_image_write_logical(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_BASENAME ),
	          EWF_TEST_TOOLS_SINGLE_FILES_FILENAME,
	          ewf_test_tools_image_entries_matching,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	ewf_test_tools_single_files_remove_export();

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

	export_handle->notify_stream = file_stream_open(
	   EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT,
	  "w" );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle->notify_stream",
	 export_handle->notify_stream );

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

	result = export_handle_open_input(
	          export_handle,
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

	result = export_handle_set_string(
	          export_handle,
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_EXPORT ),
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

	result = export_handle_export_single_files(
	          export_handle,
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_EXPORT ),
	          0,
	          NULL,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = export_handle_close(
	          export_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          export_handle->notify_stream );

	export_handle->notify_stream = stdout;

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = ewf_test_tools_single_files_check_file(
	          EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries/file one.txt",
	          0,
	          1000 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = ewf_test_tools_single_files_check_file(
	          EWF_TEST_TOOLS_SINGLE_FILES_EXPORT "/LogicalEntries/directory/file2.bin",
	          1000,
	          5000 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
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

	ewf_test_tools_single_files_remove_export();

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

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
	ewf_test_tools_single_files_remove_export();

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_OUTPUT );

	return( 0 );
}

/* Tests the libewf_file_entry_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_file_entry(
     void )
{
	uint16_t utf16_directory[ 10 ]  = { 'd', 'i', 'r', 'e', 'c', 't', 'o', 'r', 'y', 0 };
	uint16_t utf16_file_name[ 13 ] = { 'f', 'i', 'l', 'e', ' ', 'o', 'n', 'e', '.', 't', 'x', 't', 0 };
	uint16_t utf16_path[ 20 ]       = { 'd', 'i', 'r', 'e', 'c', 't', 'o', 'r', 'y', '\\', 'f', 'i', 'l', 'e', '2', '.', 'b', 'i', 'n', 0 };
	uint16_t utf16_full_path[ 21 ]  = { '\\', 'd', 'i', 'r', 'e', 'c', 't', 'o', 'r', 'y', '\\', 'f', 'i', 'l', 'e', '2', '.', 'b', 'i', 'n', 0 };
	uint16_t utf16_name[ 33 ];
	uint8_t buffer[ 600 ];
	uint8_t name[ 33 ];

	libcerror_error_t *error    = NULL;
	libewf_file_entry_t *entry  = NULL;
	libewf_file_entry_t *root   = NULL;
	libewf_handle_t *handle     = NULL;
	size64_t size               = 0;
	size_t name_size            = 0;
	ssize_t count               = 0;
	off64_t offset              = 0;
	uint32_t flags              = 0;
	uint32_t time_value         = 0;
	uint8_t type                = 0;
	int number                  = 0;
	int result                  = 0;

	/* Initialize test
	 */
	result = ewf_test_tools_image_write_logical(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_BASENAME ),
	          EWF_TEST_TOOLS_SINGLE_FILES_FILENAME,
	          ewf_test_tools_image_entries_matching,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_initialize(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = ewf_test_tools_image_open(
	          handle,
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_FILENAME ),
	          LIBEWF_OPEN_READ,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_get_root_file_entry(
	          handle,
	          &root,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_number_of_sub_file_entries(
	          root,
	          &number,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 2 );

	result = libewf_file_entry_get_sub_file_entry(
	          root,
	          0,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_utf8_name_size(
	          entry,
	          &name_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 13 );

	result = libewf_file_entry_get_utf8_name(
	          entry,
	          name,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          name,
	          "file one.txt",
	          13 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_file_entry_get_utf16_name_size(
	          entry,
	          &name_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 13 );

	result = libewf_file_entry_get_utf16_name(
	          entry,
	          utf16_name,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          utf16_name,
	          utf16_file_name,
	          13 * sizeof( uint16_t ) );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_file_entry_get_size(
	          entry,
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
	 (uint64_t) 1000 );

	result = libewf_file_entry_get_media_data_size(
	          entry,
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
	 (uint64_t) 1000 );

	result = libewf_file_entry_get_media_data_offset(
	          entry,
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
	 (int64_t) 0 );

	result = libewf_file_entry_get_creation_time(
	          entry,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "creation_time",
	 time_value,
	 (uint32_t) 1100 );

	result = libewf_file_entry_get_access_time(
	          entry,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "access_time",
	 time_value,
	 (uint32_t) 1200 );

	result = libewf_file_entry_get_modification_time(
	          entry,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "modification_time",
	 time_value,
	 (uint32_t) 1300 );

	result = libewf_file_entry_get_entry_modification_time(
	          entry,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "entry_modification_time",
	 time_value,
	 (uint32_t) 1400 );

	result = libewf_file_entry_get_utf8_hash_value_md5(
	          entry,
	          name,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          name,
	          "a24f1e3ef66950e1327f210e3997ba2c",
	          33 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libewf_file_entry_get_utf16_hash_value_md5(
	          entry,
	          utf16_name,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	for( number = 0;
	     number < 33;
	     number++ )
	{
		EWF_TEST_ASSERT_EQUAL_INT(
		 "utf16_name[ number ]",
		 (int) utf16_name[ number ],
		 (int) name[ number ] );
	}

	result = libewf_file_entry_get_type(
	          entry,
	          &type,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "type",
	 (int) type,
	 (int) LIBEWF_FILE_ENTRY_TYPE_FILE );

	result = libewf_file_entry_get_flags(
	          entry,
	          &flags,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_UINT32(
	 "flags",
	 flags,
	 (uint32_t) 0 );

	count = libewf_file_entry_read_buffer(
	         entry,
	         buffer,
	         600,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 600 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 599 ]",
	 (int) buffer[ 599 ],
	 (int) ( 599 % 251 ) );

	count = libewf_file_entry_read_buffer(
	         entry,
	         buffer,
	         600,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 400 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	count = libewf_file_entry_read_buffer(
	         entry,
	         buffer,
	         600,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libewf_file_entry_seek_offset(
	          entry,
	          -10,
	          SEEK_END,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 990 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	offset = libewf_file_entry_seek_offset(
	          entry,
	          -10,
	          SEEK_CUR,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 (int64_t) offset,
	 (int64_t) 980 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_offset(
	          entry,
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
	 (int64_t) 980 );

	count = libewf_file_entry_read_random(
	         entry,
	         buffer,
	         10,
	         5,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 10 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) buffer[ 0 ],
	 5 );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_name(
	          root,
	          (uint8_t *) "directory",
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_name(
	          root,
	          (uint8_t *) "missing",
	          7,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_path(
	          root,
	          (uint8_t *) "directory\\file2.bin",
	          19,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_size(
	          entry,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 5000 );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_path(
	          root,
	          (uint8_t *) "directory\\missing",
	          17,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_name(
	          root,
	          utf16_directory,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_path(
	          root,
	          utf16_path,
	          19,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_size(
	          entry,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 5000 );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_name(
	          root,
	          utf16_path,
	          19,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_get_file_entry_by_utf8_path(
	          handle,
	          (uint8_t *) "\\directory\\file2.bin",
	          20,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_size(
	          entry,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 5000 );

	result = libewf_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_get_file_entry_by_utf8_path(
	          handle,
	          (uint8_t *) "\\missing",
	          8,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_get_file_entry_by_utf16_path(
	          handle,
	          utf16_full_path,
	          20,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_file_entry_get_size(
	          entry,
	          &size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_EQUAL_UINT64(
	 "size",
	 (uint64_t) size,
	 (uint64_t) 5000 );

	result = libewf_file_entry_free(
	          &entry,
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
	result = libewf_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_number_of_sub_file_entries(
	          root,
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

	result = libewf_file_entry_get_utf8_name_size(
	          NULL,
	          &name_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf8_name_size(
	          root,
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

	result = libewf_file_entry_get_utf8_name(
	          NULL,
	          name,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf8_name(
	          root,
	          NULL,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf16_name_size(
	          NULL,
	          &name_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf16_name_size(
	          root,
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

	result = libewf_file_entry_get_utf16_name(
	          NULL,
	          utf16_name,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf16_name(
	          root,
	          NULL,
	          32,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_size(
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

	result = libewf_file_entry_get_size(
	          root,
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

	result = libewf_file_entry_get_media_data_size(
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

	result = libewf_file_entry_get_media_data_size(
	          root,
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

	result = libewf_file_entry_get_media_data_offset(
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

	result = libewf_file_entry_get_media_data_offset(
	          root,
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

	result = libewf_file_entry_get_duplicate_media_data_offset(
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

	result = libewf_file_entry_get_duplicate_media_data_offset(
	          root,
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

	result = libewf_file_entry_get_creation_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_creation_time(
	          root,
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

	result = libewf_file_entry_get_access_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_access_time(
	          root,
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

	result = libewf_file_entry_get_modification_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_modification_time(
	          root,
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

	result = libewf_file_entry_get_entry_modification_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_entry_modification_time(
	          root,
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

	result = libewf_file_entry_get_utf8_hash_value_md5(
	          NULL,
	          name,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf8_hash_value_md5(
	          root,
	          NULL,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf16_hash_value_md5(
	          NULL,
	          utf16_name,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_utf16_hash_value_md5(
	          root,
	          NULL,
	          33,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_type(
	          NULL,
	          &type,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_type(
	          root,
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

	result = libewf_file_entry_get_flags(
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

	result = libewf_file_entry_get_flags(
	          root,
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

	result = libewf_file_entry_get_offset(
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

	result = libewf_file_entry_get_offset(
	          root,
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

	result = libewf_file_entry_get_sub_file_entry(
	          NULL,
	          0,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry(
	          root,
	          -1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry(
	          root,
	          2,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry(
	          root,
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

	result = libewf_file_entry_get_sub_file_entry_by_utf8_name(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_name(
	          root,
	          NULL,
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_name(
	          root,
	          (uint8_t *) "a",
	          1,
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

	result = libewf_file_entry_get_sub_file_entry_by_utf16_name(
	          NULL,
	          utf16_directory,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_name(
	          root,
	          NULL,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_name(
	          root,
	          utf16_directory,
	          9,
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

	result = libewf_file_entry_get_sub_file_entry_by_utf8_path(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_path(
	          root,
	          NULL,
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf8_path(
	          root,
	          (uint8_t *) "a",
	          1,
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

	result = libewf_file_entry_get_sub_file_entry_by_utf16_path(
	          NULL,
	          utf16_directory,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_path(
	          root,
	          NULL,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_entry_get_sub_file_entry_by_utf16_path(
	          root,
	          utf16_directory,
	          9,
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

	result = libewf_file_get_file_entry_by_utf8_path(
	          NULL,
	          (uint8_t *) "a",
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_get_file_entry_by_utf8_path(
	          handle,
	          NULL,
	          1,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_get_file_entry_by_utf8_path(
	          handle,
	          (uint8_t *) "a",
	          1,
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

	result = libewf_file_get_file_entry_by_utf16_path(
	          NULL,
	          utf16_directory,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_get_file_entry_by_utf16_path(
	          handle,
	          NULL,
	          9,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_file_get_file_entry_by_utf16_path(
	          handle,
	          utf16_directory,
	          9,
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

	result = libewf_handle_get_root_file_entry(
	          NULL,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libewf_handle_get_root_file_entry(
	          handle,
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

	count = libewf_file_entry_read_buffer(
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

	count = libewf_file_entry_read_random(
	         NULL,
	         buffer,
	         1,
	         0,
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

	result = libewf_file_entry_free(
	          &root,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_close(
	          handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libewf_handle_free(
	          &handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( entry != NULL )
	{
		libewf_file_entry_free(
		 &entry,
		 NULL );
	}
	if( root != NULL )
	{
		libewf_file_entry_free(
		 &root,
		 NULL );
	}
	if( handle != NULL )
	{
		libewf_handle_free(
		 &handle,
		 NULL );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	return( 0 );
}

/* Tests the mount_handle_get_file_entry_by_path function
 * Returns 1 if successful or 0 if not
 */
int ewf_test_tools_single_files_mount_handle(
     void )
{
	system_character_t name[ 64 ];
	system_character_t *filenames[ 1 ];
	system_character_t missing_path[ 8 ]  = { 0 };
	system_character_t prefix[ 8 ]        = { 0 };
	system_character_t root_path[ 2 ]     = { 0 };
	uint8_t buffer[ 100 ];

	libcerror_error_t *error        = NULL;
	mount_file_entry_t *entry       = NULL;
	mount_file_entry_t *sub_entry   = NULL;
	mount_handle_t *mount_handle    = NULL;
	size64_t size                   = 0;
	size_t name_size                = 0;
	ssize_t count                   = 0;
	uint64_t time_value             = 0;
	uint16_t file_mode              = 0;
	int number                      = 0;
	int result                      = 0;

	/* Initialize test
	 */
	root_path[ 0 ]    = (system_character_t) LIBCPATH_SEPARATOR;
	missing_path[ 0 ] = (system_character_t) LIBCPATH_SEPARATOR;
	prefix[ 0 ]       = (system_character_t) LIBCPATH_SEPARATOR;

	system_string_copy(
	 &( missing_path[ 1 ] ),
	 _SYSTEM_STRING( "ewf2" ),
	 5 );

	system_string_copy(
	 &( prefix[ 1 ] ),
	 _SYSTEM_STRING( "ewf" ),
	 4 );

	result = ewf_test_tools_image_write_logical(
	          _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_BASENAME ),
	          EWF_TEST_TOOLS_SINGLE_FILES_FILENAME,
	          ewf_test_tools_image_entries_matching,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	filenames[ 0 ] = _SYSTEM_STRING( EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_format(
	          mount_handle,
	          _SYSTEM_STRING( "files" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_format(
	          mount_handle,
	          _SYSTEM_STRING( "bogus" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_maximum_number_of_open_handles(
	          mount_handle,
	          4,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mounting the media data
	 */
	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_format(
	          mount_handle,
	          _SYSTEM_STRING( "raw" ),
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          prefix,
	          5,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          entry,
	          &number,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "number",
	 number,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          entry,
	          0,
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_name(
	          sub_entry,
	          name,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = system_string_compare(
	          name,
	          _SYSTEM_STRING( "ewf1" ),
	          5 );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_get_size(
	          sub_entry,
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
	 (uint64_t) 8192 );

	result = mount_file_entry_get_file_mode(
	          sub_entry,
	          &file_mode,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "file_mode & 0x8000",
	 (int) ( file_mode & 0x8000 ),
	 0x8000 );

	count = mount_file_entry_read_buffer_at_offset(
	         sub_entry,
	         buffer,
	         100,
	         8100,
	         &error );

	EWF_TEST_ASSERT_EQUAL_SSIZE(
	 "count",
	 count,
	 (ssize_t) 92 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "buffer[ 0 ]",
	 (int) buffer[ 0 ],
	 (int) ( 8100 % 251 ) );

	result = mount_file_entry_free(
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          missing_path,
	          &entry,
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
	result = mount_handle_initialize(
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

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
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

	result = mount_handle_signal_abort(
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

	result = mount_handle_set_format(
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

	result = mount_handle_set_maximum_number_of_open_handles(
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

	result = mount_handle_set_path_prefix(
	          NULL,
	          _SYSTEM_STRING( "a" ),
	          2,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
	          NULL,
	          2,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_path_prefix(
	          mount_handle,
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

	result = mount_handle_open(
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

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_open(
	          mount_handle,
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

	result = mount_handle_close(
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

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          root_path,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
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

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          root_path,
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_file_entry_get_creation_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_creation_time(
	          entry,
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

	result = mount_file_entry_get_access_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_access_time(
	          entry,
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

	result = mount_file_entry_get_modification_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_modification_time(
	          entry,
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

	result = mount_file_entry_get_inode_change_time(
	          NULL,
	          &time_value,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_inode_change_time(
	          entry,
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

	result = mount_file_entry_get_file_mode(
	          NULL,
	          &file_mode,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_file_mode(
	          entry,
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

	result = mount_file_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name_size(
	          entry,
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

	result = mount_file_entry_get_name(
	          NULL,
	          name,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_name(
	          entry,
	          NULL,
	          64,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          NULL,
	          &number,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_number_of_sub_file_entries(
	          entry,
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

	result = mount_file_entry_get_size(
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

	result = mount_file_entry_get_size(
	          entry,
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

	result = mount_file_entry_get_sub_file_entry_by_index(
	          NULL,
	          0,
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          entry,
	          -1,
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          entry,
	          1,
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          entry,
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

	result = mount_file_entry_get_parent_file_entry(
	          NULL,
	          &sub_entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	EWF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_file_entry_get_parent_file_entry(
	          entry,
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

	result = mount_file_entry_free(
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

	result = mount_file_entry_free(
	          &entry,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	EWF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	EWF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_entry,
		 NULL );
	}
	if( entry != NULL )
	{
		mount_file_entry_free(
		 &entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	ewf_test_tools_image_remove(
	 EWF_TEST_TOOLS_SINGLE_FILES_FILENAME );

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
	 "info_handle_single_files_fprint with text output",
	 ewf_test_tools_single_files_info_handle,
	 _SYSTEM_STRING( "text" ),
	 ewf_test_tools_single_files_text_strings,
	 4 );

	EWF_TEST_RUN_WITH_ARGS(
	 "info_handle_single_files_fprint with DFXML output",
	 ewf_test_tools_single_files_info_handle,
	 _SYSTEM_STRING( "dfxml" ),
	 ewf_test_tools_single_files_dfxml_strings,
	 4 );

	EWF_TEST_RUN_WITH_ARGS(
	 "verification_handle_verify_single_files",
	 ewf_test_tools_single_files_verification_handle,
	 ewf_test_tools_image_entries_matching,
	 1 );

	EWF_TEST_RUN_WITH_ARGS(
	 "verification_handle_verify_single_files with digest hashes that do not match",
	 ewf_test_tools_single_files_verification_handle,
	 ewf_test_tools_image_entries_mismatching,
	 0 );

	EWF_TEST_RUN(
	 "export_handle_export_single_files",
	 ewf_test_tools_single_files_export_handle );

	EWF_TEST_RUN(
	 "libewf_file_entry_get_utf8_name",
	 ewf_test_tools_single_files_file_entry );

	EWF_TEST_RUN(
	 "mount_handle_get_file_entry_by_path",
	 ewf_test_tools_single_files_mount_handle );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
