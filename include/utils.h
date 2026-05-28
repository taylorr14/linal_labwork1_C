#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>
#include <stdio.h>

#define EPS 1e-18

void die(const char *message);
double now_seconds(void);
void ensure_dir(const char *path);
void write_nan_or_value(FILE *file, double value, bool ok);

#endif
