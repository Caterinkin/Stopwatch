#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "stopwatch.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief Главное окно приложения "Секундомер"
 *
 * Управляет пользовательским интерфейсом и взаимодействует
 * с логикой секундомера через методы класса Stopwatch
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Слоты для обработки нажатий кнопок
    void on_startStopButton_clicked(); ///< Обработчик кнопки Старт/Стоп
    void on_clearButton_clicked();     ///< Обработчик кнопки Очистить
    void on_lapButton_clicked();       ///< Обработчик кнопки Круг

    /**
     * @brief Обновление отображения времени
     * @param time Строка с форматированным временем
     */
    void updateTimeDisplay(const QString &time);

private:
    Ui::MainWindow *ui;      ///< Указатель на сгенерированный UI класс
    Stopwatch *stopwatch;    ///< Указатель на объект секундомера
};

#endif // MAINWINDOW_H
