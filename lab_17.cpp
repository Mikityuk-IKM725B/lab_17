#include <iostream>
#include <windows.h>
using namespace std;
class HexCounter 
{
protected:
    int min_val;
    int max_val;
    int current;
public:
    HexCounter() 
    {
        min_val = 0;
        max_val = 15; 
        current = 0;
    }
    HexCounter(int min_v, int max_v, int start_v) 
    {
        if (min_v > max_v) 
        {
            int temp = min_v;
            min_v = max_v;
            max_v = temp;
        }
        min_val = min_v;
        max_val = max_v;
        if (start_v < min_val) current = min_val;
        else if (start_v > max_val) current = max_val;
        else current = start_v;
    }
    void increment() 
    {
        if (current + 1 <= max_val) 
        {
            current++;
        }
        else {
            cout << "\n Досягнуто верхню межу діапазону!" << endl;
        }
    }
    void decrement() 
    {
        if (current - 1 >= min_val) 
        {
            current--;
        }
        else {
            cout << "\n Досягнуто нижню межу діапазону!" << endl;
        }
    }
    int getCurrentState() const 
    {
        return current;
    }
    void printState() 
    {
        cout << "Поточний стан (HEX): 0x" << hex << current;
        cout << " (DEC: " << dec << current << ")" << endl;
    }
};
class AdvancedHexCounter : public HexCounter 
{
public:
    AdvancedHexCounter() : HexCounter() {}
    AdvancedHexCounter(int min_v, int max_v, int start_v)
        : HexCounter(min_v, max_v, start_v) {}
    void incrementBy(int step) 
    {
        if (step < 0) 
        {
            decrementBy(-step);
            return;
        }
        if (current + step <= max_val) 
        {
            current += step;
        }
        else 
        {
            cout << "\n Крок +" << step << " вихід за межі. Встановлено максимум." << endl;
            current = max_val;
        }
    }
    void decrementBy(int step) 
    {
        if (step < 0) 
        {
            incrementBy(-step);
            return;
        }
        if (current - step >= min_val) 
        {
            current -= step;
        }
        else {
            cout << "\n Крок -" << step << " вихід за межі. Встановлено мінімум." << endl;
            current = min_val;
        }
    }
};
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "_____ДЕМОНСТРАЦІЯ БАЗОВОГО КЛАСУ (Крок  на 1)______" << endl;
    HexCounter base_counter(0, 30, 28);
    base_counter.printState();
    cout << "Збільшуємо на 1:" << endl;
    base_counter.increment();
    base_counter.printState();
    cout << "Збільшуємо ще на 1:" << endl;
    base_counter.increment();
    base_counter.printState();
    cout << "Спроба вийти за межі діапазону (+1):" << endl;
    base_counter.increment();
    base_counter.printState();
    cout << "\n______ДЕМОНСТРАЦІЯ ПОХІДНОГО КЛАСУ (Довільний крок)_____" << endl;
    AdvancedHexCounter adv_counter(10, 255, 100);
    adv_counter.printState();
    int stepUp = 50;
    cout << "Збільшуємо на " << stepUp << ":" << endl;
    adv_counter.incrementBy(stepUp);
    adv_counter.printState();
    int stepDown = 120;
    cout << "Зменшуємо на " << stepDown << ":" << endl;
    adv_counter.decrementBy(stepDown);
    adv_counter.printState();
    return 0;
}