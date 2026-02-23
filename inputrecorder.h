#ifndef INPUTRECORDER_H
#define INPUTRECORDER_H

#include <QObject>
#include <QElapsedTimer>
#include <vector>

#include "inputevent.h"

class InputRecorder : public QObject
{
    Q_OBJECT
public:
    explicit InputRecorder(QObject* parent = nullptr);

    void start();
    void stop();
    bool isRecording() const;

    void saveToFile(const QString& path) const;

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    bool m_recording = false;
    QElapsedTimer m_timer;
    std::vector<InputEvent> m_events;
};

#endif // INPUTRECORDER_H
