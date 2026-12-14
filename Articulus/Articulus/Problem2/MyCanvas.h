#ifndef MyCanvas_h
#define MyCanvas_h

#include <string>
#include "Canvas.h"
#include "CircleFitter.h"
#include "EllipseFitter.h"
#include "GridLayout.h"
#include "GridModel.h"

//! Problem 2: click grid points to toggle them gray/blue.
//!   G - show the best-fit circle of the selected points
//!   C - reset the grid
//!   E - (extra credit) show the best-fit ellipse of the selected points
//! This class only handles input, state and rendering; the math lives in CircleFitter / EllipseFitter.
class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;

private:
    void updateLayout();
    void resetAll();
    void clearFits();
    void fitCircle();
    void fitEllipse();
    //! Report a message in the console (the window title keeps its fixed text).
    void showStatus(const std::string& message) const;
    void drawGridPoints();
    void drawFittedShapes();

    GridLayout _layout;
    GridModel  _grid;
    bool       _hasCircle;
    Circle     _circle;     //!< fitted circle, grid space
    bool       _hasEllipse;
    Ellipse    _ellipse;    //!< fitted ellipse, grid space
};

#endif // MyCanvas_h
