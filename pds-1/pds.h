#include <stdio.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1
#define REC_NOT_FOUND 1

#define DB_OPEN 0
#define DB_CLOSED 1

#define MAX 1000

struct Rec_Ndx{
    int key;
    int old_key;
    int loc;
    int is_deleted;
};

struct CoursedbInfo{
    FILE *dbfile;
    FILE *ndxfile;
    int rec_size;
    char dbname[50];
    char ndxname[50];
    int status;
    struct Rec_Ndx ndxarray[MAX];
    int rec_count;
};

extern struct CoursedbInfo cdb_info;

int create_db(char *dbname);

int open_db(char *dname,int rec_size);

int store_db(int key, void *c);

int get_db(void *coutput, int course_num);                // -- 0 - FOUND // -- 1 - NOT FOUND

int update_db(int course_num, void *input);

int delete_db(int key);

int undelete_db(int key);

int close_db();

void db_init();