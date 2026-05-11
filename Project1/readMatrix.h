#pragma once
#include <fstream>
#include <iostream>

class LoadMatrix
{
public:double* readMatrix(const char* filename, int& rows, int& cols) {

	double* matrix = new double[rows * cols];
	std::ifstream file(filename, std::ios::binary);
	if (file.is_open()) {
		file.read((char*)matrix, (size_t)rows * cols * sizeof(double));
		file.close();
	}
	return matrix;

}
};

