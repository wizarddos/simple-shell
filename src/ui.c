#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <limits.h>
#include <stdlib.h>

#ifndef __USE_POSIX
#define __USE_POSIX
#endif

#include "ui.h"
#include "config.h"

void show_banner(){

    time_t now = time(NULL);
    struct tm *ptr_time = localtime(&now);

    printf("WizShell started..\n");
    printf("Process ID: %d           ", getpid());
    printf("Current time: %d:%d\n", ptr_time->tm_hour, ptr_time->tm_min);
}

char * assemble_ps1_prompt(char * user, char *working_dir){
    char *username = !user ? getlogin() : user;
    char hostname[HOST_NAME_MAX+1];

    gethostname(&hostname, HOST_NAME_MAX+1);

    char *ps1 = malloc(sizeof(username) + sizeof(hostname) + sizeof(working_dir) + 6);
    strncpy(ps1, username, strlen(username)+1);
    strcat(ps1, "@");
    strcat(ps1, hostname);
    strcat(ps1, ": ");
    strcat(ps1, working_dir);
    strcat(ps1, username);
    strcat(ps1, " $ ");

    return ps1;
}
