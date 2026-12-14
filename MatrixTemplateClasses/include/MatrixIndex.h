// DoppelLib
// MatrixTemplateClasses
// MatrixIndex.h
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 14 2026 by DoppelGengar
// Module file for the MatrixIndex struct.

#include <cstddef>
#include <string>

namespace dppl
{
    //
    struct MatrixIndex
    {
        std::size_t row;
        std::size_t column;

        // 
        constexpr MatrixIndex()
            : row(0uz), column(0uz) {}

        // 
        constexpr MatrixIndex(std::size_t new_row, std::size_t new_column)
            : row(new_row), column(new_column) {}

        // 
        constexpr void setValues(std::size_t new_row, std::size_t new_column)
        {
            row = new_row;
            column = new_column;
        }

        // 
        std::string toString() const
        {
            if (row == static_cast<std::size_t>(-1) || column == static_cast<std::size_t>(-1))
                return "[-1, -1]";

            return "[" + std::to_string(row) + ", " + std::to_string(column) + "]";
        }

        // 
        std::wstring toWString() const
        {
            if (row == static_cast<std::size_t>(-1) || column == static_cast<std::size_t>(-1))
                return L"[-1, -1]";

            return L"[" + std::to_wstring(row) + L", " + std::to_wstring(column) + L"]";
        }

        // 
        constexpr bool operator == (const MatrixIndex& other)
        {
            return (row == other.row && column == other.column);
        }

        // 
        constexpr bool operator != (const MatrixIndex& other)
        {
            return (row != other.row || column != other.column);
        }
    };
}