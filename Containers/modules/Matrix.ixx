// DoppelLib
// Containers
// Matrix.ixx
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 25 2026 by DoppelGengar
// Module file for the Matrix template class.

module;

#include "Arithmetic.h"
#include "MatrixIndex.h"

#include <compare>
#include <concepts>
#include <cstddef>
#include <expected>
#include <initializer_list>
#include <string>

export module Matrix;

import HeapArray;

export namespace dppl
{
    // A C++ Template class that functionally acts as a 2-dimensional array, creating a 
    // simple yet efficient and effective way of storing data in a grid.
    // A Matrix has its dimensions known at compile time, which although restrictive,
    // it enables certain optimizations to be made.
    template <std::semiregular T, std::size_t Rows, std::size_t Columns> class Matrix
    {
        public:

        using value_type = T;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;
        using iterator = HeapArray<T, Rows * Columns>::iterator;
        using const_iterator = HeapArray<T, Rows* Columns>::const_iterator;
        using reverse_iterator = HeapArray<T, Rows* Columns>::reverse_iterator;
        using const_reverse_iterator = HeapArray<T, Rows* Columns>::const_reverse_iterator;
        using expected_reference = std::expected<reference, std::string>;
        using expected_const_reference = std::expected<const_reference, std::string>;

        private:

        HeapArray<T, Rows * Columns> _data;

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                   Constructors, Assignment Operators and Destructor                   //
        ///////////////////////////////////////////////////////////////////////////////////////////

        public:

        // Default constructor.
        // Creates an empty Matrix.
        Matrix() : _data(true) { }

        // value_type constructor.
        // Sets every element of the Matrix to value.
        Matrix(const_reference value) : _data(value) {}

        // 2-dimensional std::initializer_list constructor.
        // Copies elements from the 2-dimensional std::initializer_list to the Matrix.
        Matrix(std::initializer_list<std::initializer_list<value_type>> matrix)
        {
            size_type index = 0uz;
            
            for (const std::initializer_list<value_type> row : matrix)
            {
                for (const_reference value : row)
                {
                    if (index < Rows * Columns)
                    {
                        _data[index] = value;
                        ++index;
                    }
                    else
                        return;
                }
            }
        }

        // Constructs the Matrix from another type of Matrix.
        // This constructor doesn't replace the copy constructor, it's called only when U != T.
        template <typename U>
        explicit Matrix(const Matrix<U, Rows, Columns>& other)
        {
            if (_data != nullptr && other._data != nullptr)
            {
                for (size_type row_index = 0uz; row_index < Rows; ++row_index)
                {
                    for (size_type column_index = 0uz; column_index < Columns; ++column_index)
                        setElement(row_index, column_index, static_cast<T>(other.getElement(row_index, column_index)));
                }
            }
        }

        // 2-dimensional std::initializer_list assignment operator.
        // Copies elements from the 2-dimensional std::initializer_list to the Matrix.
        Matrix& operator = (std::initializer_list<std::initializer_list<value_type>> matrix)
        {
            size_type index = 0uz;

            for (const std::initializer_list<value_type> row : matrix)
            {
                for (const_reference value : row)
                {
                    if (index < Rows * Columns)
                    {
                        _data[index] = value;
                        ++index;
                    }
                    else
                        return *this;
                }
            }

            return *this;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                    Size Functions                                     //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the amount of elements of the Matrix.
        constexpr size_type size() const noexcept
        {
            return Rows * Columns;
        }

        // Returns the amount of rows of the Matrix.
        constexpr size_type rowCount() const noexcept
        {
            return Rows;
        }

        // Returns the amount of columns of the Matrix.
        constexpr size_type columnCount() const noexcept
        {
            return Columns;
        }

        // Returns the size of each row of the Matrix.
        constexpr size_type rowSize() const noexcept
        {
            return Columns;
        }

        // Returns the size of each column of the Matrix.
        constexpr size_type columnSize() const noexcept
        {
            return Rows;
        }

        // Returns the last index of the Matrix.
        constexpr MatrixIndex lastIndex() const noexcept
        {
            return MatrixIndex(Rows - 1uz, Columns - 1uz);
        }

        // Returns the internal offset of the element of the Matrix at the given row and column.
        constexpr size_type getElementIndex(size_type row_index, size_type column_index) const noexcept
        {
            return (row_index * Columns) + column_index;
        }

        // Returns the internal offset of the element of the Matrix at the given index.
        constexpr size_type getElementIndex(const MatrixIndex& index) const noexcept
        {
            return (index.row * Columns) + index.column;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                               Element Access Functions                                //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the element at the given index of the Matrix.
        // Does NOT perform bounds-checking.
        constexpr reference getElement(size_type n)
        {
            return _data[n];
        }

        // Returns the element at the given index of the Matrix.
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(size_type n) const
        {
            return _data[n];
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr reference getElement(size_type row, size_type column)
        {
            return _data[getElementIndex(row, column)];
        }

        // Returns the element at the given index of the Matrix.
        // Does NOT perform bounds-checking.
        constexpr reference getElement(const MatrixIndex& index)
        {
            return _data[getElementIndex(index)];
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(size_type row, size_type column) const
        {
            return _data[getElementIndex(row, column)];
        }

        // Returns the element at the given index of the Matrix.
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(const MatrixIndex& index) const
        {
            return _data[getElementIndex(index)];
        }

        // Sets the element at the given index to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(size_type n, const_reference value)
        {
            _data[n] = value;
        }

        // Sets the element at [row][col] to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(size_type row, size_type column, const_reference value)
        {
            _data[getElementIndex(row, column)] = value;
        }

        // Sets the element at [row][col] to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(const MatrixIndex& index, const_reference value)
        {
            _data[getElementIndex(index)] = value;
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference getElementSafe(size_type index)
        {
            return _data.getElementSafe(index);
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference getElementSafe(size_type index) const
        {
            return _data.getElementSafe(index);
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference getElementSafe(size_type row, size_type column)
        {
            return _data.getElementSafe(getElementIndex(row, column));
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference getElementSafe(size_type row, size_type column) const
        {
            return _data.getElementSafe(getElementIndex(row, column));
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference getElementSafe(const MatrixIndex& index)
        {
            return _data.getElementSafe(getElementIndex(index));
        }

        // Returns the element at the given index of the Matrix.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference getElementSafe(const MatrixIndex& index) const
        {
            return _data.getElementSafe(getElementIndex(index));
        }

        // Sets the element at the given index to the given value.
        // Returns true if the operation was successful.
        // Returns false if unsuccessful.
        bool setElementSafe(size_type index, const_reference value)
        {
            return _data.setElementSafe(index, value);
        }

        // Sets the element at the given index to the given value.
        // Returns true if the operation was successful.
        // Returns false if unsuccessful.
        bool setElementSafe(size_type row, size_type column, const_reference value)
        {
            return _data.setElementSafe(getElementIndex(row, column), value);
        }

        // Sets the element at the given index to the given value.
        // Returns true if the operation was successful.
        // Returns false if unsuccessful.
        void setElementSafe(const MatrixIndex& index, const_reference value)
        {
            return _data.setElementSafe(getElementIndex(index), value);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                Pointers and Iterators                                 //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the pointer of the data of the Matrix.
        constexpr pointer getData() noexcept
        {
            return _data.getData();
        }

        // Returns the pointer of the data of the Matrix.
        constexpr const_pointer getData() const noexcept
        {
            return _data.getData();
        }

        // Returns the pointer to 1 past the end of the data of the Matrix.
        constexpr pointer getDataEnd() noexcept
        {
            return _data.getDataEnd();
        }

        // Returns the pointer of 1 past the end of the data of the Matrix.
        constexpr const_pointer getDataEnd() const noexcept
        {
            return _data.getDataEnd();
        }

        // Returns an iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr iterator begin() noexcept
        {
            return _data.begin();
        }

        // Returns a constant iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator begin() const noexcept
        {
            return _data.cbegin();
        }

        // Returns a constant iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator cbegin() const noexcept
        {
            return _data.cbegin();
        }

        // Returns an iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr iterator end() noexcept
        {
            return _data.end();
        }

        // Returns a constant iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator end() const noexcept
        {
            return _data.cend();
        }

        // Returns a constant iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator cend() const noexcept
        {
            return _data.cend();
        }

        // Returns a reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr reverse_iterator rbegin() noexcept
        {
            return _data.rbegin();
        }

        // Returns a constant reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator rbegin() const noexcept
        {
            return _data.crbegin();
        }

        // Returns a constant reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator crbegin() const noexcept
        {
            return _data.crbegin();
        }

        // Returns a reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr reverse_iterator rend() noexcept
        {
            return _data.rend();
        }

        // Returns a constant reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator rend() const noexcept
        {
            return _data.crend();
        }

        // Returns a constant reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator crend() const noexcept
        {
            return _data.crend();
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                              Copy and Move Functions                                  //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Copies the elements from the other Matrix to the elements of this one.
        constexpr void copyFrom(const Matrix& other) noexcept
        {
            _data.copyFrom(other._data);
        }

        // Copies the elements from the given block of memory to the Matrix.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyFrom(const_pointer data)
        {
            _data.copyFrom(data);
        }

        // Copies the elements from this Matrix to the elements of the other one.
        constexpr void copyTo(Matrix& other) const noexcept
        {
            _data.copyTo(other._data);
        }

        // Copies the elements from this Matrix to the given block of memory.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyTo(const_pointer data) const
        {
            _data.copyTo(data);
        }

        // Moves the data from the given Matrix to this one.
        // Deallocates the currently assigned memory.
        constexpr void moveFrom(Matrix& other) noexcept
        {
            _data.moveFrom(other._data);
        }

        // Moves the data from the given block of memory to this Matrix.
        // Deallocates the currently assigned memory.
        void moveFrom(const_pointer data) noexcept
        {
            _data.moveFrom(data);
        }

        // Swaps the data of this Matrix with the given one.
        constexpr void swapWith(Matrix& other) noexcept
        {
            _data.swapWith(other._data);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                   Misc Functions                                      //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Locates the given value and returns an iterator pointing to it.
        // Returns the end iterator if the value is not found.
        constexpr iterator find(const_reference value) noexcept
        {
            return _data.find(value);
        }

        // Locates the given value and returns a const_iterator pointing to it.
        // Returns the end iterator if the value is not found.
        constexpr const_iterator find(const_reference value) const noexcept
        {
            return _data.find(value);
        }

        // Returns the index of an element matching the given value.
        // If no element is found, this returns NullIndex.
        constexpr MatrixIndex findIndex(const_reference value) const noexcept
        {
            for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
            {
                for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                {
                    if (getElement(row_index, column_index) == value)
                        return MatrixIndex(row_index, column_index);
                }
            }

            return NullIndex;
        }

        // 
        template<std::size_t NewRows, std::size_t NewColumns>
        Matrix<T, NewRows, NewColumns> submatrix(const MatrixIndex& start_index) const
        {
            Matrix<T, NewRows, NewColumns> new_matrix;
            constexpr std::size_t row_end = (start_index.row + NewRows > Rows) ? Rows - start_index.row : start_index.row + NewRows;
            constexpr std::size_t column_end = (start_index.column + NewColumns > Columns) ? Columns - start_index.row : start_index.row + NewColumns;

            for (std::size_t row_index = start_index.row; row_index < row_end; ++row_index)
            {
                for (std::size_t column_index = start_index.column; column_index < column_end; ++column_index)
                    new_matrix.setElement(row_index, column_index, getElement(row_index, column_index));
            }

            return new_matrix;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                            Indexing Operator Overloads                                //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the element at the given index the Matrix.
        // Does NOT perform bounds-checking.
        constexpr reference operator [] (size_type index)
        {
            return getElement(index);
        }

        // Returns the element at the given index the Matrix.
        // Does NOT perform bounds-checking.
        constexpr const_reference operator [] (size_type index) const
        {
            return getElement(index);
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr reference operator [] (size_type row, size_type column)
        {
            return getElement(row, column);
        }

        // Returns the element at [row][col].
        // Does NOT perform bounds-checking.
        constexpr const_reference operator [] (size_type row, size_type column) const
        {
            return getElement(row, column);
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference operator () (size_type index)
        {
            return getElementSafe(index);
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference operator () (size_type index) const
        {
            return getElementSafe(index);
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference operator () (size_type row, size_type column)
        {
            return getElementSafe(row, column);
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference operator () (size_type row, size_type column) const
        {
            return getElementSafe(row, column);
        }
    };

    ///////////////////////////////////////////////////////////////////////////////////////////
    //                                  Helper Functions                                     //
    ///////////////////////////////////////////////////////////////////////////////////////////

    // Returns the determinant of the 2x2 Matrix formed as
    // {  a,  b  }
    // {  c,  d  }
    template <arithmetic T>
    constexpr T calculate_determinant(T a, T b, T c, T d) noexcept
    {
        return (a * d) - (b * c);
    }

    // Returns the determinant of the 2x2 Matrix.
    template <arithmetic T>
    T calculate_determinant(const Matrix<T, 2uz, 2uz>& M) noexcept
    {
        return (M[0uz, 0uz] * M[1uz, 1uz]) - (M[1uz, 0uz] * M[0uz, 1uz]);
    }

    // Returns the determinant of the 3x3 Matrix.
    template <arithmetic T>
    T calculate_determinant(const Matrix<T, 3uz, 3uz>& M) noexcept
    {
        T A = M[0uz, 0uz] * calculate_determinant(M[1uz, 1uz], M[1uz, 2uz], M[2uz, 1uz], M[2uz, 2]);
        T B = M[0uz, 1uz] * calculate_determinant(M[1uz, 0uz], M[1uz, 2uz], M[2uz, 0uz], M[2uz, 2]);
        T C = M[0uz, 2uz] * calculate_determinant(M[1uz, 0uz], M[1uz, 1uz], M[2uz, 0uz], M[2uz, 1]);

        return A - B + C;
    }

    // Returns the determinant of the 4x4 Matrix.
    template <arithmetic T>
    T calculate_determinant(const Matrix<T, 4uz, 4uz>& M)
    {
        Matrix<T, 3uz, 3uz> A =
        {
            { M[1uz, 1uz], M[1uz, 2uz], M[1uz, 3uz] },
            { M[2uz, 1uz], M[2uz, 2uz], M[2uz, 3uz] },
            { M[3uz, 1uz], M[3uz, 2uz], M[3uz, 3uz] }
        };

        Matrix<T, 3uz, 3uz> B =
        {
            { M[1uz, 0uz], M[1uz, 2uz], M[1uz, 3uz] },
            { M[2uz, 0uz], M[2uz, 2uz], M[2uz, 3uz] },
            { M[3uz, 0uz], M[3uz, 2uz], M[3uz, 3uz] }
        };

        Matrix<T, 3uz, 3uz> C =
        {
            { M[1uz, 0uz], M[1uz, 1uz], M[1uz, 3uz] },
            { M[2uz, 0uz], M[2uz, 1uz], M[2uz, 3uz] },
            { M[3uz, 0uz], M[3uz, 1uz], M[3uz, 3uz] }
        };

        Matrix<T, 3uz, 3uz> D =
        {
            { M[1uz, 0uz], M[1uz, 1uz], M[1uz, 2uz] },
            { M[2uz, 0uz], M[2uz, 1uz], M[2uz, 2uz] },
            { M[3uz, 0uz], M[3uz, 1uz], M[3uz, 2uz] }
        };

        return M[0uz, 0uz] * calculate_determinant(A) - M[0uz, 1uz] * calculate_determinant(B) + M[0uz, 2uz] * calculate_determinant(C) - M[0uz, 3uz] * calculate_determinant(D);
    }

    // Adds the two given Matrix objects and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> add(const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        Matrix<T, Rows, Columns> C(A);

        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            C[i] += B[i];

        return C;
    }

    // Adds the given Matrix A onto the given Matrix B and returns B. 
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr Matrix<T, Rows, Columns>& addTo(const Matrix<T, Rows, Columns>& A, Matrix<T, Rows, Columns>& B)
    {
        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            B[i] += A[i];

        return B;
    }

    // Subtracts the given Matrix B from the given Matrix A and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr Matrix<T, Rows, Columns> subtract(const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        Matrix<T, Rows, Columns> C(A);

        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            C[i] -= B[i];

        return C;
    }

    // Subtracts the given Matrix A from the given Matrix B and returns B.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    constexpr Matrix<T, Rows, Columns>& subtractFrom(const Matrix<T, Rows, Columns>& A, Matrix<T, Rows, Columns>& B)
    {
        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            B[i] -= A[i];

        return B;
    }

    // Multiplies every element of the given Matrix A by the given scalar value B and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    constexpr Matrix<T, Rows, Columns> multiply(const Matrix<T, Rows, Columns>& A, U B)
    {
        Matrix<T, Rows, Columns> C(A);

        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            C[i] *= static_cast<T>(B);

        return C;
    }

    // Multiplies every element of the given Matrix A by the given scalar value B and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns>& multiplyBy(Matrix<T, Rows, Columns>& A, U B)
    {
        for (std::size_t i = 0uz; i <= Rows * Columns; ++i)
            A[i] *= static_cast<T>(B);

        return A;
    }

    ///////////////////////////////////////////////////////////////////////////////////////////
    //                                 Operator Overloads                                    //
    ///////////////////////////////////////////////////////////////////////////////////////////

    // Overload of binary operator == 
    // Returns true if every element of Matrix A and Matrix B match.
    template <std::equality_comparable T, std::size_t Rows, std::size_t Columns>
    constexpr bool operator == (const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B) noexcept
    {
        for (std::size_t i = 0uz; i < Rows * Columns; ++i)
        {
            if (A[i] != B[i])
                return false;
        }

        return true;
    }

    // Overload of binary operator != 
    // Returns true if any element of Matrix A and Matrix B do not match.
    template <std::equality_comparable T, std::size_t Rows, std::size_t Columns>
    constexpr bool operator != (const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B) noexcept
    {
        for (std::size_t i = 0uz; i < Rows * Columns; ++i)
        {
            if (A[i] != B[i])
                return true;
        }

        return false;
    }

    // Overload of unary operator -
    // Returns a negated copy of the given Matrix.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> operator - (const Matrix<T, Rows, Columns>& A)
    {
        Matrix<T, Rows, Columns> M;

        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] = A[row_index, column_index] * static_cast<T>(-1);
        }

        return M;
    }

    // Overload of binary operator +
    // Adds the two given Matrix objects and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> operator + (const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        Matrix<T, Rows, Columns> M;

        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] = A[row_index, column_index] + B[row_index, column_index];
        }

        return M;
    }

    // Overload of binary operator -
    // Subtracts the given Matrix B from the given Matrix A and returns the result.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> operator - (const Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        Matrix<T, Columns, Rows> M;

        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] = A[row_index, column_index] - B[row_index, column_index];
        }

        return M;
    }

    // Overload of binary operator *
    // Multiplies every element of the given Matrix by the given scalar value and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> operator * (const Matrix<T, Rows, Columns>& A, U scalar)
    {
        Matrix<T, Columns, Rows> M;

        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] = A[row_index, column_index] * scalar;
        }

        return M;
    }

    // Overload of binary operator /
    // Divides every element of the given Matrix by the given scalar value and returns the result.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns> operator / (const Matrix<T, Rows, Columns>& A, U scalar)
    {
        Matrix<T, Columns, Rows> M;

        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] = A[row_index, column_index] / scalar;
        }

        return M;
    }

    // Overload of binary operator +=
    // Adds the given Matrix B onto the given Matrix A and returns A.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns>& operator += (Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                A[row_index, column_index] += B[row_index, column_index];
        }

        return A;
    }

    // Overload of binary operator -=
    // Subtracts the given Matrix B from the given Matrix A and returns A.
    template <arithmetic T, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns>& operator -= (Matrix<T, Rows, Columns>& A, const Matrix<T, Rows, Columns>& B)
    {
        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                A[row_index, column_index] -= B[row_index, column_index];
        }

        return A;
    }

    // Overload of binary operator *=
    // Multiplies every element of the given Matrix A by the given scalar value and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns>& operator *= (Matrix<T, Rows, Columns>& M, U scalar)
    {
        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] *= scalar;
        }

        return M;
    }

    // Overload of binary operator /=
    // Divides every element of the given Matrix A by the given scalar value and returns A.
    template <arithmetic T, arithmetic U, std::size_t Rows, std::size_t Columns>
    Matrix<T, Rows, Columns>& operator /= (Matrix<T, Rows, Columns>& M, U scalar)
    {
        for (std::size_t row_index = 0uz; row_index < Rows; ++row_index)
        {
            for (std::size_t column_index = 0uz; column_index < Columns; ++column_index)
                M[row_index, column_index] /= scalar;
        }

        return M;
    }
}