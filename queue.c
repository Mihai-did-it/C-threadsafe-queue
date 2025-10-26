#include "queue.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

//lecture 14 got the psuedocodes!

struct queue {

    void **void_arr;

    int starter;
    int back;

    int max_size;
    int size;

    pthread_mutex_t q_mutex; // Mutex for protecting the queue
    pthread_cond_t conditional_emp; // Condition variable to wait for the queue to not be empty
    pthread_cond_t conditional_full; // Condition variable to wait for the queue to not be full
};

queue_t *queue_new(int size) {
    queue_t *q;

    q = malloc(sizeof(queue_t));

    if (!q) {

        return NULL;
    }

    q->void_arr = malloc(sizeof(void *) * size);

    if (!q->void_arr) {
        free(q);
        return NULL;
    }

    q->starter = 0;
    q->back = 0;
    q->size = 0;

    q->max_size = size;

    pthread_mutex_init(&q->q_mutex, NULL);
    pthread_cond_init(&q->conditional_emp, NULL);
    pthread_cond_init(&q->conditional_full, NULL);

    return q;
}

void queue_delete(queue_t **q) {
    if (!q) {
        return;
    }
    if (!*q) {
        return;
    }

    pthread_mutex_destroy(&(*q)->q_mutex);
    pthread_cond_destroy(&(*q)->conditional_emp);
    pthread_cond_destroy(&(*q)->conditional_full);
    free((*q)->void_arr);
    free(*q);

    *q = NULL;
}

bool queue_push(queue_t *q, void *elem) {
    if (!q) {
        return false;
    }

    pthread_mutex_lock(&q->q_mutex);

    while (q->size == q->max_size) {
        pthread_cond_wait(&q->conditional_full, &q->q_mutex);
    }

    q->void_arr[q->back] = elem;

    int temp = (q->back + 1) % q->max_size;

    q->back = temp;
    q->size += 1;

    pthread_cond_signal(&q->conditional_emp);
    pthread_mutex_unlock(&q->q_mutex);

    return true;
}

bool queue_pop(queue_t *q, void **elem) {
    if (!q) {
        return false;
    }
    if (!elem) {
        return false;
    }

    pthread_mutex_lock(&q->q_mutex);

    while (q->size == 0) {
        pthread_cond_wait(&q->conditional_emp, &q->q_mutex);
    }

    *elem = q->void_arr[q->starter];
    int temp = (q->starter + 1) % q->max_size;

    q->starter = temp;
    q->size--;

    pthread_cond_signal(&q->conditional_full);
    pthread_mutex_unlock(&q->q_mutex);

    return true;
}
