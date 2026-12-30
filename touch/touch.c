#include <stdio.h>
#include <string.h>
#include <windows.h>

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

    HANDLE hFile = CreateFileA(
        filename,
        FILE_WRITE_ATTRIBUTES,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL,
        OPEN_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        fprintf(stderr, "Error opening/creating file. Error code: %lu\n", GetLastError());
        return 1;
    }

    FILETIME ft;
    GetSystemTimeAsFileTime(&ft);

    // Update last access and last write times (like real touch)
    if (!SetFileTime(hFile, NULL, &ft, &ft)) {
        fprintf(stderr, "Error updating timestamps. Error code: %lu\n", GetLastError());
        CloseHandle(hFile);
        return 1;
    }

    if (!CloseHandle(hFile)) {
        fprintf(stderr, "Error closing file. Error code: %lu\n", GetLastError());
        return 1;
    }

    return 0;
}