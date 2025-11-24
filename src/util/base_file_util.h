// Copyright (c) 2011, NetEase Inc. All rights reserved.
//
// Author: rl
// Date: 2011/6/12
//
// Modified by wrt(guangguang)
// Date: 2013/9/5
//
// Utilities for file and filepath operation

#ifndef BASE_FILE_FILE_UTIL_H_
#define BASE_FILE_FILE_UTIL_H_

#include <list>
#include <string>
#include "base_build_config.h"

#if defined(OS_POSIX)
typedef std::string PathString;
#elif defined(OS_WIN)
typedef std::wstring PathString;
#endif
typedef PathString::value_type PathChar;

#if defined(COMPONENT_BUILD)
#if defined(WIN32)
#if defined(BASE_IMPLEMENTATION)
#define BASE_EXPORT __declspec(dllexport)
#else
#define BASE_EXPORT __declspec(dllimport)
#endif  // defined(BASE_IMPLEMENTATION)
#else
#define BASE_EXPORT __attribute__((visibility("default")))
#endif  // defined(WIN32)
#else
#define BASE_EXPORT
#endif  // defined(COMPONENT_BUILD)

namespace nbase
{

// Null-terminated array of separators used to separate components in path.
// Each character in this array is a valid separator
extern const PathChar kFilePathSeparators[];
// A special path component meaning "this directory."
extern const PathChar kFilePathCurrentDirectory[];
// A special path component meaning "the parent directory."
extern const PathChar kFilePathParentDirectory[];
// The character used to identify a file extension.
extern const PathChar kFilePathExtensionSeparator;

// Check the filepath is exist
// If |is_directory| is true, check a directory, or check the path
BASE_EXPORT bool FilePathIsExist(const PathChar *filepath_in, bool is_directory);
BASE_EXPORT bool FilePathIsExist(const PathString &filepath_in, bool is_directory);

// Get the directory from the whole filepath
BASE_EXPORT bool FilePathApartDirectory(const PathString &filepath_in, PathString &directory_out);

// Get the filename from the whole filepath
BASE_EXPORT bool FilePathApartFileName(const PathString &filepath_in, PathString &filename_out);

}  // namespace nbase

#endif  // BASE_FILE_FILE_UTIL_H_
