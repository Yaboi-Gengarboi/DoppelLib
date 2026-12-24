// DoppelLib
// Containers
// HeapArray.ixx
// Created on Dec 14 2026 by DoppelGengar
// Last modified on Dec 24 2026 by DoppelGengar
// Module file for the HeapArray template class

module;

#include <concepts>
#include <cstddef>
#include <expected>
#include <initializer_list>
#include <string>

export module HeapArray;

import UtilityFunctions;

export namespace dppl
{
    // This template class serves as a fixed-size container.
    // This acts very much like a std::array, with the exception that it manages its own memory on the heap.
    // A HeapArray can only contain elements that satisfy the std::semiregular concept, meaning the type
    // is both copyable and default constructable.
    template <std::semiregular T, std::size_t Size> class HeapArray
    {
        public:

        using value_type = T;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using const_pointer = const T*;
        using reference = T&;
        using const_reference = const T&;
        using expected_reference = std::expected<reference, std::string>;
        using expected_const_reference = std::expected<const_reference, std::string>;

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

        // Allocates memory for the container.
        // It refrains from default-initializing the data, so it can quickly be overwritten.
        void _allocate()
        {
            if (Size != 0uz)
                _data = new value_type[Size];
        }

        // Allocates memory for the container.
        // It default-initializes the data.
        void _allocateInitialize()
        {
            if (Size != 0uz)
                _data = new value_type[Size]();
        }

        // Allocates memory for the container.
        // It initializes the data with the given value.
        void _allocateInitialize(const_reference value)
        {
            if (Size != 0uz)
                _data = new value_type[Size];

            dppl_fill_n(_data, Size, value);
        }

        // Releases the memory held by the container.
        // Sets the pointer to nullptr to prevent a dangling pointer.
        void _deallocate() noexcept
        {
            delete[] _data;
            _data = nullptr;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                      Constructors, Destructor & Assignment Operators                  //
        ///////////////////////////////////////////////////////////////////////////////////////////

        public:

        // Default constructor.
        HeapArray()
        {
            _allocateInitialize();
        }

        // Value constructor.
        HeapArray(const_reference value)
        {
            _allocateInitialize(value);
        }

        // std::initializer_list constructor.
        HeapArray(std::initializer_list<T> list)
        {
            _allocate();
            size_type length = (list.size() < Size) ? list.size() : Size;
            
            for (size_type i = 0uz; i < length; ++i)
                _data[i] = *(list.begin() + i);
        }

        // Copies the elements from the given block of memory to the HeapArray.
        HeapArray(const_pointer data)
        {
            _allocate();
            dppl_copy_n(data, _data, Size);
        }

        // Copy constructor.
        HeapArray(const HeapArray& other)
        {
            _allocate();
            dppl_copy_n(other._data, _data, Size);
        }

        // Different-type Copy constructor.
        template <typename U>
        explicit HeapArray(const HeapArray<U, Size>& other)
        {
            _allocate();

            for (size_type i = 0uz; i < Size; ++i)
                _data[i] = static_cast<T>(other._data[i]);
        }

        // Move constructor.
        HeapArray(HeapArray&& other) noexcept
        {
            _data = other._data;
            other._data = nullptr;
        }

        // std::initializer_list assignment operator.
        HeapArray& operator = (std::initializer_list<T> elements)
        {
            size_type length = (elements.size() < Size) ? elements.size() : Size;

            for (size_type i = 0uz; i < length; ++i)
                _data[i] = *(elements.begin() + i);

            return *this;
        }

        // Copy assignment operator.
        HeapArray& operator = (const HeapArray& other)
        {
            dppl_copy_n(other._data, _data, Size);
            return *this;
        }

        // Move assignment operator.
        HeapArray& operator = (HeapArray&& other) noexcept
        {
            delete[] _data;
            _data = other._data;
            other._data = nullptr;

            return *this;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                    Size Functions                                     //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the size of the HeapArray.
        constexpr size_type size() const noexcept
        {
            return Size;
        }

        // Returns true if the HeapArray has a size of 0.
        constexpr bool isEmpty() const noexcept
        {
            return Size == 0uz;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                               Element Access Functions                                //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the first element of the HeapArray.
        constexpr reference first()
        {
            return _data[0uz];
        }

        // Returns the first element of the HeapArray.
        constexpr const_reference first() const
        {
            return _data[0uz];
        }

        // Returns the last element of the HeapArray.
        constexpr reference last()
        {
            return _data[Size - 1uz];
        }

        // Returns the last element of the HeapArray.
        constexpr const_reference last() const
        {
            return _data[Size - 1uz];
        }

        // Returns the element at the given index the HeapArray.
		// Does NOT perform bounds-checking.
        constexpr reference getElement(size_type index)
        {
            return _data[index];
        }

        // Returns the element at the given index the HeapArray.
        // Does NOT perform bounds-checking.
        constexpr const_reference getElement(size_type index) const
        {
            return _data[index];
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_reference (may or may not have a reference).
        // Returns std::unexpected if given an invalid index.
        expected_reference getElementSafe(size_type index)
        {
            if (index >= size())
            {
                const std::string error_message = "Invalid element index: " + std::to_string(index) + " (Element count is " + std::to_string(size()) + ")";
                return std::unexpected(error_message);
            }

            return _data[index];
        }

        // Returns the element at the given index of the HeapArray.
        // Returns an expected_const_reference (may or may not have a const_reference).
        // Returns std::unexpected if given an invalid index.
        expected_const_reference getElementSafe(size_type index) const
        {
            if (index >= size())
            {
                const std::string error_message = "Invalid element index: " + std::to_string(index) + " (Element count is " + std::to_string(size()) + ")";
                return std::unexpected(error_message);
            }

            return _data[index];
        }

        // Sets the element at the given index to the given value.
        // Does NOT perform bounds-checking.
        constexpr void setElement(size_type index, const_reference value)
        {
            _data[index] = value;
        }

        // Sets the element at the given index to the given value.
        // Returns true if the operation was successful.
        // Returns false if unsuccessful.
        bool setElementSafe(size_type index, const_reference value)
        {
            if (index >= size())
                return false;

            _data[index] = value;
            return true;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                Pointers and Iterators                                 //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the pointer of the data of the HeapArray.
        constexpr pointer getData() noexcept
        {
            return _data;
        }

        // Returns the pointer of the data of the HeapArray.
        constexpr const_pointer getData() const noexcept
        {
            return _data;
        }

        // Returns the pointer to 1 past the end of the data of the HeapArray.
        constexpr pointer getDataEnd() noexcept
        {
            return _data + size();
        }

        // Returns the pointer of 1 past the end of the data of the HeapArray.
        constexpr const_pointer getDataEnd() const noexcept
        {
            return _data + size();
        }

        // Returns an iterator pointing to the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr iterator begin() noexcept
        {
            return iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_iterator begin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns a constant iterator pointing to the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_iterator cbegin() const noexcept
        {
            return const_iterator(_data);
        }

        // Returns an iterator pointing to one past the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr iterator end() noexcept
        {
            return iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_iterator end() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a constant iterator pointing to one past the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_iterator cend() const noexcept
        {
            return const_iterator(_data + size());
        }

        // Returns a reverse iterator pointing to the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr reverse_iterator rbegin() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data + size() - 1uz);
        }

        // Returns a constant reverse iterator pointing to the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_reverse_iterator rbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1uz);
        }

        // Returns a constant reverse iterator pointing to the last element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_reverse_iterator crbegin() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data + size() - 1uz);
        }

        // Returns a reverse iterator pointing to one before the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr reverse_iterator rend() noexcept
        {
            if (_data == nullptr)
                return reverse_iterator(nullptr);

            return reverse_iterator(_data - 1uz);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_reverse_iterator rend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1uz);
        }

        // Returns a constant reverse iterator pointing to one before the first element of the HeapArray.
        // Returns a nullptr iterator if the HeapArray is empty.
        constexpr const_reverse_iterator crend() const noexcept
        {
            if (_data == nullptr)
                return const_reverse_iterator(nullptr);

            return const_reverse_iterator(_data - 1uz);
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                              Copy and Move Functions                                  //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Copies the elements from the other HeapArray to the elements of this one.
        constexpr void copyFrom(const HeapArray& other) noexcept
        {
            dppl_copy_n(other._data, _data, Size);
        }

        // Copies the elements from the given block of memory to the HeapArray.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyFrom(const_pointer data)
        {
            dppl_copy_n(data, _data, Size);
        }

        // Copies the elements from this HeapArray to the elements of the other one.
        constexpr void copyTo(HeapArray& other) const noexcept
        {
            dppl_copy_n(_data, other._data, Size);
        }

        // Copies the elements from this HeapArray to the given block of memory.
        // Does nothing if the given pointer is nullptr.
        constexpr void copyTo(pointer data) const
        {
            dppl_copy_n(_data, data, Size);

            if (_data && data)
            {
                for (size_type i = 0uz; i < size(); ++i)
                    data[i] = _data[i];
            }
        }

        // Moves the data from the given HeapArray to this one.
        // Deallocates the currently assigned memory.
        constexpr void moveFrom(HeapArray& other) noexcept
        {
            _deallocate();
            _data = other._data;
            other._data = nullptr;
        }

        // Moves the data from the given block of memory to this HeapArray.
        // Deallocates the currently assigned memory.
        void moveFrom(const_pointer data) noexcept
        {
            _deallocate();
            _data = data;
            data = nullptr;
        }

        // Swaps the data of this HeapArray with the given one.
        constexpr void swapWith(HeapArray& other) noexcept
        {
            pointer temp = _data;
            _data = other._data;
            other._data = temp;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                   Misc Functions                                      //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Locates the given value and returns an iterator pointing to it.
        // Returns the end iterator if the value is not found.
        constexpr iterator find(const_reference value) noexcept
        {
            for (iterator iter = begin(); iter != end(); ++iter)
            {
                if (*iter == value)
                    return iter;
            }

            return end();
        }

        // Locates the given value and returns a const_iterator pointing to it.
        // Returns the end iterator if the value is not found.
        constexpr const_iterator find(const_reference value) const noexcept
        {
            for (const_iterator iter = begin(); iter != end(); ++iter)
            {
                if (*iter == value)
                    return iter;
            }

            return cend();
        }

        // Locates the given value and returns its index.
        // Returns std::size_t(-1) if not found;.
        constexpr size_type find_index(const_reference value) const noexcept
        {
            for (std::size_t i = 0uz; i < Size; ++i)
            {
                if (_data[i] == value)
                    return i;
            }

            return static_cast<std::size_t>(-1);
        }

        // Returns a sub-array containing elements starting from the given index.
        template <std::size_t NewSize> 
        HeapArray<T, NewSize> subArray(size_type start_index) const noexcept
        {
            // If either array has a size of 0, return an empty HeapArray.
            // If the start index is past the last element of this array, do the same.
            if (NewSize == 0uz || Size == 0uz || start_index >= size())
                return HeapArray<T, NewSize>();

            // If the sub-array would reach beyond the extent of the base array, 
            // we will only copy elements up to the last possible element.
            size_type end_index = 0uz;

            // The end of the new array will exceed the current one.
            if (start_index + NewSize > Size)
                end_index = Size;
            else // 
                end_index = start_index + NewSize;

            HeapArray<T, NewSize> new_arr;
            std::size_t index = 0uz;

            for (size_type i = start_index; i < end_index; ++i)
            {
                new_arr[index] = _data[i];
                ++index;
            }

            return new_arr;
        }

        ///////////////////////////////////////////////////////////////////////////////////////////
        //                                 Operator Overloads                                    //
        ///////////////////////////////////////////////////////////////////////////////////////////

        // Returns the element at the given index the HeapArray.
        // Does NOT perform bounds-checking.
        constexpr reference operator [] (size_type index)
        {
            return _data[index];
        }

        // Returns the element at the given index the HeapArray.
        // Does NOT perform bounds-checking.
        constexpr const_reference operator [] (size_type index) const
        {
            return _data[index];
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
    };

    // Overload of binary operator ==
    template <std::regular T, std::size_t N>
    bool operator == (const HeapArray<T, N>& A, const HeapArray<T, N>& B)
    {
        for (std::size_t i = 0; i < N; ++i)
        {
            if (A[i] != B[i])
                return false;
        }

        return true;
    }

    // Overload of binary operator !=
    template <std::regular T, std::size_t N>
    bool operator != (const HeapArray<T, N>& A, const HeapArray<T, N>& B)
    {
        for (std::size_t i = 0; i < N; ++i)
        {
            if (A[i] != B[i])
                return true;
        }

        return false;
    }
}