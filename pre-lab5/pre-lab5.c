#include <stdio.h>
#include <stdlib.h>

#define STRING_SIZE 30

/*
    Grocery List ADT
*/
typedef struct {

    char **items; //?
    int maxLength;
    int count;

} GroceryList;

/*
    Returns the number of items on the list.
*/
int GroceryCount(GroceryList list) {
    return list.count;
}

/*
    Initialize a grocery list.

    errorCodes:
    0 - no issues
    1 - failed to malloc
*/
GroceryList GroceryListInit(int maxLength, int *errorCode) {

    //Set basic list values
    GroceryList list;
    list.maxLength = maxLength;
    list.count = 0;

    //Create array of pointers
    char **items;
    items = malloc(sizeof(char*) * maxLength);
    if (!items) {
        *errorCode = 1;
    } else {
        *errorCode = 0;
    }

    //initialize array
    for (int i = 0; i < maxLength; i++) {

        items[i] = NULL;

    }

    list.items = items;
    return list;

}

/*
    Add a new item (string) to the end/tail of the list.

    errorCodes:
    0 - no issues
    1 - failed to malloc
*/
GroceryList GroceryListAppend(GroceryList glist, char *itemName, int *errorCode) {

    //create item string
    char *item = malloc(sizeof(char) * STRING_SIZE);
    if (!item) {
        *errorCode = 1;
    } else {
        *errorCode = 0;
    }
    
    //Copy item name from input
    for (int i = 0; i < STRING_SIZE; i++) {
        item[i] = itemName[i];
    }

    //point item array index to item string
    int count = GroceryCount(glist);
    glist.items[count] = item;

    //increment count
    glist.count++;

    return glist;
}

/*
    Access the Kth item on a list.

    errorCodes:
    0 - no issues
    1 - string does not exist.
*/
char * GroceryListGetItem(GroceryList glist, int k, int *errorCode) {
    
    char *string =  glist.items[k];

    if (!string) {
        *errorCode = 1;
        return "undefined";
    } else {
        *errorCode = 0;
    }

    return string;
}

/*
    Prints the items on the list.
*/
void GroceryListPrint(GroceryList list) {

    for (int i = 0; i < list.count; i++) {

        int ec;
        char *string = GroceryListGetItem(list, i, &ec);

        if (ec == 0) {
            printf("%s\n", string);
        }
    }

}

/*
    Frees memeory allocated for the list.
*/
void GroceryListDelete(GroceryList list) {

    for (int i = 0; i < list.maxLength; i++) {
        free(list.items[i]);
    }

    free(list.items);
}

/*
    Main testing function.
*/
int main() {

    GroceryList list;
    int ec;

    list = GroceryListInit(100, &ec); //empty grocery list that can hold 100 items
    list = GroceryListAppend(list, "Lettuce", &ec); //add Lettuce to the grocery list
    list = GroceryListAppend(list, "Applesauce", &ec);
    list = GroceryListAppend(list, "Tofu", &ec);
    list = GroceryListAppend(list, "Bananas", &ec);
    list = GroceryListAppend(list, "Tea", &ec);

    GroceryListPrint(list);
    GroceryListDelete(list);
    return 0;
}