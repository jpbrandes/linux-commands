#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <dirent.h>

int main() 
{
	char *current_working_directory = getcwd(NULL, 0);

	if (current_working_directory != NULL) {
		printf("Current directory: %s\n", current_working_directory);
		free(current_working_directory);
	} else {
		perror("getcwd error");
	}

	DIR *dir = opendir(".");
	if(dir == NULL) {
		perror("Failed to open directory");
		return 1;
	}

	struct dirent *entry;
	while ((entry = readdir(dir)) != NULL) {
		printf("%s\n", entry->d_name);
	}

	if (closedir(dir) != 0) {
		perror("closedir error");
		return 1;
	}

	return 0;
}