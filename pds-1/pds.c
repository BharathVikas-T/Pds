#include "pds.h"

struct CoursedbInfo cdb_info;

int create_db(char *dbname){
    char db_file[100], ndx_file[100];
    strcpy(db_file, dbname);
    strcpy(ndx_file, dbname);
    strcat(db_file, ".dat");
    strcat(ndx_file, ".ndx");
    cdb_info.dbfile = fopen(db_file, "wb");
    if(cdb_info.dbfile == NULL){
        return FAILURE;
    }
    fclose(cdb_info.dbfile);
    cdb_info.ndxfile = fopen(ndx_file, "wb");
    if(cdb_info.ndxfile == NULL){
        return FAILURE;
    }
    fclose(cdb_info.ndxfile);
    cdb_info.status = DB_CLOSED;
    return SUCCESS;
}

int open_db(char *dname,int rec_size){
    char db_file[100], ndx_file[100];
    strcpy(db_file, dname);
    strcpy(ndx_file, dname);
    strcat(db_file, ".dat");
    strcat(ndx_file, ".ndx");
    cdb_info.dbfile = fopen(db_file, "rb+");
    if(cdb_info.dbfile == NULL){
        return FAILURE;
    }
    cdb_info.ndxfile = fopen(ndx_file, "rb+");
    if(cdb_info.ndxfile == NULL){
        fclose(cdb_info.dbfile);
        return FAILURE;
    }
    strcpy(cdb_info.dbname, db_file);
    strcpy(cdb_info.ndxname, ndx_file);
    cdb_info.rec_count = 0;
    fseek(cdb_info.ndxfile, 0, SEEK_END);
    int ndx_size = sizeof(struct Rec_Ndx);
    cdb_info.rec_count = ftell(cdb_info.ndxfile) / ndx_size;
    fseek(cdb_info.ndxfile, 0, SEEK_SET);
    for(int i = 0; i < cdb_info.rec_count; i++){
        fread(&cdb_info.ndxarray[i], ndx_size, 1, cdb_info.ndxfile);
    }
    fclose(cdb_info.ndxfile);
    cdb_info.rec_size = rec_size;
    cdb_info.status = DB_OPEN;
    return SUCCESS;
}

int store_db(int key,void *c){
    if(cdb_info.status == DB_CLOSED){
        return FAILURE;
    }
    fseek(cdb_info.dbfile, 0, SEEK_END);
    int loc = ftell(cdb_info.dbfile);
    fwrite(c, cdb_info.rec_size, 1, cdb_info.dbfile);
    struct Rec_Ndx ndx;
    ndx.key = key;
    ndx.loc = loc;
    cdb_info.ndxarray[cdb_info.rec_count] = ndx;
    cdb_info.rec_count++;
    return SUCCESS;
}

int get_db(void *coutput, int course_num){
    if(cdb_info.status == DB_CLOSED){
        return FAILURE;
    }
    for(int i = 0; i < cdb_info.rec_count; i++){
        if(cdb_info.ndxarray[i].key == course_num){
            fseek(cdb_info.dbfile, cdb_info.ndxarray[i].loc, SEEK_SET);
            fread(coutput, cdb_info.rec_size, 1, cdb_info.dbfile);
            return SUCCESS;
        }
    }
    return REC_NOT_FOUND;
}

int update_db(int course_num, void *coutput){
    if(cdb_info.status == DB_CLOSED){
        return FAILURE;
    }
    for(int i = 0; i < cdb_info.rec_count; i++){
        if(cdb_info.ndxarray[i].key == course_num){
            fseek(cdb_info.dbfile, cdb_info.ndxarray[i].loc, SEEK_SET);
            fwrite(coutput, cdb_info.rec_size, 1, cdb_info.dbfile);
            return SUCCESS;
        }
    }
    return REC_NOT_FOUND;
}

int delete_db(int key){
    int found = 0;
    for(int i = 0; i < cdb_info.rec_count; i++){
        if(cdb_info.ndxarray[i].key == key){
            cdb_info.ndxarray[i].old_key = key;
            cdb_info.ndxarray[i].key = -1;
            cdb_info.ndxarray[i].is_deleted = 1;
            found = 1;
            break;
        }
    }
    if(!found){
        return FAILURE;
    }
    return SUCCESS;
}

int undelete_db(int key){
    int found = 0;
    for(int i = 0; i < cdb_info.rec_count; i++){
        if(cdb_info.ndxarray[i].key == -1 && cdb_info.ndxarray[i].old_key == key){
            cdb_info.ndxarray[i].key = key;
            cdb_info.ndxarray[i].is_deleted = 0;
            found = 1;
            break;
        }
    }
    if(!found){
        return FAILURE;
    }
    return SUCCESS;
}

int close_db(){
    if(cdb_info.status == DB_CLOSED){
        return FAILURE;
    }
    cdb_info.ndxfile = fopen(cdb_info.ndxname, "wb");
    if(cdb_info.ndxfile == NULL){
        return FAILURE;
    }
    for(int i = 0; i < cdb_info.rec_count; i++){
        fwrite(&cdb_info.ndxarray[i], sizeof(struct Rec_Ndx), 1, cdb_info.ndxfile);
    }
    fclose(cdb_info.ndxfile);
    fclose(cdb_info.dbfile);
    cdb_info.status = DB_CLOSED;
    return SUCCESS;
}

void db_init(){
    cdb_info.dbfile = NULL;
    cdb_info.ndxfile = NULL;
    cdb_info.rec_count = 0;
    cdb_info.status = DB_CLOSED;
}