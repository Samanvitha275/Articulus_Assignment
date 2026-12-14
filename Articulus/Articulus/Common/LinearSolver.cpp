#include "LinearSolver.h"
#include <cmath>
#include <utility>

namespace {
const double kPivotTolerance = 1e-12;
}

bool solve3x3(const double a[3][3], const double b[3], double x[3])
{
    // Augmented matrix [A | b].
    double m[3][4];
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            m[r][c] = a[r][c];
        }
        m[r][3] = b[r];
    }

    for (int col = 0; col < 3; ++col) {
        // Partial pivoting: bring the largest remaining entry of this column to the diagonal.
        int pivot = col;
        for (int r = col + 1; r < 3; ++r) {
            if (std::fabs(m[r][col]) > std::fabs(m[pivot][col])) {
                pivot = r;
            }
        }
        if (std::fabs(m[pivot][col]) < kPivotTolerance) {
            return false;
        }
        if (pivot != col) {
            for (int c = 0; c < 4; ++c) {
                std::swap(m[pivot][c], m[col][c]);
            }
        }
        for (int r = col + 1; r < 3; ++r) {
            const double factor = m[r][col] / m[col][col];
            for (int c = col; c < 4; ++c) {
                m[r][c] -= factor * m[col][c];
            }
        }
    }

    // Back substitution.
    for (int r = 2; r >= 0; --r) {
        double sum = m[r][3];
        for (int c = r + 1; c < 3; ++c) {
            sum -= m[r][c] * x[c];
        }
        x[r] = sum / m[r][r];
    }
    return true;
}
