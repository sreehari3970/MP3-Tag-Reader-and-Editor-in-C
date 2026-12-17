#include "mp3tagreader.h"

void print_help(){
	printf("\n..........HELP MENU..........\n");
	printf("usage: mp3tag -[tTaAycg] \"value\" file1 mp3tag -v\n"
       "\n"
       "-t Modifies a Title tag\n"
       "-a Modifies an Artist tag\n"
       "-A Modifies an Album tag\n"
       "-y Modifies a Year tag\n"
       "-c Modifies a Comment tag\n"
       "-g Modifies a Genre tag\n"
       "-h Displays this help info\n"
       "-v Viewing Tags info\n\n");
}