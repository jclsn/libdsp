#include "windows.h"

#include <bessel-library/core/cyl_i.h>

/*
 * Computes a von Hann window over a given set of samples
 */

struct window *hanning(size_t N)
{
	struct window *w = malloc(sizeof(struct window));
	if (!w)
		goto error;

	w->w = malloc(N * sizeof(double));
	if (!w->w)
		goto error_w;

	for (size_t n = 0; n < N; n++)
		w->w[n] = 0.5 - 0.5 * cos(2.0 * M_PI * n / (N - 1));

	w->N = N;

	return w;

error_w:
	free(w);
error:
	perror(__func__);
	return NULL;
}

/*
 * Computes a Hamming window over a given set of samples
 */

struct window *hamming(size_t N)
{
	struct window *w = malloc(sizeof(struct window));
	if (!w)
		goto error;

	w->w = malloc(N * sizeof(double));
	if (!w->w)
		goto error_w;

	for (size_t n = 0; n < N; n++)
		w->w[n] = 0.54 - 0.46 * cos(2.0 * M_PI * n / (N - 1));

	w->N = N;

	return w;

error_w:
	free(w);
error:
	perror(__func__);
	return NULL;
}

/*
 * Computes a Blackman window over a given set of samples
 */

struct window *blackman(size_t N)
{
	struct window *w = malloc(sizeof(struct window));
	if (!w)
		goto error;

	w->w = malloc(N * sizeof(double));
	if (!w->w)
		goto error_w;

	for (size_t n = 0; n < N; n++)
		w->w[n] = 0.42 - 0.5 * cos(2.0 * M_PI * n / (N - 1)) +
			  0.08 * cos(4.0 * M_PI * n / (N - 1));

	w->N = N;

	return w;

error_w:
	free(w);
error:
	perror(__func__);
	return NULL;
}

/*
 * Computes a Kaiser window over a given set of samples
 */

struct window *kaiser(size_t N, double alpha)
{
	_Complex double num;
	_Complex double den;
	double beta;
	double arg;

	struct window *w = malloc(sizeof(struct window));
	if (!w)
		goto error;

	w->w = malloc(N * sizeof(double));
	if (!w->w)
		goto error_w;

	for (size_t n = 0; n < N; n++) {
		w->N = N;

		beta = M_PI * alpha;
		arg = beta * sqrt(1.0 - pow(2.0 * n / (N - 1) - 1, 2));

		num = cyl_i(0.0, arg);
		den = cyl_i(0.0, beta);

		w->w[n] = cabs(num / den); // magnitude
	}

	return w;

error_w:
	free(w);
error:
	perror(__func__);

	return NULL;
}

/*
 * Frees the window struct
 */

void window_free(struct window *w)
{
	if (!w)
		return;

	if (w->w) {
		free(w->w);
		w->w = NULL;
	}

	w->N = 0;

	free(w);
}
/* Headers are required in this order */
