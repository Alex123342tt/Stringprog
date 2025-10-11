#include <iostream>
#include <Windows.h>
#include <cstring>
using namespace std;

class String {
private:
    char* str;
    size_t size;
    static int count;

public:
    String(size_t n)
    {
        size = n;
        str = new char[size + 1];
        str[0] = '\0';
        count++;
    }

    String() : String(80) {}

    String(const char* s) : String(strlen(s))
    {
        strcpy_s(str, size + 1, s);
    }

    String(const String& other)
    {
        size = other.size;
        str = new char[size + 1];
        strcpy_s(str, size + 1, other.str);
        count++;
    }

    String(String&& other) noexcept
        : str(other.str), size(other.size)
    {
        other.str = nullptr;
        other.size = 0;
        count++;
        cout << "Викликано конструктор переміщення\n";
    }

    ~String()
    {
        delete[] str;
        count--;
    }

    void input()
    {
        char buffer[1000];
        cout << "Введіть рядок: ";
        cin.getline(buffer, 1000);

        delete[] str;

        size = strlen(buffer);
        str = new char[size + 1];
        strcpy_s(str, size + 1, buffer);
    }

    void output() const
    {
        if (str)
            cout << str << endl;
        else
            cout << "(порожній)" << endl;
    }

    static int getCount()
    {
        return count;
    }
};

int String::count = 0;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    String s1;
    String s2(20);
    String s3("Привіт світ");
    String s4(s3);

    cout << "Виведення об’єктів \n";
    cout << "s1: "; s1.output();
    cout << "s2: "; s2.output();
    cout << "s3: "; s3.output();
    cout << "s4 (копія s3): "; s4.output();

    String s5(move(s3));
    cout << "\ns5 (переміщено з s3): ";
    s5.output();
    cout << "s3 після переміщення: ";
    s3.output();

    cout << "\n-- Введення нового рядка в s1 --\n";
    s1.input();
    cout << "s1 тепер: ";
    s1.output();
    cout << "\ns6 (переміщено з s1): ";
    String s6(move(s1));
    cout << "s6 тепер: ";
    s6.output();
    cout << "s1 тепер: ";
    s1.output();

    cout << "\nКількість створених об’єктів: " << String::getCount() << endl;
}