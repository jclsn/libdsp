#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>

#include "filters.h"

#define FS 44100
#define N 31
#define FREQ 1000
#define LENGTH 1024

int main(void)
{
	// Generate FIR lowpass filter
	struct impulse_response *h = fir_lowpass(N, 2000.0, FS, HANNING);
	if (!h) {
		fprintf(stderr, "Failed to create filter\n");
		return 1;
	}

	struct filter *f = filter_init(h);
	if (!f) {
		fprintf(stderr, "Failed to initialize filter\n");
		return 1;
	}

	double signal[LENGTH];
	double filtered[LENGTH];

	// Generate test sine wave
	for (int i = 0; i < LENGTH; i++) {
		signal[i] = sin(2.0 * M_PI * FREQ * i / FS);
		filtered[i] = filter(f, signal[i]);
	}

	// Clean up
	filter_destroy(f);

	return 0;
}
