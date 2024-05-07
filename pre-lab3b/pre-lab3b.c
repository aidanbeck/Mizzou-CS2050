#include <stdio.h>
#include <stdlib.h>

/*  This function returns a double array that can be indexed
    starting at minIndex and ending at maxIndex, i.e., minIndex
    is the index of the first element of the array and maxIndex
    is the index of the last element of the array.
*/
double *createDoubleArray(int minIndex, int maxIndex) {

    //get number of indexes
    int indexes = maxIndex - minIndex;

    //create array of i doubles
    double *array = malloc(sizeof(double) * indexes);
    if (!array) { return NULL; }

    //shift pointer forwards by the minIndex
    array += minIndex;
    return array;
}

/*
    Frees the double array.
*/
void freeDoubleArray(double *array, int minIndex) {

    //shift pointer backwards to the real start of array
    array -= minIndex;
    free(array);
}


/*
    Main testing function.
*/
int main() {
    //Create an array to that will hold the average global rainfall
    //for each year from 1900 to 2000.
    double *rainfall = createDoubleArray(1900, 2000);
    for (int i = 1900; i <= 2000; i++) {
        //fscanf(fp, "%lf", &rainfall[i]);
        rainfall[i] = i; //So I don't have to create a file
    }

    // Print average rainfall for the year 1962
    printf("Avg rainfall in 1962: %lf\n", rainfall[1962]);
    
    // Calculate and print average rainfall during the 1970s
    double sum = 0.0;
    for (int i = 1970; i < 1980; i++) {
        sum += rainfall[i];
    }
    
    printf("Avg rainfall in the 1970s: %lf\n", sum / 10);
    
    freeDoubleArray(rainfall, 1900);
    
    return 0;
}