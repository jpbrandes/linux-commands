// I have to open existing file and compare with the input string

#include <stdio.h>
#include <string.h>

int main()
{
    FILE *file;
    char string[100], filename[100];

    printf("Type the desired string: ");
    if(fgets(string, sizeof(string), stdin) == NULL){
        printf("Error reading input.\n");
        return 1;
    }

    file = fopen("lorem.txt", "r");
    if(file == NULL){
        printf("Error opening %s for reading.\n", filename);
        return 1;
    }

    if(fputs(string, file) == EOF){
        printf("Error writing to %s.\n", filename);
        return 1;
    }


    if(fclose(file) != 0){
        printf("Error closing %s.\n", filename);
        return 1;
    }

    return 0;
}