#include <stdio.h>
#include <stdlib.h>

void* input(int* index);

int main(void){
    void ** arr = malloc(128 * sizeof(void *));
    int * indexes = malloc(128 * sizeof(int));
    if(arr == NULL){
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }
    int len = 0;
    int size = 128;
    int ans;
    while(1){
        printf("Want to enter an input? press 0 for yes and 1 for no: ");
        scanf(" %d", &ans);
        getchar();
        if(ans == 1){
            break;
        }
        if(len == size){
            size++;
            void ** temp = realloc(arr, size*sizeof(void*));
            int * temp2 = realloc(indexes, size*sizeof(int));
            if(temp == NULL || temp2 == NULL){
                fprintf(stderr, "memory reallocation failed\n");
                return 1;
            }
            arr = temp;
            indexes = temp2;
        }
        *(arr + len) = input(indexes + len);
        if(*(arr + len) == NULL){
            fprintf(stderr, "Error occured\n");
            return 1;
        }
        len++;
    }
    for(int i = 0; i < len; i++){
        switch((*indexes + i)){
            case 0:
                printf("Index %i -> %li\n", i, strtol(*(arr + i), NULL, 10));
                break;
            case 1:
                printf("Index %i -> %c\n", i, *((char*)(*(arr + i))));
                break;
            case 2:
                printf("Index %i -> %s\n", i, (char*)(*(arr + i)));
                break;
        }
        free(*(arr + i));
    }
    free(arr);
    free(indexes);
    return 0;
}

void* input(int* index){
    char* in = malloc(sizeof(char));
    char c;
    int length = 0;
    int size_allocated = 1;
    while((c = fgetc(stdin)) != '\n' && c != EOF){
        if(length == size_allocated){
            size_allocated++;
            char* temp = realloc(in, size_allocated*sizeof(char));
            if(temp == NULL){
                fprintf(stderr, "memory reallocation failed\n");
                return NULL;
            }
            in = temp;
        }
        *(in + length) = c;
        length++;
    }
    if(length == 0){
        fprintf(stderr, "No input provided\n");
        return NULL;
    }
    *(in + length) = '\0';
    char* endptr;
    strtol(in, &endptr, 10);
    if(*endptr == '\0'){
        *index = 0;
        return ((void*)in);
    }
    else{
        if(length == 1)
        {
            *index = 1;
            return((void*)in);
        }
        else{
            *index = 2;
            return((void*)in);
        }
    }
}