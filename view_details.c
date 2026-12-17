#include "mp3tagreader.h"

unsigned char *frame_ids[] = {"TIT2",  "TPE1",   "TALB",  "TYER", "TCON",  "COMM"};
unsigned char *frame_labels[] = {"Title", "Artist", "Album", "Year", "Genre", "Comment"};
unsigned char *options[] = {"-t", "-a", "-A", "-y", "-g", "-c"};

 void view_details(FILE *fp){
    
    unsigned char buff[30];
    unsigned int ret;
    
    ret=fread(buff,1,3,fp);
    buff[ret]='\0';
    
    if(strcmp(buff,"ID3")!=0){
        printf("Error in Input File\n");
        exit(-1);
    }
    
    fseek(fp,3L,SEEK_CUR);
    
    ret=fread(buff,1,4,fp);
    buff[ret]='\0';
    
    big_to_little(buff);

    unsigned int tag_size;
    tag_size = synchsafe_to_num(buff);
    
    int pos=0;
    puts("...........................................................................");
    puts("MP3 Tag Reader and Editor for ID3v2");
    puts("...........................................................................");
    while(pos<6){
        
        ret=fread(buff,1,4,fp);
        
        buff[ret]='\0';
        if(strcmp(frame_ids[pos],buff)!=0){
            printf("%s Not Found\n",frame_ids[pos]);
            exit(-1);
        }
        
        ret=fread(buff,1,4,fp);
        buff[ret]='\0';
        
        big_to_little(buff);
        
        unsigned int size;
        size=string_to_num(buff);

        printf("%-15s",frame_labels[pos]);
        printf("     :     ");
        
        unsigned char data[300];
        
        fseek(fp,3L,SEEK_CUR);
        
        ret=fread(data,1,size-1,fp);
        data[ret]='\0';
        
        printf("%s\n",data);
        
        pos++;
    }
    fclose(fp);
 }