/***
* Michelle Schemkes 
* mschemke 
* 2024 Fall CSE101 PA4 
* List.c 
* Function implementations for List ADT
***/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "List.h"

typedef struct NodeObj {
    Entry data;
    struct NodeObj* next;
    struct NodeObj* prev;
} NodeObj;

typedef NodeObj* Node;

struct ListObj {
    Node front;
    Node back;
    Node cursor;
    int length;
    int index;
};

// Constructors-Destructors

List newList(void) {
    List L = malloc(sizeof(struct ListObj));
    L->front = L->back = L->cursor = NULL;
    L->length = 0;
    L->index = -1;
    return L;
}

void freeList(List* pL) {
    if (pL != NULL && *pL != NULL) {
        clear(*pL);
        free(*pL);
        *pL = NULL;
    }
}

// Access functions

int length(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling length() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    return L->length;
}

int index(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling index() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->cursor == NULL) {
        return -1;
    }
    return L->index;
}

Entry front(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling front() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0) {
        fprintf(stderr, "List Error: calling front() on empty List\n");
        exit(EXIT_FAILURE);
    }
    return L->front->data;
}

Entry back(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling back() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0) {
        fprintf(stderr, "List Error: calling back() on empty List\n");
        exit(EXIT_FAILURE);
    }
    return L->back->data;
}

Entry get(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling get() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0 || L->cursor == NULL) {
        fprintf(stderr, "List Error: calling get() on empty List or undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    return L->cursor->data;
}

bool List_equals(List A, List B) {
    if (A == NULL || B == NULL) {
        fprintf(stderr, "List Error: calling List_equals() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->length != B->length) {
        return false;
    }
    Node N = A->front;
    Node M = B->front;
    while (N != NULL && M != NULL) {
        Entry eN = N->data;
        Entry eM = M->data;
        if (eN->col != eM->col || eN->value != eM->value) {
            return false;
        }
        N = N->next;
        M = M->next;
    }
    return true;
}

// Manipulation procedures

void clear(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling clear() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    while (L->length > 0) {
        deleteFront(L);
    }
    L->cursor = NULL;
    L->index = -1;
}

void set(List L, Entry x) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling set() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0 || L->cursor == NULL) {
        fprintf(stderr, "List Error: calling set() on empty List or undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    L->cursor->data = x;
}

void moveFront(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling moveFront() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length > 0) {
        L->cursor = L->front;
        L->index = 0;
    }
}

void moveBack(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling moveBack() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length > 0) {
        L->cursor = L->back;
        L->index = L->length -1;
    }
}

void movePrev(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling movePrev() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->cursor != NULL) {
        if (L->cursor == L->front) {
            L->cursor = NULL;
            L->index = -1;
        } else {
            L->cursor = L->cursor->prev;
            L->index--;
        }
    }
}

void moveNext(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling moveNext() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->cursor != NULL) {
        if (L->cursor == L->back) {
            L->cursor = NULL;
            L->index = -1;
        } else {
            L->cursor = L->cursor->next;
            L->index++;
        }
    }
}

void prepend(List L, Entry x) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling prepend() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node N = malloc(sizeof(NodeObj));
    N->data = x;
    N->prev = NULL;
    N->next = L->front;
    if (L->front != NULL) {
        L->front->prev = N;
    } else {
        L->back = N;
    }
    L->front = N;
    L->length++;
    if (L->index != -1) {
        L->index++;
    }
}

void append(List L, Entry x) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling append() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node N = malloc(sizeof(NodeObj));
    N->data = x;
    N->next = NULL;
    N->prev = L->back;
    if (L->back != NULL) {
        L->back->next = N;
    } else {
        L->front = N;
    }
    L->back = N;
    L->length++;
}

void insertBefore(List L, Entry x) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling insertBefore() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0 || L->cursor == NULL) {
        fprintf(stderr, "List Error: calling insertBefore() on empty List or undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    Node N = malloc(sizeof(NodeObj));
    N->data = x;
    N->next = L->cursor;
    N->prev = L->cursor->prev;
    if (L->cursor->prev != NULL) {
        L->cursor->prev->next = N;
    } else {
        L->front = N;
    }
    L->cursor->prev = N;
    L->length++;
    L->index++;
}

void insertAfter(List L, Entry x) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling insertAfter() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0 || L->cursor == NULL) {
        fprintf(stderr, "List Error: calling insertAfter() on empty List or undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    Node N = malloc(sizeof(NodeObj));
    N->data = x;
    N->prev = L->cursor;
    N->next = L->cursor->next;
    if (L->cursor->next != NULL) {
        L->cursor->next->prev = N;
    } else {
        L->back = N;
    }
    L->cursor->next = N;
    L->length++;
}

void deleteFront(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling deleteFront() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0) {
        fprintf(stderr, "List Error: calling deleteFront() on empty List\n");
        exit(EXIT_FAILURE);
    }
    Node N = L->front;
    if (L->cursor == L->front) {
        L->cursor = NULL;
        L->index = -1;
    } else if (L->index != -1) {
        L->index--;
    }
    if (L->front->next != NULL) {
        L->front = L->front->next;
        L->front->prev = NULL;
    } else {
        L->front = L->back = NULL;
    }
    free(N);
    L->length--;
}

void deleteBack(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling deleteBack() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0) {
        fprintf(stderr, "List Error: calling deleteBack() on empty List\n");
        exit(EXIT_FAILURE);
    }
    Node N = L->back;
    if (L->cursor == L->back) {
        L->cursor = NULL;
        L->index = -1;
    }
    if (L->back->prev != NULL) {
        L->back = L->back->prev;
        L->back->next = NULL;
    } else {
        L->front = L->back = NULL;
    }
    free(N);
    L->length--;
}

void delete(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling delete() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if (L->length == 0 || L->cursor == NULL) {
        fprintf(stderr, "List Error: calling delete() on empty List or undefined cursor\n");
        exit(EXIT_FAILURE);
    }
    Node N = L->cursor;
    if (N->prev != NULL) {
        N->prev->next = N->next;
    } else {
        L->front = N->next;
    }
    if (N->next != NULL) {
        N->next->prev = N->prev;
    } else {
        L->back = N->prev;
    }
    L->cursor = NULL;
    L->index = -1;
    free(N);
    L->length--;
}

// Other operations

void printList(FILE* out, List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling printList() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node N = L->front;
    while (N != NULL) {
        fprintf(out, "(%d, %.1f) ", N->data->col, N->data->value);
        N = N->next;
    }
}

List copyList(List L) {
    if (L == NULL) {
        fprintf(stderr, "List Error: calling copyList() on NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    List C = newList();
    Node N = L->front;
    while (N != NULL) {
        Entry E = malloc(sizeof(EntryObj));
        E->col = N->data->col;
        E->value = N->data->value;
        append(C, E);
        N = N->next;
    }
    return C;
}