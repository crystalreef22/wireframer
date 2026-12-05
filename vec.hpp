#ifndef VEC_HPP
#define VEC_HPP

#include <cassert>
#include <iostream>

template <size_t N>
struct Vec {
    float elements[N];

    inline float& operator[](size_t n) {
        return elements[n];
    }
    inline const float& operator[](size_t n) const {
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
    inline Vec<N>& operator*=(float v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] * v;
        }
        return *this;
    }
    inline Vec<N>& operator/=(float v) {
        for (size_t i = 0; i < N; i++) {
            elements[i] = elements[i] / v;
        }
        return *this;
    }

    Vec<N+1> append(float x) const {
        Vec<N+1> result;
        for (int i = 0; i < N; i++) {
            result[i]=elements[i];
        }
        result[N] = x;
        return result;
    }

    template<size_t M>
    Vec<M> truncate() {
        Vec<M> result;
        for (int i = 0; i < M; i++) {
            result[i]=elements[i];
        }
        return result;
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
inline Vec<N> operator*(float a, Vec<N> b) {
    b *= a;
    return b;
}

template <size_t N>
inline Vec<N> operator*(Vec<N> a, float b) {
    a *= b;
    return a;
}

template <size_t N>
inline Vec<N> operator/(float a, const Vec<N>& b) {
    Vec<N> res;
    for (size_t i = 0; i < N; i++) {
        res.elements[i] = a / b.elements[i];
    }
    return res;
}

template <size_t N>
inline Vec<N> operator/(Vec<N> a, float b) {
    a /= b;
    return a;
}

template <size_t N>
float dot(const Vec<N>& a, const Vec<N>& b) {
    float result{0};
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

template <size_t N>
inline Vec<N> lerp(const Vec<N>& a, const Vec<N>& b, float percent) {
    Vec<N> result;
    for (int i = 0; i < N; i++) {
        result[i] = std::lerp(a[i],b[i],percent);
    }
    return result;
}

typedef Vec<2> Vec2;
typedef Vec<3> Vec3;
typedef Vec<4> Vec4;

#endif // VEC_HPP
