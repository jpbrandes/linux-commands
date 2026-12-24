#include <stdio.h>
#include <Windows.h>
#include <string.h>

int main()
{
    char folderName[100], fullPath[302], basePath[200];

    printf("Type the path where the folder is located: ");
    if (fgets(basePath, sizeof(basePath), stdin) == NULL) return 1;
    basePath[strcspn(basePath, "\r\n")] = 0;

    printf("Type the folder name you want to remove: ");
    if (fgets(folderName, sizeof(folderName), stdin) == NULL) return 1;
    folderName[strcspn(folderName, "\r\n")] = 0;

    // Remove trailing slash from basePath if present
    size_t len = strlen(basePath);
    if (len > 0 && (basePath[len - 1] == '\\' || basePath[len - 1] == '/')) {
        basePath[len - 1] = '\0';
    }

    // 4. Combine the path and folder name with a backslash
    snprintf(fullPath, sizeof(fullPath), "%s\\%s", basePath, folderName);

    if (RemoveDirectoryA(fullPath)) {
        printf("Success! Removed folder: %s\n", fullPath);
    } else {
        DWORD error = GetLastError();
        if (error == ERROR_FILE_NOT_FOUND || error == ERROR_PATH_NOT_FOUND) {
            printf("Error: The folder '%s' does not exist.\n", fullPath);
        } else if (error == ERROR_DIR_NOT_EMPTY) {
            printf("Error: The folder '%s' is not empty.\n", fullPath);
        } else if (error == ERROR_ACCESS_DENIED) {
            printf("Error: Access denied (check permissions or if it's read-only).\n");
        } else {
            printf("Failed to remove directory. Error code: %lu\n", error);
        }
    }

    return 0;
}
