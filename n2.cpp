#include <iostream>
#include <vector>
#include <set>
#include <string>

int main()
{
    // Исходный список с дубликатами
    std::vector<std::string> ips = {
        "192.168.1.1", "10.0.0.5", "192.168.1.1", "172.16.0.1", "10.0.0.5", "8.8.8.8"};
    // Конструктор из двух итераторов копирует элементы и заодно
    // std::set автоматически удаяет дубликаты и сортирует
    std::set<std::string> uniqueIps(ips.begin(), ips.end());

    std::cout << "Уникальные IP:\n";
    // Обход в порядке возрастания — благодаря сортировке внутри set
    for (const auto &ip : uniqueIps)
    {
        std::cout << ip << "\n";
    }

    return 0;
}