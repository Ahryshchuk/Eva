#ifndef INPUTEVENT_H
#define INPUTEVENT_H

#include <QPoint>

struct InputEvent
{
    enum Type
    {
        MouseMove,
        MousePress,
        MouseRelease,
        KeyPress,
        KeyRelease
    };

    Type type;
    QPoint globalPos;
    int code = 0;
    Qt::KeyboardModifiers modifiers = Qt::NoModifier;
    qint64 time = 0;
};

#endif // INPUTEVENT_H
