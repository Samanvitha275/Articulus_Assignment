#ifndef GridModel_h
#define GridModel_h

#include <vector>
#include "Geometry.h"

namespace grid {
//! Number of grid points along each side (the grid is kSize x kSize).
const int kSize  = 20;
//! Total number of grid points.
const int kCount = kSize * kSize;
}

//! Logical grid position: column 0..kSize-1 (left to right), row 0..kSize-1 (top to bottom).
struct GridIndex
{
    int col;
    int row;
    GridIndex() : col(0), row(0) {}
    GridIndex(int c, int r) : col(c), row(r) {}
};

//! Logical state of the 20x20 grid: which points are selected (blue) or not (gray).
//! Knows nothing about pixels; see GridLayout for the mapping to the canvas.
class GridModel
{
public:
    GridModel();

    //! Return every point to the unselected (gray) state.
    void clear();
    bool isSelected(int col, int row) const;
    void setSelected(int col, int row, bool selected);
    //! Flip a point between gray and blue. Out-of-range indices are ignored.
    void toggle(int col, int row);
    int  selectedCount() const;
    //! Selected points as (col,row) coordinates in grid space.
    std::vector<Point2D> selectedPoints() const;

private:
    static bool inRange(int col, int row);
    std::vector<char> _selected;
};

#endif // GridModel_h
