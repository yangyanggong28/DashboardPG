#include "mainwindow.h"
#include "studentdata.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
}

MainWindow::~MainWindow() { delete ui; }

// Necessary to append new row to the table, instead of
// insert all info everytime?
void MainWindow::updateTable() {
  ui->m_outputTable->setRowCount(m_studentList.size());
  int row = 0, column = 0, index = 0;
  for (const auto &student : m_studentList) {

    qDebug() << "Student " << student.Name() << "age " << student.Age()
             << "is displaying in output table";
    QTableWidgetItem *indexItem = new QTableWidgetItem(tr("%1").arg(index));
    ui->m_outputTable->setItem(row, column, indexItem);
    QTableWidgetItem *nameItem =
        new QTableWidgetItem(tr("%1").arg(student.Name()));
    ui->m_outputTable->setItem(row, column + 1, nameItem);
    QTableWidgetItem *ageItem =
        new QTableWidgetItem(tr("%1").arg(student.Age()));
    ui->m_outputTable->setItem(row, column + 2, ageItem);
    ++row;
    ++index;
  }
}

void MainWindow::updateBrowser(const QString &newStudentRow) {

  QString current = ui->m_outputTextBrowser->toPlainText();

  ui->m_outputTextBrowser->clear();
  ui->m_outputTextBrowser->append("\n" + current + newStudentRow);
}

void MainWindow::addStudent(const QString name, const quint8 age) {
  qDebug() << "Student " << name << "age " << age << "is adding";
  m_studentList.append(StudentData(name, age));
}

void MainWindow::addStudent(const StudentData &newStudent) {
  m_studentList.append(newStudent);
}

QString
MainWindow::getAllStudentInfo(const QVector<StudentData> &studentList) const {
  QString info;
  int index = 0;
  for (const auto &student : studentList) {
    ++index;
    info += QString::number(index) + "\t" + student.Name() + "\t" +
            QString::number(student.Age()) + "\n";
  }

  qDebug() << "All students infomation:\n" << info;
  return info;
}

void MainWindow::on_m_addBtn_clicked() {
  QString name = ui->m_nameEdit->text();
  int size = name.size();
  quint8 age = static_cast<quint8>(ui->m_ageEdit->text().toInt());

  if (size >= 9 || (age <= 0 || age >= 100))
    QMessageBox::warning(this, tr("Dashboard Playground"),
                         tr("Incorrect name or age input.\n"
                            "Please change your inputs. \n"
                            "Name should be less than 9 characters. "
                            "Age should be between 0 to 100"),
                         QMessageBox::Ok);
  else {
    StudentData newStudent = StudentData(name, age);
    addStudent(newStudent);
    QString newStudentRow = QString::number(m_studentList.size()) + "\t" +
                            newStudent.Name() + "\t" +
                            QString::number(newStudent.Age()) + "\n";
    updateTable();
    updateBrowser(newStudentRow);
  }
}
