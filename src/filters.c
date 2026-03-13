#include "filters.h"

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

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
