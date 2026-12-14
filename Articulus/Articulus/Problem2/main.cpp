#include "MyCanvas.h"

int main(int argc, char** argv)
{
    // Initialize GLUT with command line arguments
    glutInit(&argc, argv);
    // Create the canvas for Problem 2 (ownership passes to the Canvas singleton)
    MyCanvas* canvas = new MyCanvas();
    canvas->create(400, 400, "Problem 2 - Best-Fit Circle (G=circle, E=ellipse, C=clear)");
    // Run the GLUT event loop
    glutMainLoop();
    return 0;
}
