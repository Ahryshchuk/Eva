#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QSplitter>
#include <QLabel>
#include <QProgressBar>

class StoreTable;
class CheckoutDialog;
class InputRecorder;
class InputPlayer;


class MainWindow : public QWidget
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    void setupLayout();
    void openCheckOutDialog();
    void setupRecording();

    QVBoxLayout* m_mainVLayout = nullptr;
    QPushButton* m_checkOutButton = nullptr;
    StoreTable* m_storeTable = nullptr;
    CheckoutDialog* m_checkoutDialog = nullptr;
    InputRecorder* m_recorder = nullptr;
    InputPlayer* m_player = nullptr;
    QLabel* m_recordIndicator = nullptr;
    QProgressBar* m_progressBar = nullptr;
    QString m_currentRecordPath;

    bool m_isRecording = false;
    bool m_isPlaying = false;
};
#endif // MAINWINDOW_H
