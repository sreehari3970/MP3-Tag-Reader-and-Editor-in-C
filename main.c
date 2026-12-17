#include "mp3tagreader.h"

int main(int argc,char *argv[]){
    if(argc!=2 && argc!=3){
        puts("Error : Invalid Number of Arguments");
        return 1;
    }
    if(strcmp(argv[1],"-h")==0){
        print_help();
        return 0;
    }
    if(strncmp(argv[2]+(strlen(argv[2])-4),".mp3",4)!=0){
        puts("Pass .mp3 Files\n");
        return 1;
    }
    FILE *fp=fopen(argv[2],"r");
    if(fp==NULL){
        perror("");
        return -1;
    }
    if(strcmp(argv[1],"-v")==0){
        view_details(fp);
        return 0;
    }
    else{
        edit_tag(fp,argv[1],argv[2]);
    }
    return 0;
}
