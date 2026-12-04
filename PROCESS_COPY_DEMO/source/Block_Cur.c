#include<PROCESS_COPY.h>

//每个进程的任务量计算
int Block_Cur(const char* srcfile, int pronum){
	//计算srcfile文件大小得到filesize
	int fd = open(srcfile, O_RDONLY);
	if(fd == -1){
		printf("文件打开失败");
	}

	off_t filesize = lseek(fd, 0, SEEK_END);
	if(filesize == (off_t)-1){
		printf("lseek failed!");
	}
	lseek(fd, 0, SEEK_SET);
	close(fd);

	//如果能整除
	if(filesize % pronum == 0){
		return filesize / pronum;
	}

	//不能整除
	return filesize/pronum + 1;


}
