// This file implements the Pokemon Query Client (PQC), which connects to the Pokemon Property Server (PPS)
// and allows the user to perform queries based on Pokemon Type 1 and save the results asynchronously.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "pokemon.h"

#define MAX_TYPE 50
#define PORT 8080
#define SERVER_IP "127.0.0.1"

// Global shared search results structure and mutex for synchronization
SearchResults results;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Thread function to connect to the server and request Pokemon by type
void *search_thread(void *arg) {
    char *type = (char *)arg;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        free(type);
        pthread_exit(NULL);
    }

    // Send the type string to the server
    send(sock, type, strlen(type) + 1, 0);

    // Receive the number of matching Pokemon and then the actual data
    int count;
    recv(sock, &count, sizeof(int), 0);
    Pokemon *buffer = malloc(sizeof(Pokemon) * count);
    recv(sock, buffer, sizeof(Pokemon) * count, 0);

    // Store received Pokemon in the shared results structure
    pthread_mutex_lock(&lock);
    for (int i = 0; i < count; i++) {
        add_result(&results, buffer[i]);
    }
    pthread_mutex_unlock(&lock);

    printf("Received %d results for Type '%s'\n", count, type);
    free(buffer);
    free(type);
    close(sock);
    pthread_exit(NULL);
}

// Thread function to save the accumulated results to a file
void *save_thread(void *arg) {
    char *filename = (char *)arg;
    FILE *fp = fopen(filename, "w");
    if (!fp) {
        printf("Unable to create file.\n");
        free(filename);
        pthread_exit(NULL);
    }

    fprintf(fp, "ID,Name,Type1,Type2\n");

    // Lock the results structure to safely read and write to file
    pthread_mutex_lock(&lock);
    for (int i = 0; i < results.count; i++) {
        fprintf(fp, "%d,%s,%s,%s\n", results.data[i].id, results.data[i].name, results.data[i].type1, results.data[i].type2);
    }
    pthread_mutex_unlock(&lock);

    fclose(fp);
    printf("Results saved to %s\n", filename);
    free(filename);
    pthread_exit(NULL);
}

// Main menu loop for the client
int main() {
    init_results(&results);
    int choice;
    char type[MAX_TYPE], filename[100];

    while (1) {
        printf("\nMenu:\n1. Type Search\n2. Save Results\n3. Exit\nChoice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            // Perform a background type search
            printf("Enter Type 1 to search: ");
            scanf("%s", type);
            pthread_t t;
            pthread_create(&t, NULL, search_thread, strdup(type));
            pthread_detach(t);
        } else if (choice == 2) {
            // Save accumulated results to file in the background
            printf("Enter filename to save results: ");
            scanf("%s", filename);
            pthread_t t;
            pthread_create(&t, NULL, save_thread, strdup(filename));
            pthread_detach(t);
        } else if (choice == 3) {
            // Exit and free resources
            printf("Exiting. Total results: %d\n", results.count);
            free_results(&results);
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
    return 0;
}
