#include <stdio.h>

int main()
{
    FILE *file;
    char string[100];

    printf("Type the desired string: ");
    if(fgets(string, sizeof(string), stdin) == NULL){
        printf("Error reading input.\n");
        return 1;
    }

    printf("Typed string: %s", string);

    file = fopen("file1.txt", "w");
    if(file == NULL){
        printf("Error opening file1 for writing.\n");
        return 1;
    }

    if(fputs(string, file) == EOF){
        printf("Error writing to file1.\n");
        return 1;
    }


    if(fclose(file) != 0){
        printf("Error closing file1.\n");
        return 1;
    }

    return 0;
}