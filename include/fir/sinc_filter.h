#ifndef SINC_FILTER_H

#define SINC_FILTER_H

#include "windows.h"

#include <stddef.h>

/*
 * Generate an FIR lowpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: impulse response
 */

struct impulse_response *fir_sinc_lp(const size_t N, const double fc, const double fs,
				     struct window *window);

/*
 * Generate a FIR highpass filter using windowed sinc
 * N: number of taps (odd), fc: cutoff in Hz, fs: sampling rate, h: output array
 */

struct impulse_response *fir_sinc_hp(const size_t N, const double fc, const double fs,
				     struct window *window);

#endif /* end of include guard SINC_FILTER_H */

