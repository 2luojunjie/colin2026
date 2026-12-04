#include<PROCESS_COPY.h>

int main(int argc, char* argv[]){
	//参数校验：命令+源文件+目标文件+偏移量+块大小
	if(argc != 5){
		printf("参数数量不对");
		return 1;
	}

	const char* srcfile = argv[1];
	const char* destfile = argv[2];
	int offset = atoi(argv[3]);
	int blocksize = atoi(argv[4]);

	//打开两个文件
	int fd_src = open(srcfile, O_RDONLY);
	if (fd_src == -1)
    	{
        	perror("open source file failed");
        	return 1;
    	}
	
	int fd_dest = open(destfile, O_WRONLY | O_CREAT, 0644);
	
	if (fd_dest == -1)
    	{
        	perror("open dest file failed");
        	close(fd_src);  // 错误退出前关闭已打开的fd
        	return 1;
    	}

	
	
	//偏移
	off_t size_src = lseek(fd_src, offset, SEEK_SET);
	off_t size_dest = lseek(fd_dest, offset, SEEK_SET);

	//读写
	char buf[100];
	int len = 0;
	while(blocksize){
		len = read(fd_src, buf, sizeof(buf));
		if(len > 0){
			write(fd_dest, buf, len);
			blocksize = blocksize - len;
		}else if(len == 0){
			break;
		}else{
			printf("read/write fail");
		}
	}

	close(fd_src);
	close(fd_dest);

	
	return 0;
}
