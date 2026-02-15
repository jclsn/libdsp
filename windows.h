#ifndef WINDOWS_H

#define WINDOWS_H

#include <stddef.h>

struct window {
	double *w;
	size_t N;
};

/*
 * Computes a von Hann window over a given set of samples
 */

struct window *hanning(size_t N);

/*
 * Computes a Hamming window over a given set of samples
 */

struct window *hamming(size_t N);

/*
 * Computes a Blackman window over a given set of samples
 */

struct window *blackman(size_t N);

/*
 * Computes a Kaiser window over a given set of samples
 */

struct window *kaiser(size_t N, double alpha);

/*
 * Frees the window struct
 */

void window_free(struct window *w);

#endif /* end of include guard WINDOWS_H */
