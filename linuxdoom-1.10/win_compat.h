// Windows compatibility header for DOOM
// Provides Unix-like functions and definitions for Windows

#ifndef WIN_COMPAT_H
#define WIN_COMPAT_H

#ifdef WINDOWS

#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <direct.h>

// Unix-like file operations
#define open _open
#define close _close
#define read _read
#define write _write
#define lseek _lseek
#define access _access
#define getcwd _getcwd
#define chdir _chdir

// Windows mkdir only takes one parameter
static inline int doom_mkdir(const char *path, int mode) {
    (void)mode; // Ignore mode parameter on Windows
    return _mkdir(path);
}
#define mkdir doom_mkdir

// File mode constants
#ifndef O_BINARY
#define O_BINARY _O_BINARY
#endif

#ifndef O_RDONLY
#define O_RDONLY _O_RDONLY
#endif

#ifndef O_WRONLY
#define O_WRONLY _O_WRONLY
#endif

#ifndef O_CREAT
#define O_CREAT _O_CREAT
#endif

#ifndef O_TRUNC
#define O_TRUNC _O_TRUNC
#endif

// Directory separator
#define DIR_SEPARATOR '\\'
#define DIR_SEPARATOR_S "\\"

// Case-insensitive string comparison
#define strcasecmp _stricmp
#define strncasecmp _strnicmp

// Missing Unix functions - provide stubs
static inline int getuid(void) { return 0; }
static inline int geteuid(void) { return 0; }

#else

// Unix systems
#define DIR_SEPARATOR '/'
#define DIR_SEPARATOR_S "/"

#endif // WINDOWS

#endif // WIN_COMPAT_H