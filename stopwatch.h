#ifndef STOPWATCH_H
#define STOPWATCH_H

#include <QObject>
#include <QTimer>
#include <QTime>

/**
 * @class Stopwatch
 * @brief Класс, реализующий логику секундомера
 *
 * Отслеживает время, управляет таймером и предоставляет методы
 * для работы с секундомером
 */
class Stopwatch : public QObject
{
    Q_OBJECT

public:
    explicit Stopwatch(QObject *parent = nullptr);
    ~Stopwatch();

    // Основные методы управления секундомером
    void start();        ///< Запуск секундомера
    void stop();         ///< Остановка секундомера
    void reset();        ///< Сброс секундомера в начальное состояние
    QString lap();       ///< Фиксация времени круга и возврат информации

    // Методы получения состояния
    bool isRunning() const;     ///< Проверка, запущен ли секундомер
    QString getTime() const;    ///< Получение форматированного общего времени
    QString getLapTime() const; ///< Получение времени текущего круга

signals:
    /**
     * @brief Сигнал обновления времени
     * @param time Строка с форматированным временем
     */
    void timeUpdated(const QString &time);

private slots:
    void updateTime();  ///< Слот для периодического обновления времени

private:
    QTimer *timer;      ///< Таймер для обновления времени каждые 100 мс
    QTime baseTime;     ///< Базовое время для отсчета общего времени
    QTime lapTime;      ///< Время начала текущего круга
    int lapsCount;      ///< Счетчик completed кругов
    bool running;       ///< Флаг состояния (true - запущен, false - остановлен)
    qint64 totalElapsed; ///< Общее прошедшее время в миллисекундах
    qint64 lapElapsed;  ///< Время текущего круга в миллисекундах
};

#endif // STOPWATCH_H
