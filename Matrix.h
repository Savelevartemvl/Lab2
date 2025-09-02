#ifndef MATRIX_H
#define MATRIX_H

#include <iostream>
#include <vector>
#include <stdexcept>
#include "Vector.h"

class CSLRMatrix {
private:
    	size_t size;
	size_t nnz_lower;
	double* adiag;
        double* altr;
        size_t* jptr;
        size_t* iptr;

public:
	//Конструктор
    	CSLRMatrix(const double* diag, const double* lower_vals,
                       const size_t* cols, const size_t* rows,
                       size_t size, size_t nnz_lower);
	// Конструктор копирования
    	CSLRMatrix(const CSLRMatrix& other);

	// Деструктор
    	~CSLRMatrix();

	// Оператор присваивания
    	CSLRMatrix& operator=(const CSLRMatrix& other);

	// Умножение матрицы на вектор
    	Vector operator*(const Vector& vec) const;

	// Умножение матрицы на число
    	CSLRMatrix operator*(double scalar) const;

	// Умножение числа на матрицу
    	friend CSLRMatrix operator*(double scalar, const CSLRMatrix& mat);

	// Вывод матрицы
    	friend std::ostream& operator<<(std::ostream& os, const CSLRMatrix& mat);

	// Ввод матрицы
    	friend std::istream& operator>>(std::istream& is, CSLRMatrix& mat);

	// Методы доступа
    	size_t getSize() const { return size; }

    	size_t getNNZ() const { return nnz_lower; }
    	
	double getDiag(size_t i) const { return adiag[i]; }
    	
	size_t getRowPtr(size_t i) const { return iptr[i]; }
    	
	size_t getColIndex(size_t k) const { return jptr[k]; }
    	
	double getLowerValue(size_t k) const { return altr[k]; }
};

#endif //MATRIX_H
