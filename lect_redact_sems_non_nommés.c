#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define NBR_LECTEURS	5
#define NBR_REDACTEURS	5


pthread_t lecteurs_thread[NBR_LECTEURS];
pthread_t redacteurs_thread[NBR_REDACTEURS]; 
sem_t rw_mutex;
sem_t mutex;
int lecteurs_count=0;

void * redacteur(void * arg)
{
	while (1)
	{
		sleep(rand()%5);
		sem_wait(&rw_mutex);
		printf("Redaction (SC) ... \n");
		sleep(rand()%5);
		printf("Fin redaction (SC) ... \n");
		sem_post(&rw_mutex);

	}
}

void * lecteur(void * arg)
{
	while (1)
	{
		sleep(rand()%5);
		sem_wait(&mutex);
		lecteurs_count++;
		if(lecteurs_count==1)
			sem_wait(&rw_mutex);
		sem_post(&mutex);
		/*SC*/
		sleep(rand()%5);
		printf("Lecture ... SC... \n");
		sem_wait(&mutex);
		lecteurs_count--;
		if(lecteurs_count==0)
			sem_post(&rw_mutex);
		sem_post(&mutex);
	}

}

void main()
{
	int i;
	srand(time(NULL));
	lecteurs_count=0;

	sem_init(&rw_mutex, 0, 1);
	sem_init(&mutex, 0, 1);
	for(i=0; i<NBR_REDACTEURS; i++)
		pthread_create(&redacteurs_thread[i], NULL, &redacteur, NULL);
	for(i=0; i<NBR_LECTEURS; i++)
		pthread_create(&lecteurs_thread[i], NULL, &lecteur, NULL);

	pthread_exit(NULL);

}
