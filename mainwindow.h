#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
class TextBrowserController;
class StudentData;
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;
    void updateTable();
    void addStudent(const QString name, const quint8 age);

private slots:
    void on_m_addBtn_clicked();

private:
    Ui::MainWindow* ui;
    QVector<StudentData> m_studentList;
    std::unique_ptr<TextBrowserController> m_textbrowserController;
    QString getAllStudentInfo(const QVector<StudentData>& studentList) const;
};
#endif // MAINWINDOW_H
