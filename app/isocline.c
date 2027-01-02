#define NDEBUG // its checks fail in very narrow terminals
#ifndef _WIN32
#include <termios.h>
#include <unistd.h>
#undef TCSAFLUSH
#define TCSAFLUSH TCSADRAIN // keeps the next lines of pasted text

/// Enter arrives as a line feed while a calculation runs.
static ssize_t readKey(int file, void* key, size_t size)
{
	const ssize_t count = read(file, key, size);
	if (count == 1 && *(char*)key == '\n') *(char*)key = '\r';
	return count;
}
#define read readKey
#endif
#include <isocline.c>

void restoreTerminal(void)
{
	if (ic_get_env()->tty) tty_end_raw(ic_get_env()->tty); // there is none if the input is a file
}
