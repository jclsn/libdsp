#include "filters.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/*
 * Generate an FIR lowpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: impulse response
 */

struct impulse_response *fir_sinc_lp(const size_t N, const double fc, const double fs,
				     const window_t window)
{
	if (!N || !fc || !fs || window > 3) {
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
	double w = 1.0; /* Window (no window) */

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

		if (window == HANNING)
			w = 0.5 - 0.5 * cos(2.0 * M_PI * n / (N - 1));
		else if (window == HAMMING)
			w = 0.54 - 0.46 * cos(2.0 * M_PI * n / (N - 1));
		else if (window == BLACKMAN)
			w = 0.42 - 0.5 * cos(2.0 * M_PI * n / (N - 1)) +
			    0.08 * cos(4.0 * M_PI * n / (N - 1));

		h->b[n] *= w;
	}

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
 */

struct impulse_response *fir_sinc_hp(const size_t N, const double fc, const double fs,
				      const window_t window)
{
	if (!N || !fc || !fs || window > 3) {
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

void impulse_response_destroy(struct impulse_response *h)
{
	if (!h)
		return;

	if (h->b) {
		free(h->b);
		h->b = NULL;
	}

	if (h->a) {
		free(h->a);
		h->a = NULL;
	}

	free(h);
}

struct filter *filter_init(struct impulse_response *h)
{
	if (!h) {
		errno = EINVAL;
		perror(__func__);
		return NULL;
	}

	struct filter *f = malloc(sizeof(struct filter));
	if (!f) {
		perror(__func__);
		goto error;
	}

	f->h = h;

	f->x = rb_alloc(f->h->Nb, sizeof(double));
	if (!f->x) {
		perror(__func__);
		goto error_zeros;
	}

	if (f->h->a && f->h->Na > 1) {
		f->y = rb_alloc(f->h->Na, sizeof(double));
		if (!f->y) {
			perror(__func__);
			goto error_poles;
		}
	} else {
		f->y = NULL;
	}

	return f;

error_poles:
	free(f->x);
error_zeros:
	free(f);
error:
	impulse_response_destroy(h);

	return NULL;
}

void filter_destroy(struct filter *f)
{
	if (!f)
		return;

	if (f->x) {
		rb_free(f->x);
		f->x = NULL;
	}

	if (f->y) {
		rb_free(f->y);
		f->y = NULL;
	}

	if (f->h) {
		impulse_response_destroy(f->h);
		f->h = NULL;
	}

	free(f);
}

static inline double filter_generic(const struct filter *f, double x)
{
	if (!f) {
		errno = EINVAL;
		perror(__func__);
		return 0.0;
	}

	double y = 0.0;

	rb_push(f->x, &x);

	for (size_t i = 0; i < f->h->Nb; i++)
		y += f->h->b[i] * *(double *)rb_at(f->x, i);

	if (f->h->Na > 1) { /* Only needed for IIR filters */
		for (size_t i = 1; i < f->h->Na; i++)
			y -= f->h->a[i] * *(double *)rb_at(f->y, i);

		rb_push(f->y, &y);
	}

	return y;
}

int16_t filter_i16(const struct filter *f, int16_t x)
{
	if (!f) {
		errno = EINVAL;
		perror(__func__);
		return 0;
	}

	double xf = (double)x / ((double)SHRT_MAX + 1);
	double y = filter_generic(f, xf);

	if (y > 1.0)
		y = 1.0;
	if (y < -1.0)
		y = -1.0;

	return (int16_t)floor(y * (double)SHRT_MAX);
}

int32_t filter_i32(const struct filter *f, int32_t x)
{
	if (!f) {
		errno = EINVAL;
		perror(__func__);
		return 0;
	}

	double xf = (double)x / ((double)INT_MAX + 1);
	double y = filter_generic(f, xf);

	if (y > 1.0)
		y = 1.0;
	if (y < -1.0)
		y = -1.0;

	return (int32_t)floor(y * (double)INT_MAX);
}

double filter_fp64(const struct filter *f, double x)
{
	if (!f) {
		errno = EINVAL;
		perror(__func__);
		return 0.0;
	}

	double y = filter_generic(f, x);

	return y;
}
