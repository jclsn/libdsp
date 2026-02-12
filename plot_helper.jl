module PlotHelper

using Plots

export plot_two

function plot_two(p1, p2)
    p = plot(p1, p2; layout = (2, 1))
    display(p)
end

end
