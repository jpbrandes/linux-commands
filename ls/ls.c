#include <stdio.h>
#include <windows.h>

int main()
{
    char directory_path[MAX_PATH], search_content[MAX_PATH];

    GetCurrentDirectory(MAX_PATH, directory_path);

    printf("The current directory is : %s\n", directory_path);

    return 0;
}