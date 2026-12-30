#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

int main(void)
{
    char filename[100];

    printf("Type the name of the file: ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        fprintf(stderr, "Error reading filename.\n");
        return 1;
    }

    filename[strcspn(filename, "\r\n")] = '\0';

    if (filename[0] == '\0') {
        fprintf(stderr, "Filename cannot be empty.\n");
        return 1;
    }

    int fd = open(filename, O_WRONLY | O_CREAT, 0644);
    if (fd < 0) {
        perror("Error opening/creating file");
        return 1;
    }

    // Update access and modification timestamps to now (like real touch)
    if (futimens(fd, NULL) != 0) {
        perror("Error updating timestamps");
        close(fd);
        return 1;
    }

    if (close(fd) != 0) {
        perror("Error closing file");
        return 1;
    }

    return 0;
}