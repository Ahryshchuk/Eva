#include "inputplayer.h"

#include <QFile>
#include <QTextStream>
#include <QApplication>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QPointingDevice>
#include <QTimer>
#include <QWidget>

InputPlayer::InputPlayer(QObject* parent)
    : QObject(parent)
{
}

std::vector<InputEvent> InputPlayer::loadFromFile(const QString& path)
{
    std::vector<InputEvent> events;

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return events;

    QTextStream in(&file);

    while (!in.atEnd())
    {
        InputEvent e;
        int type;
        int modifiers;

        in >> type
            >> e.globalPos.rx()
            >> e.globalPos.ry()
            >> e.code
            >> modifiers
            >> e.time;

        e.type = static_cast<InputEvent::Type>(type);
        e.modifiers = static_cast<Qt::KeyboardModifiers>(modifiers);

        events.push_back(e);
    }

    return events;
}

void InputPlayer::start(const std::vector<InputEvent>& events,
                        bool loop)
{
    if (events.empty())
        return;

    m_events = events;
    m_loop = loop;
    m_index = 0;

    m_elapsed.restart();
    m_startTimestamp = m_events.front().time;

    processNext();
}

void InputPlayer::processNext()
{
    if (m_index >= m_events.size())
    {
        if (m_loop)
        {
            m_index = 0;
            m_elapsed.restart();
            m_startTimestamp = m_events.front().time;
        }
        else
        {
            emit progressChanged(100);
            emit finished();
            return;
        }
    }

    const auto& e = m_events[m_index];

    qint64 targetTime = e.time - m_startTimestamp;
    qint64 currentTime = m_elapsed.elapsed();

    int delay = static_cast<int>(targetTime - currentTime);

    if (delay > 0)
    {
        QTimer::singleShot(delay, this, &InputPlayer::processNext);
        return;
    }

    if (e.type == InputEvent::MouseMove ||
        e.type == InputEvent::MousePress ||
        e.type == InputEvent::MouseRelease)
    {
        QWidget* receiver = QApplication::widgetAt(e.globalPos);
        if (!receiver)
        {
            m_index++;
            processNext();
            return;
        }

        QPoint localPos = receiver->mapFromGlobal(e.globalPos);

        Qt::MouseButton btn =
            static_cast<Qt::MouseButton>(e.code);

        QMouseEvent ev(
            e.type == InputEvent::MousePress
                ? QEvent::MouseButtonPress
                : e.type == InputEvent::MouseRelease
                      ? QEvent::MouseButtonRelease
                      : QEvent::MouseMove,
            localPos,
            localPos,
            e.globalPos,
            btn,
            btn,
            Qt::NoModifier,
            QPointingDevice::primaryPointingDevice());

        QCoreApplication::sendEvent(receiver, &ev);
    }
    else
    {
        QWidget* receiver = QApplication::focusWidget();
        if (!receiver)
            receiver = QApplication::activeWindow();

        QKeyEvent ev(
            e.type == InputEvent::KeyPress
                ? QEvent::KeyPress
                : QEvent::KeyRelease,
            e.code,
            e.modifiers);

        QCoreApplication::sendEvent(receiver, &ev);
    }

    m_index++;

    int percent =
        static_cast<int>((100.0 * m_index) / m_events.size());

    emit progressChanged(percent);

    QTimer::singleShot(0, this, &InputPlayer::processNext);
}
