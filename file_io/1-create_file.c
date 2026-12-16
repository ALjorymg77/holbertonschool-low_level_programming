#include "main.h"
#include <fcntl.h>
#include <unistd.h>

/**
 * create_file - Creates or truncates a file and writes text to it.
 * @filename: Path of the file to write.
 * @text_content: Text to write, or NULL for an empty file.
 *
 * Return: 1 on success or -1 on failure.
 */
int create_file(const char *filename, char *text_content)
{
	int fd;
	size_t length = 0;
	ssize_t bytes_written = 0;

	if (filename == NULL)
		return (-1);

	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (fd == -1)
		return (-1);

	if (text_content != NULL)
	{
		while (text_content[length] != '\0')
			length++;
	}

	if (length > 0)
		bytes_written = write(fd, text_content, length);

	if (close(fd) == -1 || bytes_written < 0 ||
	    (size_t)bytes_written != length)
		return (-1);

	return (1);
}
