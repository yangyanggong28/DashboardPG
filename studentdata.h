#ifndef STUDENTDATA_H
#define STUDENTDATA_H

#include <QString>

class StudentData {
public:
  StudentData(QString name = "", quint8 age = 0);
  quint8 Age() const;
  QString Name() const;

private:
  QString m_name;
  quint8 m_age;
};

#endif // STUDENTDATA_H
