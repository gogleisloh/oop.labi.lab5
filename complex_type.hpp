#ifndef COMPLEX_TYPE_HPP
#define COMPLEX_TYPE_HPP

#include <string>
#include <iostream>

struct ComplexType {
    int id;
    double value;
    std::string name;

    ComplexType(int i = 0, double v = 0.0, std::string n = "")
        : id(i), value(v), name(std::move(n)) {}
    
    friend std::ostream& operator<<(std::ostream& os, const ComplexType& obj) {
        return os << "{" << obj.id << ", " << obj.value << ", \"" << obj.name << "\"}";
    }
    
    bool operator==(const ComplexType& other) const {
        return id == other.id && value == other.value && name == other.name;
    }
};

#endif 