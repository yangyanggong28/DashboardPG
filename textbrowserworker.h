#ifndef TEXTBROWSERWORKER_H
#define TEXTBROWSERWORKER_H

#include <QObject>

class TextbrowserWorker : public QObject {
  Q_OBJECT

public slots:
  void updateTextbrowserContent(const QString &studentInfo);
signals:
  void resultReady(const QString &result);
};

#endif // TEXTBROWSERWORKER_H
