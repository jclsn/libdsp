module PlotHelper

using GLMakie
using FFTW
using DSP

export makie_plot_signal
export makie_plot_filter

function makie_plot_signal(x, y, fs)
    set_theme!(theme_black())

    N = length(x)
    n = 1:N
    t = n/fs
    n = n * fs

    X = fft(x)
    Y = fft(y)

    X_mags = abs.(X)
    Y_mags = abs.(Y)

    fig = Figure()
    ga = fig[1, 1] = GridLayout()

    ax1 = Axis(ga[1,1])
    lines!(ax1, t, x, label = "Signal")
    axislegend(ax1)

    ax2 = Axis(ga[1,2], xtickformat = "{:.0f}Hz")
    lines!(ax2, fftfreq(N)*fs, X_mags, label = "Signal Spectrum")
    axislegend(ax2)

    ax3 = Axis(ga[2,1])
    lines!(ax3, t, y, label = "Filtered")
    axislegend(ax3)

    ax4 = Axis(ga[2,2], xtickformat = "{:.0f}Hz")
    lines!(ax4, fftfreq(N)*fs, Y_mags, label = "Filtered Spectrum")
    axislegend(ax4)

    display(fig)

    print("Press any key to continue")
    readline()
end

function makie_plot_filter(b, a, fs; N=2048)
    set_theme!(theme_black())

    # Build proper filter coefficient object
    z = PolynomialRatio(b, a)

    # Frequency response
    H, ω = freqresp(z)

    f = fs * ω /2π

    # Extract the amplitude response
    mag = abs.(H)
    mag_norm = mag ./ maximum(mag)
    mag_db = 20 .* log10.(mag_norm .+ 1e-12)

    # Extract the unwrapped phase response
    phase = atan.(imag.(H), real.(H)) .* 180 / π

    # Find the relevant cutoff regions
    idx_p = findfirst(>(-3.0), mag_db)
    f_p = f[idx_p]

    idx_s = findlast(<(-6.0), mag_db)
    f_s = f[idx_s]

    # Create figure with proper layout
    fig = Figure()

    ga = fig[1, 1] = GridLayout()

    ax1 = Axis(ga[1,1], xtickformat = "{:d} Hz", ytickformat = "{:d} dB", title = "Amplitude response")
    ylims!(ax1, -150, 0)
    lines!(ax1, f, mag_db, label = "Amplitude response")
    hlines!(ax1, [-6], linestyle = :dash, linewidth = 2)
    hlines!(ax1, [-3], linestyle = :dash, linewidth = 2)
    vlines!(ax1, [f_s], linestyle = :dash)
    vlines!(ax1, [f_p], linestyle = :dash)
    display(fig)

    ax2 = Axis(ga[1,2], xtickformat = "{:d} Hz", ytickformat = "{:d} °", title = "Phase response")
    ylims!(ax2, -180, 180)
    lines!(ax2, f, phase, label = "Phase response")
    display(fig)

    println("Press enter to continue")
    readline()
    return fig  # Return figure for further manipulation if needed
end

end
