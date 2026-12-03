#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}

class StudentData;
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow() override;
  void updateTable();
  void updateBrowser(const QString &newStudentRow);
  void addStudent(const QString name, const quint8 age);
  void addStudent(const StudentData &newStudent);

private slots:
  void on_m_addBtn_clicked();

private:
  Ui::MainWindow *ui;
  QVector<StudentData> m_studentList;
  QString getAllStudentInfo(const QVector<StudentData> &studentList) const;
};
#endif // MAINWINDOW_H
