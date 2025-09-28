#include <iostream>
#include <fstream>
#include <cmath>
#include <string>

using namespace std;


class Equation {
public:
    virtual void Solve() = 0; 
    virtual ~Equation() {}    
};

class LinearEquation : public Equation {
private:
    double a, b; 
public:
    LinearEquation(double a_, double b_) : a(a_), b(b_) {}
    void Solve() override {
        if (a == 0) {
            if (b == 0)
                cout << "Безліч розв'язків\n";
            else
                cout << "Розв'язків немає\n";
        }
        else {
            double x = -b / a;
            cout << "Корінь лінійного рівняння: x = " << x << "\n";
        }
    }
};

class QuadraticEquation : public Equation {
private:
    double a, b, c; 
public:
    QuadraticEquation(double a_, double b_, double c_) : a(a_), b(b_), c(c_) {}
    void Solve() override {
        if (a == 0) {
            LinearEquation lin(b, c);
            lin.Solve();
            return;
        }
        double D = b * b - 4 * a * c;
        if (D < 0)
            cout << "Розв'язків немає (комплексні корені)\n";
        else if (D == 0)
            cout << "Один корінь: x = " << -b / (2 * a) << "\n";
        else {
            double x1 = (-b + sqrt(D)) / (2 * a);
            double x2 = (-b - sqrt(D)) / (2 * a);
            cout << "Два корені: x1 = " << x1 << ", x2 = " << x2 << "\n";
        }
    }
};



class Shape {
public:
    virtual void Show() = 0;
    virtual void Save(ofstream& out) = 0;
    virtual void Load(ifstream& in) = 0;
    virtual ~Shape() {}
};

class Square : public Shape {
private:
    double x, y, side;
public:
    Square() : x(0), y(0), side(0) {}
    Square(double x_, double y_, double s) : x(x_), y(y_), side(s) {}
    void Show() override {
        cout << "Square at (" << x << "," << y << "), side=" << side << "\n";
    }
    void Save(ofstream& out) override {
        out << "Square " << x << " " << y << " " << side << "\n";
    }
    void Load(ifstream& in) override {
        in >> x >> y >> side;
    }
};

class Rectangle : public Shape {
private:
    double x, y, width, height;
public:
    Rectangle() : x(0), y(0), width(0), height(0) {}
    Rectangle(double x_, double y_, double w, double h) : x(x_), y(y_), width(w), height(h) {}
    void Show() override {
        cout << "Rectangle at (" << x << "," << y << "), width=" << width << ", height=" << height << "\n";
    }
    void Save(ofstream& out) override {
        out << "Rectangle " << x << " " << y << " " << width << " " << height << "\n";
    }
    void Load(ifstream& in) override {
        in >> x >> y >> width >> height;
    }
};

class Circle : public Shape {
private:
    double cx, cy, r;
public:
    Circle() : cx(0), cy(0), r(0) {}
    Circle(double cx_, double cy_, double r_) : cx(cx_), cy(cy_), r(r_) {}
    void Show() override {
        cout << "Circle at (" << cx << "," << cy << "), radius=" << r << "\n";
    }
    void Save(ofstream& out) override {
        out << "Circle " << cx << " " << cy << " " << r << "\n";
    }
    void Load(ifstream& in) override {
        in >> cx >> cy >> r;
    }
};

class Ellipse : public Shape {
private:
    double x, y, width, height;
public:
    Ellipse() : x(0), y(0), width(0), height(0) {}
    Ellipse(double x_, double y_, double w, double h) : x(x_), y(y_), width(w), height(h) {}
    void Show() override {
        cout << "Ellipse at (" << x << "," << y << "), width=" << width << ", height=" << height << "\n";
    }
    void Save(ofstream& out) override {
        out << "Ellipse " << x << " " << y << " " << width << " " << height << "\n";
    }
    void Load(ifstream& in) override {
        in >> x >> y >> width >> height;
    }
};


int main() {
    // Завдання 1
    cout << "=== Завдання 1 ===\n";
    LinearEquation le(2, -4);
    QuadraticEquation qe(1, -3, 2);
    le.Solve();
    qe.Solve();

    
    cout << "\n=== Завдання 2 ===\n";

    const int SIZE = 4;
    Shape* shapes[SIZE];
    shapes[0] = new Square(0, 0, 5);
    shapes[1] = new Rectangle(1, 1, 4, 6);
    shapes[2] = new Circle(2, 2, 3);
    shapes[3] = new Ellipse(3, 3, 6, 4);

    ofstream fout("shapes.txt");
    for (int i = 0; i < SIZE; i++)
        shapes[i]->Save(fout);
    fout.close();

    Shape* loadedShapes[SIZE];
    ifstream fin("shapes.txt");
    for (int i = 0; i < SIZE; i++) {
        string type;
        fin >> type;
        if (type == "Square") loadedShapes[i] = new Square();
        else if (type == "Rectangle") loadedShapes[i] = new Rectangle();
        else if (type == "Circle") loadedShapes[i] = new Circle();
        else if (type == "Ellipse") loadedShapes[i] = new Ellipse();
        loadedShapes[i]->Load(fin);
    }
    fin.close();

    cout << "\nLoaded shapes:\n";
    for (int i = 0; i < SIZE; i++)
        loadedShapes[i]->Show();

  
    for (int i = 0; i < SIZE; i++) {
        delete shapes[i];
        delete loadedShapes[i];
    }

    return 0;
}
