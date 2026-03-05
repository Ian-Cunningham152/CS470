#include <stdio.h>
#include <string.h>
#include "Ian_libFC.h"

#define BUFFER_SIZE 1024

int main() {
    //initalizing variables
    int choice;
    int fd = -1;
    char filename[] = "Ian_Introduction.txt";
    char buffer[BUFFER_SIZE];

    //this is the first 4 sentences of darth plagueis
    char introduction[] = "A tremor took hold of the planet. Sprung from death\n"
        "it unleashed itself in a powerful wave, at once burrowing\n"
        "deep into the world's core and radiating through its saccharine\n"
        "atmosphhere to shake the stars themselves.\n\n"
        "At the quake's epicenter stood Sidious, one elegant hand vised on the\n"
        "burnished sill of an expansive translucency, a vessel filled suddenly\n"
        "to burting, the Force so strong within him that he feared he might\n"
        "dissapear into it, never to return. But the moment didn't constitute\n"
        "an ending so much as a true beginning, long overdue; it was less a\n"
        "transformation than an intensification - a gravitic shift.";


    //while loop for inputs
    while(1) {
        //prints the options
        printf("\n==== Ian's File System ----\n");
        printf("1. Create File\n");
        printf("2. Open File\n");
        printf("3. Write Introduction\n");
        printf("4. Read File\n");
        printf("5. Close File\n");
        printf("6. Delete File\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                fileCreate(filename);
                break;
            case 2:
                fd = fileOpen(filename);
                break;
            case 3:
                if(fd >= 0)
                    fileWrite(fd, introduction, strlen(introduction));
                else
                    printf("Open the file first\n");
                break;
            case 4:
                if(fd >= 0) {
                    fileRead(fd, buffer, BUFFER_SIZE -1);
                    printf("\n--- File Content ---\n%s\n", buffer);
                } else {
                    printf("Open the file first\n");
                }
                break;
            case 5:
                if(fd >= 0) {
                    fileClose(fd);
                    fd = -1;
                } else {
                    printf("No file is open.\n");
                }
            case 6:
                fileDelete(filename);
                break;
            case 7:
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}