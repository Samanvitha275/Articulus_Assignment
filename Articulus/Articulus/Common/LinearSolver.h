#ifndef LinearSolver_h
#define LinearSolver_h

//! Solve the 3x3 linear system A x = b by Gaussian elimination with partial pivoting.
//! \return false if a pivot is smaller than a fixed tolerance (singular / ill-conditioned system).
bool solve3x3(const double a[3][3], const double b[3], double x[3]);

#endif // LinearSolver_h
