#ifndef STORAGE_H
#define STORAGE_H

void storage_init();
void set_value(const char *key, const char *value);
char *get_value(const char *key);
void delete_value(const char *key);

#endif
