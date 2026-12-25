// DoppelLib
// Containers
// Test.cpp
// Created on Dec 15 2026 by DoppelGengar
// Last modified on Dec 25 2026 by DoppelGengar
// File for testing purposes.

#include <cstddef>
using std::size_t;

#include <iostream>
using std::cout;

import HeapArray;
using dppl::HeapArray;

import Matrix;
using dppl::Matrix;

template <typename T, size_t size>
void print_array(const HeapArray<T, size>& arr)
{
	cout << '{';

	for (size_t i = 0uz; i < size - 1uz; ++i)
		cout << arr[i] << ", ";

	cout << arr[size - 1uz] << "}\n";
}

template <typename T, size_t Rows, size_t Columns>
void print_matrix(const Matrix<T, Rows, Columns>& matr)
{
	cout << "{\n";

	for (size_t row_index = 0uz; row_index < Rows; ++row_index)
	{
		cout << "   {";

		for (size_t column_index = 0uz; column_index < Columns - 1uz; ++column_index)
			cout << matr[row_index, column_index] << ", ";

		cout << matr[row_index, Columns - 1uz] << "}\n";
	}

	cout << "}\n";
}

int main()
{
	Matrix<int, 4, 4> matrix;
	print_matrix(matrix);

	int num = 10;

	for (size_t i = 0uz; i < matrix.size(); ++i)
		matrix[i] = num++;

	print_matrix(matrix);

	return 0;
}