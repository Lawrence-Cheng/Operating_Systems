#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int within_the_circle;
void *runner(void *param);
double get_random_range(double min, double max);
int main(int argc, char *argv[]){
    pthread_t tid;
    pthread_attr_t attr;

    if (argc != 2){
        fprintf(stderr, "Usage: ./pi_mc <number_of_points>\n");
        return 1;
    }
    int total_points = atoi(argv[1]);
    if (total_points <= 0){
        fprintf(stderr, "Usage: ./pi_mc <number_of_points>\n");
        return 1;
    }

    pthread_attr_init(&attr);
    pthread_create(&tid, &attr, runner, argv[1]);
    pthread_join(tid, NULL);
    printf("Main thread: worker thread has finished.\n");
    printf("Total points = %d\n", total_points);
    printf("Points in circle = %d\n", within_the_circle);
    printf("Estimated PI = %f\n", 4 * (double)within_the_circle / total_points);
    pthread_attr_destroy(&attr);
    return 0;
}

void *runner(void *param)
{
    within_the_circle = 0;
    srand((unsigned int)time(NULL));
    int total = atoi(param);
    double rand_x;
    double rand_y;
    for (int i = 0; i < total; i++){
        rand_x = get_random_range(-1, 1);
        rand_y = get_random_range(-1, 1);
        double distance = rand_x * rand_x + rand_y * rand_y;
        if (distance <= 1){
            within_the_circle += 1;
        }
        
    }

    pthread_exit(0);
}

double get_random_range(double min, double max){
    double scale = (double)rand() / (double)RAND_MAX;
    return min + scale * (max - min); 
}
