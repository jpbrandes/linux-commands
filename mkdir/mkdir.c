#include <stdio.h>
#include <Windows.h>
#include <string.h>

int main()
{
    char folderName[100], fullPath[256], basePath[200];

    printf("Type the path you want the folder to be created:");
    if (fgets(basePath, 200, stdin) == NULL) return 1;

    basePath[strcspn(basePath, "\r\n")] = 0; // Remove end of line

    printf("Type the folder you want: ");
    if (fgets(folderName, 100, stdin) == NULL){
        return 1;
    }

    folderName[strcspn(folderName, "\r\n")] = 0; // Remove end of line

    size_t len = strlen(basePath);
    if (len > 0 && (basePath[len - 1] == '\\' || basePath[len - 1] == '/')){
        basePath[len - 1] = '\0'; // This line remove acidental end bars like C:/Folder'/'
    }

    // Join the path and folder name with a backslash in between
    snprintf(fullPath, sizeof(fullPath), "%s\\%s", basePath, folderName);

    if(CreateDirectoryA(fullPath, NULL)){
        printf("Sucess! Created folder: %s\n", fullPath);
    } else {
        DWORD error = GetLastError();
        if (error == ERROR_ALREADY_EXISTS) {
            printf("Error: The folder %s already exists.\n", fullPath);
        } else if (error == ERROR_PATH_NOT_FOUND) {
            printf("Error: The parent path '%s' does not exist.\n", basePath);
        } else {
            printf("Failed to create directory. Error code: %lu\n", error);
        }
    }

    return 0;
}