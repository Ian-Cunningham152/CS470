#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Ian_libFC.h"

FileDescriptor fdTable[MAX_OPEN_FILES];

//creates a new file
int fileCreate(const char *filename) {
    FILE *fp = fopen(filename, "w");
    //if failed to open
    if(fp == NULL) {
        printf("Error Could not create file.\n");
        return -1;
    }
    fclose(fp);
    printf("File created successfully.\n");
    return 0;
}

//opens an existing file
int fileOpen(const char *filename) {
    for (int i=0;i<MAX_OPEN_FILES;i++) {
        if(!fdTable[i].inUse) {
            FILE *fp = fopen(filename, "r+");
            //if file doesn't exist
            if(fp == NULL) {
                printf("Error: File does not exist.\n");
                return -1;
            }
            fdTable[i].fp = fp;
            strcpy(fdTable[i].filename, filename);
            fdTable[i].inUse = 1;
            printf("File open successfully. FD = %d\n", i);
            return i;
        }
    }
    //if too many files are open
    printf("Error: too many open files.\n");
    return -1;
}

//write to a file
int fileWrite(int fd, const char *buffer, int size) {
    //if file can't be found
    if(fd < 0 || fd >= MAX_OPEN_FILES || !fdTable[fd].inUse) {
        printf("Error: Invalid file descriptor.\n");
        return -1;
    }

    int written = fwrite(buffer, sizeof(char), size, fdTable[fd].fp);
    fflush(fdTable[fd].fp);

    printf("Wrote %d bytes.\n", written);
    return written;
}

int fileRead(int fd, char *buffer, int size) {
    //if file can't be found
    if(fd < 0 || fd >= MAX_OPEN_FILES || !fdTable[fd].inUse) {
        printf("Error: Invalid file descriptor");
    }

    rewind(fdTable[fd].fp);
    int bytesRead = fread(buffer, sizeof(char), size, fdTable[fd].fp);
    buffer[bytesRead] = '\0';
    printf("Read %d bytes.\n", bytesRead);
    return 0;
}

//close file
int fileClose(int fd) {
    //if file can't be found
    if(fd < 0 || fd >= MAX_OPEN_FILES || !fdTable[fd].inUse) {
        printf("Error: Invalid file descriptor.\n");
        return -1;
    }
    fclose(fdTable[fd].fp);
    fdTable[fd].inUse = 0;
    printf("File closed successfully.\n");
    return 0;
}

//Delete file
int fileDelete(const char *filename) {
    //if successfull
    if(remove(filename) == 0) {
        printf("File deleted successfully.\n");
        return 0;
    }
    //if failed
    else {
        printf("Error: could not delete file.\n");
        return -1;
    }
}