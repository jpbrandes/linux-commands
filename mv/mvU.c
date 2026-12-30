#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int main(void)
{
    FILE *file;
    char directory_path_desired[PATH_MAX];
    char current_directory_path[PATH_MAX];
    char source_file[PATH_MAX + 32];
    char dest_file[PATH_MAX + 32];

    file = fopen("test.txt", "a+");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    if (fclose(file) != 0) {
        printf("Error closing test.txt.\n");
        return 1;
    }

    if (getcwd(current_directory_path, sizeof(current_directory_path)) == NULL) {
        perror("getcwd");
        return 1;
    }

    printf("The current directory is : %s\n", current_directory_path);

    printf("Type the directory you want to move the file: ");
    if (fgets(directory_path_desired, sizeof(directory_path_desired), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    directory_path_desired[strcspn(directory_path_desired, "\n")] = '\0';

    int n1 = snprintf(source_file, sizeof(source_file), "%s/test.txt", current_directory_path);
    int n2 = snprintf(dest_file, sizeof(dest_file), "%s/test.txt", directory_path_desired);
    if (n1 < 0 || (size_t)n1 >= sizeof(source_file) || n2 < 0 || (size_t)n2 >= sizeof(dest_file)) {
        fprintf(stderr, "Error: Path too long.\n");
        return 1;
    }

    if (rename(source_file, dest_file) == 0) {
        printf("File moved successfully.\n");
    } else {
        perror("Error moving file");
        return 1;
    }

    return 0;
}