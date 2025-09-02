#include "Vector.h"
#include "Matrix.h"
#include "Exceptions.h"
#include <stdexcept>
#include <cmath>

// Конструктор объявления 
Vector::Vector(size_t size, double init_value) : size(size) {
	if (size > 0){	
		mas = new double[size];
    		for (size_t i = 0; i < size; ++i){
    			mas[i] = init_value;
    		}
	} else{
		mas = nullptr;
	}
}

// Копирующий конструктор
Vector::Vector(const Vector& other) : size(other.size) {
    if (size > 0){
                mas = new double[size];
                for (size_t i = 0; i < size; ++i){
                        mas[i] = other.mas[i];
                }
        } else{
                mas = nullptr;
        }
}

//Деструктор
Vector::~Vector(){
	delete[] mas;
}

//Присваивание вектора
Vector& Vector::operator=(const Vector& other){
	if (this == &other) return *this;

	if (size != other.size){
		delete[] mas;
		size = other.size;
		mas = new double[size];
	}

    	for (size_t i = 0; i < size; ++i){
        	mas[i] = other.mas[i];
    	}
    	return *this;
}

//Прибавление к вектору числа
Vector& Vector::operator+=(const Vector& other){
	if (size != other.size){
                throw IncompatibleDimException("Vectors has diffenrent size. It's wrong for this operator! (+=)");
        }

	for (size_t i = 0; i < size; ++i){
    		mas[i] += other.mas[i];
    	}
    	return *this;
}

//Вычитание из вектора числа
Vector& Vector::operator-=(const Vector& other){
	if (size != other.size){
                throw IncompatibleDimException("Vectors has diffenrent size. It's wrong for this operator! (-=)");
        }

	for (size_t i = 0; i < size; ++i){
		mas[i] -= other.mas[i];
	}
	return *this;
}

//Бинарный +
Vector Vector::operator+(const Vector& other) const{
	if (size != other.size){
        	throw IncompatibleDimException("Vectors has diffenrent size. It's wrong for this operator! (+)");
    	}
		
	Vector result(size);
	for (size_t i = 0; i < size; ++i){
		result[i] = mas[i] + other.mas[i];
	}
	return result;
}

//Бинарный -
Vector Vector::operator-(const Vector& other) const{
	if (size != other.size){
        	throw IncompatibleDimException("Vectors has diffenrent size. It's wrong for this operator! (-)");
    	}

	Vector result(size);
    	for (size_t i = 0; i < size; ++i){
        	result[i] = mas[i] - other.mas[i];
	}
    	return result;
}

//Унарный +
Vector Vector::operator+() const {
	return *this;
}

//Унарный -
Vector Vector::operator-() const {
    Vector result(size);
    for (size_t i = 0; i < size; ++i) {
        result[i] = -mas[i];
    }
    return result;
}
	
//Произведение вектора на число
Vector Vector::operator*(double value) const{
	Vector result(size);
	for (size_t i = 0; i < size; ++i){
		result[i] = mas[i] *  value;
	}
	return result;
}

//Скалярное произведение векторов
double Vector::operator*(const Vector& other) const {
    	if (size != other.size){
    		throw IncompatibleDimException("Vectors has diffenrent size. It's wrong for this operator! (scalar *)");
    	}
    	double result = 0.0;
    	for (size_t i = 0; i < size; ++i) {
        	result += mas[i] * other.mas[i];
    	}
    	return result;
}


// Умножение вектора на матрицу (v * A)
Vector Vector::operator*(const CSLRMatrix& mat) const {
    	if (getSize() != mat.getSize()) {
        	throw IncompatibleDimException("Vector and matrix have different sizes. Invalid operation for vector-matrix multiplication!");
    	}

    	Vector result(size);
    	const size_t n = mat.getSize();
    
    	// Умножение на диагональные элементы
    	for (size_t i = 0; i < n; ++i) {
        	result[i] = mas[i] * mat.getDiag(i);
    	}

    	// Обработка нижнего треугольника (симметричное умножение)
    	const size_t k;
	const double val;
	for (size_t i = 0; i < n; ++i) {
        	for (size_t j = mat.getRowPtr(i); j < mat.getRowPtr(i+1); ++j) {
            		k = mat.getColIndex(j);  // j < i (нижний треугольник)
            		val = mat.getLowerValue(j);
            
            		// Вклад в j-ю компоненту (a_ij * v_i)
            		result[k] += mas[i] * val;
            
            		// Вклад в i-ю компоненту (a_ji * v_j)
            		result[i] += mas[k] * val;
        	}
    	}
    	return result;
}

//Умножение числа на вектор (дружественная функция)
Vector operator*(double scalar, const Vector& vec) {
    	return vec * scalar;
}

//Обращение по индексу
const double& Vector::operator[](size_t index) const {
    	if (index >= size){
		throw OutOfRangeException("Index out of range! Index must be less that size = " + std::to_string(size));
	}
    	return mas[index];
}

//Замена по индексу
double& Vector::operator[](size_t index) {
    	if (index >= size) {
        	throw OutOfRangeException("Index out of range! Index must be less that size = " + std::to_string(size));
    	}
    	return mas[index];
}

//Вывод
std::ostream& operator<<(std::ostream& os, const Vector& vec){
	os << "[ ";
	for (size_t i = 0; i < vec.getSize(); ++i){
		os << vec[i] << " ";
	}
	os << "]";
	return os;
}

//Ввод
std::istream& operator>>(std::istream& is, Vector& vec){
	for (size_t i = 0; i < vec.getSize(); ++i){
		is >> vec[i];
	}
	return is;
}

//Приведение к указтелю на double
Vector::operator double*() {
    	return mas;
}

//Метод нахождения длины вектора
double Vector::length() const {
    	double sum = 0.0;
    	for (size_t i = 0; i < size; ++i) {
        	sum += mas[i] * mas[i];
    	}
    	return std::sqrt(sum);
}
	
//Размерность вектора
size_t Vector::getSize() const {
	return size;
}
