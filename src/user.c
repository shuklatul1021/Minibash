
#include "db.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>



int read_user(int fd , struct db_file_header *db_header , struct user_data **new_user){
    if(fd == -1){
        printf("Invalid File Descriptor From User Read\n");
        return -1;
    }
    int count = db_header->user_count;

    struct user_data *user = calloc(1 , sizeof(struct user_data));
    if(user == NULL){
        printf("Error While Allocating Memory For New User");
        return -1;
    }

    read(fd , user , count * sizeof(struct user_data));

    *new_user = user;

    return 0;
}


/**
 * Before Calling and Relloc
 * bdheader->user_count += 1
 * relloc(user , dbheader->user_count * sizeof(struct user_data))
 */
int add_user(char*username , char * password , struct db_file_header *db_header , struct user_data *new_user){
    printf("Inside Add User Function\n");
    printf("Adding User : %s\n" , username);
    strcpy(new_user[db_header->user_count - 1].username , username);
    strcpy(new_user[db_header->user_count - 1].password , password);
    
    return 0;
}