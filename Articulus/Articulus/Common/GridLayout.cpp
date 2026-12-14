#include "GridLayout.h"
#include "GridModel.h"
#include <algorithm>
#include <cmath>

namespace {
// Fraction of the shorter window side left empty on each side of the grid.
const double kMarginFraction = 0.10;
}

GridLayout::GridLayout()
: _originX(0.0)
, _originY(0.0)
, _spacing(1.0)
{
}

void GridLayout::resize(double canvasWidth, double canvasHeight)
{
    const double side   = std::min(canvasWidth, canvasHeight);
    const double margin = side * kMarginFraction;
    _spacing = (side - 2.0 * margin) / (grid::kSize - 1);
    if (_spacing <= 0.0) {
        _spacing = 1.0; // minimized window; keep the mapping invertible
    }
    const double span = _spacing * (grid::kSize - 1);
    _originX = 0.5 * (canvasWidth  - span);
    _originY = 0.5 * (canvasHeight - span);
}

Point2D GridLayout::gridToCanvas(const Point2D& g) const
{
    return Point2D(_originX + g.x * _spacing, _originY + g.y * _spacing);
}

Point2D GridLayout::canvasToGrid(const Point2D& c) const
{
    return Point2D((c.x - _originX) / _spacing, (c.y - _originY) / _spacing);
}

bool GridLayout::pickNearest(const Point2D& canvasPos, double maxPixelDistance, int& col, int& row) const
{
    // The grid is a regular lattice, so the nearest point is found by rounding: O(1).
    const Point2D g = canvasToGrid(canvasPos);
    const int c = static_cast<int>(std::floor(g.x + 0.5));
    const int r = static_cast<int>(std::floor(g.y + 0.5));
    if (c < 0 || c >= grid::kSize || r < 0 || r >= grid::kSize) {
        return false;
    }
    const Point2D pointOnCanvas = gridToCanvas(Point2D(c, r));
    if (distanceBetween(pointOnCanvas, canvasPos) > maxPixelDistance) {
        return false;
    }
    col = c;
    row = r;
    return true;
}
