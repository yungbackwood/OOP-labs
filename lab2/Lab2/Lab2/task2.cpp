#include <iostream>
#include <string>
#include <windows.h>


using namespace std;


class Publication {

private:

    string title;


public:

    void getdata() {

        cout << "Введите название: ";

        getline(cin >> ws, title);

    }


    void putdata() const {

        cout << "Название: " << title << '\n';

    }

};


class Sales {

private:

    float monthlySales[3]{};


public:

    void getdata() {

        cout << "Введите стоимость продаж за три месяца:\n";

        for (int month = 0; month < 3; ++month) {

            cout << "Месяц " << month + 1 << ": ";

            cin >> monthlySales[month];

        }

    }


    void putdata() const {

        cout << "Продажи за три месяца:\n";

        for (int month = 0; month < 3; ++month) {

            cout << "Месяц " << month + 1 << ": "

                << monthlySales[month] << '\n';
        }

    }

};


class Book : public Publication, public Sales {

private:

    int pages{};


public:

    void getdata() {

        Publication::getdata();

        cout << "Введите количество страниц: ";

        cin >> pages;

        Sales::getdata();

    }


    void putdata() const {

        Publication::putdata();

        cout << "Количество страниц: " << pages << '\n';

        Sales::putdata();

    }

};


class AudioBook : public Publication, public Sales {

private:

    float duration{};


public:

    void getdata() {

        Publication::getdata();

        cout << "Введите длительность записи (минуты): ";

        cin >> duration;

        Sales::getdata();

    }


    void putdata() const {

        Publication::putdata();

        cout << "Длительность записи: " << duration << " мин." << '\n';

        Sales::putdata();

    }

};


int main() {

    SetConsoleCP(1251);

    SetConsoleOutputCP(1251);


    Book printedBook;

    AudioBook audioBook;


    cout << "=== Ввод данных о книге ===\n";

    printedBook.getdata();


    cout << "\n=== Ввод данных об аудиокниге ===\n";

    audioBook.getdata();


    cout << "\n=== Данные о книге ===\n";

    printedBook.putdata();


    cout << "\n=== Данные об аудиокниге ===\n";

    audioBook.putdata();


    system("pause");

    return 0;

}
