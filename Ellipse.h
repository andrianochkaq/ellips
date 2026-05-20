#pragma once
#include "Point.h"
#include <iostream>
using namespace std;
class Ellipse {
private:
    Point center;
    double a; // велика піввісь
    double b; // мала піввісь

public:
    Ellipse();
    Ellipse(Point c, double a, double b);

    // копіювання / переміщення
    Ellipse(const Ellipse& other);
    Ellipse(Ellipse&& other) noexcept;

    Ellipse& operator=(const Ellipse& other);
    Ellipse& operator=(Ellipse&& other) noexcept;

    double area() const;
    double eccentricity() const;

    bool isValid() const; //чи правильні значення

    friend   ostream& operator<<(  ostream& os, const Ellipse& e);
};
//
//1. S — Single Responsibility Principle(SRP)
//клас має мати лише одну відповідальність
//Його відповідальність :
//✔️ представляти геометричний еліпс ✔️ виконувати математичні обчислення для нього
//2. O — Open / Closed Principle(OCP)
//клас відкритий для розширення, але закритий для зміни
//Ellipse & operator=(Ellipse&& other) noexcept
//Ellipse(const Ellipse& other)
//Кращі методи
//double area() const;
//double eccentricity() const;
//bool isValid() const;
//додати нові методи(perimeter, focus)
//НЕ змінюючи існуючий код
//📌 Але ще краще OCP проявляється через :
//👉 ти додаєш нову поведінку(вивід) без зміни внутрішньої логіки класу
//
//4. I — Interface Segregation Principle(ISP) не змушувати клас реалізовувати зайві інтерфейси
//Клас НЕ перевантажений зайвими інтерфейсами.
//Він має тільки потрібне :
//обчислення
//перевірка
//копіювання
//вивід
// немає “всього і одразу”(типу saveToFile, draw, network)
//🔥 Чи є тут DIP ?
//✔️ Так — але слабко
//Бо :
//Ellipse НЕ працює з “сирими координатами”(double x, y)
//він використовує окрему сутність Point
//📌 Але чому це НЕ ідеальний DIP
// Ellipse напряму залежить від конкретного класу
