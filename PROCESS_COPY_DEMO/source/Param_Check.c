#include<PROCESS_COPY.h>


//校验参数
int Param_Check(const char* srcfile, int argc, int pronum){
	//验证srcfile是否真实有效
	if(access(srcfile, F_OK) == -1){
		printf("文件%s不存在", srcfile);
		return -1;
	}
	//验证参数数量不能小于3
	if(argc < 3){
		printf("参数数量小于3");
		return -2;
	}
	//进程数量限制，不能大于100
	if(pronum > 100){
		printf("进程数量大于100");
		return -3;
	}

	return 0;
	
}
