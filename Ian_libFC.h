#ifndef Ian_LIBFS_H
#define Ian_LIBF_S

#define MAX_OPEN_FILES 10
#define MAX_FILENAME 100

typedef struct {
    FILE *fp;
    char filename[MAX_FILENAME];
    int inUse;
}FileDescriptor;

int fileCreate(const char *filename);
int fileOpen(const char *filename);
int fileWrite(int fd, const char *buffer, int size);
int fileRead(int fd, char *buffer, int size);
int fileClose(int fd);
int fileDelete(const char *filename);
#endif