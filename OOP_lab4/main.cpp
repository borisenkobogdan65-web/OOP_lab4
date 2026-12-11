
#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <climits>

using namespace std;

class Money
{
private:
    long hryvnias;
    unsigned char kopecks;

    // Перетворення суми в копійки
    long long toKopecks() const
    {
        return (long long)hryvnias * 100 + kopecks;
    }

    // Створення суми з копійок
    static Money fromKopecks(long long value)
    {
        if (value < 0 || value / 100 > LONG_MAX)
            throw invalid_argument("Incorrect money amount!");

        return Money((long)(value / 100),
            (int)(value % 100));
    }

public:

    // Конструктор без параметрів
    Money() : hryvnias(0), kopecks(0)
    {
        cout << "Default constructor\n";
    }

    // Конструктор з одним параметром
    Money(long h) : hryvnias(0), kopecks(0)
    {
        if (!Init(h, 0))
            throw invalid_argument("Incorrect amount!");

        cout << "Constructor with one parameter\n";
    }

    // Конструктор з двома параметрами
    Money(long h, int k) : hryvnias(0), kopecks(0)
    {
        if (!Init(h, k))
            throw invalid_argument("Incorrect amount!");

        cout << "Constructor with two parameters\n";
    }

    // Конструктор копіювання
    Money(const Money& other)
        : hryvnias(other.hryvnias),
        kopecks(other.kopecks)
    {
        cout << "Copy constructor\n";
    }

    // Деструктор
    ~Money()
    {
        cout << "Destructor called\n";
    }

    // Ініціалізація
    bool Init(long h, int k)
    {
        if (h < 0 || k < 0 || k > 99)
            return false;

        hryvnias = h;
        kopecks = (unsigned char)k;

        return true;
    }

    // Введення даних
    void Read()
    {
        long h;
        int k;

        do
        {
            cout << "Enter hryvnias: ";

            if (!(cin >> h))
                throw invalid_argument("Invalid input!");

            cout << "Enter kopecks (0-99): ";

            if (!(cin >> k))
                throw invalid_argument("Invalid input!");

            if (!Init(h, k))
                cout << "Incorrect data! Try again.\n";

        } while (h < 0 || k < 0 || k > 99);
    }

    // Перетворення в рядок
    string toString() const
    {
        ostringstream out;

        out << hryvnias << ","
            << setw(2) << setfill('0')
            << (int)kopecks << " UAH";

        return out.str();
    }

    // Виведення на екран
    void Display() const
    {
        cout << toString() << endl;
    }

    // Додавання
    Money operator+(const Money& other) const
    {
        return fromKopecks(
            toKopecks() + other.toKopecks()
        );
    }

    // Віднімання
    Money operator-(const Money& other) const
    {
        return fromKopecks(
            toKopecks() - other.toKopecks()
        );
    }

    // Ділення однієї суми на іншу
    double operator/(const Money& other) const
    {
        if (other.toKopecks() == 0)
            throw invalid_argument("Division by zero!");

        return (double)toKopecks() /
            other.toKopecks();
    }

    // Ділення на дробове число
    Money operator/(double number) const
    {
        if (number <= 0)
            throw invalid_argument("Invalid divisor!");

        return fromKopecks(
            (long long)(toKopecks() / number + 0.5)
        );
    }

    // Множення на дробове число
    Money operator*(double number) const
    {
        if (number < 0)
            throw invalid_argument("Invalid multiplier!");

        return fromKopecks(
            (long long)(toKopecks() * number + 0.5)
        );
    }

    // Операції порівняння
    bool operator==(const Money& other) const
    {
        return toKopecks() == other.toKopecks();
    }

    bool operator!=(const Money& other) const
    {
        return !(*this == other);
    }

    bool operator<(const Money& other) const
    {
        return toKopecks() < other.toKopecks();
    }

    bool operator>(const Money& other) const
    {
        return toKopecks() > other.toKopecks();
    }

    bool operator<=(const Money& other) const
    {
        return toKopecks() <= other.toKopecks();
    }

    bool operator>=(const Money& other) const
    {
        return toKopecks() >= other.toKopecks();
    }
};

int main()
{
    try
    {
        cout << "LABORATORY WORK 4\n";
        cout << "Operator overloading - Money\n\n";

        Money a;
        Money b(100);
        Money c(50, 75);

        cout << "\nFirst object: ";
        a.Display();

        cout << "Second object: ";
        b.Display();

        cout << "Third object: ";
        c.Display();

        // Перевірка конструктора копіювання
        Money copy(c);

        cout << "\nCopied object: ";
        copy.Display();

        // Введення двох сум
        cout << "\nEnter first amount:\n";
        a.Read();

        cout << "\nEnter second amount:\n";
        b.Read();

        cout << "\nFirst amount: ";
        a.Display();

        cout << "Second amount: ";
        b.Display();

        // Додавання
        cout << "\nAddition: ";
        Money sum = a + b;
        sum.Display();

        // Віднімання
        cout << "Subtraction: ";

        if (a >= b)
        {
            Money difference = a - b;
            difference.Display();
        }
        else
        {
            cout << "Result is negative\n";
        }

        // Ділення сум
        cout << "Division of amounts: ";

        if (b == Money())
            cout << "Division by zero!\n";
        else
            cout << a / b << endl;

        // Ділення на дробове число
        cout << "\nDivision by 2:\n";
        Money divided = a / 2.0;
        divided.Display();

        // Множення на дробове число
        cout << "Multiplication by 2:\n";
        Money multiplied = a * 2.0;
        multiplied.Display();

        // Порівняння
        cout << "\nComparison:\n";

        if (a == b)
            cout << "Amounts are equal\n";
        else if (a > b)
            cout << "First amount is greater\n";
        else
            cout << "Second amount is greater\n";
    }
    catch (const exception& e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    return 0;
}
