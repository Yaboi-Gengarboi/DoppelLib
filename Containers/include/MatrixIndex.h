// DoppelLib
// Containers
// MatrixIndex.h
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 25 2026 by DoppelGengar
// Header file for the MatrixIndex struct.

#include <array>
#include <cstddef>
#include <string>

namespace dppl
{
    // Simple struct acting as a row-column index of a Matrix.
    // Useful for element lookup and referencing.
    struct MatrixIndex
    {
        std::size_t row;
        std::size_t column;

        // 
        constexpr MatrixIndex() noexcept 
            : row(0uz), column(0uz) {}

        // 
        constexpr MatrixIndex(std::size_t new_row, std::size_t new_column) noexcept 
            : row(new_row), column(new_column) {}

        // 
        constexpr MatrixIndex(const std::size_t (&arr)[2uz]) noexcept 
            : row(arr[0]), column(arr[1]) {}

        // 
        constexpr MatrixIndex(const std::array<std::size_t, 2>& arr) noexcept 
            : row(arr[0]), column(arr[1]) {}

        // 
        constexpr void setValues(std::size_t new_row, std::size_t new_column)
        {
            row = new_row;
            column = new_column;
        }
    };

    // 
    constexpr std::array<std::size_t, 2uz> to_array(const MatrixIndex& index) noexcept
    {
        std::array<std::size_t, 2uz> arr = { index.row, index.column };
        return arr;
    }

    // 
    inline std::string to_string(const MatrixIndex& index)
    {
        return "[" + std::to_string(index.row) + ", " + std::to_string(index.column) + "]";
    }

    // 
    inline std::wstring to_wstring(const MatrixIndex& index)
    {
        return L"[" + std::to_wstring(index.row) + L", " + std::to_wstring(index.column) + L"]";
    }

    // 
    constexpr bool operator == (const MatrixIndex& A, const MatrixIndex& B) noexcept 
    {
        return (A.row == B.row && A.column == B.column);
    }

    // 
    constexpr bool operator != (const MatrixIndex& A, const MatrixIndex& B) noexcept
    {
        return (A.row != B.row || A.column != B.column);
    }

    // 
    inline constexpr MatrixIndex NullIndex(static_cast<std::size_t>(-1), static_cast<std::size_t>(-1));
}