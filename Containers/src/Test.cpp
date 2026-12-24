// DoppelLib
// Containers
// Test.cpp
// Created on Dec 15 2026 by DoppelGengar
// Last modified on Dec 24 2026 by DoppelGengar
// File for testing purposes.

#include <cstddef>
using std::size_t;

#include <iostream>
using std::cout;

import HeapArray;
using dppl::HeapArray;

template <typename T, size_t size>
void print_array(const HeapArray<T, size>& arr)
{
	cout << '{';

	for (size_t i = 0uz; i < size - 1uz; ++i)
		cout << arr[i] << ", ";

	cout << arr[size - 1uz] << "}\n";
}

int main()
{
	HeapArray<int, 10> arr(1);

	print_array(arr);
}