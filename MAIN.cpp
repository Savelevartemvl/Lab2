#include "Matrix.h"
#include "Vector.h"
#include <iostream>
#include <random>
#include <stdexcept>
#include <ctime>

int main() {
	srand(time(nullptr));
	size_t SIZE;
	std::cout << "ВВЕДИТЕ РАЗМЕРНОСТЬ ВЕКТОРА И МАТРИЦЫ N:" << std::endl;
	std::cin >> SIZE;

	// Проверка корректности введенного размера
    	if (SIZE == 0) {
        	std::cerr << "Ошибка: размерность не может быть 0." << std::endl;
        	return 1;
    	}

    	// Объявление и заполнение векторов случайными данными
    	Vector x(SIZE), y(SIZE), z(SIZE);
	for (size_t i = 0; i < SIZE; ++i){
		x[i] = (static_cast<double>(rand()) / RAND_MAX) * 201 - 100;
		y[i] = (static_cast<double>(rand()) / RAND_MAX) * 201 - 100;
		z[i] = (static_cast<double>(rand()) / RAND_MAX) * 201 - 100;
	}

	// Создание матрицы в формате CSlR
	double* adiag = new double[SIZE];
	double* lower_vals = nullptr;
    	size_t* jptr = nullptr;
    	size_t* iptr = new size_t[SIZE + 1]{};
    	size_t nnz_lower = 0;

    	// Временные структуры для хранения нижнего треугольника
    	std::vector<std::vector<double>> temp_values(SIZE);
    	std::vector<std::vector<size_t>> temp_cols(SIZE);

    	// Заполнение диагонали
    	for (size_t i = 0; i < SIZE; ++i) {
        	adiag[i] = (static_cast<double>(rand()) / RAND_MAX) * 201 - 100;
    	}

    	// Генерация нижнего треугольника (элементы с j < i)
    	for (size_t i = 0; i < SIZE; ++i) {
        	for (size_t j = 0; j < i; ++j) {
            		if (static_cast<double>(rand()) / RAND_MAX > 0.5) {
                		double val = (static_cast<double>(rand()) / RAND_MAX) * 201 - 100;
                		temp_values[i].push_back(val);
                		temp_cols[i].push_back(j);
                		nnz_lower++;
            		}
        	}
    	}

    	// Выделение памяти для нижнего треугольника
    	if (nnz_lower > 0) {
        	lower_vals = new double[nnz_lower];
        	jptr = new size_t[nnz_lower];
    	}

    	// Заполнение массивов CSlR
    	size_t index = 0;
    	iptr[0] = 0;
    
    	for (size_t i = 0; i < SIZE; ++i) {
        	// Копируем элементы строки i
        	for (size_t k = 0; k < temp_values[i].size(); ++k) {
            		lower_vals[index] = temp_values[i][k];
            		jptr[index] = temp_cols[i][k];
            		index++;
        	}
        	iptr[i + 1] = index;
    	}

    	// Создание матрицы
    	CSLRMatrix A(adiag, lower_vals, jptr, iptr, SIZE, nnz_lower);
    	delete[] adiag;
    	delete[] lower_vals;
    	delete[] jptr;
    	delete[] iptr;

    	// Вывод данных
    	std::cout << "=== Случайные данные ===" << std::endl;
   	std::cout << "Вектор x:\n" << x << std::endl;
    	std::cout << "Вектор y:\n" << y << std::endl;
    	std::cout << "Вектор z:\n" << z << std::endl;
	std::cout << "Матрица A:\n" << A << std::endl;

	std::cout << "\n----------ПРОВЕРКА МЕТОДОВ КЛАССА VECTOR---------\n" << std::endl; 
	std::cout << "1) Присваивание вектора z вектору y:" << std::endl;
	y = z;
	std::cout << "Новый вектор y: (y = z) " << y << std::endl;
	std::cout << std::endl;

	std::cout << "2) Суммирование векторов x и z через оператор +=:" << std::endl;
	x += z;
	std::cout << "Результат суммирования: (x += z) " << x << std::endl;
	std::cout << std::endl;

	std::cout << "3) Вычитание вектора z из x через оператор -=:" << std::endl;
	x -= z;
	std::cout << "Результат вычитания: (x -= z) " << x << std::endl;
	std::cout << std::endl;

	std::cout << "4) Бинарное суммирование векторов y и z с помощью оператора +:" << std::endl;
	std::cout << "Результат бинарного суммирования: (y+z) " << y+z << std::endl;
	std::cout << std::endl;

	std::cout << "5) Бинарное вычитание векторов y и z с помощью оператора -:" << std::endl;
	std::cout << "Результат бинарного вычитания: (y-z) " << y-z << std::endl;
	std::cout << std::endl;

	std::cout << "6) Унарное суммирование вектора x:" << std::endl;
	std::cout << "Результат унарного суммирования: (+x) " << +x << std::endl;
	std::cout << std::endl;

	std::cout << "7) Унарное вычитание вектора x:" << std::endl;
	std::cout << "Результат унарного вычитания: (-x) " << - x << std::endl;
	std::cout << std::endl;

	std::cout << "8) Умножение вектора x на число value:" << std::endl;
	std::cout << "Результат умножения вектора на число 24: (x*24) " << x*24 << std::endl;
	std::cout << std::endl;

	std::cout << "9) Скалярное произведение векторов x и y:" << std::endl;
	std::cout << "Результат скалярного произведения: (x*y) " << x*y << std::endl;
	std::cout << std::endl;

	std::cout << "10) Произведение вектора x на матрицу A:" << std::endl;
        std::cout << "Результат произведения: (x*A) " << x*A << std::endl;
	std::cout << std::endl;

	std::cout << "11) Умножение числа value на вектор x:" << std::endl;
        std::cout << "Результат умножения числа 24 на вектор: (24*x) " << 24*x << std::endl;
    	std::cout << std::endl;

	std::cout << "12) Обращение по индексу в векторе y:" << std::endl;
	std::cout << "Значение вектора y на 0 индексе: y[0] " << y[0] << std::endl;
	std::cout << std::endl;

	std::cout << "13) Изменение элемента по индексу в векторе y:" << std::endl;
	y[0] = 0.0;
	std::cout << "Результат изменения значения по 0 индексу на 0.0: (y[0] = 0.0) " << y << std::endl;
	std::cout << std::endl;

	std::cout << "14) Длина вектора z: " << z.length() << std::endl;
	std::cout << std::endl;

	std::cout << "15) Размерность вектора z: " << z.getSize() << std::endl;
	std::cout << std::endl;

	std::cout << "\n----------ПРОВЕРКА МЕТОДОВ КЛАССА MATRIX---------\n" << std::endl;
	std::cout << "1) Произведение матрицы A на вектор x:" << std::endl;
	std::cout << "Результат произведения: (A*x) " << A*x << std::endl;

	std::cout << "2) Произведение матрицы A на скаляр 24:" << std::endl;
        std::cout << "Результат произведения: (A*24) " << A*24 << std::endl;

	std::cout << "3) Произведение скаляра 24 на матрицу A:" << std::endl;
        std::cout << "Результат произведения: (24*A) " << 24*A << std::endl;

	std::cout << "4) Размерность матрицы A: " << A.getSize() << std::endl;

	std::cout << "5) Количество ненулевых элементов в матрице A: " << A.getNNZ() << std::endl;

	return 0;
}

