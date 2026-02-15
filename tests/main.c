#include "../filters.h"
#include "tests.h"

#include <math.h>

#define FS 44100.0
#define FREQ 2500.0
#define LENGTH 1024

int main(void)
{
	double x[LENGTH];
	double y[LENGTH];

	size_t N = 101;
	struct filter *f = filter_init(fir_sinc_hp(N, 5000, FS, NULL));
	if (!f)
		return 1;

	for (int i = 0; i < LENGTH; i++) {
		x[i] = sin(2.0 * M_PI * FREQ * i / FS);
		y[i] = filter(f, x[i]);
	}

	load_julia_plotting();

	plot_filter(f, FS);
	plot_signal(LENGTH, x, y, FS);

	exit_julia();

	filter_destroy(f);

	return 0;
}
