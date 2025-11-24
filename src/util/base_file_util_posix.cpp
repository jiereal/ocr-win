#include "base_file_util.h"

#if defined(OS_POSIX)
#include <string>
#include <vector>
#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/errno.h>
#include <sys/stat.h>
#include <unistd.h>

namespace nbase
{

bool FilePathIsExist(const char *filepath_in, bool is_directory)
{
	if (!is_directory)
		return access(filepath_in, F_OK) == 0;
	else
	{
		DIR *directory = opendir(filepath_in);
		if (directory != NULL)
		{
			closedir(directory);
			return true;
		}
	}
	return false;
}
 
} // namespace nbase

#endif // OS_POSIX