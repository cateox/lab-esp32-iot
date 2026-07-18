#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlQueryModel>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButtonGuardar_clicked();
    void on_pushButtonActualizar_clicked();

private:
    Ui::MainWindow *ui;
    QSqlQueryModel *modelo;
    void cargarMediciones();
};
#endif // MAINWINDOW_H
