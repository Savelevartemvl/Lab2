#include "Matrix.h"
#include "Vector.h"
#include "Exceptions.h"
#include <iostream>
#include <cstring>
#include <stdexcept>
#include <algorithm>

//Конструктор
CSLRMatrix::CSLRMatrix(const double* diag, const double* lower_vals, 
                       const size_t* cols, const size_t* rows, 
                       size_t size, size_t nnz_lower)
    	: size(size), nnz_lower(nnz_lower) {
    	adiag = new double[size];
    	altr = new double[nnz_lower];
    	jptr = new size_t[nnz_lower];
    	iptr = new size_t[size + 1];

    	std::memcpy(adiag, diag, size * sizeof(double));
    	if (nnz_lower > 0) {
        	std::memcpy(altr, lower_vals, nnz_lower * sizeof(double));
        	std::memcpy(jptr, cols, nnz_lower * sizeof(size_t));
    	}
    	std::memcpy(iptr, rows, (size + 1) * sizeof(size_t));
}

// Конструктор копирования
CSLRMatrix::CSLRMatrix(const CSLRMatrix& other)
    	: size(other.size), nnz_lower(other.nnz_lower) {
    	adiag = new double[size];
    	altr = new double[nnz_lower];
    	jptr = new size_t[nnz_lower];
    	iptr = new size_t[size + 1];

    	std::memcpy(adiag, other.adiag, size * sizeof(double));
    	std::memcpy(altr, other.altr, nnz_lower * sizeof(double));
    	std::memcpy(jptr, other.jptr, nnz_lower * sizeof(size_t));
    	std::memcpy(iptr, other.iptr, (size + 1) * sizeof(size_t));
}

CSLRMatrix& CSLRMatrix::operator=(const CSLRMatrix& other) {
    if (this != &other) {
        double* new_adiag = new double[other.size];
        double* new_altr = new double[other.nnz_lower];
        size_t* new_jptr = new size_t[other.nnz_lower];
        size_t* new_iptr = new size_t[other.size + 1];
        
        std::copy(other.adiag, other.adiag + other.size, new_adiag);
        std::copy(other.altr, other.altr + other.nnz_lower, new_altr);
        std::copy(other.jptr, other.jptr + other.nnz_lower, new_jptr);
        std::copy(other.iptr, other.iptr + other.size + 1, new_iptr);
        
        delete[] adiag;
        delete[] altr;
        delete[] jptr;
        delete[] iptr;
        
        size = other.size;
        nnz_lower = other.nnz_lower;
        adiag = new_adiag;
        altr = new_altr;
        jptr = new_jptr;
        iptr = new_iptr;
    }
    return *this;
}

// Деструктор
CSLRMatrix::~CSLRMatrix() {
    delete[] adiag;
    delete[] altr;
    delete[] jptr;
    delete[] iptr;
}

// Умножение матрицы на вектор с использованием симметрии
Vector CSLRMatrix::operator*(const Vector& vec) const {
    	if (size != vec.getSize()) {
       		throw IncompatibleDimException("Vector has different size. Matrix-vector multiplication failed!");
    	}

    	Vector result(size);
    	// Обработка диагональных элементов
    	for (size_t i = 0; i < size; ++i) {
        	result[i] = adiag[i] * vec[i];
    	}

    	// Обработка нижнего треугольника
    	for (size_t i = 0; i < size; ++i) {
        	for (size_t k = iptr[i]; k < iptr[i + 1]; ++k) {
            		const size_t j = jptr[k];  // j < i для нижнего треугольника
            		const double val = altr[k];

            		// Вклад в i-ю строку (элемент a_ij)
            		result[i] += val * vec[j];

            		// Вклад в j-ю строку (симметричный элемент a_ji = a_ij)
            		result[j] += val * vec[i];
        	}
    	}
    	return result;
}

// Умножение матрицы на скаляр
CSLRMatrix CSLRMatrix::operator*(double scalar) const {
    	double* new_diag = new double[size];
    	double* new_altr = new double[nnz_lower];
    
    	for (size_t i = 0; i < size; ++i) {
        	new_diag[i] = adiag[i] * scalar;
    	}
    	for (size_t i = 0; i < nnz_lower; ++i) {
        	new_altr[i] = altr[i] * scalar;
    	}
    
    	CSLRMatrix result(new_diag, new_altr, jptr, iptr, size, nnz_lower);
    	delete[] new_diag;
    	delete[] new_altr;
    	return result;
}

// Умножение скаляра на матрицу
CSLRMatrix operator*(double scalar, const CSLRMatrix& mat) {
    	return mat * scalar;
}

// Вывод матрицы
std::ostream& operator<<(std::ostream& os, const CSLRMatrix& mat) {
    	os << "Matrix size: " << mat.size << "x" << mat.size << "\n";
    	os << "Diagonal elements: " << mat.size << "\n";
    	os << "Lower triangle elements: " << mat.nnz_lower << "\n";
    	os << "Format: [row_start, row_end) -> (col, value)\n";
    	// Вывод диагонали
    	os << "Diagonal: ";
    	for (size_t i = 0; i < mat.size; ++i) {
        	os << mat.adiag[i] << " ";
    	}
    	os << "\n";

    	// Вывод нижнего треугольника
    	for (size_t i = 0; i < mat.size; ++i) {
        	os << "Row " << i << ": ";
        	for (size_t j = mat.iptr[i]; j < mat.iptr[i + 1]; ++j) {
            		os << "(" << mat.jptr[j] << ", " << mat.altr[j] << ") ";
        	}
        	os << "\n";
    	}
    	return os;
}

// Ввод матрицы
std::istream& operator>>(std::istream& is, CSLRMatrix& mat) {
    	// Освобождение старых ресурсов
    	delete[] mat.adiag;
    	delete[] mat.altr;
    	delete[] mat.jptr;
    	delete[] mat.iptr;

    	// Чтение размеров
    	is >> mat.size >> mat.nnz_lower;

    	// Выделение памяти
    	mat.adiag = new double[mat.size];
    	mat.altr = new double[mat.nnz_lower];
    	mat.jptr = new size_t[mat.nnz_lower];
    	mat.iptr = new size_t[mat.size + 1];

    	// Чтение диагонали
    	for (size_t i = 0; i < mat.size; ++i) {
        	is >> mat.adiag[i];
    	}

    	// Чтение нижнего треугольника
    	for (size_t i = 0; i < mat.nnz_lower; ++i) {
        	is >> mat.altr[i] >> mat.jptr[i];
    	}

    	// Чтение указателей строк
    	for (size_t i = 0; i <= mat.size; ++i) {
        	is >> mat.iptr[i];
    	}

    	return is;
} 
