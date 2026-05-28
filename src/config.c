#include "config.h"
#include "utils.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void set_default_config(Config *config) {
    config->quick = 0;
    config->seed = 42;
    config->sizes_count = 4;
    config->sizes[0] = 100;
    config->sizes[1] = 200;
    config->sizes[2] = 500;
    config->sizes[3] = 1000;
    config->multi_n = 500;
    config->k_count = 3;
    config->k_values[0] = 1;
    config->k_values[1] = 10;
    config->k_values[2] = 100;
}

static bool is_option(const char *arg) {
    return arg[0] == '-';
}

static void apply_quick_config(Config *config) {
    config->quick = 1;
    config->sizes_count = 3;
    config->sizes[0] = 50;
    config->sizes[1] = 100;
    config->sizes[2] = 200;
    config->multi_n = 200;
    config->k_count = 3;
    config->k_values[0] = 1;
    config->k_values[1] = 5;
    config->k_values[2] = 10;
}

void print_usage(const char *program_name) {
    printf("Usage: %s [options]\n", program_name);
    printf("Options:\n");
    printf("  --quick                 Run a faster demo experiment.\n");
    printf("  --seed N                Set random seed.\n");
    printf("  --sizes n1 n2 ...       Set sizes for one-system experiment.\n");
    printf("  --multi-n N             Set matrix size for multiple RHS experiment.\n");
    printf("  --k-values k1 k2 ...    Set numbers of right-hand sides.\n");
    printf("  --help                  Show this message.\n");
}

static size_t parse_size_value(const char *text) {
    char *end = NULL;
    unsigned long value = strtoul(text, &end, 10);
    if (end == text || *end != '\0' || value == 0) {
        die("invalid positive integer argument");
    }
    return (size_t)value;
}

void parse_arguments(int argc, char **argv, Config *config) {
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--quick") == 0) {
            apply_quick_config(config);
        } else if (strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            exit(EXIT_SUCCESS);
        } else if (strcmp(argv[i], "--seed") == 0) {
            if (i + 1 >= argc) {
                die("--seed requires a value");
            }
            config->seed = (unsigned int)parse_size_value(argv[++i]);
        } else if (strcmp(argv[i], "--multi-n") == 0) {
            if (i + 1 >= argc) {
                die("--multi-n requires a value");
            }
            config->multi_n = parse_size_value(argv[++i]);
        } else if (strcmp(argv[i], "--sizes") == 0) {
            config->sizes_count = 0;
            while (i + 1 < argc && !is_option(argv[i + 1])) {
                if (config->sizes_count >= MAX_VALUES) {
                    die("too many size values");
                }
                config->sizes[config->sizes_count++] = parse_size_value(argv[++i]);
            }
            if (config->sizes_count == 0) {
                die("--sizes requires at least one value");
            }
        } else if (strcmp(argv[i], "--k-values") == 0) {
            config->k_count = 0;
            while (i + 1 < argc && !is_option(argv[i + 1])) {
                if (config->k_count >= MAX_VALUES) {
                    die("too many k values");
                }
                config->k_values[config->k_count++] = parse_size_value(argv[++i]);
            }
            if (config->k_count == 0) {
                die("--k-values requires at least one value");
            }
        } else {
            die("unknown command line option");
        }
    }
}
