#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include "storage.h"

#define PORT 8080

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in addr;
    char buffer[1024];

    storage_init();

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);

    bind(server_fd, (struct sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 5);

    printf("Server running on port %d...\n", PORT);

    while (1) {
        client_fd = accept(server_fd, NULL, NULL);

        while (1) {   // <-- NEW: keep talking to the same client
            int n = read(client_fd, buffer, 1023);

            if (n <= 0) break;  // client disconnected

            buffer[n] = '\0';

            char *cmd = strtok(buffer, " \n");
            char *key = strtok(NULL, " \n");
            char *val = strtok(NULL, " \n");

            if (!cmd || !key) {
                write(client_fd, "ERROR\n", 6);
                continue;
            }

            if (strcmp(cmd, "SET") == 0) {
                set_value(key, val);
                write(client_fd, "OK\n", 3);
            }
            else if (strcmp(cmd, "GET") == 0) {
                char *res = get_value(key);
                if (res) write(client_fd, res, strlen(res));
                else write(client_fd, "NOT_FOUND", 9);
                write(client_fd, "\n", 1);
            }
            else if (strcmp(cmd, "DEL") == 0) {
                delete_value(key);
                write(client_fd, "OK\n", 3);
            }
            else {
                write(client_fd, "ERROR\n", 6);
            }
        }

        close(client_fd);
    }
}
