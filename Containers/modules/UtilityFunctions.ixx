// DoppelLib
// Containers
// UtilityFunctions.ixx
// Created on Dec 17 2026 by DoppelGengar
// Last modified on Dec 24 2026 by DoppelGengar
// Module file for utility functions

module;

#include <concepts>
#include <cstddef>
#include <type_traits>

export module UtilityFunctions;

export namespace dppl
{
    // 
    template <std::semiregular T>
    constexpr typename std::remove_reference_t<T>&& dppl_move(T&& arg) noexcept
    {
        return static_cast<typename std::remove_reference_t<T>>(arg);
    }

    // 
    template <std::semiregular T>
    void dppl_swap(T& A, T& B)
    {
        T C(dppl_move(A));
        A = dppl_move(B);
        B = dppl_move(C);
    }

    // 
    template <std::semiregular T>
    constexpr void dppl_copy(const T* startPtr, const T* endPtr, T* copyToPtr)
    {
        if (endPtr <= startPtr)
            return;
        if (startPtr == nullptr || copyToPtr == nullptr || endPtr == nullptr)
            return;

        for (std::ptrdiff_t i = 0z; i < endPtr - startPtr; ++i)
            copyToPtr[i] = startPtr[i];
    }

    // 
    template <std::semiregular T>
    constexpr void dppl_copy_n(const T* copyFromPtr, T* copyToPtr, std::size_t length)
    {
        if (copyFromPtr == copyToPtr)
            return;
        if (copyFromPtr == nullptr || copyToPtr == nullptr)
            return;

        for (std::size_t i = 0uz; i < length; ++i)
            copyToPtr[i] = copyFromPtr[i];
    }

    // 
    template <std::semiregular T>
    constexpr void dppl_fill(T* startPtr, T* endPtr, const T& value)
    {
        if (endPtr <= startPtr)
            return;
        if (startPtr == nullptr || endPtr == nullptr)
            return;

        for (T* ptr = startPtr; ptr < endPtr; ++ptr)
            *ptr = value;
    }

    // 
    template <std::semiregular T>
    constexpr void dppl_fill_n(T* ptr, std::size_t length, const T& value)
    {
        if (ptr == nullptr || length == 0uz)
            return;

        for (std::size_t i = 0uz; i < length; ++i)
            ptr[i] = value;
    }
}