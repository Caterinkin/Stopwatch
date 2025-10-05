#include "mainwindow.h"
#include <QApplication>

/**
 * @brief Точка входа в приложение
 * @param argc Количество аргументов командной строки
 * @param argv Массив аргументов командной строки
 * @return Код возврата приложения
 */
int main(int argc, char *argv[])
{
    // Создание объекта приложения Qt
    QApplication a(argc, argv);

    // Создание главного окна приложения
    MainWindow w;

    // Отображение главного окна
    w.show();

    // Запуск главного цикла обработки событий Qt
    return a.exec();
}
