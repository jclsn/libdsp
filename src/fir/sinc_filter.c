#include "filters.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
 * Generate an FIR lowpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: impulse response
 */

struct impulse_response *fir_sinc_lp(const size_t N, const double fc, const double fs,
				     struct window *w)
{
	if (!N || !fc || !fs) {
		errno = EINVAL;
		perror(__func__);
		return NULL;
	}

	if (N % 2 == 0) {
		fprintf(stderr, "%s: N must be odd\n", __func__);
		errno = EINVAL;
		return NULL;
	}

	unsigned int m = (N - 1) / 2; /* Center */
	double sum = 0.0;

	/* Allocate the impulse response */

	struct impulse_response *h = malloc(sizeof(struct impulse_response));
	if (!h)
		goto error;

	h->b = calloc(N, sizeof(double));
	if (!h->b)
		goto error_b;

	h->a = calloc(1, sizeof(double));
	if (!h->a)
		goto error_a;

	h->Nb = N;
	h->Na = 1;
	h->order = h->Nb - 1; /* The filter order is N-taps - 1 */

	/* Construct the input coefficients */

	for (size_t n = 0; n < h->Nb; n++) {
		int k = n - (int)m;

		if (k == 0)
			h->b[n] = 2.0 * fc / fs; /* DC gain */
		else
			h->b[n] = sin(2.0 * M_PI * fc * k / fs) / (M_PI * k);

		if (w)
			h->b[n] *= w->w[n];
	}

	window_free(w);

	h->a[0] = 1.0;

	/* Normalize to make DC gain = 1.0 */

	for (size_t n = 0; n < h->Nb; n++)
		sum += h->b[n];
	for (size_t n = 0; n < h->Nb; n++)
		h->b[n] /= sum;

	return h;

error_a:
	free(h->b);
error_b:
	free(h);
error:
	perror(__func__);

	return NULL;
}

/*
 * Generate a FIR highpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: output array
 *
 * The function takes ownership of the window pointer, consumes the window and frees the memory.
 */

struct impulse_response *fir_sinc_hp(const size_t N, const double fc, const double fs,
				     struct window *window)
{
	if (!N || !fc || !fs) {
		errno = EINVAL;
		perror(__func__);
		return NULL;
	}

	unsigned int m = (N - 1) / 2; /* Center */

	struct impulse_response *h = fir_sinc_lp(N, fc, fs, window); /* Start with lowpass */

	for (size_t n = 0; n < N; n++)
		h->b[n] = -h->b[n];

	h->b[m] += 1.0;

	return h;
}


