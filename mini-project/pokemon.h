// This header defines the data structures and function declarations
// for managing Pokemon records and dynamic search results.
#ifndef POKEMON_UTILS_H
#define POKEMON_UTILS_H

#define MAX_NAME 100
#define MAX_TYPE 50

// Struct to represent a Pokemon record from CSV
typedef struct {
    int id;
    char name[MAX_NAME];
    char type1[MAX_TYPE];
    char type2[MAX_TYPE];
} Pokemon;

// Struct to store an expandable array of Pokemon results
typedef struct {
    Pokemon *data;
    int count;
    int capacity;
} SearchResults;

// Function declarations
void init_results(SearchResults *res);
void add_result(SearchResults *res, Pokemon p);
void free_results(SearchResults *res);

#endif
