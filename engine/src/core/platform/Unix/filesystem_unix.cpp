#include "core/platform/platform.h"
#include "core/filesystem.h"

#include <time.h>
#include <sys/stat.h>
#include <shlobj.h>
#include <unistd.h>
#include <dirent.h>


namespace ic
{
	struct PlatformDirIterator {
		DIR *handle;
		struct dirent *entry;
	};

	char *__platformCalcBaseDir()
	{
		char *buffer = (char *)ic_malloc(FS_MAX_PATH);
		if (!buffer)
			return NULL;

		if (getcwd(buffer, FS_MAX_PATH) != NULL) {
			return buffer;	
		} else {
			IC_CORE_ERROR("getcwd() failed");
			return NULL;
		}
	}

	char *__platformCalcUserDir()
	{
		// TODO: fixme return base directory for now.
		return __platformCalcBaseDir();
	}

	char *__platformCalcWriteDir()
	{
		// TODO: fixme return base directory for now
		return __platformCalcBaseDir()
	}


	bool __platformMkDir(const char *path)
	{
		if (!path || !path[0])
			return false;
		
		// unix syscalls handle the errors for wrong path input.
		if (mkdir(path, 0755) == -1) {
			if (errno == EEXIST) {
				IC_CORE_WARN("Directory {0} already exists", path);
				return false;
			}
			else {
				// This might fail
				IC_CORE_ERROR("Error creating directory: {0}", strerror(errno));
				return false;
			}
		}
		return true;
	}

	bool __platformRmDir(const char *dirName)
	{
		if (!dirName || !dirName[0]) {
			return false;
		}

		if (rmdir(dirName) != 0) {
			IC_CORE_ERROR("Error deleting directory: {0}", strerror(errno));
			return false;
		}
		return true;
	}

	bool __platformFileExists(const char *fullpath)
	{
		struct stat buffer;
		return (stat(fullpath, &buffer) == 0);
	}

	bool __platformIsDirectory(const char *path)
	{
		return access(path, F_OK) == 0;
	}

	bool __platformDeleteFile(const char *filename)
	{
		return unlink(filename) == 0;
	}

	uint64_t platformGetLastModTime(const char *filename)
	{
		struct stat file_stat;
		if (stat(filename, &file_stat) == -1) {
			IC_CORE_ERROR("Could not find last modified time (stat() call failed)");
			return 0;
		}
		return (uint64_t)ctime(&file_stat.st_mtime);
	}

	bool __platformCopyFile(const char *src, const char *dst)
	{
		// TODO: look into this can be done using mmap maybe
		return false;
	}

	bool __platformMoveFile(const char *src, const char *dst)
	{
		return false;
	}

	PlatformDirIterator *__platformOpenDir(const char *path)
	{
		PlatformDirIterator *it = new PlatformDirIterator();

		it->handle = opendir(path);
		if (!it->handle) {
			IC_CORE_ERROR("Cannot open directory");
			return nullptr;
		}
		it->entry = readdir(it->handle);
		return it;
	}

	bool __platformReadDir(PlatformDirIterator *iter, char *out_name, size_t name_size, bool *out_is_dir)
	{
		if (!iter || iter->handle == nullptr)
			return false;

		it->entry = readdir(it->handle);
		return it->entry != nullptr;
	}

	void __platformCloseDir(PlatformDirIterator *iter)
	{
		// TODO: implement
	}

	
	const char *__platformGetBaseDir(void)
	{
		return __platformCalcBaseDir();
	}
	const char *__platformGetUserDir(void)
	{
		return __platformCalcUserDir();
	}
	const char *__platformGetCurrentDir(void)
	{
		return __platformCalcBaseDir();
	}

}  // namespace ic

