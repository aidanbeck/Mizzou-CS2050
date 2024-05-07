#include <stdio.h>
#include <stdlib.h>

/*
    Creates an array of integers from a file.
    The first integer represents the number of integers.
    Calculates the mean of the array.
    Hides a float before the beginning of the array to store mean.
*/
int *createIntArray(FILE *fptr) { //what is the second value?

    //retrieve size from list header
    int size;
    fscanf(fptr, "%d", &size);

    //create array with proper memory
    float *array = malloc(size * sizeof(int) + sizeof(float));
    if (!array) { return NULL; }
    
    //increment array pointer (create hidden float)
    array++;

    //Cast into int array
    int *intArray = (int *)(array);

    float sum = 0;

    for (int i = 0; i < size; i++) {
        fscanf(fptr, "%d", &intArray[i]);
        sum += intArray[i];
    }
    
    float mean = sum / size;
    array[-1] = mean;
    return intArray;

}

/*
    Returns the average of integers in an array created by createIntArray.
    Does not calculate Mean. It simply returns the float stored at index -1.
*/
float getArrayMean(int *array) {

    float *floatArray = (float *) array;
    return floatArray[-1];
}

/*
    Free an array created by createIntArray.

*/
void freeIntArray(void *array) {

    //Cast int array to float array and deecrement by 1 float.
    float *floatArray = (float *) array;
    floatArray--;

    free(floatArray);
}

/*
    Main testing function.
*/
int main() {

    FILE* list = fopen("integers.txt", "r");

    int *array = createIntArray(list);

    float mean = getArrayMean(array);

    printf("Mean: %f\n", mean);

    freeIntArray(array);

    return 0;
}