#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <clocale>

using namespace std;

// Типы книг
enum BookType
{
    Fiction = 1,
    Technical = 2
};

// Базовый класс книги
class Book
{
protected:
    string author;
    string title;

public:
    // Конструктор с проверкой автора и названия
    Book(const string& a, const string& t)
    {
        if (a.find_first_not_of(" \t\n\r") == string::npos ||
            t.find_first_not_of(" \t\n\r") == string::npos)
        {
            throw invalid_argument(
                "Автор и название книги не могут быть пустыми!");
        }

        author = a;
        title = t;
    }

    virtual ~Book() = default;

    virtual BookType getType() const = 0;

    virtual string getTypeName() const = 0;

    // Вывод информации о книге
    void show() const
    {
        cout << "Автор: " << author << endl;
        cout << "Название: " << title << endl;
        cout << "Тип: " << getTypeName() << endl;
        cout << "------------------------" << endl;
    }
};

// Класс художественной книги
class FictionBook : public Book
{
public:
    FictionBook(const string& a, const string& t)
        : Book(a, t)
    {
    }

    BookType getType() const override
    {
        return Fiction;
    }

    string getTypeName() const override
    {
        return "художественная";
    }
};

// Класс технической книги
class TechnicalBook : public Book
{
public:
    TechnicalBook(const string& a, const string& t)
        : Book(a, t)
    {
    }

    BookType getType() const override
    {
        return Technical;
    }

    string getTypeName() const override
    {
        return "техническая";
    }
};

// Класс библиотеки
class Library
{
private:
    vector<unique_ptr<Book>> books;

public:
    // Добавление книги в библиотеку
    void addBook(unique_ptr<Book> book)
    {
        books.push_back(move(book));
    }

    // Вывод всех книг
    void showBooks() const
    {
        for (const auto& book : books)
        {
            book->show();
        }
    }

    // Подсчёт книг с помощью switch
    void countWithSwitch() const
    {
        int fiction = 0;
        int technical = 0;

        for (const auto& book : books)
        {
            switch (book->getType())
            {
            case Fiction:
                fiction++;
                break;

            case Technical:
                technical++;
                break;
            }
        }

        cout << "\nПодсчёт с помощью switch:" << endl;
        cout << "Художественных книг: "
            << fiction << endl;
        cout << "Технических книг: "
            << technical << endl;
    }

    // Подсчёт книг без switch
    void countWithoutSwitch() const
    {
        int fiction = 0;
        int technical = 0;

        for (const auto& book : books)
        {
            if (book->getType() == Fiction)
            {
                fiction++;
            }
            else if (book->getType() == Technical)
            {
                technical++;
            }
        }

        cout << "\nПодсчёт без switch:" << endl;
        cout << "Художественных книг: "
            << fiction << endl;
        cout << "Технических книг: "
            << technical << endl;
    }
};

int main()
{
    setlocale(LC_ALL, "Russian");

    try
    {
        Library library;

        // Добавление художественных книг
        library.addBook(make_unique<FictionBook>(
            "Александр Пушкин",
            "Капитанская дочка"));

        library.addBook(make_unique<FictionBook>(
            "Лев Толстой",
            "Война и мир"));

        library.addBook(make_unique<FictionBook>(
            "Фёдор Достоевский",
            "Преступление и наказание"));

        // Добавление технических книг
        library.addBook(make_unique<TechnicalBook>(
            "Бьярне Страуструп",
            "Язык программирования C++"));

        library.addBook(make_unique<TechnicalBook>(
            "Эндрю Таненбаум",
            "Архитектура компьютера"));

        // Вывод списка книг
        cout << "Список книг библиотеки:" << endl;
        cout << "========================" << endl;

        library.showBooks();

        // Подсчёт двумя способами
        library.countWithSwitch();
        library.countWithoutSwitch();
    }
    catch (const exception& e)
    {
        cout << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
