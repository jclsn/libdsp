#include <math.h>
#include <stdint.h>

#include "filters.h"
#include "tests.h"

#define FS 44100.0
#define FREQ 2500.0
#define LENGTH 1024

int main(void)
{
	double signal[LENGTH];
	double filtered[LENGTH];
	double n[LENGTH];

	struct impulse_response *h = fir_sinc_hp(51, 100, FS, HANNING);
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

	/* Load Julia API */

	jl_init();

	/* Load GLMakie */

	jl_value_t *makie = jl_eval_string("using GLMakie");
	if (!makie) {
		jl_printf(jl_stderr_stream(), "GLMakie is not installed\n");
		return 1;
	}

	jl_value_t *fftw = jl_eval_string("using FFTW");
	if (!fftw) {
		jl_printf(jl_stderr_stream(), "FFTW is not installed\n");
		return 1;
	}

	jl_value_t *dsp = jl_eval_string("using DSP");
	if (!dsp) {
		jl_printf(jl_stderr_stream(), "DSP is not installed\n");
		return 1;
	}


	/* One dimensional Float64 array type */

	jl_value_t *array_type = jl_apply_array_type((jl_value_t *)jl_float64_type, 1);

	/* File the arrays with values */

	jl_array_t *j_n = jl_ptr_to_array_1d(array_type, n, LENGTH, 0);
	jl_array_t *j_signal = jl_ptr_to_array_1d(array_type, signal, LENGTH, 0);
	jl_array_t *j_filtered = jl_ptr_to_array_1d(array_type, filtered, LENGTH, 0);
	jl_value_t *j_fs = jl_box_float64(FS);

	jl_array_t *j_b = jl_ptr_to_array_1d(array_type, h->b, h->N_zeros, 0);
	jl_array_t *j_a = jl_ptr_to_array_1d(array_type, h->a, h->N_zeros, 0);

	/* Load plot helper */

	jl_eval_string("include(\"plot_helper.jl\")");

	/* Get PlotHelper module explicitly */

	jl_module_t *plot_helper = (jl_module_t *)jl_eval_string("PlotHelper");
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "Module load failed\n");
		return 1;
	}

	/* Get makie_plot */

	/* jl_function_t *makie_plot_signal = jl_get_function(plot_helper, "makie_plot_signal"); */
	/* if (!makie_plot_signal) { */
	/* 	jl_printf(jl_stderr_stream(), "makie_plot_signal not found\n"); */
	/* 	return 1; */
	/* } */

	/* jl_value_t *args[4] = { (jl_value_t *)j_n, */
	/* 			(jl_value_t *)j_signal, */
	/* 			(jl_value_t *)j_filtered, */
	/* 			j_fs}; */

	/* jl_value_t *result = jl_call(makie_plot_signal, args, 4); */
	/* if (jl_exception_occurred()) { */
	/* 	jl_printf(jl_stderr_stream(), "plot_signal call failed\n"); */
	/* 	return 1; */
	/* } */

	jl_function_t *makie_plot_filter = jl_get_function(plot_helper, "makie_plot_filter");
	if (!makie_plot_filter) {
		jl_printf(jl_stderr_stream(), "makie_plot_filter not found\n");
		return 1;
	}

	jl_value_t *args2[3] = { (jl_value_t *)j_b,
				(jl_value_t *)j_a,
				j_fs};

	jl_value_t *result2 = jl_call(makie_plot_filter, args2, 3);
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "plot_filter call failed\n");
		return 1;
	}

	jl_atexit_hook(0);

	filter_destroy(f);

	return 0;
}
