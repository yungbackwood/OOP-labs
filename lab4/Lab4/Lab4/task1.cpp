#ifdef _WIN32
#include <windows.h>
#endif
#if defined(_WIN32) && defined(_DEBUG)
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>
#endif

#include <iostream>
#include <string>
#include <stdexcept>
#include <cstddef>

#if defined(_WIN32) && defined(_DEBUG)
#define new new(_NORMAL_BLOCK, __FILE__, __LINE__)   // чтобы в отчёте об утечках были файл и строка
#endif

// =====================================================================
//  Иерархия классов: средство передвижения
// =====================================================================
class Vehicle {
public:
    Vehicle(const std::string& name, double maxSpeed) : name_(name), maxSpeed_(maxSpeed) { ++alive_; }
    virtual ~Vehicle() { --alive_; }

    virtual void info() const = 0;            // чисто виртуальная функция
    static int alive() { return alive_; }     // сколько объектов Vehicle сейчас существует

protected:
    std::string name_;
    double maxSpeed_;

private:
    static int alive_;
};
int Vehicle::alive_ = 0;

class Bicycle : public Vehicle {
public:
    Bicycle(const std::string& name, double maxSpeed, int gears)
        : Vehicle(name, maxSpeed), gears_(gears) {
    }
    void info() const override {
        std::cout << "Велосипед: " << name_ << ", макс. скорость " << maxSpeed_
            << " км/ч, число передач " << gears_ << "\n";
    }
private:
    int gears_;
};

class Car : public Vehicle {
public:
    Car(const std::string& name, double maxSpeed, int doors)
        : Vehicle(name, maxSpeed), doors_(doors) {
    }
    void info() const override {
        std::cout << "Автомобиль: " << name_ << ", макс. скорость " << maxSpeed_
            << " км/ч, число дверей " << doors_ << "\n";
    }
private:
    int doors_;
};

class Truck : public Vehicle {
public:
    Truck(const std::string& name, double maxSpeed, double capacity)
        : Vehicle(name, maxSpeed), capacity_(capacity) {
    }
    void info() const override {
        std::cout << "Грузовик: " << name_ << ", макс. скорость " << maxSpeed_
            << " км/ч, грузоподъёмность " << capacity_ << " т\n";
    }
private:
    double capacity_;
};

// =====================================================================
//  Шаблонный класс: массив указателей на объекты произвольного класса
// =====================================================================
template <typename T>
class PtrArray {
public:
    // Максимально допустимый размер массива для данного типа
    static const std::size_t MAX_CAPACITY = 100;

    explicit PtrArray(std::size_t capacity) : data_(nullptr), size_(0), capacity_(capacity) {
        if (capacity > MAX_CAPACITY)   // дополнительное задание: length_error
            throw std::length_error("Размер массива " + std::to_string(capacity) +
                " больше допустимого (" + std::to_string(MAX_CAPACITY) + ")");
        data_ = new T * [capacity_];
    }

    // Массив владеет объектами и сам их удаляет
    ~PtrArray() {
        for (std::size_t i = 0; i < size_; ++i) {
            delete data_[i];
        }
        delete[] data_;
    }

    // Копирование запрещено, чтобы не получить двойное удаление объектов
    PtrArray(const PtrArray&) = delete;
    PtrArray& operator=(const PtrArray&) = delete;

    // Добавление объекта. При переполнении объект остаётся во владении вызывающего кода
    void add(T* p) {
        if (size_ >= capacity_)
            throw std::length_error("Массив заполнен: нельзя добавить больше " +
                std::to_string(capacity_) + " элементов");
        data_[size_++] = p;
    }

    // Перегруженная операция [ ]: при несуществующем индексе выбрасывается исключение
    T& operator[](std::size_t index) {
        check(index);
        return *data_[index];
    }
    const T& operator[](std::size_t index) const {
        check(index);
        return *data_[index];
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }

private:
    void check(std::size_t index) const {
        if (index >= size_)
            throw std::out_of_range("Индекс " + std::to_string(index) +
                " вне диапазона [0; " + std::to_string(size_) + ")");
    }

