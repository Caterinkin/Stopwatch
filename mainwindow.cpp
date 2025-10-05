#include "mainwindow.h"
#include "ui_mainwindow.h"

/**
 * @brief Конструктор главного окна
 * @param parent Родительский виджет
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , stopwatch(new Stopwatch(this))  // Создание объекта секундомера
{
    ui->setupUi(this); // Настройка пользовательского интерфейса

    // Начальная настройка интерфейса
    ui->startStopButton->setText("Старт");
    ui->lapButton->setEnabled(false);  // Кнопка "Круг" изначально неактивна

    // ЕДИНСТВЕННЫЙ НЕОБХОДИМЫЙ CONNECT - для обновления времени
    connect(stopwatch, &Stopwatch::timeUpdated, this, &MainWindow::updateTimeDisplay);
}

/**
 * @brief Деструктор главного окна
 */
MainWindow::~MainWindow()
{
    delete ui; // Освобождение памяти, занятой UI
}

/**
 * @brief Обработчик нажатия кнопки Старт/Стоп
 */
void MainWindow::on_startStopButton_clicked()
{
    if (stopwatch->isRunning()) {
        // Если секундомер запущен - останавливаем
        stopwatch->stop();
        ui->startStopButton->setText("Старт");
        ui->lapButton->setEnabled(false);  // Делаем кнопку "Круг" неактивной
    } else {
        // Если секундомер остановлен - запускаем
        stopwatch->start();
        ui->startStopButton->setText("Стоп");
        ui->lapButton->setEnabled(true);   // Делаем кнопку "Круг" активной
    }
}

/**
 * @brief Обработчик нажатия кнопки Очистить
 */
void MainWindow::on_clearButton_clicked()
{
    stopwatch->reset();           // Сброс секундомера
    ui->startStopButton->setText("Старт");
    ui->lapButton->setEnabled(false);  // Кнопка "Круг" неактивна
    ui->textBrowser->clear();     // Очистка текстового браузера
}

/**
 * @brief Обработчик нажатия кнопки Круг
 */
void MainWindow::on_lapButton_clicked()
{
    // Вызываем метод lap() и получаем результат напрямую
    QString lapInfo = stopwatch->lap();
    if (!lapInfo.isEmpty()) {
        ui->textBrowser->append(lapInfo);  // Добавляем информацию о круге
    }
}

/**
 * @brief Обновление отображения времени на метке
 * @param time Строка с форматированным временем
 */
void MainWindow::updateTimeDisplay(const QString &time)
{
    ui->timeLabel->setText(time);
}
