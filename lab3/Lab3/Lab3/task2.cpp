#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <vector>
#include <random>

class Base {
public:
    Base() { std::cout << "  Base()\n"; }
    Base(const Base&) { std::cout << "  Base(const Base&)\n"; }
    virtual ~Base() { std::cout << "  ~Base()\n"; }

    virtual void whoAmI() const { std::cout << "Я объект типа Base\n"; }
    virtual Base* clone() const { return new Base(*this); }   // виртуальное копирование
};

class Derived : public Base {
public:
    Derived() { std::cout << "  Derived()\n"; }
    Derived(const Derived& other) : Base(other) { std::cout << "  Derived(const Derived&)\n"; }
    ~Derived() override { std::cout << "  ~Derived()\n"; }

    void whoAmI() const override { std::cout << "Я объект типа Derived\n"; }
    Base* clone() const override { return new Derived(*this); }

    void onlyDerived() const { std::cout << "  (метод, существующий только в Derived)\n"; }
};

// Функция add: получает КОПИЮ объекта и помещает её в общее хранилище
void add(const Base& obj, std::vector<Base*>& storage) {
    storage.push_back(obj.clone());
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // корректный вывод кириллицы в консоли
#endif
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(1, 100);

    std::vector<Base*> storage;
    const int N = 8;

    std::cout << "=== Создание объектов и добавление копий в хранилище ===\n";
    for (int i = 0; i < N; ++i) {
        int r = dist(gen);
        Base* original = (r % 2 == 0) ? new Base() : new Derived();   // чёт -> Base, нечёт -> Derived
        std::cout << "Случайное число " << r << " -> создан "
            << (r % 2 == 0 ? "Base" : "Derived") << "\n";
        add(*original, storage);   // в хранилище попадает копия
        delete original;           // оригинал больше не нужен
    }

    std::cout << "\n=== Поведение объектов из хранилища ===\n";
    for (std::size_t i = 0; i < storage.size(); ++i) {
        std::cout << i + 1 << ") ";
        storage[i]->whoAmI();   // виртуальный вызов
        if (const Derived* d = dynamic_cast<const Derived*>(storage[i]))
            d->onlyDerived();
    }

    std::cout << "\n=== Освобождение ресурсов ===\n";
    for (Base* p : storage) delete p;
    storage.clear();
    return 0;
}
