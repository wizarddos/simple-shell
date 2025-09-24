#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "config.h"

char *tokenize_command(char *command){
    char *org_command = malloc(256);
    strncpy(org_command, command, 256);
    
    strtok(command, " ");
    if(DEBUG){
        printf("Original: %s\n", org_command);
        printf("Tokenized: %s\n", command);
    }
    return org_command;

}

char **extract_arguments(char *full_input){
    char *arg;
    char **argument_array = malloc(21 * sizeof(char *));
    if (!argument_array) return NULL;

    int count = 0;
    char *token = strtok(full_input, " ");
    while (token != NULL && count < 20) {
        argument_array[count++] = token;
        token = strtok(NULL, " ");
    }
    argument_array[count] = NULL; 
    return argument_array;
}