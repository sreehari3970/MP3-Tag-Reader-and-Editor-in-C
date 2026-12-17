#include "mp3tagreader.h"

extern unsigned char *frame_ids[];
extern unsigned char *frame_labels[];
extern unsigned char *options[];


void edit_tag(FILE *fp, char *key ,char *file_name){
    unsigned int pos=0;
    while(options[pos]!=NULL){
        if(strcmp(options[pos],key)==0)
            break;
        pos++;
    }
    if(pos==6){
        puts("Invalid Option");
        exit(-1);
    }
    unsigned char buff[10];
    unsigned char input_str[100];
    
    unsigned int current_size;
    unsigned int input_size;
    int change_in_size;
    
    fseek(fp,10L,SEEK_SET);
    unsigned int i=0;
    while(i<6){
        fseek(fp,4L,SEEK_CUR);
        fread(buff,1,4,fp);
        big_to_little(buff);
        unsigned int size;
        size=string_to_num(buff);
        if(i==pos){
            current_size=size;
            fseek(fp,0L,SEEK_SET);
            break;
        }
        else{
            fseek(fp,2+size,SEEK_CUR);
        }
        i++;
    }
    printf("Enter the New %s\n",frame_labels[pos]);
    scanf("%[^\n]",input_str);
    input_size=strlen(input_str)+1;
    change_in_size =(int)input_size -(int)current_size;

    FILE *backup = fopen("temp.mp3","w");
    if(backup==NULL){
        puts("Temporary File Creation Failed");
        exit(-1);
    }
    unsigned int ret;
    fread(buff,1,6,fp);
    fwrite(buff,1,6,backup);
    ret = fread(buff,1,4,fp);
    buff[ret]='\0';
    unsigned int tag_size;
    big_to_little(buff);
    tag_size = synchsafe_to_num(buff);
    tag_size=tag_size + change_in_size;
    unsigned char *edit;
    edit = num_to_synchsafe(tag_size);
    little_to_big(edit);
    fwrite(edit,4,1,backup);
    
    unsigned int cur=0;
    while(cur<6){
        fread(buff,4,1,fp);
        fwrite(buff,4,1,backup);
        if(cur==pos){
            unsigned char *new_size=num_to_string(input_size);
            little_to_big(new_size);
            fwrite(new_size,1,4,backup);
            unsigned int old_size;
            ret=fread(buff,1,4,fp);
            buff[ret]='\0';
            big_to_little(buff);
            old_size=string_to_num(buff);
            fread(buff,1,3,fp);
            fwrite(buff,1,3,backup);
            fwrite(input_str,1,input_size-1,backup);
            fseek(fp,old_size-1,SEEK_CUR);
            break;
        }
        else{
            unsigned int size;
            ret=fread(buff,1,4,fp);
            fwrite(buff,1,4,backup);
            buff[ret]='\0';
            big_to_little(buff);
            size=string_to_num(buff);
            unsigned char cur_str[100];
            fread(cur_str,1,size+2,fp);
            fwrite(cur_str,1,size+2,backup);
        }
        cur++;
    }
    int ch;
    while((ch=fgetc(fp))!=EOF){
        fputc(ch,backup);
    }
    fclose(fp);
    fclose(backup);

    FILE *wp=fopen(file_name,"w");
    FILE *rp=fopen("temp.mp3","r");

    while((ch=fgetc(rp))!=EOF){
        fputc(ch,wp);
    }
    fclose(rp);
    fclose(wp);
    remove("temp.mp3");
    printf("-------- EDITING SUCCESSFULL --------\n");
    return;
}