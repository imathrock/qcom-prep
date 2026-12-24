#include<stdio.h>
#include<pthread.h>
#include<string.h>
#include<stdlib.h>
#include<unistd.h>
#include<time.h>
#include<stdbool.h>

#define NUM_THREADS 8

pthread_mutex_t mutexQ = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condQ = PTHREAD_COND_INITIALIZER;

bool exitt = false;

typedef struct task{
    int a, b;
} task;

task taskQ[256];
int taskcount = 0;

void executeTask(task* task){
    usleep(100000);
    int result = task->a + task->b;
    printf("The sum is %d\n",result);
}

void* startThread(void* args){
    while(1){
        pthread_mutex_lock(&mutexQ);
        while (taskcount == 0 && !exitt){
            pthread_cond_wait(&condQ,&mutexQ);
        }
        if(taskcount == 0 && exitt){
            pthread_mutex_unlock(&mutexQ);
            break;
        }
        task tk = taskQ[0];
        for(size_t i = 0; i < taskcount-1; i++){
            taskQ[i] = taskQ[i+1];
        }
        taskcount--;
        pthread_mutex_unlock(&mutexQ);
        executeTask(&tk);
    }
}

void submitTask(task task){
    pthread_mutex_lock(&mutexQ);
    taskQ[taskcount++] = task; 
    pthread_mutex_unlock(&mutexQ);
    pthread_cond_signal(&condQ);
}

int main(int argc, char* argv[]){
     
    pthread_t threads[NUM_THREADS];
    for (size_t i = 0; i < NUM_THREADS; i++){
        if(pthread_create(&threads[i],NULL,&startThread,NULL)!=0){
            printf("thread creation fail\n");
        }
    }

    srand(time(NULL));
    for (size_t i = 0; i < 256; i++){
        task t ={ .a = rand()%100, .b = rand()%100, };
        submitTask(t);
    }
    
    pthread_mutex_lock(&mutexQ);
    exitt = true;
    pthread_mutex_unlock(&mutexQ);
    pthread_cond_broadcast(&condQ);


    for (size_t i = 0; i < NUM_THREADS; i++){
        pthread_join(threads[i],NULL);
    }

    pthread_mutex_destroy(&mutexQ);
    pthread_cond_destroy(&condQ);
    printf("Function finished\n");
    return 0;
    
}