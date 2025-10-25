// This file implements the Pokemon Property Server (PPS), which accepts incoming socket
// connections from clients, loads the Pokemon CSV data, and returns query results.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>
#include "pokemon.h"

#define PORT 8080
#define BACKLOG 5

Pokemon *all_data = NULL;
int total_pokemon = 0;

// Handle each client connection on a separate thread
void *handle_client(void *arg) {
    int client_sock = *(int *)arg;
    free(arg);
    char type[MAX_TYPE];
    read(client_sock, type, sizeof(type));

    // Search for Pokemon matching the type
    SearchResults res;
    init_results(&res);
    for (int i = 0; i < total_pokemon; i++) {
        if (strcmp(all_data[i].type1, type) == 0) {
            add_result(&res, all_data[i]);
        }
    }

    // Send back the number and actual data
    write(client_sock, &res.count, sizeof(int));
    write(client_sock, res.data, sizeof(Pokemon) * res.count);
    free_results(&res);
    close(client_sock);
    return NULL;
}

// Load Pokemon data from a CSV file
int load_csv(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp) return 0;

    char line[1024];
    int capacity = 100;
    total_pokemon = 0;
    all_data = malloc(sizeof(Pokemon) * capacity);

    fgets(line, sizeof(line), fp); // Skip header
    while (fgets(line, sizeof(line), fp)) {
        if (total_pokemon >= capacity) {
            capacity *= 2;
            all_data = realloc(all_data, sizeof(Pokemon) * capacity);
        }

        Pokemon p;
        char *token = strtok(line, ",");
        p.id = atoi(token);
        token = strtok(NULL, ",");
        strncpy(p.name, token, MAX_NAME);
        token = strtok(NULL, ",");
        strncpy(p.type1, token ? token : "", MAX_TYPE);
        token = strtok(NULL, ",");
        strncpy(p.type2, token ? token : "", MAX_TYPE);

        all_data[total_pokemon++] = p;
    }

    fclose(fp);
    return 1;
}

int main() {
    // Ask user for CSV file and load it
    char filename[100];
    printf("Enter CSV filename: ");
    scanf("%s", filename);
    while (!load_csv(filename)) {
        printf("File not found. Try again: ");
        scanf("%s", filename);
    }

    // Create socket and listen for incoming connections
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in addr = {
           .sin_family = AF_INET,
           .sin_port = htons(PORT),
           .sin_addr = { .s_addr = INADDR_ANY }
    };
    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));
    listen(server_fd, BACKLOG);

    printf("PPS Server listening on port %d...\n", PORT);

    // Loop and accept connections in separate threads
    while (1) {
        int *client_sock = malloc(sizeof(int));
        *client_sock = accept(server_fd, NULL, NULL);
        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, client_sock);
        pthread_detach(tid);
    }

    free(all_data);
    return 0;
}
