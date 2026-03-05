#include <iostream>
#include <string>

class Figure {
protected:
    std::string name;
    int sides_count;

public:
    Figure() {
        name = "Фигура";
        sides_count = 0;
    }

    virtual bool check() {
        return sides_count == 0;
    }

    virtual void print_info() {
        std::cout << name << ":\n";
        std::cout << (check() ? "Правильная" : "Неправильная") << "\n";
        std::cout << "Количество сторон: " << sides_count << "\n";
    }

    virtual ~Figure() {}
};

class Triangle : public Figure {
protected:
    int a, b, c;
    int A, B, C;

public:
    Triangle(int a, int b, int c, int A, int B, int C) {
        name = "Треугольник";
        sides_count = 3;
        this->a = a;
        this->b = b;
        this->c = c;
        this->A = A;
        this->B = B;
        this->C = C;
    }

    bool check() override {
        return sides_count == 3 && (A + B + C == 180);
    }

    void print_info() override {
        Figure::print_info();
        std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << "\n";
        std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << "\n\n";
    }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(int a, int b, int c, int A, int B, int C)
        : Triangle(a, b, c, A, B, C) {
        name = "Прямоугольный треугольник";
    }

    bool check() override {
        return Triangle::check() && C == 90;
    }
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(int a, int b, int c, int A, int B, int C)
        : Triangle(a, b, c, A, B, C) {
        name = "Равнобедренный треугольник";
    }

    bool check() override {
        return Triangle::check() && a == c && A == C;
    }
};

class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(int a, int b, int c, int A, int B, int C)
        : Triangle(a, b, c, A, B, C) {
        name = "Равносторонний треугольник";
    }

    bool check() override {
        return Triangle::check() && a == b && b == c && A == 60 && B == 60 && C == 60;
    }
};

class Quadrilateral : public Figure {
protected:
    int a, b, c, d;
    int A, B, C, D;

public:
    Quadrilateral(int a, int b, int c, int d, int A, int B, int C, int D) {
        name = "Четырёхугольник";
        sides_count = 4;
        this->a = a;
        this->b = b;
        this->c = c;
        this->d = d;
        this->A = A;
        this->B = B;
        this->C = C;
        this->D = D;
    }

    bool check() override {
        return sides_count == 4 && (A + B + C + D == 360);
    }

    void print_info() override {
        Figure::print_info();
        std::cout << "Стороны: a=" << a << " b=" << b << " c=" << c << " d=" << d << "\n";
        std::cout << "Углы: A=" << A << " B=" << B << " C=" << C << " D=" << D << "\n\n";
    }
};

class Rectangle : public Quadrilateral {
public:
    Rectangle(int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(a, b, c, d, A, B, C, D) {
        name = "Прямоугольник";
    }

    bool check() override {
        return Quadrilateral::check() &&
            a == c && b == d &&
            A == 90 && B == 90 && C == 90 && D == 90;
    }
};

class Square : public Rectangle {
public:
    Square(int a, int b, int c, int d, int A, int B, int C, int D)
        : Rectangle(a, b, c, d, A, B, C, D) {
        name = "Квадрат";
    }

    bool check() override {
        return Rectangle::check() && a == b && b == c && c == d;
    }
};

class Parallelogram : public Quadrilateral {
public:
    Parallelogram(int a, int b, int c, int d, int A, int B, int C, int D)
        : Quadrilateral(a, b, c, d, A, B, C, D) {
        name = "Параллелограмм";
    }

    bool check() override {
        return Quadrilateral::check() &&
            a == c && b == d &&
            A == C && B == D;
    }
};

class Rhombus : public Parallelogram {
public:
    Rhombus(int a, int b, int c, int d, int A, int B, int C, int D)
        : Parallelogram(a, b, c, d, A, B, C, D) {
        name = "Ромб";
    }

    bool check() override {
        return Parallelogram::check() && a == b && b == c && c == d;
    }
};

int main() {

    Figure fig;
    Triangle tri(10, 20, 30, 50, 60, 70);
    RightTriangle rtri_bad(10, 20, 30, 50, 60, 90);
    RightTriangle rtri(10, 20, 30, 50, 40, 90);
    IsoscelesTriangle iso(10, 20, 10, 50, 60, 50);
    EquilateralTriangle equi(30, 30, 30, 60, 60, 60);
    Quadrilateral quad(10, 20, 30, 40, 50, 60, 70, 80);
    Rectangle rect(10, 20, 10, 20, 90, 90, 90, 90);
    Square sq(20, 20, 20, 20, 90, 90, 90, 90);
    Parallelogram para(20, 30, 20, 30, 30, 40, 30, 40);
    Rhombus rh(30, 30, 30, 30, 30, 40, 30, 40);

    Figure* figures[] = { &fig, &tri, &rtri_bad, &rtri, &iso, &equi, &quad, &rect, &sq, &para, &rh };

    for (Figure* f : figures) {
        f->print_info();
        std::cout << std::endl;
    }

    return 0;
}