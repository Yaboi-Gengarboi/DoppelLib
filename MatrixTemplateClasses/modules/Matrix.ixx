// DoppelLib
// MatrixTemplateClasses
// Matrix.ixx
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 14 2026 by DoppelGengar
// Module file for the Matrix template class.

module;

#include "Arithmetic.h"
#include "MatrixIndex.h"

#include <compare>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string>

export module Matrix;

export namespace dppl
{
    // A C++ Template class that functionally acts as a 2-dimensional array, creating a 
    // simple yet efficient and effective way of storing data in a grid.
    // A Matrix has its dimensions known at compile time, which although restrictive,
    // it enables certain optimizations to be made.
    template <typename T, std::size_t Rows, std::size_t Columns> class Matrix
    {
        public:

        using value_type = T;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;

        const static inline MatrixIndex NullIndex = MatrixIndex(static_cast<std::size_t>(-1), static_cast<std::size_t>(-1));

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                       Iterator Class                                      //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        // Simple iterator implementation.
        // This essentially acts as a pointer to the underlying data.
        // Iterates through elements in the order they appear in raw memory.
        class iterator
        {
            pointer _ptr;

            public:

            constexpr iterator(pointer ptr = nullptr) : _ptr(ptr) {}

            constexpr reference operator * ()
            {
                return *_ptr;
            }

            constexpr pointer operator -> ()
            {
                return _ptr;
            }

            constexpr iterator& operator ++ ()
            {
                ++_ptr;
                return *this;
            }

            constexpr iterator operator ++ (int)
            {
                iterator temp = *this;
                ++_ptr;
                return temp;
            }

            constexpr bool operator == (const iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            std::strong_ordering operator <=> (const iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                    Const Iterator Class                                   // 
        ///////////////////////////////////////////////////////////////////////////////////////////////

        // Simple constant iterator implementation.
        // This essentially acts as a const pointer to the underlying data.
        // Iterates through elements in the order they appear in raw memory.
        class const_iterator
        {
            const_pointer _ptr;

            public:

            constexpr const_iterator(const_pointer ptr = nullptr) : _ptr(ptr) {}

            constexpr const_reference operator * () const
            {
                return *_ptr;
            }

            constexpr const_pointer operator -> () const
            {
                return _ptr;
            }

            constexpr iterator& operator ++ ()
            {
                ++_ptr;
                return *this;
            }

            constexpr iterator operator ++ (int)
            {
                iterator temp = *this;
                ++_ptr;
                return temp;
            }

            constexpr bool operator == (const const_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const const_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const const_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const const_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const const_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const const_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            std::strong_ordering operator <=> (const const_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                                  Reverse Iterator Class                                   //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        // Simple reverse iterator implementation.
        // This essentially acts as a reverse pointer to the underlying data.
        // Iterates through elements in the opposite order they appear in raw memory.
        class reverse_iterator
        {
            pointer _ptr;

            public:

            constexpr reverse_iterator(pointer ptr = nullptr) : _ptr(ptr) {}

            constexpr reference operator * ()
            {
                return *_ptr;
            }

            constexpr const_pointer operator -> ()
            {
                return _ptr;
            }

            constexpr reverse_iterator& operator ++ ()
            {
                --_ptr;
                return *this;
            }

            constexpr reverse_iterator operator ++ (int)
            {
                reverse_iterator temp = *this;
                --_ptr;
                return temp;
            }

            constexpr bool operator == (const reverse_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const reverse_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const reverse_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const reverse_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const reverse_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const reverse_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            std::strong_ordering operator <=> (const reverse_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                              Const Reverse Iterator Class                                 //                               
        ///////////////////////////////////////////////////////////////////////////////////////////////

        // Simple constant reverse iterator implementation.
        // This essentially acts as a reverse const pointer to the underlying data.
        // Iterates through elements in the opposite order they appear in raw memory.
        class const_reverse_iterator
        {
            const_pointer _ptr;

            public:

            constexpr const_reverse_iterator(const_pointer ptr = nullptr) : _ptr(ptr) {}

            constexpr const_reference operator * () const
            {
                return *_ptr;
            }

            constexpr const_pointer operator -> () const
            {
                return _ptr;
            }

            constexpr const_reverse_iterator& operator ++ ()
            {
                --_ptr;
                return *this;
            }

            constexpr const_reverse_iterator operator ++ (int)
            {
                const_reverse_iterator temp = *this;
                --_ptr;
                return temp;
            }

            constexpr bool operator == (const const_reverse_iterator& other) const
            {
                return _ptr == other._ptr;
            }

            constexpr bool operator != (const const_reverse_iterator& other) const
            {
                return _ptr != other._ptr;
            }

            constexpr bool operator < (const const_reverse_iterator& other) const
            {
                return _ptr < other._ptr;
            }

            constexpr bool operator <= (const const_reverse_iterator& other) const
            {
                return _ptr <= other._ptr;
            }

            constexpr bool operator > (const const_reverse_iterator& other) const
            {
                return _ptr > other._ptr;
            }

            constexpr bool operator >= (const const_reverse_iterator& other) const
            {
                return _ptr >= other._ptr;
            }

            std::strong_ordering operator <=> (const const_reverse_iterator& other) const
            {
                return _ptr <=> other._ptr;
            }
        };

        ///////////////////////////////////////////////////////////////////////////////////////////////
        //                              Private Variables and Functions                              //
        ///////////////////////////////////////////////////////////////////////////////////////////////

        private:

        pointer _data = nullptr;

        // Allocates memory and assigns it to the _data pointer.
        // If the Rows or Columns are set to 0, no memory is allocated.
        void _allocateMemory()
        {
            if (Rows == 0uz || Columns == 0uz)
                _data = nullptr;
            else
                _data = new value_type[Rows * Columns];
        }

        // Deallocates the memory assigned to the _data pointer.
        // The _data pointer is then set to nullptr.
        void _deallocateMemory() noexcept
        {
            delete[] _data;
            _data = nullptr;
        }

        // 
        constexpr void _copyData(const_pointer copyFromPtr, size_type position, size_type length)
        {
            if (copyFromPtr == nullptr)
                return;

            const size_type begin_index = position;
            const size_type end_index = position + length;

            for (size_type i = begin_index; i < end_index; ++i)
                _data[i] = copyFromPtr[i];
        }

        // 
        void _annexData(pointer& moveFromPtr)
        {
            if (moveFromPtr == nullptr)
                return;

            _deallocateMemory();
            _data = moveFromPtr;
            moveFromPtr = nullptr;
        }

        // 
        constexpr void _swapData(pointer& swapWithPtr)
        {
            pointer copy_ptr = _data;
            _data = swapWithPtr;
            swapWithPtr = copy_ptr;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                   Constructors, Assignment Operators and Destructor                   //
        ///////////////////////////////////////////////////////////////////////////////////////////

        public:

        // Default constructor.
        // Creates an empty Matrix.
        Matrix()
        {
            _allocateMemory();
        }

        // value_type constructor.
        // Sets every element of the Matrix to value.
        Matrix(const_reference value)
        {
            _allocateMemory();

            if (_data)
            {
                for (size_type i = 0uz; i < size(); ++i)
                    _data[i] = value;
            }
        }

        // 2-dimensional std::initializer_list constructor.
        // Copies elements from the 2-dimensional std::initializer_list to the Matrix.
        Matrix(std::initializer_list<std::initializer_list<value_type>> matrix)
        {
            _allocateMemory();
            size_type index = 0uz;

            if (_data)
            {
                for (const std::initializer_list<value_type> row : matrix)
                {
                    for (const_reference value : row)
                    {
                        _data[index] = value;
                        ++index;
                    }
                }
            }
        }

        // Copies the elements from the given block of memory to the Matrix.
        // Does nothing if the given pointer is nullptr.
        Matrix(const_pointer data)
        {
            _allocateMemory();
            _copyData(data);
        }

        // Copy constructor.
        // Copies the elements from the other Matrix to the elements of this one.
        Matrix(const Matrix& other)
        {
            _allocateMemory();
            _copyData(other._data);
        }

        // Move constructor.
        // Moves the data from the given Matrix to this one.
        Matrix(Matrix&& other) noexcept
        {
            _data = other._data;
            other._data = nullptr;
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

            if (_data)
            {
                for (const std::initializer_list<value_type> row : matrix)
                {
                    for (const_reference value : row)
                    {
                        setElement(index, value);
                        ++index;
                    }
                }
            }

            return *this;
        }

        // Copy assignment operator.
        Matrix& operator = (const Matrix& other) noexcept
        {
            _copyData(other);
            return *this;
        }

        // Move assignment operator.
        Matrix& operator = (Matrix&& other) noexcept
        {
            _annexData(other);
            return *this;
        }

        // Destructor.
        // Deallocates the memory assigned to the Matrix.
        ~Matrix() noexcept
        {
            _deallocateMemory();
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
        // Throws a std::out_of_range if given an invalid index.
        reference getElementSafe(size_type n)
        {
            if (n >= size())
            {
                std::string error_message = "Invalid element index: " + std::to_string(n) + " (Element count is: " + std::to_string(size()) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[n];
        }

        // Returns the element at the given index of the Matrix.
        // Throws a std::out_of_range if given an invalid index.
        const_reference getElementSafe(size_type n) const
        {
            if (n >= size())
            {
                std::string error_message = "Invalid element index: " + std::to_string(n) + " (Element count is: " + std::to_string(size()) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[n];
        }

        // Returns the element at the given index of the Matrix.
        // Throws a std::out_of_range if given an invalid index.
        reference getElementSafe(size_type row, size_type column)
        {
            if (row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[getElementIndex(row, column)];
        }

        // Returns the element at the given index of the Matrix.
        // Throws a std::out_of_range if given an invalid index.
        const_reference getElementSafe(size_type row, size_type column) const
        {
            if (row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[getElementIndex(row, column)];
        }

        // Returns the element at the given index of the Matrix.
        // Throws a std::out_of_range if given an invalid index.
        reference getElementSafe(const MatrixIndex& index)
        {
            if (index.row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(index.row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (index.column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(index.column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[getElementIndex(index)];
        }

        // Returns the element at the given index of the Matrix.
        // Throws a std::out_of_range if given an invalid index.
        const_reference getElementSafe(const MatrixIndex& index) const
        {
            if (index.row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(index.row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (index.column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(index.column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }

            return _data[getElementIndex(index)];
        }

        // Sets the element at the given index to the given value.
        // Throws a std::out_of_range if given an invalid index.
        void setElementSafe(size_type n, const_reference value)
        {
            if (n >= size())
            {
                std::string error_message = "Invalid element index: " + std::to_string(n) + " (Element count is: " + std::to_string(size()) + ")";
                throw std::out_of_range(error_message);
            }

            _data[n] = value;
        }

        // Sets the element at [row][col] to the given value.
        // Throws a std::out_of_range if given an invalid index.
        void setElementSafe(size_type row, size_type column, const_reference value)
        {
            if (row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }

            _data[getElementIndex(row, column)] = value;
        }

        // Sets the element at the given to the given value.
        // Throws a std::out_of_range if given an invalid index.
        void setElementSafe(const MatrixIndex& index, const_reference value)
        {
            if (index.row >= Rows)
            {
                std::string error_message = "Invalid row index: " + std::to_string(index.row) + " (Row count is: " + std::to_string(Rows) + ")";
                throw std::out_of_range(error_message);
            }
            if (index.column >= Columns)
            {
                std::string error_message = "Invalid column index: " + std::to_string(index.column) + " (Column count is: " + std::to_string(Columns) + ")";
                throw std::out_of_range(error_message);
            }
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                Pointers and Iterators                                 //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the pointer of the data of the Matrix.
        constexpr pointer getData() noexcept
        {
            return _data;
        }

        // Returns the pointer of the data of the Matrix.
        constexpr const_pointer getData() const noexcept
        {
            return _data;
        }

        // Returns the pointer to 1 past the end of the data of the Matrix.
        constexpr pointer getDataEnd() noexcept
        {
            return _data + size();
        }

        // Returns the pointer of 1 past the end of the data of the Matrix.
        constexpr const_pointer getDataEnd() const noexcept
        {
            return _data + size();
        }

        // Returns the last index of the Matrix.
        //constexpr MatrixIndex getLastIndex() const
        //{ return MatrixIndex(Rows - 1, Columns - 1); }

        // Returns an iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr iterator begin() noexcept
        {
            return iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator begin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator cbegin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns an iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr iterator end() noexcept
        {
            return iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator end() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_iterator cend() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr reverse_iterator rbegin() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data + size() - 1uz);
        }

        // Returns a constant reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator rbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1uz);
        }

        // Returns a constant reverse iterator pointing to the last element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator crbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1uz);
        }

        // Returns a reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr reverse_iterator rend() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data - 1uz);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator rend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1uz);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the Matrix.
        // Returns a nullptr iterator if the Matrix is empty.
        constexpr const_reverse_iterator crend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1uz);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                              Copy and Move Functions                                  //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Copies the elements from the other Matrix to the elements of this one.
        constexpr void copyFrom(const Matrix& other) noexcept
        {
            _copyData(other._data, 0uz, size());
        }

        // Copies the elements from the given block of memory to the Matrix.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyFrom(const_pointer data)
        {
            _copyData(data, 0uz, size());
        }

        // Copies the elements from this Matrix to the elements of the other one.
        constexpr void copyTo(Matrix& other) const noexcept
        {
            other._copyData(_data, 0uz, size());
        }

        // Copies the elements from this Matrix to the given block of memory.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyTo(const_pointer data) const
        {
            if (_data && data)
            {
                for (size_type i = 0uz; i < size(); ++i)
                    data[i] = _data[i];
            }
        }

        // Moves the data from the given Matrix to this one.
        // Deallocates the currently assigned memory.
        constexpr void moveFrom(Matrix& other) noexcept
        {
            _deallocateMemory();
            _data = other._data;
            other._data = nullptr;
        }

        // Moves the data from the given block of memory to this Matrix.
        // Deallocates the currently assigned memory.
        void moveFrom(const_pointer data) noexcept
        {
            _annexData(data);
        }

        // Swaps the data of this Matrix with the given one.
        constexpr void swapWith(Matrix& other) noexcept
        {
            _swapData(other._data);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                   Misc Functions                                      //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the index of an element matching the given value.
        // If no element is found, this returns MatrixIndex::NullIndex.
        MatrixIndex find(const_reference value) const noexcept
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