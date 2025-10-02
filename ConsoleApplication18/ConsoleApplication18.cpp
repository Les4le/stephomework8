// ConsoleApplication18.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

class Shape {
public:
    virtual void Show() const = 0;           
    virtual void Save(ofstream& out) const = 0;
    virtual void Load(ifstream& in) = 0;   
    virtual string Type() const = 0;      
    virtual ~Shape() {}
};

class Square : public Shape {
private:
    int x, y;  
    int side;  
public:
    Square(int x = 0, int y = 0, int s = 0) : x(x), y(y), side(s) {}

    void Show() const override {
        cout << "Square: (" << x << ", " << y << "), side = " << side << endl;
    }

    void Save(ofstream& out) const override {
        out << "Square " << x << " " << y << " " << side << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> side;
    }

    string Type() const override { return "Square"; }
};

class Rectangle : public Shape {
private:
    int x, y;
    int width, height;
public:
    Rectangle(int x = 0, int y = 0, int w = 0, int h = 0) : x(x), y(y), width(w), height(h) {}

    void Show() const override {
        cout << "Rectangle: (" << x << ", " << y << "), width = "
            << width << ", height = " << height << endl;
    }

    void Save(ofstream& out) const override {
        out << "Rectangle " << x << " " << y << " " << width << " " << height << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> width >> height;
    }

    string Type() const override { return "Rectangle"; }
};

class Circle : public Shape {
private:
    int x, y;  
    int r;      
public:
    Circle(int x = 0, int y = 0, int r = 0) : x(x), y(y), r(r) {}

    void Show() const override {
        cout << "Circle: center (" << x << ", " << y << "), radius = " << r << endl;
    }

    void Save(ofstream& out) const override {
        out << "Circle " << x << " " << y << " " << r << endl;
    }

    void Load(ifstream& in) override {
        in >> x >> y >> r;
    }

    string Type() const override { return "Circle"; }
};

int main() {

    vector<Square> squares = { Square(1, 2, 5) };
    vector<Rectangle> rects = { Rectangle(0, 0, 4, 6) };
    vector<Circle> circles = { Circle(3, 3, 10) };

    ofstream fout("shapes.txt");
    for (auto& s : squares) s.Save(fout);
    for (auto& r : rects) r.Save(fout);
    for (auto& c : circles) c.Save(fout);
    fout.close();

    vector<Square> loadSquares;
    vector<Rectangle> loadRects;
    vector<Circle> loadCircles;

    ifstream fin("shapes.txt");
    string type;
    while (fin >> type) {
        if (type == "Square") {
            Square sq;
            sq.Load(fin);
            loadSquares.push_back(sq);
        }
        else if (type == "Rectangle") {
            Rectangle rect;
            rect.Load(fin);
            loadRects.push_back(rect);
        }
        else if (type == "Circle") {
            Circle cir;
            cir.Load(fin);
            loadCircles.push_back(cir);
        }
    }
    fin.close();

    cout << "\nLoaded shapes:\n";
    for (auto& s : loadSquares) s.Show();
    for (auto& r : loadRects) r.Show();
    for (auto& c : loadCircles) c.Show();

}
