#pragma once
class Point {
private:
    double x, y;

public:
   Point() : x(0), y(0) {}

   Point(double x, double y) : x(x), y(y) {}


    double getX() const { return x; };
    double getY() const { return y; };

    void setX(double a){x=a;};
    void setY(double b){y=b;};
};
//(Принцип єдиної відповідальності).Суть Клас повинен мати одну відповідальність.

//Клас Point :лише зберігає координати точки.Тобто має одну чітку задачу :представляти точку