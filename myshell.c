#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_LINE 1024
#define MAX_ARGS 100

void parse_input(char *line, char **args,
                 char ** input_file, char **output_file,
                 int *append_mode) {
    
    int i=0;
    int arg_index =0;
    *input_file = NULL;
    *output_file = NULL;
    *append_mode = 0;

    while(line[i]) {
        while (isspace(line[i])) i++;

        if(line[i] == '\0')
            break;

        if(line[i] == '<') {
            i++;
            while(isspace(line[i])) i++;
            *input_file = &line[i];
            while (line[i] && !isspace(line[i])) i++;
            if(line[i]) line[i++] = '\0';
        }
        else if(line[i] == '>') {
            i++;
            if(line[i] == '>') {
                *append_mode = 1;
                i++;
            }
            while(isspace(line[i])) i++;
            *output_file = &line[i];
            while(line[i] && !isspace(line[i])) i++;
            if(line[i]) line[i++] = '\0';

        }
        else if(line[i] == '"') {
            i++;
            args[arg_index++] = &line[i];
            while(line[i] && line[i] != '"') i++;
            if(line[i]) line[i++] = '\0';
        }
        else {
            args[arg_index++] = &line[i];
            while(line[i] && !isspace(line[i]) &&
                  line[i] != '<' && line[i] != '>') i++;
            if(line[i]) line[i++] = '\0';
        }
        args[arg_index] = NULL;
    }



}

int main() {
    char  line[MAX_LINE];
    char *args[MAX_ARGS];
    char *input_file, *output_file;
    int append_mode;

    while(1) {
        printf("myshell> ");
        fflush(stdout);

        if(!fgets(line, sizeof(line), stdin))
            break;

        line[strcspn(line, "\n")] = '\0';

        if(strlen(line) == 0) {
            continue;
        }

        parse_input(line, args, &input_file, &output_file, &append_mode);

        if (args[0] == NULL) {
            continue;
        }

        if(strcmp(args[0], "exit") == 0) {
            break;
        }

        if(strcmp(args[0], "cd") == 0) {
            if(args[1] == NULL) {
                char *home = getenv("HOME");
                if(chdir(home)!= 0)
                    perror("cd");
            }
            else {
                if(chdir(args[1])!= 0) {
                    perror("cd");
                }
            }
            continue;
        }

        pid_t pid = fork();

        if(pid < 0) {
            perror("fork");
        }

        if(pid == 0) {
            if(input_file) {
                int fd = open(input_file, O_RDONLY);
                if(fd < 0) {
                    perror("input file");
                    exit(1);
                }
                dup2(fd, STDIN_FILENO);
                close(fd);
            }
        

        if(output_file) {
            int fd;
            if(append_mode) 
                fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
            else
                fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if(fd < 0) {
                perror("output file");
                exit(1);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        execvp(args[0], args);
        perror("execvp");
        exit(1);
    }
    else{
        waitpid(pid, NULL, 0);
    }
}
    printf("Goodbye!\n");
    return 0;

}