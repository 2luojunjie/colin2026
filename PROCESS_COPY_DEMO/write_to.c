#include<stdio.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<unistd.h>
#include<fcntl.h>

int main(int argc,char* argv[])
{
	if(argc != 4){
		perror("parameter error!");
		return -1;
	}
	
	int flag;
	if(strcmp(argv[2],">") == 0){
		flag = O_WRONLY|O_TRUNC;
	}else if(strcmp(argv[2],">>") == 0){
		flag = O_WRONLY|O_APPEND;
	}else{
		perror("mode error, only support > or >>");
        	return -1;
        }
	
	int fd_dest = open(argv[3],flag);
	if(fd_dest == -1){
		perror("open destfile error!");
		return -1;
	}
	
	char buf[100];
	int len = sprintf(buf, "%s\n", argv[1]);
	//strcpy(buf, argv[1]);
	//strcat(buf,"\n");
	//int len = strlen(buf);
	write(fd_dest,buf, len);
	
	close(fd_dest);

	return 0;
}
