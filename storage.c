#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "storage.h"

struct Node {
    char key[100];
    char value[100];
    struct Node *next;
};

struct Node *head = NULL;

void storage_init() {
    head = NULL;
}

void set_value(const char *key, const char *value) {
    struct Node *curr = head;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            strcpy(curr->value, value);
            return;
        }
        curr = curr->next;
    }

    struct Node *new_node = malloc(sizeof(struct Node));
    strcpy(new_node->key, key);
    strcpy(new_node->value, value);
    new_node->next = head;
    head = new_node;
}

char *get_value(const char *key) {
    struct Node *curr = head;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            return curr->value;
        }
        curr = curr->next;
    }

    return NULL;
}

void delete_value(const char *key) {
    struct Node *curr = head;
    struct Node *prev = NULL;

    while (curr) {
        if (strcmp(curr->key, key) == 0) {
            if (prev) prev->next = curr->next;
            else head = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}
