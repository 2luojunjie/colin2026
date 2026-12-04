#include<PROCESS_COPY.h>


//循环非阻塞回收子进程
int Process_Wait(void){
	pid_t zpid;
	int cnt=0;
	while(1){
		zpid = waitpid(-1,NULL,WNOHANG);
		if(zpid > 0){
			cnt++;
			printf("成功回收一个子进程\n");
		}else if(zpid == 0){
			usleep(10*1000);
			continue;
		}else {
			break;
		}
	}
	return cnt;

}
