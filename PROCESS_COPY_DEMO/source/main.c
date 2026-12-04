#include<PROCESS_COPY.h>


int main(int argc, char* argv[]){

	//1. 参数校验
	const char* srcfile = argv[1];
	const char* destfile = argv[2];
	int pronum;
	if(argc < 4) {
		//pronum可以缺省，默认值是3
		pronum = 3;
	}else if(argc == 4){
		pronum = atoi(argv[3]);
	}
	
	printf("参数校验.....\n");
	int parm_flag = Param_Check(srcfile, argc, pronum);
	if(parm_flag == 0){
		//2. 任务量计算
		printf("任务量计算......\n");
		int blocksize = Block_Cur(srcfile, pronum);

		//3. 进程创建
		printf("进程创建.....\n");
		Process_Create(srcfile, destfile, pronum, blocksize);

		//4. 进程回收
		printf("进程回收.....\n");
		Process_Wait();
	}

	return 0;
}
