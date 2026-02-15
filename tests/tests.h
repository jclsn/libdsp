#ifndef TESTS_H

#define TESTS_H

#include "../filters.h"

#include <stddef.h>

int load_julia_plotting(void);
int exit_julia(void);
int plot_filter(struct filter *f, double fs);
int plot_signal(size_t N, double *x, double *y, double fs);

#endif /* end of include guard TESTS_H */
