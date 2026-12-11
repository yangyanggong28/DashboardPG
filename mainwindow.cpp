#include "mainwindow.h"
#include "studentdata.h"
#include "textbrowsercontroller.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <QMessageBox>
#include <QTimer>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    m_textbrowserController.reset(new TextBrowserController());
    connect(m_textbrowserController.get(), &TextBrowserController::resultReady,
        ui->m_outputTextBrowser, &QTextBrowser::append);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::updateTable()
{
    ui->m_outputTable->setRowCount(m_studentList.size());
    int row = 0, column = 0, index = 0;
    for (const auto& student : m_studentList) {

        qDebug() << "Student " << student.Name() << "age " << student.Age()
                 << "is displaying in output table";
        QTableWidgetItem* indexItem = new QTableWidgetItem(tr("%1").arg(index));
        ui->m_outputTable->setItem(row, column, indexItem);
        QTableWidgetItem* nameItem = new QTableWidgetItem(tr("%1").arg(student.Name()));
        ui->m_outputTable->setItem(row, column + 1, nameItem);
        QTableWidgetItem* ageItem = new QTableWidgetItem(tr("%1").arg(student.Age()));
        ui->m_outputTable->setItem(row, column + 2, ageItem);
        ++row;
        ++index;
    }
}

void MainWindow::addStudent(const QString name, const quint8 age)
{
    qDebug() << "Student " << name << "age " << age << "is adding";
    m_studentList.append(StudentData(name, age));
}

QString
MainWindow::getAllStudentInfo(const QVector<StudentData>& studentList) const
{
    QString info;
    int index = 0;
    for (const auto& student : studentList) {
        ++index;
        info += QString::number(index) + "\t" + student.Name() + "\t" + QString::number(student.Age()) + "\n";
    }

    qDebug() << "All students infomation:\n"
             << info;
    return info;
}

void MainWindow::on_m_addBtn_clicked()
{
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
        int interval = 500;

        QTimer* timer = new QTimer(this);
        timer->setInterval(interval);
        connect(timer, &QTimer::timeout, [this]() {
            QString data = ui->m_outputTextBrowser->toPlainText();
            QString list = getAllStudentInfo(m_studentList);
            if (data.isEmpty()) {
                data = list;
            }
            ui->m_outputTextBrowser->clear();
            m_textbrowserController->operate(data);
        });
        timer->start();
    }
}
