#ifndef STATE_VECTOR_HPP
#define STATE_VECTOR_HPP

#include <cstddef>
#include <initializer_list>
 //заготовка для работы с векорами
template <std::size_t N>
class StateVector {
private:
    double data_[N];

public:
    // Создание нуль вектора
    StateVector() {
        for (std::size_t i = 0; i < N; ++i) {
            data_[i] = 0.0;
        }
    }

    // Заполнение вектора значениями из фигурных
    StateVector(std::initializer_list<double> init) {
        std::size_t i = 0;
        for (double val : init) {
            if (i < N) {
                data_[i++] = val;
            }
        }
    }

    // Доступ к некоторойц координате вектора
    double& operator[](std::size_t index) { return data_[index]; }
    const double& operator[](std::size_t index) const { return data_[index]; }

    // Сложение двух векторов
    StateVector operator+(const StateVector& rhs) const {
        StateVector result;
        for (std::size_t i = 0; i < N; ++i) {
            result.data_[i] = data_[i] + rhs.data_[i];
        }
        return result;
    }

    // Умножение вектора на число справа
    StateVector operator*(double scalar) const {
        StateVector result;
        for (std::size_t i = 0; i < N; ++i) {
            result.data_[i] = data_[i] * scalar;
        }
        return result;
    }
};

// Умножение числа на вектор слева
template <std::size_t N>
StateVector<N> operator*(double scalar, const StateVector<N>& vec) {
    return vec * scalar;
}

#endif

