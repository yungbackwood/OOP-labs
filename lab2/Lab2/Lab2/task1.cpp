#include <iostream>
#include <string>
#include <windows.h>

using namespace std;


class Publication {

protected:

    string title;

    float price{};

public:

    virtual void getdata() {

        cout << "Введите название: ";

        getline(cin >> ws, title);



        cout << "Введите цену: ";

        cin >> price;

    }


    virtual void putdata() const {

        cout << "Название: " << title << '\n';

        cout << "Цена: " << price << " руб." << '\n';

    }


    virtual ~Publication() = default;

};


class Book : public Publication {

private:

    int pages{};


public:

    void getdata() override {

        Publication::getdata();

        cout << "Введите количество страниц: ";

        cin >> pages;

    }


    void putdata() const override {

        Publication::putdata();

        cout << "Количество страниц: " << pages << '\n';

    }

};


class AudioBook : public Publication {

private:

    int duration{};


public:

    void getdata() override {

        Publication::getdata();

        cout << "Введите длительность записи в минутах: ";

        cin >> duration;

    }


    void putdata() const override {

        Publication::putdata();

        cout << "Длительность записи: " << duration << " мин." << '\n';

    }

};


int main() {

    SetConsoleCP(1251);

    SetConsoleOutputCP(1251);


    Book printedBook;

    AudioBook audioBook;


    cout << "=== Ввод данных о печатной книге ===\n";

    printedBook.getdata();


    cout << "\n=== Ввод данных об аудиокниге ===\n";

    audioBook.getdata();


    cout << "\n=== Информация о печатной книге ===\n";

    printedBook.putdata();


    cout << "\n=== Информация об аудиокниге ===\n";

    audioBook.putdata();

    return 0;

}
