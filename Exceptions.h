#pragma once
#include <exception>
#include <string>
using namespace std;
class EllipseException : public exception {
private:
    string msg;

public:
    EllipseException(string m) : msg(m) {}

    const char* what() const noexcept override {
        return msg.c_str();
    }
};


//Клас EllipseException реалізує власний тип виключення, наслідуючи std::exception, що дозволяє дотримуватись SRP та OCP, оскільки він ізолює логіку помилок і розширює стандартну систему обробки виключень без її зміни.