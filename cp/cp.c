#include <stdio.h>
#include <Windows.h>
#include <direct.h>
#include <stdlib.h>

int main()
{
    FILE *file;
    char directory_path_desired[MAX_PATH], current_directory_path[MAX_PATH]; 
    char source_file[MAX_PATH], dest_file[MAX_PATH];

    file = fopen("test.txt", "a+");
    if(file == NULL){
        printf("Error open file.\n");
        return 1;
    }

    if(fclose(file) != 0){
        printf("Error closing test.txt.\n");
        return 1;
    }

    GetCurrentDirectory(MAX_PATH, current_directory_path);

    printf("The current directory is : %s\n", current_directory_path);

    printf("Type the directory you want to move the file: ");
    fgets(directory_path_desired, MAX_PATH, stdin);

    directory_path_desired[strcspn(directory_path_desired, "\n")] = '\0';

    snprintf(source_file, MAX_PATH, "%s\\test.txt", current_directory_path);
    snprintf(dest_file, MAX_PATH, "%s\\test.txt", directory_path_desired);


// The 3rd parameter defines the behavior if the file already exists at the destination:
// FALSE -> Overwrites the file (just like the default Linux 'cp')
// TRUE  -> Fails and returns an error if the file already exists there    

    if(CopyFile(source_file, dest_file, FALSE)){ // 
        printf("File copied sucessfully.\n");
    } else {
        printf("Error copying file.\n");
    }

    return 0;
}