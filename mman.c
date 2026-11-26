#include<stdio.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/types.h>
#include<sys/mman.h>
#include<fcntl.h>
#include<string.h>
#include<regex.h>


char* map_file(const char* filename,int* psize){


	int fd = open(filename,O_RDONLY);

	int size = lseek(fd,0,SEEK_END);
	*psize = size;

	char* ptr = NULL;
	ptr = mmap(NULL, size, PROT_READ|PROT_WRITE,MAP_PRIVATE,fd,0);
	//映射完毕，可以通过ptr访问文件数据
	close(fd);

	return ptr;

}
int main(void){
	//文件映射
	char* ptr = NULL;
	int  psize;
	ptr = map_file("url.txt", &psize);
	char* copy_ptr = NULL;
	copy_ptr = ptr;

	//正则类型的生成
	regex_t preg;
	char* regex_str = "<a[^>]\\+\\?href=\"\\([^\"]\\+\\?\\)\"[^>]*\\?>\\([^<]\\+\\?\\)</a>";
	//将正则字符串转为regex_t类型
	int err;
	if((err = regcomp(&preg, regex_str,0)) != 0){
		printf("regcomp error\n");
	}

	int nmatch = 3;
	regmatch_t pmatch[nmatch];
	char adress[1024*1024];
	char title[1024*1024];
	while((regexec(&preg, ptr, nmatch, pmatch, 0)) == 0){
		bzero(adress,sizeof(adress));
		bzero(title,sizeof(title));
		snprintf(adress, pmatch[1].rm_eo-pmatch[1].rm_so+1, "%s", ptr + pmatch[1].rm_so);
		snprintf(title, pmatch[2].rm_eo-pmatch[2].rm_so+1, "%s", ptr + pmatch[2].rm_so);
		//ptr指针要偏移
		ptr += pmatch[0].rm_eo;
		printf("%s\n",adress);
		printf("%s\n", title);
	}
	
	munmap(copy_ptr, psize);

	return 0;
}