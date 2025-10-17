#include <iostream>
#include <fstream>
#include <string>
#include <stack>
#include <sstream>
#include <vector>
#include <cctype>
#include <stdexcept>

class RPNCalculator {
private:
    std::string inputExpression;
    std::string rpnExpression;
    double result;
    
    // Проверка корректности скобок
    bool validateBrackets(const std::string& expr) {
        std::stack<char> brackets;
        for (char c : expr) {
            if (c == '(' || c == '[' || c == '{') {
                brackets.push(c);
            } else if (c == ')' || c == ']' || c == '}') {
                if (brackets.empty()) return false;
                char top = brackets.top();
                brackets.pop();
                if ((c == ')' && top != '(') || 
                    (c == ']' && top != '[') || 
                    (c == '}' && top != '{')) {
                    return false;
                }
            }
        }
        return brackets.empty();
    }
    
    // Определение приоритета операторов
    int getPriority(char op) {
        switch (op) {
            case '+':
            case '-':
                return 1;
            case '*':
            case '/':
                return 2;
            default:
                return 0;
        }
    }
    
    // Проверка, является ли символ оператором
    bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/';
    }
    
    // Преобразование в обратную польскую запись
    std::string convertToRPN(const std::string& expr) {
        std::stack<char> operators;
        std::string result = "";
        
        for (size_t i = 0; i < expr.length(); i++) {
            char c = expr[i];
            
            if (std::isspace(c)) continue;
            
            if (std::isdigit(c)) {
                // Читаем многозначное число
                while (i < expr.length() && (std::isdigit(expr[i]) || expr[i] == '.')) {
                    result += expr[i];
                    i++;
                }
                i--; // Корректируем индекс
                result += " ";
            }
            else if (c == '(' || c == '[' || c == '{') {
                operators.push(c);
            }
            else if (c == ')' || c == ']' || c == '}') {
                char openBracket = (c == ')') ? '(' : (c == ']') ? '[' : '{';
                while (!operators.empty() && operators.top() != openBracket) {
                    result += operators.top();
                    result += " ";
                    operators.pop();
                }
                if (!operators.empty()) {
                    operators.pop(); // Удаляем открывающую скобку
                }
            }
            else if (isOperator(c)) {
                while (!operators.empty() && 
                       getPriority(operators.top()) >= getPriority(c) &&
                       operators.top() != '(' && operators.top() != '[' && operators.top() != '{') {
                    result += operators.top();
                    result += " ";
                    operators.pop();
                }
                operators.push(c);
            }
        }
        
        // Выгружаем оставшиеся операторы
        while (!operators.empty()) {
            result += operators.top();
            result += " ";
            operators.pop();
        }
        
        return result;
    }
    
    // Вычисление результата по обратной польской записи
    double calculateRPN(const std::string& rpn) {
        std::stack<double> operands;
        std::istringstream iss(rpn);
        std::string token;
        
        while (iss >> token) {
            if (token == "+" || token == "-" || token == "*" || token == "/") {
                if (operands.size() < 2) {
                    throw std::runtime_error("Некорректное выражение");
                }
                
                double b = operands.top(); operands.pop();
                double a = operands.top(); operands.pop();
                
                double result;
                if (token == "+") result = a + b;
                else if (token == "-") result = a - b;
                else if (token == "*") result = a * b;
                else if (token == "/") {
                    if (b == 0) throw std::runtime_error("Деление на ноль");
                    result = a / b;
                }
                
                operands.push(result);
            } else {
                // Это число
                operands.push(std::stod(token));
            }
        }
        
        if (operands.size() != 1) {
            throw std::runtime_error("Некорректное выражение");
        }
        
        return operands.top();
    }

