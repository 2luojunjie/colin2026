#include<PROCESS_COPY.h>

int Process_Create(const char* srcfile, const char* destfile, int pronum, int blocksize){
	//根据pronum创建多个子进程
	int i;
	pid_t pid;
	for(i = 0; i < pronum; i++){
		pid = fork();
		if(pid == 0){
			break;
		}
	}
	if(pid > 0){

	}else if(pid == 0){
		//子进程
		//每个子进程执行execl重载拷贝程序
		int offset = i * blocksize;
		//将int转为char*
		char str_offset[10];
		char str_blocksize[10];
		sprintf(str_offset,"%d", offset);
		sprintf(str_blocksize,"%d", blocksize);
		execl("/home/colin/ljj/linux-high/PROCESS_COPY_DEMO/mod/Copy","Copy",srcfile, destfile, str_offset, str_blocksize,NULL);

	}

}
