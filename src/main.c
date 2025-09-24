#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <limits.h>
#include <dirent.h>

#include "ui.h"
#include "config.h"
#include "dir.h"
#include "parsing.h"

int main(){
    show_banner();

    char *ps1 = assemble_ps1_prompt(NULL, wd);
    

    while(1){
        char *command = NULL;
        printf("%s", ps1);
        getline(&command, &commlen, stdin);
        printf("\n");

        if(!strncmp(command, "\r\n",2)){
            if(DEBUG){
                printf("empty string!\n");
            }
            free(command);
            continue;
        }

        char *org_comm = malloc(strlen(command)+1);
        strncpy(org_comm, command, strlen(command));
        char **arguments = extract_arguments(tokenize_command(command));
        
        if(!strncmp(command, "exit", 4)){
            return 0;
        }
        pid_t childPid = fork(); //* Create a child process
        int stat_loc;
        if(childPid == 0){ // * If we are in a child process
            int is_src = 0;

            if(!strncmp(command, "src", 3)){
                command = arguments[1];
                is_src = 1;
            }
            
            char * present = locate_binary(command);
            if(!present){
                puts("Can't find this binary");
            }else{
                if(is_src){
                    puts(present);
                }else{
                    system(org_comm);
                }
            }

            free(present);
            return 0;
        }else{ // *If we are in a parent process
            pid_t waitForResult = waitpid(childPid, &stat_loc, WUNTRACED);
            printf("Process ID: %d\n", childPid);
            
            free(arguments);
            free(command);
            free(org_comm);
            continue;
        }
    }
    
    return 0;
}