    T** data_;
    std::size_t size_;
    std::size_t capacity_;
};

// =====================================================================
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // корректный вывод кириллицы в консоли
#endif
#if defined(_WIN32) && defined(_DEBUG)
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);   // отчёт об утечках при выходе
#endif

    {   // отдельный блок: все массивы будут уничтожены до проверки счётчика объектов
        // ---------- 1. Массив указателей на Vehicle (полиморфные объекты) ----------
        std::cout << "=== 1. PtrArray<Vehicle> ===\n";
        PtrArray<Vehicle> vehicles(5);
        vehicles.add(new Bicycle("Stels Navigator", 35.0, 21));
        vehicles.add(new Car("Toyota Camry", 210.0, 4));
        vehicles.add(new Truck("КАМАЗ-5320", 90.0, 8.0));
        vehicles.add(new Car("Lada Vesta", 180.0, 4));
        vehicles.add(new Bicycle("Forward Sporting", 40.0, 24));

        std::cout << "Элементов: " << vehicles.size() << " из " << vehicles.capacity() << "\n";
        for (std::size_t i = 0; i < vehicles.size(); ++i) {
            std::cout << i << ") ";
            vehicles[i].info();         // operator[] + полиморфный вызов
        }

        // ---------- 2. Тот же шаблон с другими классами ----------
        std::cout << "\n=== 2. PtrArray<Car> ===\n";
        PtrArray<Car> cars(2);
        cars.add(new Car("Kia Rio", 190.0, 4));
        cars.add(new Car("Mazda MX-5", 220.0, 2));
        for (std::size_t i = 0; i < cars.size(); ++i)
            cars[i].info();

        std::cout << "\n=== 3. PtrArray<std::string> ===\n";
        PtrArray<std::string> names(3);
        names.add(new std::string("велосипед"));
        names.add(new std::string("автомобиль"));
        names.add(new std::string("грузовик"));
        for (std::size_t i = 0; i < names.size(); ++i)
            std::cout << i << ") " << names[i] << "\n";

        // ---------- 4. Несуществующий индекс -> out_of_range ----------
        std::cout << "\n=== 4. Обращение по несуществующему индексу ===\n";
        try {
            vehicles[10].info();
        }
        catch (const std::out_of_range& e) {
            std::cout << "Перехвачено std::out_of_range: " << e.what() << "\n";
        }

        // ---------- 5. Дополнительное задание: length_error ----------
        std::cout << "\n=== 5. Обработка std::length_error ===\n";
        try {
            PtrArray<Vehicle> huge(1000000);   // размер больше допустимого
            std::cout << "Этого сообщения быть не должно\n";
        }
        catch (const std::length_error& e) {
            std::cout << "Перехвачено std::length_error: " << e.what() << "\n";
        }

        // Массивы cars (2 из 2) и vehicles (5 из 5) уже заполнены.
        // Если массив не принял объект, им по-прежнему владеет вызывающий код и он должен его удалить.
        Car* lexus = new Car("Lexus LS", 250.0, 4);
        try {
            cars.add(lexus);
        }
        catch (const std::length_error& e) {
            std::cout << "Перехвачено std::length_error: " << e.what() << "\n";
            delete lexus;
        }
        Truck* extra = new Truck("МАЗ-5440", 100.0, 20.0);
        try {
            vehicles.add(extra);
        }
        catch (const std::length_error& e) {
            std::cout << "Перехвачено std::length_error: " << e.what() << "\n";
            delete extra;
        }
        std::cout << "\nОбъектов Vehicle до выхода из блока: " << Vehicle::alive() << "\n";
    }   // здесь массивы удаляют свои объекты

    std::cout << "\n=== Проверка утечек памяти ===\n";
    std::cout << "Объектов Vehicle после освобождения: " << Vehicle::alive() << "\n";
    return 0;
}
