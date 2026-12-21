#include <stdio.h>
#include <Windows.h>
#include <direct.h>
#include <stdlib.h>

int main()
{
    FILE *file;
    char directory_path_desired[MAX_PATH], current_directory_path[MAX_PATH];

    file = fopen("test.txt", "a+");
    if(file == NULL){
        printf("Error open file.\n");
        return 1;
    }

    if(fclose(file) != 0){
        printf("Error closing test.txt.\n", file);
        return 1;
    }

    GetCurrentDirectory(MAX_PATH, current_directory_path);

    printf("The current directory is : %s\n", current_directory_path);

    // Just need a function to move that file, to another directory.

    return 0;
}