// DoppelLib
// MatrixTemplateClasses
// Arithmetic.h
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 14 2026 by DoppelGengar
// Header file for the Arithmetic concept.

#pragma once

#include <type_traits>

namespace dppl
{
	// This concept encompasses all integral or floating-point types
	// that satisfy the std::is_arithmetic boolean function.
	// These types are the following:
	// 
	// > bool
	// > char
	// > signed char
	// > unsigned char
	// > wchar_t
	// > char8_t
	// > char16_t
	// > char32_t
	// > short
	// > unsigned short
	// > int
	// > unsigned int
	// > long
	// > unsigned long
	// > long long
	// > unsigned long long
	// > float
	// > double
	// > long double
	template <typename T> concept arithmetic = std::is_arithmetic_v<T>;
}