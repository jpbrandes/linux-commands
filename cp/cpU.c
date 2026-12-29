#include <stdio.h>
#include <unistd.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

static int copy_file_unix(const char *src, const char *dst)
{
    FILE *in = fopen(src, "rb");
    if (in == NULL) {
        perror("Error opening source file");
        return 0;
    }

    FILE *out = fopen(dst, "wb");
    if (out == NULL) {
        perror("Error opening destination file");
        fclose(in);
        return 0;
    }

    unsigned char buffer[8192];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        if (fwrite(buffer, 1, bytes_read, out) != bytes_read) {
            perror("Error writing destination file");
            fclose(in);
            fclose(out);
            return 0;
        }
    }

    if (ferror(in)) {
        perror("Error reading source file");
        fclose(in);
        fclose(out);
        return 0;
    }

    if (fclose(in) != 0) {
        perror("Error closing source file");
        fclose(out);
        return 0;
    }

    if (fclose(out) != 0) {
        perror("Error closing destination file");
        return 0;
    }

    return 1;
}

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

    printf("Type the directory you want to copy the file to: ");
    if (fgets(directory_path_desired, sizeof(directory_path_desired), stdin) == NULL) {
        printf("Error reading input.\n");
        return 1;
    }

    directory_path_desired[strcspn(directory_path_desired, "\n")] = '\0';

    int n1 = snprintf(source_file, sizeof(source_file), "%s/test.txt", current_directory_path);
    int n2 = snprintf(dest_file, sizeof(dest_file), "%s/test.txt", directory_path_desired);
    if (n1 < 0 || (size_t)n1 >= sizeof(source_file) || n2 < 0 || (size_t)n2 >= sizeof(dest_file)) {
        fprintf(stderr, "Path too long.\n");
        return 1;
    }

    if (copy_file_unix(source_file, dest_file)) {
        printf("File copied successfully.\n");
    } else {
        printf("Error copying file.\n");
        return 1;
    }

    return 0;
}
