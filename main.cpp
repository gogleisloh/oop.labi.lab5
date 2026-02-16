#include "fixed_block_memory_resource.hpp"
#include "stack.hpp"
#include "stack_iterator.hpp"
#include "complex_type.hpp"
#include <iostream>

int main() {
    std::cout << "=== Лабораторная работа №5: Итераторы и аллокаторы ===\n";
    std::cout << "Вариант 2: Стек с фиксированным блоком памяти\n\n";
    
    {
        std::cout << "1. Демонстрация стека int:\n";
        FixedBlockMemoryResource mr(1024);
        Stack<int> intStack(&mr);
        
        for (int i = 1; i <= 5; ++i) {
            intStack.push(i * 10);
        }
        
        std::cout << "   Содержимое стека (сверху вниз): ";
        for (auto it = StackIterator<int>(intStack.get_top()); 
             it != StackIterator<int>(nullptr); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";
        
        std::cout << "   Извлечение элементов: ";
        while (!intStack.empty()) {
            std::cout << intStack.top() << " ";
            intStack.pop();
        }
        std::cout << "\n\n";
    }
    
    {
        std::cout << "2. Демонстрация стека ComplexType:\n";
        FixedBlockMemoryResource mr(2048);
        Stack<ComplexType> complexStack(&mr);
        
        complexStack.push(ComplexType(1, 3.14159, "Pi"));
        complexStack.push(ComplexType(2, 2.71828, "Euler"));
        complexStack.push(ComplexType(3, 1.61803, "Золотое сечение"));
        
        std::cout << "   Содержимое стека:\n";
        for (auto it = StackIterator<ComplexType>(complexStack.get_top()); 
             it != StackIterator<ComplexType>(nullptr); ++it) {
            std::cout << "     " << *it << "\n";
        }
        
        std::cout << "\n   Извлечение элементов:\n";
        while (!complexStack.empty()) {
            std::cout << "     " << complexStack.top() << "\n";
            complexStack.pop();
        }
        std::cout << "\n";
    }
    
    {
        std::cout << "3. Демонстрация переиспользования памяти:\n";
        FixedBlockMemoryResource mr(512);
        Stack<int> stack(&mr);
        
        std::cout << "   Выделяем 10 элементов...\n";
        for (int i = 0; i < 10; ++i) {
            stack.push(i);
        }
        
        std::cout << "   Освобождаем память...\n";
        while (!stack.empty()) {
            stack.pop();
        }
        
        std::cout << "   Выделяем снова 10 элементов...\n";
        for (int i = 10; i < 20; ++i) {
            stack.push(i);
        }
        
        std::cout << "   Результат: ";
        while (!stack.empty()) {
            std::cout << stack.top() << " ";
            stack.pop();
        }
        std::cout << "\n";
    }
    
    std::cout << "\n=== Программа успешно завершена ===\n";
    return 0;
}
