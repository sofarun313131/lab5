#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

class ArithmeticProgression;

//класс исключения
class ProgressionException : public std::invalid_argument {
private:
    double first_elem;
    double diff;
    int size;
    std::vector<double> invalid_data;
public:
    ProgressionException(const std::string& msg, double a1, double d, int s, const double* arr)
        : std::invalid_argument(msg), first_elem(a1), diff(d), size(s) {
        for (int i = 0; i < s; ++i) {
            invalid_data.push_back(arr[i]);
        }
    }
    //печать всех данных
    void printDetails() const {
        std::cout << "--- Exception Details ---" << std::endl;
        std::cout << "Error:" << what() << std::endl;
        std::cout << "Expected: a1 =" << first_elem << ", d = " << diff << std::endl;
        std::cout << "Provided array:";
        for (double val : invalid_data) std::cout << val << " ";
    }
};

class ArithmeticProgression {
private:
    double first;    // первый элемент
    double difference; // разность
    double* array;   // указатель на массив
    int dimension;   // размерность

public:
    //конструктор для инициализации [cite: 32]
    ArithmeticProgression(double a1, double d, int n, const double* source_arr)
        : first(a1), difference(d), dimension(n) {
        for (int i = 0; i < n; ++i) {
            double expected = a1 + i * d;
            //используем небольшую погрешность для сравнения double
            if (std::abs(source_arr[i] - expected) > 1e-9) {
                throw ProgressionException("Array is not a valid arithmetic progression!", a1, d, n, source_arr);
            }
        }
        array = new double[n];
        for (int i = 0; i < n; ++i) array[i] = source_arr[i];
    }
    ~ArithmeticProgression() {
        delete[] array;
    }
    void print() const {
        std::cout << "Object created successfully. Progression:";
        for (int i = 0; i < dimension; ++i) std::cout << array[i] << " ";
        std::cout << std::endl;
    }
};
int main() {
    //корректный случай
    double valid_data[] = { 2.0, 5.0, 8.0, 11.0 };
    //исключение
    double invalid_data[] = { 2.0, 5.0, 9.0, 11.0 };
    std::cout << "Test 1: Normal execution" << std::endl;
    try {
        ArithmeticProgression ap1(2.0, 3.0, 4, valid_data);
        ap1.print();
    }
    catch (const ProgressionException& e) {
        e.printDetails();
    }
    std::cout << "\nTest 2: Exception handling" << std::endl;
    try {
        ArithmeticProgression ap2(2.0, 3.0, 4, invalid_data);
        ap2.print();
    }
    catch (const ProgressionException& e) {
        //обработка и печать данных исключения
        e.printDetails();
    }
    return 0;
}