#include "rwlock.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <limits.h>

typedef struct rwlock {
    pthread_mutex_t my_mutex;
    pthread_cond_t read_allowed;
    pthread_cond_t write_allowed;
    PRIORITY priority;

    int reading_readers;
    int writing_writers;

    int inline_writers;
    int inline_readers;

    int reads_since_writer;
    int n_wayztop;

} rwlock_t;

rwlock_t *rwlock_new(PRIORITY p, uint32_t n) {
    rwlock_t *rw;

    rw = malloc(sizeof(rwlock_t));

    if (!rw) {
        return NULL;
    }

    pthread_mutex_init(&rw->my_mutex, NULL);
    pthread_cond_init(&rw->read_allowed, NULL);
    pthread_cond_init(&rw->write_allowed, NULL);

    rw->priority = p;

    rw->reading_readers = 0;
    rw->writing_writers = 0;

    rw->inline_readers = 0;
    rw->inline_writers = 0;

    rw->reads_since_writer = 0;
    rw->n_wayztop = n;

    return rw;
}

void rwlock_delete(rwlock_t **rw) {

    if (!rw) {
        return;
    }
    if (!*rw) {
        return;
    }

    pthread_mutex_destroy(&(*rw)->my_mutex);
    pthread_cond_destroy(&(*rw)->read_allowed);
    pthread_cond_destroy(&(*rw)->write_allowed);

    free(*rw);

    *rw = NULL;
}

void reader_lock(rwlock_t *rw) {

    pthread_mutex_lock(&rw->my_mutex);

    while (rw->writing_writers > 0
           || (rw->inline_writers > 0 && rw->reads_since_writer >= rw->n_wayztop)) {

        rw->inline_readers++;
        pthread_cond_wait(&rw->read_allowed, &rw->my_mutex);

        rw->inline_readers--;
    }

    rw->reading_readers++;
    //MOVED INC here //FIXED
    rw->reads_since_writer++;

    pthread_mutex_unlock(&rw->my_mutex);
}

void reader_unlock(rwlock_t *rw) {
    pthread_mutex_lock(&rw->my_mutex);
    rw->reading_readers--;
    rw->reads_since_writer++;

    if (rw->reading_readers == 0) {

        if (rw->inline_writers > 0
            && (rw->reads_since_writer >= rw->n_wayztop || rw->inline_readers == 0)) {
            pthread_cond_signal(&rw->write_allowed);
        } else {
            pthread_cond_broadcast(&rw->read_allowed);
        }
    }

    pthread_mutex_unlock(&rw->my_mutex);
}

void writer_lock(rwlock_t *rw) {
    pthread_mutex_lock(&rw->my_mutex);

    while (rw->reading_readers > 0 || rw->writing_writers > 0
           || (rw->inline_readers > 0 && rw->reads_since_writer < rw->n_wayztop)) {
        rw->inline_writers++;
        pthread_cond_wait(&rw->write_allowed, &rw->my_mutex);
        rw->inline_writers--;
    }

    rw->writing_writers = 1;
    pthread_mutex_unlock(&rw->my_mutex);
}

void writer_unlock(rwlock_t *rw) {
    pthread_mutex_lock(&rw->my_mutex);

    rw->writing_writers = 0;
    rw->reads_since_writer = 0;
    //N readers === 1 writer //

    if (rw->inline_readers > 0) {
        pthread_cond_broadcast(&rw->read_allowed);
    } else if (rw->inline_writers > 0) {
        pthread_cond_signal(&rw->write_allowed);
    }

    pthread_mutex_unlock(&rw->my_mutex);
}
