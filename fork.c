#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdio.h>

int main() {
	
	pid_t pid;
	int x=0;
	
	pid = fork();
	
	if(pid<0) {
		printf("erreur\n");
	}
	
	else if(pid == 0) {
		/*Le fils*/
		sleep(10);
		printf("je suis le fils\n");
		x = 10;
		printf("j'ai modifie x en %d\n", x);
	}
	
	else {
		/*Le pere*/
		wait(NULL);
		sleep(10);
		printf("je suis le pere\n");
		printf("la valeur de x est:%d\n", x);
	}

	return 0;
}

