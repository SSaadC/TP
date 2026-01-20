#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/shm.h>

#include <unistd.h>
#include <sys/types.h>

#include <sys/mman.h>
#include <sys/stat.h>        /* For mode constants */
#include <fcntl.h>           /* For O_* constants */



int main()
{
	printf("Main\n");
	/*  the  size  (in  bytes)  of  shared  memory  object  */
	const int SIZE = 4096;
	/*  name  of  the  shared  memory  object  */
	const char *name = "OS";
	/*  strings  written  to  shared  memory  */
	const char *message_0 = "INE1";
	const char *message_1 = " SUD";
	/*  shared  memory  file  descriptor  */
	int fd;
	/*  pointer  to  shared  memory  obect  */
	char *ptr;
	printf("Starting\n");
	/*  create  the  shared  memory  object  */
	fd = shm_open(name, O_CREAT | O_RDWR, 0666);
	printf("shared memory opened, fd:= %d\n", fd);
	/*  configure  the  size  of  the  shared  memory  object  */
	ftruncate(fd, SIZE);
	printf("Shared memory truncated\n");	
	/*  memory  map  the  shared  memory  object  */
	ptr = (char *) mmap(0, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	printf("shared memory mmaped, ptr:= %x\n", ptr);	
	/*  write  to  the  shared  memory  object  */
	sprintf(ptr,"%s",message_0);
	ptr += strlen(message_0);
	sprintf(ptr,"%s",message_1);
	ptr += strlen(message_1);
	sleep(30);
	printf("Done\n");
	return  0;
}
