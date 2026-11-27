#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>

void *runner(void *param);
double get_random_range(double min, double max, unsigned int *seed);

pthread_mutex_t mutex;
int within_the_circle = 0;
int total_points = 0;
int main(void){
    pthread_t tid[5];
    pthread_attr_t attr[5];
    pthread_mutex_init(&mutex, NULL);

    for (int i = 0; i < 5; i++){
        pthread_attr_init(&attr[i]);
        pthread_create(&tid[i], &attr[i], runner, NULL);
    }
    for (int i = 0; i < 5; i++){
        pthread_join(tid[i], NULL);
    }
    
    printf("Main thread: worker threads have finished.\n");
    printf("Total generated points : %d\n", total_points);
    printf("Total points in circle : %d\n", within_the_circle);
    printf("Estimated PI           : %f\n", 4 * (double)within_the_circle / total_points);
    for (int i = 0; i < 5; i++){
        pthread_attr_destroy(&attr[i]);
    }
    pthread_mutex_destroy(&mutex);
    return 0;
}

void *runner(void *param)
{
    (void)param; // unused
    unsigned int seed = (unsigned int)time(NULL) ^ (unsigned int)(uintptr_t)pthread_self();
    pthread_t id = pthread_self();
    double rand_x;
    double rand_y;
    int within_the_circle_local = 0;
    for (int i = 0; i < 1000; i++){
        rand_x = get_random_range(-1, 1, &seed);
        rand_y = get_random_range(-1, 1, &seed);
        double distance = rand_x * rand_x + rand_y * rand_y;
        if (distance <= 1){
            within_the_circle_local += 1;
        }
        
    }
    pthread_mutex_lock(&mutex);
    within_the_circle += within_the_circle_local;
    total_points += 1000;
    pthread_mutex_unlock(&mutex);
    printf("Thread ID %p generated points : 1000\n", (void *)id);
    printf("Thread ID %p points in circle : %d\n", (void *)id, within_the_circle_local);
    pthread_exit(0);
}

double get_random_range(double min, double max, unsigned int *seed){
    double scale = (double)rand_r(seed) / (double)RAND_MAX;
    return min + scale * (max - min); 
}
