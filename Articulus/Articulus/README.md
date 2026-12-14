# Articulus C++ Assignment – Circle Rasterization, Best-Fit Circle / Ellipse

Candidate: <your name>  |  Tested toolchain: Visual Studio 2013 (v120), Win32, C++11, no third-party libraries.

## Build & run (Windows)
1. Copy `glut.h` and `glut32.lib` (from the supplied starter) into `Common\`. Put `glut32.dll` next to each built `.exe` (or in `C:\Windows\SysWOW64`).
2. Open `Articulus.sln`. If you use a newer Visual Studio, accept "Retarget solution" (v120 -> installed toolset). Keep the platform **Win32** (glut32.lib is 32-bit).
3. Build. Run `Problem1` or `Problem2` (set as startup project). ESC quits.

## Problem 1 – Circle rasterization
Press the left button (circle center, *not* snapped), drag (radius), release.
Result: nearest grid points turn blue; original circle = thick blue; inner & outer circles = thin red. A new press resets everything.

## Problem 2 – Best-fit circle
Click a point to toggle gray/blue. `G` = best-fit circle (red). `C` = clear grid. 
Extra credit: `E` = best-fit ellipse (magenta; needs >= 5 points). Messages (too few points, collinear, ...) are printed to the console window.
Changing the selection removes an old fit, because it no longer describes the selection.

## Design
| Module | Responsibility |
|---|---|
| `Canvas` (starter, extended) | GLUT window, drawing helpers. Added: `onMouseMotion` + `glutMotionFunc`, `setLineWidth`, `drawEllipse` |
| `GridModel` | 20x20 selection state, no pixels |
| `GridLayout` | grid space <-> canvas pixels, centered, resize-aware |
| `CircleRasterizer` | Problem 1 math |
| `CircleFitter`, `EllipseFitter` | Problem 2 / extra-credit math (no OpenGL) |
| `Geometry`, `LinearSolver` | shared types, collinearity test, 3x3 Gaussian elimination |
| `MyCanvas` (per problem) | input, state, rendering only |

## Algorithms
**Coordinate spaces.** The circle is stored in *grid units* (grid points are integers 0..19). The mouse position is converted with `GridLayout`; the center stays real-valued, so it is never snapped.

**Rasterization (O(grid size)).** A grid point "represents" the circle when the circle passes within half a cell of it. Where the circle is shallow (|slope| <= 1) walk the 20 grid columns, compute the exact y of the circle in each column (upper and lower arc) and take the nearest row; where it is steep, do the same over rows. This is a lattice version of the midpoint algorithm: radial error <= 0.5 grid unit, no gaps, duplicates removed, and it is not "all points inside the circle". Inner/outer circles = min/max center-to-selected-point distance (same center). A circle that crosses no grid line (tiny, or entirely outside the grid) selects nothing; inner/outer circles are then skipped.

**Circle fit.** Minimise sum (x²+y²+Ax+By+C)². Data are centered/scaled, the 3x3 normal equations are solved by Gaussian elimination with partial pivoting; center = (-A/2,-B/2), r² = (A²+B²)/4 − C. Rejected: < 3 points, collinear / repeated points (covariance eigenvalue ratio), non-finite or non-positive r², absurdly large radius (near-collinear).

**Ellipse fit (extra credit).** Direct least squares with the ellipse constraint 4ac−b²=1 (Fitzgibbon), in the stable Halir–Flusser form. The 3x3 eigenproblem is solved with the closed-form roots of the characteristic cubic and the eigenvector with 4ac−b²>0 is chosen; the conic is converted to center, semi-axes, rotation.

## Known limitations
- Pen width > 1 px depends on the OpenGL driver.
- Fits are computed in grid units; they are not clipped to the window.
- Tests: `Tests\GeometryTests.cpp` (console, no OpenGL): `g++ -std=c++11 Tests/GeometryTests.cpp Common/{Geometry,LinearSolver,CircleFitter,EllipseFitter,CircleRasterizer,GridModel,GridLayout}.cpp -o tests`
