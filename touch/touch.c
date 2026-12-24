#include <stdio.h>
#include <string.h>

int main (){
    FILE *file;
    char filename[100];

    printf("Type the name of the file: ");
    fgets(filename, 100, stdin);

    filename[strcspn(filename, "\n")] = '\0';

    file = fopen(filename, "w+");
    if(file == NULL){
        printf("Error open file.\n");
    }

    fclose(file);
    if(fclose == NULL){
        printf("Error closing file.\n");
    }

    return 0;
}