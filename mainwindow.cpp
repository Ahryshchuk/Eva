#include "mainwindow.h"

#include <QToolBar>
#include <QAction>
#include <QTimer>
#include <QLabel>
#include <QApplication>
#include <QFileDialog>
#include <QMessageBox>
#include <QSpacerItem>

#include "storetable.h"
#include "storeitem.h"
#include "checkoutdialog.h"
#include "inputrecorder.h"
#include "inputplayer.h"

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(600, 400);

    m_mainVLayout = new QVBoxLayout(this);
    m_storeTable = new StoreTable(this);
    m_checkOutButton = new QPushButton("Оплата", this);

    setupLayout();
    setupRecording();

    connect(m_checkOutButton, &QPushButton::clicked, this, &MainWindow::openCheckOutDialog);
}

MainWindow::~MainWindow() {}


void MainWindow::setupLayout()
{
    m_mainVLayout->addWidget(m_storeTable);
    m_mainVLayout->addWidget(m_checkOutButton);
}

void MainWindow::openCheckOutDialog()
{
    double total;
    auto items = std::make_unique<std::vector<StoreItem>>();
    m_storeTable->getItems(*items, total);

    m_checkoutDialog = new CheckoutDialog(std::move(items), total, this);
    connect(m_checkoutDialog, &QDialog::accepted,
            m_storeTable, &StoreTable::clearTable);
    m_checkoutDialog->show();
}

void MainWindow::setupRecording()
{
    m_recorder = new InputRecorder(this);
    m_player = new InputPlayer(this);

    qApp->installEventFilter(m_recorder);

    QToolBar* toolbar = new QToolBar("Recorder", this);
    m_mainVLayout->insertWidget(0, toolbar);

    QAction* recordAction = toolbar->addAction("Record");
    recordAction->setShortcut(QKeySequence("Ctrl+R"));

    QAction* stopAction = toolbar->addAction("Stop");
    stopAction->setShortcut(QKeySequence("Ctrl+S"));

    QAction* playAction = toolbar->addAction("Play");
    playAction->setShortcut(QKeySequence("Ctrl+P"));

    QAction* loopAction = toolbar->addAction("Loop");
    loopAction->setCheckable(true);
    loopAction->setShortcut(QKeySequence("Ctrl+L"));

    toolbar->addSeparator();

    m_recordIndicator = new QLabel("Standby", this);
    m_recordIndicator->setStyleSheet("color:red;font-weight:bold;");
    toolbar->addWidget(m_recordIndicator);

    m_progressBar = new QProgressBar(this);
    m_progressBar->setFixedWidth(200);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);

    connect(m_player, &InputPlayer::progressChanged, this, [this](int progress)
            {
        m_progressBar->setValue(progress);
        m_progressBar->update();
        QApplication::processEvents(QEventLoop::ExcludeUserInputEvents);
    });

    connect(m_player, &InputPlayer::finished,
            this, [this]() {
                m_progressBar->setValue(100);
                m_recordIndicator->setText("Standby");

                QTimer::singleShot(300, this, [this]() {
                    m_progressBar->setValue(0);
                });
            });

    QWidget* spacer = new QWidget(this);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(spacer);
    toolbar->addWidget(m_progressBar);

    connect(recordAction, &QAction::triggered, this, [this]() {

        QString path = QFileDialog::getSaveFileName(
            this,
            "Save Script",
            "",
            "Text Files (*.txt)");

        if (path.isEmpty())
            return;

        m_recorder->start();
        m_isRecording = true;

        m_recordIndicator->setText("● REC");

        m_currentRecordPath = path;
    });

    connect(stopAction, &QAction::triggered, this, [this]() {

        m_recorder->stop();
        m_isRecording = false;

        m_recordIndicator->setText("Standby");

        if (!m_currentRecordPath.isEmpty())
            m_recorder->saveToFile(m_currentRecordPath);
    });

    connect(playAction, &QAction::triggered, this,
            [this, loopAction]()
            {
                QString path = QFileDialog::getOpenFileName(
                    this,
                    "Open Script",
                    "",
                    "Text Files (*.txt)");

                if (path.isEmpty())
                    return;

                m_recordIndicator->setText("Playing the recording");
                auto events = m_player->loadFromFile(path);

                if(m_isRecording)
                {
                    m_recorder->stop();
                    m_isRecording = false;
                }

                m_progressBar->setValue(0);
                QApplication::processEvents();

                m_isPlaying=true;
                m_player->start(events, loopAction->isChecked());
    });
}

