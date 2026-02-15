#ifndef WINDOWS_H

#define WINDOWS_H

#include <math.h>
#include <stddef.h>

#include "bessel-library/include/bessel-library.h"

inline double hanning(size_t n, size_t N)
{
	return 0.5 - 0.5 * cos(2.0 * M_PI * n / (N - 1));
}

inline double hamming(size_t n, size_t N)
{
	return 0.54 - 0.46 * cos(2.0 * M_PI * n / (N - 1));
}

inline double blackman(size_t n, size_t N)
{
	return 0.42 - 0.5 * cos(2.0 * M_PI * n / (N - 1)) + 0.08 * cos(4.0 * M_PI * n / (N - 1));
}

inline double kaiser(size_t n, size_t N, double beta)
{
	double alpha = (N - 1) / 2.0;
	double t = (n - alpha) / alpha; // normalized to [-1, 1]

	double arg = beta * sqrt(1.0 - t * t);

	return cyl_i(0.0, arg) / cyl_i(0.0, beta);
}


#endif /* end of include guard WINDOWS_H */
