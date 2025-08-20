/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA4
* List.h 
* Header file containing function declarations for List ADT
***/
#ifndef LIST_H_INCLUDED
#define LIST_H_INCLUDED

#include <stdio.h>
#include <stdbool.h>

// Entry type for storing column index and value
typedef struct EntryObj {
    int col;
    double value;
} EntryObj;

typedef EntryObj* Entry;

// Exported type
typedef struct ListObj* List;

// Constructors-Destructors
List newList(void);
void freeList(List* pL);

// Access functions
int length(List L);
int index(List L);
Entry front(List L);
Entry back(List L);
Entry get(List L);
bool List_equals(List A, List B);  // Renamed function

// Manipulation procedures
void clear(List L);
void set(List L, Entry x);
void moveFront(List L);
void moveBack(List L);
void movePrev(List L);
void moveNext(List L);
void prepend(List L, Entry x);
void append(List L, Entry x);
void insertBefore(List L, Entry x);
void insertAfter(List L, Entry x);
void deleteFront(List L);
void deleteBack(List L);
void delete(List L);

// Other operations
void printList(FILE* out, List L);
List copyList(List L);

#endif