public:
    // Конструктор
    RPNCalculator() : result(0.0) {}
    
    // Основной метод обработки выражения
    bool processExpression(const std::string& expression) {
        inputExpression = expression;
        
        // Проверка корректности скобок
        if (!validateBrackets(expression)) {
            std::cout << "Ошибка: Некорректная расстановка скобок!" << std::endl;
            return false;
        }
        
        std::cout << "Выражение корректно" << std::endl;
        
        try {
            // Преобразование в ОПЗ
            rpnExpression = convertToRPN(expression);
            
            // Вычисление результата
            result = calculateRPN(rpnExpression);
            
            return true;
        } catch (const std::exception& e) {
            std::cout << "Ошибка при вычислении: " << e.what() << std::endl;
            return false;
        }
    }
    
    // Вывод результатов
    void printResults() {
        std::cout << "Результат в постфиксной записи: " << rpnExpression << std::endl;
        std::cout << "Результат вычисления выражения в постфиксной нотации: " << result << std::endl;
    }
    
    // Сохранение в файл
    void saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            file << "Исходное выражение: " << inputExpression << std::endl;
            file << "Обратная польская запись: " << rpnExpression << std::endl;
            file << "Результат: " << result << std::endl;
            file.close();
            std::cout << "Результаты сохранены в файл: " << filename << std::endl;
        } else {
            std::cout << "Ошибка при сохранении файла!" << std::endl;
        }
    }
    
    // Геттеры
    std::string getInputExpression() const { return inputExpression; }
    std::string getRPNExpression() const { return rpnExpression; }
    double getResult() const { return result; }
};

// Класс для генерации исходных данных
class DataGenerator {
private:
    std::vector<std::string> expressions;
    
public:
    DataGenerator() {
        // Примеры выражений для тестирования
        expressions = {
            "12+3*45/{67-58}",
            "2+3*4",
            "(1+2)*3",
            "10-2*3",
            "15/{3+2}",
            "2*{3+4*[5-2]}",
            "100/[20-{5*2}]"
        };
    }
    
    void generateTestFile(const std::string& filename) {
        std::ofstream file(filename);
        if (file.is_open()) {
            for (const auto& expr : expressions) {
                file << expr << std::endl;
            }
            file.close();
            std::cout << "Тестовые данные сохранены в файл: " << filename << std::endl;
        } else {
            std::cout << "Ошибка при создании файла с тестовыми данными!" << std::endl;
        }
    }
    
    void printExpressions() {
        std::cout << "Доступные выражения для тестирования:" << std::endl;
        for (size_t i = 0; i < expressions.size(); i++) {
            std::cout << i + 1 << ". " << expressions[i] << std::endl;
        }
    }
    
    std::string getExpression(int index) {
        if (index >= 0 && index < static_cast<int>(expressions.size())) {
            return expressions[index];
        }
        return "";
    }
    
    size_t getExpressionsCount() const { return expressions.size(); }
};

int main() {
    std::cout << "=== Лабораторная работа №2: Обратная польская запись ===" << std::endl << std::endl;
    
    RPNCalculator calculator;
    DataGenerator generator;
    
    // Задание 2: Генератор исходных данных
    std::cout << "=== Задание 2: Генератор исходных данных ===" << std::endl;
    generator.generateTestFile("test_expressions.txt");
    generator.printExpressions();
    std::cout << std::endl;
    
    // Задание 1: Основная работа
    std::cout << "=== Задание 1: Обработка выражений ===" << std::endl;
    
    int choice;
    std::cout << "Выберите способ ввода:" << std::endl;
    std::cout << "1. Ввести выражение вручную" << std::endl;
    std::cout << "2. Выбрать из готовых примеров" << std::endl;
    std::cout << "3. Обработать пример из задания: 12+3*45/{67-58}" << std::endl;
    std::cout << "Ваш выбор: ";
    std::cin >> choice;
    
    std::string expression;
    
    switch (choice) {
        case 1: {
            std::cout << "Введите арифметическое выражение: ";
            std::cin.ignore();
            std::getline(std::cin, expression);
            break;
        }
        case 2: {
            generator.printExpressions();
            int exprChoice;
            std::cout << "Выберите номер выражения: ";
            std::cin >> exprChoice;
            expression = generator.getExpression(exprChoice - 1);
            if (expression.empty()) {
                std::cout << "Некорректный номер выражения!" << std::endl;
                return 1;
            }
            break;
        }
        case 3: {
            expression = "12+3*45/{67-58}";
            break;
        }
        default: {
            std::cout << "Некорректный выбор!" << std::endl;
            return 1;
        }
    }
    
    std::cout << std::endl << "Обрабатываем выражение: " << expression << std::endl;
    
    // Обработка выражения
    if (calculator.processExpression(expression)) {
        calculator.printResults();
        
        // Сохранение в файл
        calculator.saveToFile("result.txt");
    }
    
    return 0;
}