// DoppelLib
// MatrixTemplateClasses
// Test.cpp
// Created on Dec 13 2026 by DoppelGengar
// Last modified on Dec 14 2026 by DoppelGengar
// File for testing purposes.

import Matrix;
using namespace dppl;

#include <iostream>
using std::cout;

int main()
{
    Matrix<int, 3, 3> matrixA =
    {
        { 0, 1, 2 },
        { 3, 4, 5 },
        { 6, 7, 8 }
    };

    Matrix<int, 3, 3> matrixB =
    {
        { 1, 1, 1 },
        { 1, 1, 1 },
        { 1, 1, 1 }
    };

    Matrix<int, 3, 3> matrixC = matrixA + matrixB;

    for (std::size_t i = 0uz; i < matrixC.size() - 1; ++i)
        cout << matrixC[i] << ", ";
    cout << matrixC[8];

    return 0;
}