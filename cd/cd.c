// O segundo passo é achar alguma função em que eu possa conversar com o sistema operacional.

#include <stdio.h>
#include <windows.h>

int main()
{
    char directory_path[MAX_PATH], new_directory[MAX_PATH], ch;

    GetCurrentDirectory(MAX_PATH, directory_path);

    printf("The current directory is : %s\n", directory_path);

    printf("Type the desired directory: ");

    if (fgets(new_directory, MAX_PATH, stdin) != NULL){

        printf("New directory: %s", new_directory);
        // bloco que compoem a mudança de diretório com a função do windows.

    } else if (fgets(new_directory, MAX_PATH, stdin) == NULL){ // Verificar se a função do windows do diretório não consegue se encaixar no null, aí pode ser usado para comparação

        printf("Invalid directory.\n");

    }

    new_directory[strcspn(new_directory, "\n")] = '\0';

    return 0;
}