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

	struct impulse_response *h_hp = fir_sinc_hp(51, 100, FS, HANNING);
	if (!h_hp)
		return 1;


	struct filter *f_hp = filter_init(h_hp);
	if (!f_hp)
		return 1;

	struct impulse_response *h_lp = fir_sinc_lp(51, 15000, FS, HANNING);
	if (!h_lp)
		return 1;

	struct filter *f_lp = filter_init(h_lp);
	if (!f_lp)
		return 1;

	for (int i = 0; i < LENGTH; i++) {
		signal[i] = sin(2.0 * M_PI * FREQ * i / FS);
		filtered[i] = filter(f_hp, signal[i]);
		filtered[i] = filter(f_lp, filtered[i]);
		n[i] = i / FS;
	}

	/* Load Julia API */

	jl_init();

	/* Load GLMakie */

	jl_value_t *makie = jl_eval_string("using GLMakie");
	if (!makie) {
		jl_printf(jl_stderr_stream(), "GLMakie is not installed\n");
		return 1;
	}
	/* One dimensioanl Float64 array type */
	jl_value_t *array_type = jl_apply_array_type((jl_value_t *)jl_float64_type, 1);

	/* File the arrays with values */
	jl_array_t *j_n = jl_ptr_to_array_1d(array_type, n, LENGTH, 0);
	jl_array_t *j_signal = jl_ptr_to_array_1d(array_type, signal, LENGTH, 0);
	jl_array_t *j_filtered = jl_ptr_to_array_1d(array_type, filtered, LENGTH, 0);

	/* Create an argument pointer for jl_call */
	jl_value_t *plot_args[] = { (jl_value_t *)j_n,
				    (jl_value_t *)j_signal,
				    (jl_value_t *)j_filtered };

	/* Load plot helper */

	jl_eval_string("include(\"plot_helper.jl\")");

	/* Get PlotHelper module explicitly */

	jl_module_t *plot_helper = (jl_module_t *)jl_eval_string("PlotHelper");
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "Module load failed\n");
		return 1;
	}

	/* Get light makie_plot */

	jl_function_t *makie_plot = jl_get_function(plot_helper, "makie_plot");
	if (!makie_plot) {
		jl_printf(jl_stderr_stream(), "makie_plot not found\n");
		return 1;
	}

	/* Get dark makie_plot */

	jl_function_t *makie_plot_dark = jl_get_function(plot_helper, "makie_plot_dark");
	if (!makie_plot_dark) {
		jl_printf(jl_stderr_stream(), "makie_plot_dark not found\n");
		return 1;
	}

	jl_value_t *args[3] = { (jl_value_t *)j_n,
				(jl_value_t *)j_signal,
				(jl_value_t *)j_filtered };

	jl_value_t *result = jl_call(makie_plot_dark, args, 3);
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "plot call failed\n");
		return 1;
	}

	jl_atexit_hook(0);

	filter_destroy(f_hp);
	filter_destroy(f_lp);

	return 0;
}
