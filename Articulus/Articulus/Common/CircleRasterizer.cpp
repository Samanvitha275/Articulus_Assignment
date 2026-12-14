#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>

namespace {

// Circles smaller than this (grid units) are treated as "no circle".
const double kMinRadius = 1e-9;

int roundToInt(double v)
{
    return static_cast<int>(std::floor(v + 0.5));
}

} // namespace

RasterResult CircleRasterizer::rasterize(const Circle& circle, int n)
{
    RasterResult result;
    const double cx = circle.center.x;
    const double cy = circle.center.y;
    const double r  = circle.radius;
    if (n <= 0 || !(r > kMinRadius) || !std::isfinite(cx) || !std::isfinite(cy) || !std::isfinite(r)) {
        return result; // empty selection, handled safely by callers
    }

    std::vector<char> marked(static_cast<std::size_t>(n) * n, 0);
    const double r2 = r * r;

    // Shallow parts of the circle: one point per grid column, on the upper and lower arcs.
    for (int col = 0; col < n; ++col) {
        const double dx = col - cx;
        const double h2 = r2 - dx * dx;
        if (h2 < 0.0) {
            continue;                       // column does not meet the circle
        }
        const double h = std::sqrt(h2);
        if (std::fabs(dx) > h) {
            continue;                       // steep part, handled by the row sweep
        }
        for (int sign = -1; sign <= 1; sign += 2) {
            const int row = roundToInt(cy + sign * h);
            if (row >= 0 && row < n) {
                marked[row * n + col] = 1;
            }
        }
    }

    // Steep parts of the circle: one point per grid row, on the left and right arcs.
    for (int row = 0; row < n; ++row) {
        const double dy = row - cy;
        const double w2 = r2 - dy * dy;
        if (w2 < 0.0) {
            continue;
        }
        const double w = std::sqrt(w2);
        if (std::fabs(dy) > w) {
            continue;                       // shallow part, handled by the column sweep
        }
        for (int sign = -1; sign <= 1; sign += 2) {
            const int col = roundToInt(cx + sign * w);
            if (col >= 0 && col < n) {
                marked[row * n + col] = 1;  // duplicates at exactly 45 degrees collapse here
            }
        }
    }

    // Collect points and the inner/outer radii in a single pass.
    double minD = 0.0, maxD = 0.0;
    for (int row = 0; row < n; ++row) {
        for (int col = 0; col < n; ++col) {
            if (!marked[row * n + col]) {
                continue;
            }
            const double d = std::sqrt((col - cx) * (col - cx) + (row - cy) * (row - cy));
            if (result.points.empty()) {
                minD = maxD = d;
            } else {
                minD = std::min(minD, d);
                maxD = std::max(maxD, d);
            }
            result.points.push_back(GridIndex(col, row));
        }
    }
    if (!result.points.empty()) {
        result.hasBounds   = true;
        result.innerRadius = minD;
        result.outerRadius = maxD;
    }
    return result;
}
