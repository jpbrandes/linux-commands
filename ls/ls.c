#include <stdio.h>
#include <stdlib.h>
#include <direct.h>
#include <windows.h>

int main() {
    // Passing NULL automatically allocates a buffer of the needed size
    char *current_working_directory = _getcwd(NULL, 0);
    
    if (current_working_directory != NULL) {
        printf("Current directory: %s\n", current_working_directory);
        free(current_working_directory); // Must free when buffer is NULL
    } else {
        perror("_getcwd error");
    }

    WIN32_FIND_DATA findData;
    HANDLE hFind= FindFirstFile(".\\*", &findData);

    if(hFind == INVALID_HANDLE_VALUE){
        printf("Failed to open directory.\n");
        return 1;
    }

    do {
        printf("%s\n", findData.cFileName);
    } while (FindNextFile(hFind, &findData) != 0);

    FindClose(hFind);
    
    return 0;
}