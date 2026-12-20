#include <stdio.h>
#include <windows.h>
#include <direct.h>
#include <stdlib.h>
#include <errno.h>

int main( int argc, char *argv[] )
{

    char current_directory_path[MAX_PATH];

    GetCurrentDirectory(MAX_PATH, current_directory_path);

    printf("Current directory is -> %s\n", current_directory_path);

    if (_chdir(argv[1]))
    {
        switch (errno)
        {
            case ENOENT:
            printf("Unable to locale directory -> %s\n", argv[1]);
            break;

            case EINVAL:
            printf("Invalid buffer.\n");
            break;

            default:
            printf("Unkown error.\n");
        }
    }

    else 
        system("dir *.exe");

    return 0;
}