#ifndef CONFIG_H
#define CONFIG_H

#include <stddef.h>

#define MAX_VALUES 32

typedef struct {
    int quick;
    unsigned int seed;
    size_t sizes[MAX_VALUES];
    size_t sizes_count;
    size_t multi_n;
    size_t k_values[MAX_VALUES];
    size_t k_count;
} Config;

void set_default_config(Config *config);
void parse_arguments(int argc, char **argv, Config *config);
void print_usage(const char *program_name);

#endif
