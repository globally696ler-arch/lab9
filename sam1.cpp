#include <iostream>
#include <map>
#include <string>
#include <stdexcept>

class Inventory
{
private:
    // товар (название) -> количество
    std::map<std::string, int> items_;

public:
    // ── Добавление товара ────────────────────────────────────────────────
    // Если товар уже есть — увеличиваем количество.
    void add(const std::string &name, int qty = 1)
    {
        if (qty <= 0)
            throw std::invalid_argument("Количество должно быть положительным");
        items_[name] += qty; // operator[] создаёт запись со значением 0, если её нет
    }

    // ── Удаление товара ──────────────────────────────────────────────────
    // Полное удаление позиции из инвентаря.
    // Возвращает true, если товар был и удалён.
    bool remove(const std::string &name)
    {
        return items_.erase(name) > 0; // erase возвращает число удалённых элементов (0 или 1)
    }

    // ── Обновление количества (установить точное значение) ───────────────
    void update(const std::string &name, int qty)
    {
        auto it = items_.find(name);
        if (it == items_.end())
            throw std::out_of_range("Товар не найден: " + name);
        if (qty < 0)
            throw std::invalid_argument("Количество не может быть отрицательным");
        if (qty == 0)
            items_.erase(it); // 0 штук = товара нет
        else
            it->second = qty;
    }

    // ── Изменение количества на дельту (может быть отрицательной) ────────
    void change(const std::string &name, int delta)
    {
        auto it = items_.find(name);
        if (it == items_.end())
            throw std::out_of_range("Товар не найден: " + name);
        int new_qty = it->second + delta;
        if (new_qty < 0)
            throw std::invalid_argument("Недостаточно товара на складе");
        if (new_qty == 0)
            items_.erase(it);
        else
            it->second = new_qty;
    }

    // ── Получение количества (0, если товара нет) ────────────────────────
    int count(const std::string &name) const
    {
        auto it = items_.find(name);
        return it == items_.end() ? 0 : it->second;
    }

    bool contains(const std::string &name) const
    {
        return items_.count(name) > 0;
    }

    // ── Вывод инвентаря (std::map уже отсортирован по ключу) ─────────────
    void print() const
    {
        if (items_.empty())
        {
            std::cout << "(инвентарь пуст)\n";
            return;
        }
        std::cout << "Инвентарь:\n";
        for (const auto &[name, qty] : items_) // structured bindings (C++17)
            std::cout << "  " << name << ": " << qty << " шт.\n";
    }

    size_t size() const { return items_.size(); }
    bool empty() const { return items_.empty(); }
};

// ── Демонстрация ─────────────────────────────────────────────────────────
int main()
{
    Inventory inv;

    inv.add("яблоко", 5);
    inv.add("банан", 3);
    inv.add("яблоко", 2); // яблоко: 5 + 2 = 7
    inv.add("груша");     // по умолчанию 1

    inv.print();
    // банан: 3
    // груша: 1
    // яблоко: 7   (порядок — по алфавиту, т.к. std::map)

    std::cout << "\nЯблок: " << inv.count("яблоко") << "\n\n";

    inv.change("банан", -1); // продали 1 банан → осталось 2
    inv.update("груша", 10); // установили ровно 10

    inv.remove("яблоко"); // убрали позицию целиком

    inv.print();

    std::cout << "\nЯблок после удаления: " << inv.count("яблоко") << "\n";
    std::cout << "Позиций в инвентаре: " << inv.size() << "\n";

    // Проверка обработки ошибок:
    try
    {
        inv.change("молоко", -1); // товара нет
    }
    catch (const std::exception &e)
    {
        std::cout << "\nОшибка: " << e.what() << "\n";
    }
    try
    {
        inv.change("банан", -100); // недостаточно на складе
    }
    catch (const std::exception &e)
    {
        std::cout << "Ошибка: " << e.what() << "\n";
    }

    return 0;
}