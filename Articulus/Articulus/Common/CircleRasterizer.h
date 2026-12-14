#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include <vector>
#include "Geometry.h"
#include "GridModel.h"

//! Result of rasterizing a circle onto the grid.
struct RasterResult
{
    std::vector<GridIndex> points;   //!< grid points that best represent the circle (no duplicates)
    bool   hasBounds;                //!< false when no point was selected
    double innerRadius;              //!< smallest center-to-point distance (grid units)
    double outerRadius;              //!< largest  center-to-point distance (grid units)
    RasterResult() : hasBounds(false), innerRadius(0.0), outerRadius(0.0) {}
};

//! Chooses the grid points that best represent a circle (Problem 1).
//!
//! Algorithm (a lattice analogue of the midpoint circle algorithm, valid for ANY real center):
//!   Where the circle is shallow (|slope| <= 1) walk along the grid COLUMNS, compute the exact
//!   y of the circle in that column and take the nearest grid row.
//!   Where the circle is steep (|slope| > 1) walk along the grid ROWS and take the nearest column.
//! Consequences: every chosen point is within half a grid unit of the circle (radial error <= 0.5),
//! there are no gaps (the dominant axis advances by exactly one cell per step), and the
//! cost is O(kSize) for the walk instead of testing every point against a tolerance.
//! All values are in grid units; the caller converts pixels <-> grid units with GridLayout.
class CircleRasterizer
{
public:
    static RasterResult rasterize(const Circle& circleInGridUnits, int gridSize);
};

#endif // CircleRasterizer_h
