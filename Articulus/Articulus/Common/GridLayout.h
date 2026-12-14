#ifndef GridLayout_h
#define GridLayout_h

#include "Geometry.h"

//! Maps between the two coordinate spaces of the application:
//!   - grid space   : continuous (col,row) coordinates; grid points sit at integers 0..kSize-1.
//!   - canvas space : window pixels, origin top-left, Y pointing down.
//! The grid is centered in the window, keeps square cells and leaves a margin on every side.
//! Call resize() whenever the window size changes.
class GridLayout
{
public:
    GridLayout();

    void resize(double canvasWidth, double canvasHeight);

    //! Distance in pixels between two neighboring grid points.
    double spacing() const { return _spacing; }

    Point2D gridToCanvas(const Point2D& gridPos) const;
    Point2D canvasToGrid(const Point2D& canvasPos) const;

    //! Find the grid point nearest to a canvas position.
    //! \return true (and the indices) only if that point is within maxPixelDistance.
    bool pickNearest(const Point2D& canvasPos, double maxPixelDistance, int& col, int& row) const;

private:
    double _originX;  //!< canvas X of grid column 0
    double _originY;  //!< canvas Y of grid row 0
    double _spacing;  //!< pixels per grid unit
};

#endif // GridLayout_h
