#include <matplot/matplot.h>
#include <cmath>

int main() {
    using namespace matplot;

    // Generate x data from 0 to 2*pi
    std::vector<double> x = linspace(0, 2 * M_PI, 100);
    std::vector<double> y(x.size());

    // Calculate y = sin(x)
    for (size_t i = 0; i < x.size(); ++i) {
        y[i] = std::sin(x[i]);
    }

    // Plot and display the window
    plot(x, y);
    show();

    return 0;
}
