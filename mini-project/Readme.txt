COIS3380 Mini-Project: Pokemon Query System

- Project Summary:

This project is a multithreaded client-server system written in C that allows users to query a dataset of Pokemon by Type 1 and save the results. It was developed as part of the COIS3380 course and demonstrates the use of file I/O, socket programming, dynamic memory, and multithreading.

The project includes:

pps_server: A server program that loads Pokemon data from a CSV file and responds to client queries.

pqc_client: A client program that sends Type 1 queries to the server and saves the received results to a file.


- How to Build the Program:

Requirements:

1) GCC compiler

2) pthread library (usually available by default on Unix/Linux/Mac)

Build Instructions:

1) Open a terminal in the project folder.

2) Run: make

This will build both:

client ← from pqc_client.c

server ← from pps_server.c

3) To clean up compiled binaries: make clean


- How to Run:

1)  Start the Server: ./server

Enter the filename when prompted (e.g. pokemon_data.csv).

The server will begin listening for incoming queries.

2) Run the Client (in a separate terminal): ./client

Follow the menu options to search by Pokemon Type 1 and save the results.


- Design & Implementation Highlights:

1) File I/O and Data Parsing (Stage 1):
CSV data is loaded on the server side using fgets() and strtok().

A Pokemon struct is used to store each row of data.

Dynamic Memory and Struct Management

SearchResults is a dynamically resizing array of Pokemon structs.

Functions init_results, add_result, and free_results manage memory for search results.

2) Multithreading (Stage 2):
Client uses threads to run searches and save results in the background.

This keeps the menu interface responsive even during longer operations.

3) Socket Programming (Stage 3)
Server uses TCP sockets and listens on localhost:8080.

Each client connection is handled on a separate thread via pthread_create.

Communication protocol: client sends a string (type), server sends back count + matching Pokemon[].

4)Code Organization:
pokemon.h defines shared data structures and function declarations.

pokemon.c implements result management logic.

pps_server.c contains all server-side logic: CSV loading, listening, query handling.


- Example Interaction:
Menu:
1. Type Search
2. Save Results
3. Exit
Choice: 1
Enter Type 1 to search: Fire
Received 12 results for Type 'Fire'

Choice: 2
Enter filename to save results: fire_team.txt
Results saved to fire_team.txt
pqc_client.c handles the client interface, communication, multithreaded queries, and saving.
