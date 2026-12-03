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

void MainWindow::updateBrowser() {
  QTextCursor cursor = ui->m_outputTextBrowser->textCursor();
  qDebug() << "Old cursor position: " << cursor.position() << Qt::endl;
  // Way 1: move down cursor
  // bool moveDown = cursor.movePosition(QTextCursor::NextRow);
  // if (moveDown) {
  //   qDebug() << "New cursor position: " << cursor.position();
  //   ui->m_outputTextBrowser->setTextCursor(cursor);
  // }

  // Way 2: set cursor position explicitly
  // cursor.setPosition(
  //     cursor.position() * 2,
  //     QTextCursor::KeepAnchor); // Still not succeed to move down 1 row
  // qDebug() << "New cursor position: " << cursor.position();

  ui->m_outputTextBrowser->clear();
  ui->m_outputTextBrowser->append(getAllStudentInfo(
      m_studentList)); // Need to adjust to only append the new row
}

void MainWindow::addStudent(const QString name, const quint8 age) {
  qDebug() << "Student " << name << "age " << age << "is adding";
  m_studentList.append(StudentData(name, age));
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
    addStudent(name, age);
    updateTable();
    updateBrowser();
  }
}
