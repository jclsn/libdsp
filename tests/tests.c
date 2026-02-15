#include "tests.h"

#include <julia.h>

JULIA_DEFINE_FAST_TLS

int load_julia_plotting(void)
{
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

	/* Load plot helper */

	jl_eval_string("include(\"plot_helper.jl\")");
}

int exit_julia(void)
{
	jl_atexit_hook(0);
}

int plot_signal(size_t N, double *x, double *y, double fs)
{
	jl_value_t *array_type = jl_apply_array_type((jl_value_t *)jl_float64_type, 1);

	jl_value_t *j_fs = jl_box_float64(fs);
	jl_array_t *j_x = jl_ptr_to_array_1d(array_type, x, N, 0);
	jl_array_t *j_y = jl_ptr_to_array_1d(array_type, y, N, 0);

	/* Get PlotHelper module explicitly */

	jl_module_t *plot_helper = (jl_module_t *)jl_eval_string("PlotHelper");
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "Module load failed\n");
		return 1;
	}


	jl_function_t *makie_plot_signal = jl_get_function(plot_helper, "makie_plot_signal");
	if (!makie_plot_signal) {
		jl_printf(jl_stderr_stream(), "makie_plot_signal not found\n");
		return 1;
	}

	jl_value_t *args[3] = { (jl_value_t *)j_x,
				(jl_value_t *)j_y,
				j_fs};

	jl_value_t *result = jl_call(makie_plot_signal, args, 3);
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "plot_signal call failed\n");
		return 1;
	}
}

int plot_filter(struct filter *f, double fs)
{

	/* One dimensional Float64 array type */

	jl_value_t *array_type = jl_apply_array_type((jl_value_t *)jl_float64_type, 1);

	/* File the arrays with values */

	jl_value_t *j_fs = jl_box_float64(fs);
	jl_array_t *j_b = jl_ptr_to_array_1d(array_type, f->h->b, f->h->Nb, 0);
	jl_array_t *j_a = jl_ptr_to_array_1d(array_type, f->h->a, f->h->Na, 0);

	/* Get PlotHelper module explicitly */

	jl_module_t *plot_helper = (jl_module_t *)jl_eval_string("PlotHelper");
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "Module load failed\n");
		return 1;
	}

	jl_function_t *makie_plot_filter = jl_get_function(plot_helper, "makie_plot_filter");
	if (!makie_plot_filter) {
		jl_printf(jl_stderr_stream(), "makie_plot_filter not found\n");
		return 1;
	}

	jl_value_t *args[3] = { (jl_value_t *)j_b, (jl_value_t *)j_a, j_fs };

	jl_value_t *result = jl_call(makie_plot_filter, args, 3);
	if (jl_exception_occurred()) {
		jl_printf(jl_stderr_stream(), "plot_filter call failed\n");
		return 1;
	}

	return 0;
}
