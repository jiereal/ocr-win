#include "base_file_util.h"

#if defined(OS_WIN)
#include <windows.h>

namespace nbase
{

bool FilePathIsExist(const PathChar *filepath_in, bool is_directory)
{
	const DWORD file_attr = ::GetFileAttributesW(filepath_in);
	if (file_attr != INVALID_FILE_ATTRIBUTES)
	{
		if (is_directory)
			return (file_attr & FILE_ATTRIBUTE_DIRECTORY) != 0;
		else
			return true;
	}
	return false;
}

}  // namespace nbase

#endif // OS_WIN