#include <stdio.h>
#include <string.h>

int main()
{
    FILE *file;
    char string[100], line[1024];
    const char *filename = "lorem.txt";
    int line_number = 0;
    int found = 0;

    printf("Type the desired string: ");
    if(fgets(string, sizeof(string), stdin) == NULL){
        printf("Error reading input.\n");
        return 1;
    }

// This line is necessary because it removes the \n character from the end; if that character were present, the code would never work, since the program would never find the string.    
    string[strcspn(string, "\n")] = '\0'; 

    if (string[0] == '\0'){
        printf("Empty string is not allowed.\n");
        return 1;
    }

    file = fopen(filename, "r");
    if(file == NULL){
        printf("Error opening %s for reading.\n", filename);
        return 1;
    }

    while(fgets(line, sizeof(line), file) != NULL){
        line_number++;

        if(strstr(line, string) != NULL){
            printf("%d: %s", line_number, line);

            if (line[strlen(line) - 1] != '\n'){
                printf("\n");
            }
            found = 1;
        }
    }

    if (!found){
        printf("No matches found for '%s' in %s", string, filename);
    }
    fclose(file);

    return 0;
}