#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <getopt.h>
#include <unistd.h> 
#include <readline/readline.h>
#include <readline/history.h>
#include "db.h"

void help(){
    printf("Usage: minibash [options]\n");
    printf("Options:\n");
    printf("  -u <username>   Specify the username\n");
    printf("  -p <password>   Specify the password\n");
    printf("  -h              Display this help message\n");
}

int main(int argc , char *argv[]){
    int input;
    char *username = NULL;
    char *password = NULL;
    char *filename = NULL;
    char *input_line;

    int user_database_file_fd = -1;

    struct db_file_header *file_header = NULL;
    struct user_data *user = NULL;

    bool is_new_file = false;
    bool is_help = false;
    bool isTerminalActive = false;

    while ((input = getopt(argc , argv , ":u:p:hc:bo:")) != -1)
    { 
        switch(input){
            case 'u':
                username = optarg;
                break;
            case 'p':
                password = optarg;
                break;
            case 'b':
                isTerminalActive = true;
                break;
            case 'o':
                filename = optarg;
                break;
            case 'c':
                filename = optarg;
                is_new_file = true;
                break;
            case 'h':
                is_help = true;
                break;
            case '?':
                printf("Wrong Flag Try Again");
                break;
            default :
                return -1;
        } 
    }
    
    if(is_help){
        help();
        return 0;
    }

    if(is_new_file){
        user_database_file_fd = create_db_file(filename);
        if(user_database_file_fd == -1){
            printf("Error While Creating Database File");
            return -1;
        }

        int create_header_result = create_header(user_database_file_fd , &file_header);
        if(create_header_result == -1){
            printf("Error While Creating Your File Header");
            return -1;
        }

    }else if(filename != NULL){
        user_database_file_fd = open_db_file(filename);
        if(user_database_file_fd == -1){
            printf("Error While Opening Database File\n");
            return -1;
        }
        printf("The Databasre File Decriptor : %d\n" , user_database_file_fd);
        int validate = validate_header(user_database_file_fd , &file_header);
        if(validate == -1){
            printf("The File Has Been Currupted From Header Validation\n");
            return -1;
        }
    }

    if(filename != NULL){
        printf("The Database File Has Been Opened Successfully\n");
        if(read_user(user_database_file_fd , file_header , &user) == -1){
        printf("Error While Accessing User File");
        return -1;
    }
    }

    if(username && password){
        file_header->user_count++; 
        user = realloc(user , file_header->user_count * sizeof(struct user_data));
        int file = add_user(username , password , file_header , user);
        if(file == -1){
            printf("Error while Creating your Account");
        }
    }

    if(filename != NULL){
        output_file(user_database_file_fd, file_header, user);
         close(user_database_file_fd);
    }
  
    while(isTerminalActive != false){
        input_line = readline("minibash:$>");

        if(input_line[0] != '\0'){
            add_history(input_line);
        }
        if(strcmp(input_line , "exit") == 0){
            printf("Thank You For Using MiniBash");
            free(input_line);
            break;
        }
        system(input_line);
    }

    free(file_header);
    free(user);

    return 0;
    
}