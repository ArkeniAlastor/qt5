#include <iostream>
#include <thread>
#include <mutex>
#include <Windows.h>
#include <condition_variable>
#include <fstream>

using namespace std;


mutex mtx;
condition_variable cv;
bool start = false;  // сигнальная переменная

void Wait()
{
    unique_lock<mutex>lock(mtx);
    cout << "Скоро будильник прозвенит..... \n";
    // Классический цикл ожидания
    while (start == false)
    {
        cv.wait(lock); // pause
    }
    // воспроизведение нот
    Beep(261, 100); // До, 300 мс
    Beep(294, 100); // Ре
    Beep(329, 100); // Ми
    Beep(349, 200); // Фа
    Beep(392, 100); // Соль
    Beep(440, 100); // Ля
    Beep(493, 100); // Си
    Beep(523, 500); // До (выше)
}
void Taimer()
{
    {
        lock_guard<mutex> lk(mtx);
        Sleep(3000); // таимер,пауз на 4 секунды
        start = true;
    }
    cv.notify_one(); // пробуждает ожидающий поток(воспроизведение звукового сигнала)
}

/*
Разделяемый ресурс - файл.
waitingThread() - реализует чтение из файла и вывод на консоль. Переходит в состояние ожидания, до получения сигнала.
signalingThread() - реализует запись данных в файл(запись строк в цикле),
после завершения записи, отправляет сигнал ожидающему потоку!
*/

void waitingThread()
{
    unique_lock<mutex> lock(mtx);
    cout << "Ожидание сигнала для чтения из файла...\n";
    while (!start)
    {
        cv.wait(lock); // Ожидание сигнала
    }
    ifstream inFile("data.txt");
    string line;
    cout << "Чтение из файла:\n";
    while (getline(inFile, line))
    {
        cout << line << endl; // Вывод строк на консоль
	}
}

void signalingThread()
{
    {
        lock_guard<mutex> lock(mtx);
        ofstream outFile("data.txt");
        for (int i = 1; i <= 5; ++i)
        {
            outFile << "Строка " << i << endl; // Запись строк в файл
            Sleep(500); // Пауза между записями
        }
        start = true; // Установка сигнальной переменной
    }
    cv.notify_one(); // Отправка сигнала ожидающему потоку
}


int main()
{
    setlocale(0, "ru");

    thread t1(Wait);
    thread t2(Taimer);

    t1.join();
    t2.join();

	thread t3(waitingThread);
	thread t4(signalingThread);
    t3.join();
    t4.join();
	return 0;
}