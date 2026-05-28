#include "config.h"
#include "experiments.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    Config config;
    set_default_config(&config);
    parse_arguments(argc, argv, &config);

    srand(config.seed);
    ensure_dir("results");

    printf("Linear algebra lab 1: Gauss and LU methods in C\n");
    printf("Dynamic arrays: matrices and vectors are stored in calloc/free memory.\n");
    printf("Seed: %u\n", config.seed);
    if (config.quick) {
        printf("Mode: quick\n");
    } else {
        printf("Mode: full\n");
    }

    experiment_single_system(&config);
    experiment_multiple_rhs(&config);
    experiment_hilbert_accuracy();

    printf("\nCSV files were saved to the results/ directory.\n");
    return 0;
}
