#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cassert>
#include <iostream>
#include "vec.hpp"

template <size_t ROWS, size_t COLS>
struct Matrix {
    float elements[ROWS*COLS];

    inline float& operator[](size_t row, size_t col) {
        return elements[row*COLS+col];
    }
    inline const float& operator[](size_t row, size_t col) const {
        return elements[row*COLS+col];
    }

    // addition by same size

    inline Matrix<ROWS, COLS>& operator+=(const Matrix<ROWS,COLS> &v) {
        for (size_t i = 0; i < ROWS*COLS; i++) {
            elements[i] = elements[i] + v.elements[i];
        }
        return *this;
    }

    inline Matrix<ROWS,COLS>& operator-=(const Matrix<ROWS,COLS> &v) {
        for (size_t i = 0; i < ROWS*COLS; i++) {
            elements[i] = elements[i] - v.elements[i];
        }
        return *this;
    }

    // scalar multiplication
    inline Matrix<ROWS,COLS>& operator*=(float v) {
        for (size_t i = 0; i < ROWS*COLS; i++) {
            elements[i] = elements[i] * v;
        }
        return *this;
    }
    inline Matrix<ROWS,COLS>& operator/=(float v) {
        for (size_t i = 0; i < ROWS*COLS; i++) {
            elements[i] = elements[i] / v;
        }
        return *this;
    }
    std::string toString() const {
        std::string s{'\n'};
        for (size_t row = 0; row < ROWS; row++) {
            for (size_t col = 0; col < COLS - 1; col++) {
                s += std::to_string(elements[row*COLS+col]);
                s += "\t";
            }
            s += std::to_string(elements[row*COLS+COLS-1]);
            s += "\n";
        }
        s.pop_back();
        return s;
    }
};


// addition by same size

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator+(Matrix<ROWS,COLS> a, const Matrix<ROWS,COLS> &b) {
    a += b;
    return a;
}

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator-(Matrix<ROWS,COLS> a, const Matrix<ROWS,COLS> &b) {
    a -= b;
    return a;
}

// scalar multiplication

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator*(float a, Matrix<ROWS,COLS> b) {
    b *= a;
    return b;
}

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator*(Matrix<ROWS,COLS> a, float b) {
    b *= a;
    return b;
}

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator/(Matrix<ROWS,COLS> a, float b) {
    a /= b;
    return a;
}

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator/(float a, const Matrix<ROWS,COLS>& b) {
    Matrix<ROWS, COLS> res;
    for (size_t i = 0; i < ROWS*COLS; i++) {
        res = a / b.elements[i];
    }
    return res;
}

template <size_t ROWS, size_t COLS>
inline Matrix<ROWS,COLS> operator-(const Matrix<ROWS,COLS> &m) {
    return m * -1;
}

// vector multiplication

template <size_t ROWS, size_t COLS>
Vec<ROWS> operator*(const Matrix<ROWS, COLS>& a, const Vec<COLS>& b) {
    Vec<ROWS> result{0};
    for (size_t row = 0; row < ROWS; row++) {
        for (size_t col = 0; col < COLS; col++) {
            result[row] += a[row, col] * b[col];
        }
    }
    return result;
}

// multiply

template <size_t RESULTROWS, size_t INNER, size_t RESULTCOLS>
Matrix<RESULTROWS, RESULTCOLS> operator*(const Matrix<RESULTROWS, INNER>& a, const Matrix<INNER, RESULTCOLS>& b) {
    Matrix<RESULTROWS, RESULTCOLS> result = {0};
    for (size_t resultRow = 0; resultRow < RESULTROWS; resultRow++) {
        for (size_t resultCol = 0; resultCol < RESULTCOLS; resultCol++) {
            for (size_t i = 0; i < INNER; i++) {
                result[resultRow, resultCol] += a[resultRow, i]*b[i, resultCol];
            }
        }
    }
    return result;
}

// other stuff

template <size_t N>
Matrix<N, N> det(const Matrix<N, N>& m) {
    assert(false); // not implemented
}

template <size_t ROWS, size_t COLS>
std::ostream& operator<<(std::ostream& stream, const Matrix<ROWS,COLS>& m) {
    return stream << m.toString();
}


#endif // MATRIX_HPP
