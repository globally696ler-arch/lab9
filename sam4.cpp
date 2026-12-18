#include <iostream>
#include <map>
#include <string>
#include <vector>

// Меняет местами ключи и значения.
// Если у нескольких ключей было одинаковое значение,
// они собираются в вектор (чтобы не потерять дубликаты).
std::map<std::string, std::vector<std::string>>
invertMap(const std::map<std::string, std::string> &original)
{
    std::map<std::string, std::vector<std::string>> inverted;

    // проходим по всем парам ключ-значение
    for (const auto &[key, value] : original)
    {
        // бывшее значение становится ключом,
        // а бывший ключ добавляется в список значений
        inverted[value].push_back(key);
    }

    return inverted;
}

int main()
{
    // исходный словарь: ФИО -> группа (или любой другой пример)
    std::map<std::string, std::string> students = {
        {"Иванов", "ИУ7-11"},
        {"Петров", "ИУ7-12"},
        {"Сидоров", "ИУ7-11"},
        {"Кузнецов", "ИУ7-12"},
        {"Смирнова", "ИУ7-13"}};

    auto inverted = invertMap(students);

    // вывод результата
    for (const auto &[group, names] : inverted)
    {
        std::cout << group << ": ";
        for (const auto &name : names)
        {
            std::cout << name << " ";
        }
        std::cout << "\n";
    }

    return 0;
}