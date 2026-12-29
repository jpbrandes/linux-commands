#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <errno.h>

int main( int argc, char *argv[] )
{

	if(argc < 2) {
		fprintf(stderr, "Usage: %s <directory>\n", argv[0]);
		return 1;
	}

	char current_directory_path[PATH_MAX];

	if(getcwd(current_directory_path, sizeof(current_directory_path)) != NULL) {
		printf("Current directory is -> %s\n", current_directory_path);
	} else {
		perror("getcwd");
	}

	if (chdir(argv[1]) != 0) {
		switch (errno) {
			case ENOENT:
				printf("Unable to locate directory -> %s\n", argv[1]);
				break;

			case ENOTDIR:
				printf("Not a directory -> %s\n", argv[1]);
				break;

			case EACCES:
				printf("Permission denied -> %s\n", argv[1]);
				break;

			default:
				perror("chdir");
				break;
		}
	} else {
		system("ls -la");
	}

    return 0;
}
