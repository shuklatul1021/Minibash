#ifndef USERDATA_H
#define USERDATA_H
//USERDB in hex : 0x555345524442
#define DB_FILE_MAGIC 0x4c4c4144

struct db_file_header
{
    unsigned int magic;
    unsigned int filesize;
    unsigned short version;
    unsigned short user_count;
};


struct user_data
{
    char username[100];
    char password[100];
};

//Creating File For Storing User Input
int create_db_file(char *filename);
int create_header(int fd , struct db_file_header **db_header);
int validate_header(int fd , struct db_file_header **db_header);
void output_file(int fd , struct db_file_header *db_header, struct user_data *user);
int open_db_file(char *filename);

//Adding User To The Database
int add_user(char*username , char * password , struct db_file_header *db_header , struct user_data *new_user);
int read_user(int fd , struct db_file_header *db_header , struct user_data **new_user);

#endif