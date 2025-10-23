#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <locale> // по зд: для поддержки кириллицы

// по зд: Класс для управления логикой программы
class NumberProcessor {
private:
    std::vector<double> numbers; // по зд: поле - коллекция для вещественных чисел

public:
    // по зд: метод загрузки чисел из файла
    bool loadNumbersFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Ошибка: не удалось открыть файл " << filename << std::endl;
            return false; // по зд: защита от ошибок
        }

        double num;
        while (file >> num) {
            numbers.push_back(num);
        }
        file.close();
        return true;
    }

    // по зд: метод вывода содержимого коллекции
    void printNumbers() const {
        for (const auto& num : numbers) {
            std::cout << num << " ";
        }
        std::cout << std::endl;
    }

    // по зд: метод выполнения сортировки с компаратором
    void sortNumbers() {
        std::sort(numbers.begin(), numbers.end(), [](double a, double b) {
            bool a_in_24 = (a >= 2.0 && a <= 4.0);
            bool b_in_24 = (b >= 2.0 && b <= 4.0);
            bool a_in_01 = (a >= 0.0 && a <= 1.0);
            bool b_in_01 = (b >= 0.0 && b <= 1.0);

            // по зд: если оба числа в [2;4]
            if (a_in_24 && b_in_24) {
                // по зд: сортировка по убыванию
                return a > b;
            }
            // по зд: если a в [2;4], а b нет
            if (a_in_24) {
                return true; // по зд: a идёт перед b
            }
            // по зд: если b в [2;4], а a нет
            if (b_in_24) {
                return false; // по зд: a идёт после b
            }

            // по зд: если оба числа в [0;1]
            if (a_in_01 && b_in_01) {
                // по зд: сортировка по возрастанию
                return a < b;
            }
            // по зд: если a в [0;1], а b нет
            if (a_in_01) {
                return true; // по зд: a идёт перед b
            }
            // по зд: если b в [0;1], а a нет
            if (b_in_01) {
                return false; // по зд: a идёт после b
            }

            // по зд: если оба числа не в [2;4] и не в [0;1]
            // по зд: сортировка по убыванию
            return a > b;
            });
    }

    // по зд: геттер для проверки результата
    const std::vector<double>& getNumbers() const {
        return numbers;
    }
};

int main() {
    // по зд: установка русской локализации
    setlocale(LC_ALL, "Russian");

    NumberProcessor processor; // по зд: создание экземпляра класса

    // по зд: загрузка чисел из файла
    if (!processor.loadNumbersFromFile("input.txt")) {
        return 1; // по зд: выход при ошибке
    }

    // по зд: вывод содержимого коллекции до сортировки
    std::cout << "Содержимое коллекции до сортировки:" << std::endl;
    processor.printNumbers();

    // по зд: выполнение сортировки
    processor.sortNumbers();

    // по зд: вывод содержимого коллекции после сортировки
    std::cout << "Содержимое коллекции после сортировки:" << std::endl;
    processor.printNumbers();

    return 0;
}