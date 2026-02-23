#include "inputrecorder.h"

#include <QMouseEvent>
#include <QKeyEvent>
#include <QFile>
#include <QTextStream>
#include <QApplication>

InputRecorder::InputRecorder(QObject* parent)
    : QObject(parent)
{
}

void InputRecorder::start()
{
    m_events.clear();
    m_timer.start();
    m_recording = true;
}

void InputRecorder::stop()
{
    m_recording = false;
}

bool InputRecorder::isRecording() const
{
    return m_recording;
}

bool InputRecorder::eventFilter(QObject*, QEvent* event)
{
    if (!m_recording)
        return false;

    InputEvent e;
    e.time = m_timer.elapsed();

    switch (event->type())
    {
    case QEvent::MouseMove:
    {
        auto* me = static_cast<QMouseEvent*>(event);
        e.type = InputEvent::MouseMove;
        e.globalPos = me->globalPosition().toPoint();
        break;
    }
    case QEvent::MouseButtonPress:
    {
        auto* me = static_cast<QMouseEvent*>(event);
        e.type = InputEvent::MousePress;
        e.globalPos = me->globalPosition().toPoint();
        e.code = me->button();
        break;
    }
    case QEvent::MouseButtonRelease:
    {
        auto* me = static_cast<QMouseEvent*>(event);
        e.type = InputEvent::MouseRelease;
        e.globalPos = me->globalPosition().toPoint();
        e.code = me->button();
        break;
    }
    case QEvent::KeyPress:
    {
        auto* ke = static_cast<QKeyEvent*>(event);

        // Ignore hotkeys Ctrl+R, Ctrl+S, Ctrl+P, Ctrl+L
        if (ke->modifiers() == Qt::ControlModifier &&
            (ke->key() == Qt::Key_R ||
             ke->key() == Qt::Key_S ||
             ke->key() == Qt::Key_P ||
             ke->key() == Qt::Key_L))
            return false;

        e.type = InputEvent::KeyPress;
        e.code = ke->key();
        e.modifiers = ke->modifiers();
        break;
    }
    case QEvent::KeyRelease:
    {
        auto* ke = static_cast<QKeyEvent*>(event);

        if (ke->modifiers() == Qt::ControlModifier &&
            (ke->key() == Qt::Key_R ||
             ke->key() == Qt::Key_S ||
             ke->key() == Qt::Key_P ||
             ke->key() == Qt::Key_L))
            return false;

        e.type = InputEvent::KeyRelease;
        e.code = ke->key();
        e.modifiers = ke->modifiers();
        break;
    }
    default:
        return false;
    }

    m_events.push_back(e);
    return false;
}

void InputRecorder::saveToFile(const QString& path) const
{
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;

    QTextStream out(&file);

    for (const auto& e : m_events)
    {
        out << static_cast<int>(e.type) << " "
            << e.globalPos.x() << " "
            << e.globalPos.y() << " "
            << e.code << " "
            << static_cast<int>(e.modifiers) << " "
            << e.time << "\n";
    }
}
