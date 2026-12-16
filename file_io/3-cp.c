#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

/**
 * read_buffer - Reads the next block of the source file.
 * @fd: Source file descriptor.
 * @buffer: Buffer of BUFFER_SIZE bytes.
 * @filename: Source file name for error messages.
 *
 * Return: Number of bytes read, or 0 at end of file.
 */
static ssize_t read_buffer(int fd, char *buffer, const char *filename)
{
	ssize_t bytes_read;

	bytes_read = read(fd, buffer, BUFFER_SIZE);
	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
		exit(98);
	}

	return (bytes_read);
}

/**
 * write_buffer - Writes a block, continuing after any partial writes.
 * @fd: Destination file descriptor.
 * @buffer: Bytes to write.
 * @length: Number of bytes in the block.
 * @filename: Destination file name for error messages.
 */
static void write_buffer(int fd, const char *buffer, size_t length,
			 const char *filename)
{
	ssize_t bytes_written;

	while (length > 0)
	{
		bytes_written = write(fd, buffer, length);
		if (bytes_written <= 0)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
			exit(99);
		}

		buffer += bytes_written;
		length -= (size_t)bytes_written;
	}
}

/**
 * close_file - Closes a descriptor or exits with a close error.
 * @fd: File descriptor to close.
 */
static void close_file(int fd)
{
	if (close(fd) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", fd);
		exit(100);
	}
}

/**
 * main - Copies the contents of one file to another.
 * @argc: Number of arguments.
 * @argv: Program name, source path, and destination path.
 *
 * Return: 0 on success or an error code from 97 to 100.
 */
int main(int argc, char *argv[])
{
	int source, destination;
	ssize_t bytes_read;
	char buffer[BUFFER_SIZE];

	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		return (97);
	}

	source = open(argv[1], O_RDONLY);
	if (source == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", argv[1]);
		return (98);
	}

	bytes_read = read_buffer(source, buffer, argv[1]);
	destination = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0664);
	if (destination == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", argv[2]);
		return (99);
	}

	while (bytes_read > 0)
	{
		write_buffer(destination, buffer, (size_t)bytes_read, argv[2]);
		bytes_read = read_buffer(source, buffer, argv[1]);
	}

	close_file(source);
	close_file(destination);
	return (0);
}
