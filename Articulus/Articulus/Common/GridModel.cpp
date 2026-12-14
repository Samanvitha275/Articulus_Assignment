#include "GridModel.h"

GridModel::GridModel()
: _selected(grid::kCount, 0)
{
}

void GridModel::clear()
{
    _selected.assign(grid::kCount, 0);
}

bool GridModel::inRange(int col, int row)
{
    return col >= 0 && col < grid::kSize && row >= 0 && row < grid::kSize;
}

bool GridModel::isSelected(int col, int row) const
{
    return inRange(col, row) && _selected[row * grid::kSize + col] != 0;
}

void GridModel::setSelected(int col, int row, bool selected)
{
    if (inRange(col, row)) {
        _selected[row * grid::kSize + col] = selected ? 1 : 0;
    }
}

void GridModel::toggle(int col, int row)
{
    setSelected(col, row, !isSelected(col, row));
}

int GridModel::selectedCount() const
{
    int count = 0;
    for (std::size_t i = 0; i < _selected.size(); ++i) {
        count += _selected[i];
    }
    return count;
}

std::vector<Point2D> GridModel::selectedPoints() const
{
    std::vector<Point2D> points;
    for (int row = 0; row < grid::kSize; ++row) {
        for (int col = 0; col < grid::kSize; ++col) {
            if (isSelected(col, row)) {
                points.push_back(Point2D(col, row));
            }
        }
    }
    return points;
}
