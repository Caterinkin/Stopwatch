#include "stopwatch.h"
#include <QDebug>

/**
 * @brief Конструктор класса Stopwatch
 * @param parent Родительский объект Qt
 */
Stopwatch::Stopwatch(QObject *parent) : QObject(parent)
{
    // Создание и настройка таймера
    timer = new QTimer(this);
    timer->setInterval(100); // Интервал 100 мс (0.1 секунды)

    // Подключение сигнала таймера к слоту обновления времени
    connect(timer, &QTimer::timeout, this, &Stopwatch::updateTime);

    // Инициализация всех переменных
    reset();
}

/**
 * @brief Деструктор класса Stopwatch
 */
Stopwatch::~Stopwatch()
{
    delete timer; // Освобождение памяти, занятой таймером
}

/**
 * @brief Запуск секундомера
 */
void Stopwatch::start()
{
    if (!running) {
        // Установка базового времени с учетом уже прошедшего времени
        baseTime = QTime::currentTime().addMSecs(-totalElapsed);
        lapTime = QTime::currentTime().addMSecs(-lapElapsed);
        timer->start();
        running = true;
    }
}

/**
 * @brief Остановка секундомера
 */
void Stopwatch::stop()
{
    if (running) {
        timer->stop();
        // Сохранение прошедшего времени перед остановкой
        totalElapsed = baseTime.msecsTo(QTime::currentTime());
        lapElapsed = lapTime.msecsTo(QTime::currentTime());
        running = false;
    }
}

/**
 * @brief Сброс секундомера в начальное состояние
 */
void Stopwatch::reset()
{
    timer->stop();
    baseTime = QTime::currentTime();
    lapTime = QTime::currentTime();
    lapsCount = 0;
    totalElapsed = 0;
    lapElapsed = 0;
    running = false;
    // Отправка сигнала с нулевым временем
    emit timeUpdated("00:00:00.0");
}

/**
 * @brief Фиксация времени круга
 * @return Строка с информацией о круге или пустая строка если секундомер не запущен
 */
QString Stopwatch::lap()
{
    if (running) {
        // Расчет времени текущего круга
        qint64 currentLapTime = lapTime.msecsTo(QTime::currentTime());
        lapsCount++;

        // Формирование информационной строки о круге
        QString lapInfo = QString("Круг %1, время: %2 сек")
                         .arg(lapsCount)
                         .arg(QString::number(currentLapTime / 1000.0, 'f', 1));

        // Сброс времени для следующего круга
        lapTime = QTime::currentTime();

        return lapInfo; // Возвращаем информацию о круге
    }
    return QString(); // Возвращаем пустую строку если секундомер не запущен
}

/**
 * @brief Проверка, запущен ли секундомер
 * @return true если секундомер запущен, false в противном случае
 */
bool Stopwatch::isRunning() const
{
    return running;
}

/**
 * @brief Получение форматированного общего времени
 * @return Строка с временем в формате ЧЧ:ММ:СС.Д
 */
QString Stopwatch::getTime() const
{
    qint64 elapsed = running ? baseTime.msecsTo(QTime::currentTime()) : totalElapsed;

    // Разбивка времени на компоненты
    int hours = elapsed / 3600000;
    int minutes = (elapsed % 3600000) / 60000;
    int seconds = (elapsed % 60000) / 1000;
    int tenths = (elapsed % 1000) / 100;

    // Форматирование времени в строку
    return QString("%1:%2:%3.%4")
           .arg(hours, 2, 10, QLatin1Char('0'))
           .arg(minutes, 2, 10, QLatin1Char('0'))
           .arg(seconds, 2, 10, QLatin1Char('0'))
           .arg(tenths);
}

/**
 * @brief Получение времени текущего круга в секундах
 * @return Строка с временем круга
 */
QString Stopwatch::getLapTime() const
{
    qint64 elapsed = running ? lapTime.msecsTo(QTime::currentTime()) : lapElapsed;
    return QString::number(elapsed / 1000.0, 'f', 1);
}

/**
 * @brief Обновление времени (вызывается по таймеру)
 */
void Stopwatch::updateTime()
{
    emit timeUpdated(getTime());
}
