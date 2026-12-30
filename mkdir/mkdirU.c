#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <errno.h>

int main(void)
{
    char folderName[100], fullPath[320], basePath[200];

    printf("Type the path you want the folder to be created: ");
    if (fgets(basePath, sizeof(basePath), stdin) == NULL) {
        return 1;
    }

    basePath[strcspn(basePath, "\r\n")] = '\0';

    printf("Type the folder you want: ");
    if (fgets(folderName, sizeof(folderName), stdin) == NULL) {
        return 1;
    }

    folderName[strcspn(folderName, "\r\n")] = '\0';

    size_t len = strlen(basePath);
    while (len > 0 && (basePath[len - 1] == '/' || basePath[len - 1] == '\\')) {
        basePath[--len] = '\0';
    }

    int n = snprintf(fullPath, sizeof(fullPath), "%s/%s", basePath, folderName);
    if (n < 0 || (size_t)n >= sizeof(fullPath)) {
        fprintf(stderr, "Error: Resulting path is too long.\n");
        return 1;
    }

    if (mkdir(fullPath, 0755) == 0) {
        printf("Success! Created folder: %s\n", fullPath);
    } else {
        if (errno == EEXIST) {
            printf("Error: The folder %s already exists.\n", fullPath);
        } else if (errno == ENOENT) {
            printf("Error: The parent path '%s' does not exist.\n", basePath);
        } else if (errno == EACCES) {
            printf("Error: Permission denied for '%s'.\n", fullPath);
        } else {
            perror("Failed to create directory");
        }
        return 1;
    }

    return 0;
}