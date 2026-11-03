#include <ctype.h> //to upper/ to lower
#include <fcntl.h> //open
#include <stdio.h> //printf
#include <sys/mman.h> //mman
#include <sys/stat.h> //fstat
#include <unistd.h>   //close
#include <string.h> //strcmp

int main(int argc, char *argv[])
{

	//check command line arguments
	if (argc != 3)
	{
		fprintf(stderr, "Usage: ./caseconv upper|lower filename\n");
		return 1;
	}

	//check conversion 
	if (strcmp(argv[1], "upper") != 0 && strcmp(argv[1], "lower") != 0)
	{
		fprintf(stderr, "Invalif conversion mode.\n");
		return 1;
	}

	int fd = open(argv[2], O_RDWR);

	if (fd == -1)
	{
		perror("Could not open file");
		return 1; 
	}

	//Data structure to hold file status buffer.
	struct stat sb;

	if(fstat(fd, &sb) == -1)
	{
		perror("Could not get the file size!\n");
		close(fd);
		return 1;
	}

	//check for empty file
	if (sb.st_size == 0)

	{
		close(fd);
		return 0;
	}

	char *memfile = mmap(NULL, sb.st_size, PROT_READ, MAP_PRIVATE, fd, 0);

	if (memfile == MAP_FAILED)
	{
		perror("Could not map file");
		close(fd);
		return 1;
	}

	for (int i=0; i < sb.st_size; i++)
	{
		unsigned char c = (unsigned char) memfile[i];

		if (strcmp(argv[1], "upper") == 0)
		{
			printf("%c", toupper(c));
		}
		else
		{
			printf("%c", tolower(c));
		}
	}

	if (munmap(memfile, sb.st_size) == -1)
	{
		perror("Could not unmap file");
		close(fd);
		return 1;
	}

	if (close(fd) == -1)
	{
		perror("Could not close file");
		return 1;
	}

	return 0;
}
