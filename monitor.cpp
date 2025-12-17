#include <iostream>
#include <pthread.h>
#include <unistd.h>


pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;


bool ready = false;

void* producer(void*) {
    while (true) {
        sleep(1);

        pthread_mutex_lock(&lock);

        while (ready) {
            pthread_cond_wait(&cond, &lock);
        }

        ready = true;
        std::cout << "Поставщик: отправка события" << std::endl;

        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
    return nullptr;
}

void* consumer(void*) {
    while (true) {
        pthread_mutex_lock(&lock);

        while (!ready) {
            pthread_cond_wait(&cond, &lock);
        }

        ready = false;
        std::cout << "Потребитель: событие принято" << std::endl;

        pthread_cond_signal(&cond);
        pthread_mutex_unlock(&lock);
    }
    return nullptr;
}

int main() {
    pthread_t producerThread;
    pthread_t consumerThread;

    pthread_create(&producerThread, nullptr, producer, nullptr);
    pthread_create(&consumerThread, nullptr, consumer, nullptr);


    pthread_join(producerThread, nullptr);
    pthread_join(consumerThread, nullptr);

    return 0;
}
