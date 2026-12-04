#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<fcntl.h>
#include<sys/wait.h>
#include<errno.h>

//参数校验
int Param_Check(const char* srcfile, int argc, int pronum);

//任务量计算
int Block_Cur(const char * srcfile, int pronum);


//进程创建、任务分布
int Process_Create(const char* srcfile, const char* destfile, int pronum, int blocksize);

//非阻塞回收子进程
int Process_Wait(void);

