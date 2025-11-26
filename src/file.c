#include "db.h"
#include <fcntl.h> 
#include <sys/stat.h> 
#include <unistd.h> 
#include <stdio.h> 
#include <stdlib.h>
#include <arpa/inet.h>

/**
 * Different File Operations
 * read and Open file => It returns file descriptor and It directly talk to OS
 * 
 * fread and fwrite => It uses Buffering Mechanism
 * fopen and fclose => It returns FILE Pointer and It uses Buffering Mechanism
 */

/**
 * So The File Permissions Are As Follows :
 * Owner : Read , Write , execute
 * Read - 4   => 100 
 * Write - 2   => 010
 * Execute - 1 => 001
 * so : 4 + 2 + 1 = 7
 * 6 - Read , Write  : User 
 * 4 - Read Only     : Group
 * 1 - Execute Only  : Others
 */

int create_db_file(char *filename){
    int fd  = open(filename , O_RDONLY);
    if(fd != -1){
        printf("Database File Already Exists\n");
        close(fd);
        return fd;
    }

    fd = open(filename , O_CREAT | O_RDWR , 0644);
    if(fd == -1){
        printf("Error While Creating Database File");
        return -1;
    }
    return fd; 
}

int open_db_file(char *filename){
    int fd  = open(filename , O_RDWR);
    if(fd == -1){
        printf("Error While Opening Database File");
        return -1;
    }
    return fd;
}

int create_header(int fd , struct db_file_header **db_header){
    printf("Inside The Creater Header\n");
    struct db_file_header *header = calloc(1 , sizeof(struct db_file_header));
    if(header == NULL){
        printf("Error While Allocating Memory For File Header");
        return -1;
    }
    header->magic = DB_FILE_MAGIC;
    header->filesize = sizeof(struct db_file_header);
    header->version = 0x1;
    header->user_count = 0;

    *db_header = header;

    return 0;
}


int validate_header(int fd , struct db_file_header **db_header){
    if(fd == -1){
        printf("Invalid File Descriptor From Validate Header\n");
        return -1;
    }
    struct db_file_header *header = calloc(1 , sizeof(struct db_file_header));
    if(header == NULL){
        printf("Error While Allocating Memory For File Header\n");
        return -1;
    }

    int read_bytes = read(fd , header , sizeof(struct db_file_header));
    if(read_bytes != sizeof(struct db_file_header)){
        printf("Error While Reading File Header");
        free(header);
        return -1;
    }
    header->version = ntohs(header->version);
    header->filesize = ntohl(header->filesize);
    header->user_count = ntohs(header->user_count);
    header->magic = ntohl(header->magic);

    printf("The Verion For Network To HOST : %d\n" , header->version);
    if(header->version != 1){
        printf("Unsupported Database Version\n");
        free(header);
        return -1;
    }

    if(header->magic != DB_FILE_MAGIC){
        printf("Invalid Database File\n");
        free(header);
        return -1;
    }

    struct stat dbstat = {0};
    fstat(fd , &dbstat);
    if(header->filesize != dbstat.st_size){
        printf("File Size is Not Valid\n");
        free(header);
        return -1;
    }


    *db_header = header;
    return 0;
}

//Putting Back The Header To The Disk
void output_file(int fd , struct db_file_header *db_header, struct user_data *user){
    if(fd == -1){
        printf("Invalid File Descriptor From File Outpu\n");
        return;
    }
    int realcount = db_header->user_count;
    db_header->magic = htonl(db_header->magic);
    db_header->filesize = htonl(sizeof(struct db_file_header) + (realcount * sizeof(struct user_data)));
    db_header->user_count = htons(db_header->user_count);
    db_header->version = htons(db_header->version);

    lseek(fd , 0 , SEEK_SET);
    write(fd , db_header , sizeof(struct db_file_header));

    printf("Writing Users Back To The File For UserDetails\n");
    int i = 0;
    for(i = 0 ; i < realcount ; i++){
        write(fd , &user[i] , sizeof(struct user_data));
    }

    return;

}