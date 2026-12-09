#pragma once
#include "raylib.h"
#include <algorithm>
#include <array>
#include <span>

template <int Cols, int Rows, int MaxPerCell = 64>
class SpatialGrid {
public:
    static constexpr int kCellCount = Cols * Rows;

    struct Cell {
        std::array<int, MaxPerCell> indices{};
        int count = 0;

        std::span<const int> span() const noexcept {
            return std::span<const int>(indices.data(), static_cast<size_t>(count));
        }
    };

    SpatialGrid(float arena_width, float arena_height) noexcept
        : cell_width(arena_width / static_cast<float>(Cols))
        , cell_height(arena_height / static_cast<float>(Rows)) 
        {}

    void clear() noexcept {
        for (auto& cell : cells_) {
            cell.count = 0;
        }
    }

    int col_for_x(float x) const noexcept {
        return std::clamp(static_cast<int>(x / cell_width), 0, Cols - 1);
    }

    int row_for_y(float y) const noexcept {
        return std::clamp(static_cast<int>(y / cell_height), 0, Rows - 1);
    }

    void insert(Vector2 pos, int entity_index) noexcept {
        const int c = col_for_x(pos.x);
        const int r = row_for_y(pos.y);
        auto& cell = cells_[static_cast<size_t>(r * Cols + c)];
        if (cell.count < MaxPerCell) {
            cell.indices[static_cast<size_t>(cell.count++)] = entity_index;
        }
    }

    std::span<const int> cell_span(int col, int row) const noexcept {
        if (col < 0 || col >= Cols || row < 0 || row >= Rows) {
            return {};
        }
        return cells_[static_cast<size_t>(row * Cols + col)].span();
    }

    template <typename Visitor>
    void visit_neighbours(Vector2 pos, Visitor&& visitor) const {
        const int center_c = col_for_x(pos.x);
        const int center_r = row_for_y(pos.y);

        const int min_c = std::max(0, center_c - 1);
        const int max_c = std::min(Cols - 1, center_c + 1);
        const int min_r = std::max(0, center_r - 1);
        const int max_r = std::min(Rows - 1, center_r + 1);

        for (int r = min_r; r <= max_r; ++r) {
            for (int c = min_c; c <= max_c; ++c) {
                std::span<const int> bucket = cell_span(c, r);
                for (int idx : bucket) {
                    visitor(idx);
                }
            }
        }
    }

private:
    const float cell_width;
    const float cell_height;
    std::array<Cell, kCellCount> cells_{};
};