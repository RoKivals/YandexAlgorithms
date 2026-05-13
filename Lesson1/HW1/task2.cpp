#include <iostream>


template<class T>
class Point2D {
    static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type (e.g., int, float)");
    T x_coord_, y_coord_;

    public:
        Point2D()=default;
        Point2D(T x, T y) : x_coord_(x), y_coord_(y) {};

        T get_x() {return this->x_coord_;}
        T get_y() {return this->y_coord_;}

        void setX(const T& x) {x_coord_ = x;}
        void setY(const T& y) {y_coord_ = y;}

        friend std::istream& operator>>(std::istream& in, Point2D<T>& point) {
            in >> point.x_coord_;
            in >> point.y_coord_;
            
            return in;
        }

        friend bool operator ==(const Point2D<T>& left, const Point2D<T>& right) {
            return (left.x_coord_ == right.x_coord_ && left.y_coord_ == right.y_coord_);
        }
};

template<typename  T>
class Vector {
    Point2D<T> start_, end_;

    public:
        Vector() = default;
        Vector(Point2D<T> start, Point2D<T> end): start_(start), end_(end) {};

        Point2D<T> get_start() {return this->start_;}
        Point2D<T> get_end() {return this->end_;}

       // float vector_length(Vector<T> vector);
        Point2D<T> center_point() {
            T x = (this->get_start().get_x() + this->get_end().get_x()) / 2;
            T y = (this->get_start().get_y() + this->get_end().get_y()) / 2;

            Point2D<T> result(x, y);
            return result;
        }
};

template<typename T>
bool solution(Point2D<T> a, Point2D<T> b, Point2D<T> c, Point2D<T> d) {
    
    Vector<T> diag1(a, c);
    Vector<T> diag2(b, d);
    Vector<T> diag3(a, d);
    Vector<T> diag4(b, c);
    Vector<T> diag5(a, b);
    Vector<T> diag6(c, d);

    if (diag1.center_point() == diag2.center_point()) {
        return true;
    }
    if (diag3.center_point() == diag4.center_point()) {
        return true;
    }
    if (diag5.center_point() == diag6.center_point()) {
        return true;
    }

    return false;
}

int main() {
    int cnt;
    std::cin >> cnt;

    for (int idx(0); idx < cnt; ++idx) {
        Point2D<float> a, b, c, d;
        std::cin >> a >> b >> c >> d;
        std::cout << (solution<float>(a, b, c, d) ? "YES" : "NO") << "\n";
    }
    return 0;
}