#include "mp3tagreader.h"

void big_to_little(unsigned char *str){
    unsigned char temp;
    for(int i=0;i<2;i++){
        temp=str[i];
        str[i]=str[3-i];
        str[3-i]=temp;
    }
}

void little_to_big(unsigned char *str){
    unsigned char temp;
    for(int i=0;i<2;i++){
        temp=str[i];
        str[i]=str[3-i];
        str[3-i]=temp;
    }
}

int synchsafe_to_num(unsigned char *str){
    unsigned int num=0;
    unsigned int pow=1;
    for(int i=0;i<4;i++){
        for(int j=0;j<7;j++){
            if((str[i]>>j)&1)
                num+=pow;
            pow*=2;
        }
    }
    return num;
}

char *num_to_synchsafe(unsigned int num){
    char *str=calloc(10,1);
    int num_pos=0;
    for(int i=0;i<4;i++){
        for(int j=0;j<7;j++){
            str[i]=(str[i]) | (((num>>num_pos)&1)<<j);
            num_pos++;
        }
    }
    str[4]='\0';
    return str;
} 

int string_to_num(unsigned char *str){
    unsigned int num=0;
    num=str[0] | str[1] << 8 | str[2] << 16 | str[3] << 24 ;
    return num;
}

char *num_to_string(unsigned int num){
    char *str=calloc(10,1);
    str[0]=(num)&0xff;
    str[1]=(num>>8)&0xff;
    str[2]=(num>>16)&0xff;
    str[3]=(num>>24)&0xff;
    str[4]='\0';
    return str;
}
