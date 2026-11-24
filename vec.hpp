#ifndef VEC_HPP
#define VEC_HPP

#include <cassert>
#include <iostream>

template <size_t N>
struct Vec {
    double elements[N];

    inline double& operator[](size_t n) {
        return elements[n];
    }
    inline const double& operator[](size_t n) const {
        return elements[n];
    }

    inline Vec<N>& operator+=(const Vec<N> &v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] + v[i];
        }
        return *this;
    }
    inline Vec<N>& operator-=(const Vec<N> &v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] - v[i];
        }
        return *this;
    }
    inline Vec<N>& operator*=(double v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] * v;
        }
        return *this;
    }
    inline Vec<N>& operator/=(double v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] / v;
        }
        return *this;
    }
};

template <size_t N>
inline Vec<N> operator-(const Vec<N> &v) {
    Vec<N> result;
    for (size_t i = 0; i < N; i++) {
        result[i] = -v[i];
    }
    return result;
}

template <size_t N>
inline Vec<N> operator+(Vec<N> a, const Vec<N> &b) {
    a += b;
    return a;
}

template <size_t N>
inline Vec<N> operator-(Vec<N> a, const Vec<N> &b) {
    a -= b;
    return a;
}

template <size_t N>
inline Vec<N> operator*(double a, Vec<N> b) {
    b *= a;
    return b;
}

template <size_t N>
inline Vec<N> operator*(Vec<N> a, double b) {
    a *= b;
    return a;
}

template <size_t N>
inline Vec<N> operator/(double a, Vec<N> b) {
    b /= a;
    return b;
}

template <size_t N>
inline Vec<N> operator/(Vec<N> a, double b) {
    a /= b;
    return a;
}

template <size_t N>
double dot(const Vec<N>& a, const Vec<N>& b) {
    double result{0};
    for (size_t i = 0; i < N; i++) {
        result += a[i]*b[i];
    }
    return result;
}

inline Vec<3> cross(const Vec<3>& a, const Vec<3>& b) {
    assert(false); // not implemented
}

template <size_t N>
std::ostream& operator<<(std::ostream& stream, const Vec<N>& v) {
    std::string s;
    for (int i = 0; i < N-1; i++) {
        s += std::to_string(v[i]);
        s += ", ";
    }
    s += std::to_string(v[N-1]);
    return stream << '<' << s << '>';
}

typedef Vec<2> Vec2;
typedef Vec<3> Vec3;
typedef Vec<4> Vec4;

#endif // VEC_HPP
