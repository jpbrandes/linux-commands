#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

int main(void)
{
    char folderName[100], fullPath[320], basePath[200];

    printf("Type the path where the folder is located: ");
    if (fgets(basePath, sizeof(basePath), stdin) == NULL) return 1;
    basePath[strcspn(basePath, "\r\n")] = '\0';

    printf("Type the folder name you want to remove: ");
    if (fgets(folderName, sizeof(folderName), stdin) == NULL) return 1;
    folderName[strcspn(folderName, "\r\n")] = '\0';

    // Remove trailing slashes from basePath if present
    size_t len = strlen(basePath);
    while (len > 0 && (basePath[len - 1] == '/' || basePath[len - 1] == '\\')) {
        basePath[--len] = '\0';
    }

    int n = snprintf(fullPath, sizeof(fullPath), "%s/%s", basePath, folderName);
    if (n < 0 || (size_t)n >= sizeof(fullPath)) {
        fprintf(stderr, "Error: Resulting path is too long.\n");
        return 1;
    }

    if (rmdir(fullPath) == 0) {
        printf("Success! Removed folder: %s\n", fullPath);
    } else {
        if (errno == ENOENT) {
            printf("Error: The folder '%s' does not exist.\n", fullPath);
        } else if (errno == ENOTEMPTY || errno == EEXIST) {
            printf("Error: The folder '%s' is not empty.\n", fullPath);
        } else if (errno == EACCES || errno == EPERM) {
            printf("Error: Access denied (check permissions or if it's read-only).\n");
        } else {
            perror("Failed to remove directory");
        }
        return 1;
    }

    return 0;
}