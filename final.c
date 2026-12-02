#include <stdio.h>
#include <unistd.h>
#include <semaphore.h>
#include <pthread.h>

#define N 5
#define LEFT (i+N-1)%N
#define RIGHT (i+1)%N
#define THINKING 0
#define HUNGRY 1
#define EATING 2
int state[N];
sem_t mutex;
sem_t s[N];

void test(int i){
    if (state[i] == HUNGRY && state[LEFT] != EATING && state[RIGHT] != EATING){
        state[i] = EATING;
        sem_post(&s[i]);
    }
}

void take_fork(int i){
    sem_wait(&mutex);
    state[i] = HUNGRY;
    test(i);
    sem_post(&mutex);
    sem_wait(&s[i]);
}

void put_fork(int i){
    sem_wait(&mutex);
    state[i] = THINKING;
    test((i+N-1)%N);
    test((i+1)%N);
    sem_post(&mutex);
}

void *philosopher(void *arg){
    int i = *(int *)arg;
    while(1){
        printf("Philosopher %d is Thinking\n", i);
        take_fork(i);
        printf("Philosopher %d is Eating\n", i);
        sleep(1);
        put_fork(i);
    }
    return NULL;
}

int main(){
    pthread_t thread[N];
    int id[N];
    sem_init(&mutex,0,1);
    for(int i=0;i<N;i++){
        state[i] = THINKING;
        sem_init(&s[i],0,0);
    }

    for(int i=0;i<N;i++){
        id[i] = i;
        pthread_create(&thread[i], NULL, philosopher, &id[i]);
    }

    for(int i=0;i<N;i++){
        pthread_join(thread[i], NULL);
    }
    return 0;
}