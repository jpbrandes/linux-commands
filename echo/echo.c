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

    printf("Type the name of the file: ");
    fgets(filename, sizeof(filename), stdin);

    // Within the `filename` variable, I used the `strcspn` function to check for the `\n` character; this character will be replaced with `\0` so as not to interfere with the program.
    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "w");
    if(file == NULL){
        printf("Error opening %s for writing.\n", filename);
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