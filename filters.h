#ifndef FILTERS_H

#define FILTERS_H

#include <stddef.h>
#include <stdint.h>

#include <ringbuffer/ringbuffer.h>

#define UNWINDOWED 0x0
#define HANNING 0x1
#define HAMMING 0x2
#define BLACKMAN 0x3

typedef unsigned short window_t;

struct impulse_response {
	size_t order; /* Filter order */
	size_t Nb; /* Number of input taps */
	size_t Na; /* Number of output taps */

	double *b; /* Input coefficients */
	double *a; /* Feedback coefficients */
};

struct filter {
	struct impulse_response *h;
	struct ringbuffer *x; // Past inputs
	struct ringbuffer *y; // Past outputs
};

/*
 * Generate an FIR lowpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: impulse response
 */

struct impulse_response *fir_sinc_lp(const size_t N, const double fc, const double fs,
				     const window_t window);

/*
 * Generate a FIR highpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: output array
 */

struct impulse_response *fir_sinc_hp(const size_t N, const double fc, const double fs,
				      const window_t window);

void impulse_response_destroy(struct impulse_response *h);

void filter_destroy(struct filter *f);
struct filter *filter_init(struct impulse_response *h);

int16_t filter_i16(const struct filter *f, int16_t x);
int32_t filter_i32(const struct filter *f, int32_t x);
double filter_fp64(const struct filter *f, double x);

#define filter(f, x) \
    _Generic((x), \
        int16_t: filter_i16, \
        int32_t: filter_i32, \
        float:  filter_fp64, \
        double: filter_fp64 \
    )(f, x)

#endif /* end of include guard FILTERS_H */
