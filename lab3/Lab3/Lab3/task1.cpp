#ifdef _WIN32
#include <windows.h>
#endif
#include <iostream>
#include <string>
#include <vector>
#include <utility>

// Шаблонная функция создания объектов (объявление нужно заранее,
// чтобы указать её дружественной в классах)
template <typename T, typename... Args>
T* create(Args&&... args);

// ---------- Базовый класс: деталь ----------
class Detail {
protected:
    // Конструкторы в зоне protected: явное создание объектов запрещено
    Detail() : name_("Безымянная деталь"), mass_(0.0) {}
    Detail(const std::string& name, double mass) : name_(name), mass_(mass) {}

public:
    virtual ~Detail() { std::cout << "  ~Detail: " << name_ << "\n"; }

    virtual void print() const {
        std::cout << "Деталь: " << name_ << ", масса = " << mass_ << " кг\n";
    }
    virtual double totalMass() const { return mass_; }

    const std::string& name() const { return name_; }

    // Шаблонная дружественная функция получает доступ к protected-конструкторам
    template <typename T, typename... Args>
    friend T* create(Args&&... args);

protected:
    std::string name_;
    double mass_;
};

// ---------- Производный класс: сборка ----------
class Assembly : public Detail {
protected:
    Assembly() : Detail("Безымянная сборка", 0.0), partsCount_(0) {}
    Assembly(const std::string& name, double ownMass, int partsCount)
        : Detail(name, ownMass), partsCount_(partsCount) {
    }

public:
    ~Assembly() override { std::cout << "  ~Assembly: " << name_ << "\n"; }

    void print() const override {
        std::cout << "Сборка: " << name_ << ", собственная масса = " << mass_
            << " кг, количество деталей = " << partsCount_ << "\n";
    }
    double totalMass() const override { return mass_ + partsCount_ * 0.5; }

    template <typename T, typename... Args>
    friend T* create(Args&&... args);

private:
    int partsCount_;
};

// Определение шаблонной дружественной функции
template <typename T, typename... Args>
T* create(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // корректный вывод кириллицы в консоли
#endif
    // Detail d;            // ошибка компиляции: конструктор protected
    // Assembly a;          // ошибка компиляции: конструктор protected
    // Detail* p = new Detail();   // тоже ошибка

    std::vector<Detail*> storage;   // хранилище

    storage.push_back(create<Detail>("Болт М8", 0.02));
    storage.push_back(create<Detail>("Гайка М8", 0.01));
    storage.push_back(create<Assembly>("Редуктор", 3.5, 12));
    storage.push_back(create<Detail>());
    storage.push_back(create<Assembly>("Корпус двигателя", 12.0, 30));
    storage.push_back(create<Assembly>());

    std::cout << "=== Содержимое хранилища ===\n";
    for (const Detail* p : storage) {
        p->print();   // полиморфный вызов
        std::cout << "   Полная масса: " << p->totalMass() << " кг\n";
    }

    std::cout << "\n=== Освобождение ресурсов ===\n";
    for (Detail* p : storage)
        delete p;     // виртуальный деструктор
    storage.clear();
    return 0;
}
