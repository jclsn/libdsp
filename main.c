#include "windows.h"
#include <math.h>
#include <stdint.h>

#include "filters.h"

#define FS 44100.0
#define FREQ 2500.0
#define LENGTH 1024

int main(void)
{
	double signal[LENGTH];
	double filtered[LENGTH];
	double n[LENGTH];

	size_t N = 51;
	struct impulse_response *h = fir_sinc_hp(N, 100000, FS, hamming(N));
	if (!h)
		return 1;

	struct filter *f = filter_init(h);
	if (!f)
		return 1;

	for (int i = 0; i < LENGTH; i++) {
		signal[i] = sin(2.0 * M_PI * FREQ * i / FS);
		filtered[i] = filter(f, signal[i]);
		n[i] = i;
	}

	filter_destroy(f);

	return 0;
}
