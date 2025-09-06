#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
using namespace std;

sem_t mutexLock, wrt;
int readcount = 0, data = 0;

void* reader(void* arg) {
    int id = *(int*)arg;
    sem_wait(&mutexLock);
    readcount++;
    if (readcount == 1) sem_wait(&wrt);
    sem_post(&mutexLock);

    cout << "Reader " << id << " reads data = " << data << endl;
    sleep(1);

    sem_wait(&mutexLock);
    readcount--;
    if (readcount == 0) sem_post(&wrt);
    sem_post(&mutexLock);
    return NULL;
}

void* writer(void* arg) {
    int id = *(int*)arg;
    sem_wait(&wrt);
    data++;
    cout << "Writer " << id << " writes data = " << data << endl;
    sleep(1);
    sem_post(&wrt);
    return NULL;
}

int main() {
    pthread_t r[5], w[3];
    int rid[5] = {1,2,3,4,5}, wid[3] = {1,2,3};
    sem_init(&mutexLock, 0, 1);
    sem_init(&wrt, 0, 1);

    for (int i = 0; i < 5; i++) pthread_create(&r[i], NULL, reader, &rid[i]);
    for (int i = 0; i < 3; i++) pthread_create(&w[i], NULL, writer, &wid[i]);

    for (int i = 0; i < 5; i++) pthread_join(r[i], NULL);
    for (int i = 0; i < 3; i++) pthread_join(w[i], NULL);

    sem_destroy(&mutexLock);
    sem_destroy(&wrt);
    return 0;
}
