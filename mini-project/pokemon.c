// Implements utility functions for managing dynamic Pokemon result arrays

#include <stdlib.h>
#include <string.h>
#include "pokemon.h"

// Initialize a SearchResults structure with default capacity
void init_results(SearchResults *res) {
    res->count = 0;
    res->capacity = 10;
    res->data = malloc(sizeof(Pokemon) * res->capacity);
}

// Add a Pokemon to the result list, resizing if needed
void add_result(SearchResults *res, Pokemon p) {
    if (res->count >= res->capacity) {
        res->capacity *= 2;
        res->data = realloc(res->data, sizeof(Pokemon) * res->capacity);
    }
    res->data[res->count++] = p;
}

// Free memory allocated for SearchResults
void free_results(SearchResults *res) {
    free(res->data);
    res->data = NULL;
    res->count = res->capacity = 0;
}
