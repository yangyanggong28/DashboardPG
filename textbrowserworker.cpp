#include "textbrowserworker.h"

void TextbrowserWorker::updateTextbrowserContent(const QString &studentInfo) {
  QString result = studentInfo;
  result = "\n" + result;
  emit resultReady(result);
}
