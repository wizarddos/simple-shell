#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>


int is_inside_directory(char *dir_path, char *command){
    DIR *directory = opendir(dir_path);
    struct dirent *entry;

    if(directory == NULL){
        return -1;
    }

    while((entry = readdir(directory)) != NULL){
        if(!strncmp(command, entry->d_name, strlen(command)-1)){
            return 1;
        }
    }

    return 0;
}

char * locate_binary(char * command){
    char *const_path = getenv("PATH"); // * path now stores and address to read-only string inside memory;
    char path[PATH_MAX];
    char *completePath = malloc(PATH_MAX);
        
    strncpy(path, const_path, strlen(const_path));
    
        
    char *token = strtok(path, ":");
    while(token != NULL){
        

        int result = is_inside_directory(token, command);
        if(result == -1){
            perror("Error opening directory");
            return NULL;
        }

        if(result){
            strncpy(completePath, token, PATH_MAX);
            strcat(completePath, "/");
            strncat(completePath, command, PATH_MAX-strlen(completePath));
            return completePath;
            break;
        }
        token = strtok(NULL, ":");
    }

    return NULL;
}