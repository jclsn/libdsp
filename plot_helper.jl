module PlotHelper

using GLMakie

export makie_plot
export makie_plot_dark

function makie_plot(n, signal, filtered)
    fig = Figure()
    ga = fig[1, 1] = GridLayout()

    ax1 = Axis(ga[1,1])
    lines!(ax1, n, signal, label = "Signal")
    axislegend(ax1)

    ax2 = Axis(ga[2,1])
    lines!(ax2, n, filtered, label = "Filtered")
    axislegend(ax2)

    display(fig)

    print("Press any key to continue")
    readline()
end

function makie_plot_dark(n, signal, filtered)
    set_theme!(theme_black())

    fig = Figure()
    ga = fig[1, 1] = GridLayout()

    ax1 = Axis(ga[1,1])
    lines!(ax1, n, signal, label = "Signal")
    axislegend(ax1)

    ax2 = Axis(ga[2,1])
    lines!(ax2, n, filtered, label = "Filtered")
    axislegend(ax2)

    display(fig)

    print("Press any key to continue")
    readline()
end

end
