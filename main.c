#include <julia.h>
#include <math.h>
#include <stdint.h>

#include "filters.h"

JULIA_DEFINE_FAST_TLS // required by Julia C API

#define N 127
#define CUTOFF 100.0
#define FS 44100.0

#define FREQ 2500.0
#define LENGTH 1024

	int main(void)
{
	jl_init();

	struct impulse_response *h = fir_highpass(N, CUTOFF, FS, HANNING);
	struct filter *f = filter_init(h);

	double signal[LENGTH];
	double filtered[LENGTH];
	double n[LENGTH];

	for (int i = 0; i < LENGTH; i++) {
		signal[i] = sin(2.0 * M_PI * FREQ * i / FS);
		filtered[i] = filter(f, signal[i]);
		n[i] = i / FS;
	}

	// Now you can plot in Julia without globals
	jl_eval_string("using Plots");
	jl_value_t *jl_plots_mod_val = jl_eval_string("Plots");
	jl_module_t *jl_plots_module = (jl_module_t *)jl_plots_mod_val;

	/* One dimensioanl Float64 array type */
	jl_value_t *array_type = jl_apply_array_type((jl_value_t *)jl_float64_type, 1);

	/* File the arrays with values */
	jl_array_t *j_signal = jl_ptr_to_array_1d(array_type, signal, LENGTH, 0);
	jl_array_t *j_filtered = jl_ptr_to_array_1d(array_type, filtered, LENGTH, 0);
	jl_array_t *j_n = jl_ptr_to_array_1d(array_type, n, LENGTH, 0);

	/* Create an argument pointer for jl_call */

	jl_function_t *jl_plot = jl_get_function(jl_plots_module, "plot");

	jl_value_t *fig1_args[] = { (jl_value_t *)j_n, (jl_value_t *)j_signal };
	jl_value_t *plot1 = jl_call(jl_plot, fig1_args, 2);

	jl_value_t *fig2_args[] = { (jl_value_t *)j_n, (jl_value_t *)j_filtered };
	jl_value_t *plot2 = jl_call(jl_plot, fig2_args, 2);

	// Load helper and bring it into scope
	jl_eval_string("include(\"plot_helper.jl\")");
	jl_eval_string("using .PlotHelper");

	// Get the function
	jl_function_t *plot_two = jl_get_function(jl_main_module, "plot_two");

	// Call it with your two plot objects
	jl_value_t *args[2] = { (jl_value_t *)plot1, (jl_value_t *)plot2 };
	jl_value_t *plot = jl_call(plot_two, args, 2);

	printf("Press any key to exit...\n");
	fflush(stdout);
	getchar();

	jl_atexit_hook(0);

	filter_destroy(f);

	return 0;
}
