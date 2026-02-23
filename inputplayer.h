#ifndef INPUTPLAYER_H
#define INPUTPLAYER_H

#include <QObject>
#include <vector>
#include <QElapsedTimer>

#include "inputevent.h"

class InputPlayer : public QObject
{
    Q_OBJECT
public:
    explicit InputPlayer(QObject* parent = nullptr);

    std::vector<InputEvent> loadFromFile(const QString& path);

    void start(const std::vector<InputEvent>& events,
               bool loop);

signals:
    void progressChanged(int percent);
    void finished();

private:
    void processNext();

    std::vector<InputEvent> m_events;
    std::size_t m_index = 0;

    QElapsedTimer m_elapsed;
    qint64 m_startTimestamp = 0;

    bool m_loop = false;
};

#endif // INPUTPLAYER_H
