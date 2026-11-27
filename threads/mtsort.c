#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

int *array_to_be_merged;
int *merged_array;
typedef struct{
    int start;
    int end;
    int index;
} Start_End_Index;

typedef struct{
    int start_first;
    int end_first;
    int start_second;
    int end_second;
} Two_Starts_and_Two_Ends;
void *Sort_Subarray(void *param);
void *Merge_Subarrays(void *param);

int main(int argc, char *argv[]){
    pthread_t tids[3];
    pthread_attr_t attr;

    if (argc < 2){
        fprintf(stderr, "Usage: %s <int> [<int> ...]\n", argv[0]);
        return 1;
    }

    int element_cnt = argc - 1;
    array_to_be_merged = (int *)malloc(element_cnt * sizeof(int));
    merged_array = (int *)malloc(element_cnt * sizeof(int));
    for (int i = 0; i < element_cnt; i++){
        array_to_be_merged[i] = atoi(argv[i+1]);
    }
    
    Start_End_Index *start_end_for_the_first_thread = (Start_End_Index *) malloc(sizeof(Start_End_Index));
    start_end_for_the_first_thread->start = 0;
    start_end_for_the_first_thread->end = element_cnt / 2 - 1;
    start_end_for_the_first_thread->index = 0;
    Start_End_Index *start_end_for_the_second_thread = (Start_End_Index *) malloc(sizeof(Start_End_Index));
    start_end_for_the_second_thread->start = element_cnt / 2;
    start_end_for_the_second_thread->end = element_cnt - 1;
    start_end_for_the_second_thread->index = 1;

    printf("Original array: ");
    for (int i = 0; i < element_cnt; i++){
        printf("%d ", array_to_be_merged[i]);
        if (i == element_cnt - 1){
            printf("\n");
        }
    }
    printf("Parent thread: creating sorting threads...\n");
    pthread_attr_init(&attr);
    pthread_create(&tids[0], &attr, Sort_Subarray, start_end_for_the_first_thread);
    pthread_create(&tids[1], &attr, Sort_Subarray, start_end_for_the_second_thread);
    printf("Parent thread: waiting for sorting threads to finish...\n");
    pthread_join(tids[0], NULL);
    pthread_join(tids[1], NULL);

    Two_Starts_and_Two_Ends *starts_ends_for_the_merge_thread = (Two_Starts_and_Two_Ends *) malloc(sizeof(Two_Starts_and_Two_Ends));
    starts_ends_for_the_merge_thread->start_first = start_end_for_the_first_thread->start;
    starts_ends_for_the_merge_thread->end_first = start_end_for_the_first_thread->end;
    starts_ends_for_the_merge_thread->start_second = start_end_for_the_second_thread->start;    
    starts_ends_for_the_merge_thread->end_second = start_end_for_the_second_thread->end;    
    printf("\n");
    printf("Parent thread: creating merging thread...\n");
    pthread_create(&tids[2], &attr, Merge_Subarrays, starts_ends_for_the_merge_thread);
    pthread_join(tids[2], NULL);
    printf("\n");
    printf("Parent thread: all threads have finished.\n");
    printf("Sorted array:");
    for (int i = 0; i < element_cnt; i++){
        printf(" %d", merged_array[i]);
    }
    printf("\n");
    free(array_to_be_merged);
    array_to_be_merged = NULL;
    free(merged_array);
    merged_array = NULL;
    free(starts_ends_for_the_merge_thread);
    starts_ends_for_the_merge_thread = NULL;
    free(start_end_for_the_first_thread);
    start_end_for_the_first_thread = NULL;
    free(start_end_for_the_second_thread);
    start_end_for_the_second_thread = NULL;
    pthread_attr_destroy(&attr);
    return 0;

}
void *Sort_Subarray(void *param)
{
    Start_End_Index *data = (Start_End_Index *)param;
    printf("Sorting thread %d: sorting sublist ", data->index);
    printf("[");
    for (int i = data->start; i <= data->end; i++){
        printf("%d",array_to_be_merged[i]);
        if (i != data->end){
            printf(", ");
        }
    }
    printf("]\n");
    for (int i = data->start; i <= data->end; i++){
        for (int j = i; j > data->start; j--){
            if (array_to_be_merged[j] < array_to_be_merged[j-1]){
                int temp = array_to_be_merged[j];
                array_to_be_merged[j] = array_to_be_merged[j-1];
                array_to_be_merged[j-1] = temp;
            }
        }
    }
    
    printf("Sorting thread %d: finished.\n", data->index);
    pthread_exit(0);
}

void *Merge_Subarrays(void *param)
{
    printf("Merging thread: merging two sorted sublists...\n");
    Two_Starts_and_Two_Ends *data = (Two_Starts_and_Two_Ends *)param;
    int left = data->start_first;
    int right = data->start_second;
    int i = 0;
    while (left <= data->end_first && right <= data->end_second){
        if (array_to_be_merged[left] <= array_to_be_merged[right]){
            merged_array[i] = array_to_be_merged[left]; 
            left += 1;
        }
        else{
            merged_array[i] = array_to_be_merged[right];
            right += 1;
        }
        i += 1;
    }
    while (left <= data->end_first) {merged_array[i++] = array_to_be_merged[left++];}

    while (right <= data->end_second) {merged_array[i++] = array_to_be_merged[right++];}
    printf("Merging thread: finished.\n");
    pthread_exit(0);
}
