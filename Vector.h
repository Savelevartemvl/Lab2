#ifndef VECTOR_H
#define VECTOR_H

#include <iostream>
#include <vector>
#include <stdexcept>
class CSLRMatrix;

class Vector{
private:
        double* mas;
        size_t size;

public:
	// Конструктор объявления
        explicit Vector(size_t size = 0, double init_value = 0.0);

	// Копирующий конструктор
        Vector(const Vector& other);

	//Деструктор
        ~Vector();

	//Присваивание вектора
        Vector& operator=(const Vector& other);

	//Прибавление к вектору числа
        Vector& operator+=(const Vector& other);
	
	//Вычитание из вектора числа
        Vector& operator-=(const Vector& other);

	//Бинарный +
        Vector operator+(const Vector& other) const;

	//Бинарный -
        Vector operator-(const Vector& other) const;

	//Унарный +
        Vector operator+() const;

	//Унарный -
        Vector operator-() const;
	
	//Произведение вектора на число
        Vector operator*(double value) const;
        
	//Скалярное произведение векторов
	double operator*(const Vector& other) const;

	// Умножение вектора на матрицу
	Vector operator*(const CSLRMatrix& mat) const;

	//Умножение числа на вектор (дружественная функция)
        friend Vector operator*(double value, const Vector& vec);

	//Обращение по индексу
        const double& operator[](size_t index) const;

	//Замена по индексу
	double& operator[](size_t index);

	//Вывод
        friend std::ostream& operator<<(std::ostream& os, const Vector& vec);

	//Ввод
        friend std::istream& operator>>(std::istream& is, Vector& vec);

	//Приведение к указтелю на double
        explicit operator double*();

	//Метод нахождения длины вектора
        double length() const;

	//Размерность вектора
        size_t getSize() const;
};

#endif //VECTOR_H
