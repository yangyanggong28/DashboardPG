#include "studentdata.h"

StudentData::StudentData(QString name, quint8 age) : m_name(name), m_age(age) {}

quint8 StudentData::Age() const { return m_age; }

QString StudentData::Name() const { return m_name; }
