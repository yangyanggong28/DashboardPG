#ifndef TEXTBROWSERCONTROLLER_H
#define TEXTBROWSERCONTROLLER_H

#include <QObject>

class QThread;
class QTimer;
class TextBrowserController : public QObject {
    Q_OBJECT
private:
    QThread* m_workerThread;
    QTimer* m_timer;

public:
    TextBrowserController();
    ~TextBrowserController();

signals:
    void operate(const QString& studentInfo);
    void resultReady(const QString& result);
};

#endif // TEXTBROWSERCONTROLLER_H
