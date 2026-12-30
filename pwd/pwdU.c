#include <stdio.h>
#include <unistd.h>
#include <limits.h>

int main()
{
    char directory_path[PATH_MAX];

    if (getcwd(directory_path, sizeof(directory_path)) == NULL) {
        perror("getcwd");
        return 1;
    }

    printf("The current directory is : %s\n", directory_path);

    return 0;
}