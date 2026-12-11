#include "textbrowsercontroller.h"
#include "textbrowserworker.h"
#include <QThread>
#include <QTimer>

// namespace {
// const std::chrono::seconds TEXTBROWSER_DISPLAY_INTERVAL { 500 };
// } // namespace

TextBrowserController::TextBrowserController()
    : m_workerThread(new QThread)
    , m_timer(new QTimer)
{
    TextbrowserWorker* worker = new TextbrowserWorker;
    worker->moveToThread(m_workerThread);
    connect(m_workerThread, &QThread::finished, worker, &QObject::deleteLater);
    connect(this, &TextBrowserController::operate, worker,
        &TextbrowserWorker::updateTextbrowserContent);
    connect(worker, &TextbrowserWorker::resultReady, this,
        &TextBrowserController::resultReady);
    // m_timer->setInterval(TEXTBROWSER_DISPLAY_INTERVAL);
    m_workerThread->start();
}

TextBrowserController::~TextBrowserController()
{
    m_workerThread->terminate();
}
