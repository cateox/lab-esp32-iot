#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDateTime>
#include <QHeaderView>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("127.0.0.1");
    db.setPort(5432);
    db.setDatabaseName("iot_lab");
    db.setUserName("mateo");
    db.setPassword("mateo16m!");

    if(!db.open()){
    qDebug() << "ERROR DE CONEXION" << db.lastError().text();
        return;
    }

    qDebug()<<"CONEXION EXITOSA";

    QSqlQuery query;
    if(!query.exec("SELECT id, dispositivo, sensor, valor, unidad, fecha "
                    "FROM mediciones "
                    "ORDER BY fecha DESC")) {
        qDebug() << "Error en SELECT:" << query.lastError().text();
        return;
    }

    while (query.next()) {
        qDebug() << "ID:" << query.value("id").toLongLong()
                 << "Dispositivo:" << query.value("dispositivo").toString()
                 << "Sensor:" << query.value("sensor").toString()
                 << "Valor:" << query.value("valor").toDouble()
                 << "Unidad:" << query.value("unidad").toString()
                 << "Fecha:" << query.value("fecha").toDateTime();
    }

    modelo = new QSqlQueryModel(this); // creamos el modelo para la base de datos

    modelo->setQuery(
        "SELECT id, dispositivo, sensor, valor, unidad, fecha "
        "FROM mediciones "
        "ORDER BY fecha DESC"
        );

    if (modelo->lastError().isValid()) {
        qDebug() << "Error cargando mediciones:"
                 << modelo->lastError().text();
        return;
    }
    modelo->setHeaderData(0, Qt::Horizontal, "ID");
    modelo->setHeaderData(1, Qt::Horizontal, "Dispositivo"); //CAMBIAMOS LOS NOMBRES DE CADA COLUMNA
    modelo->setHeaderData(2, Qt::Horizontal, "Sensor");
    modelo->setHeaderData(3, Qt::Horizontal, "Valor");
    modelo->setHeaderData(4, Qt::Horizontal, "Unidad");
    modelo->setHeaderData(5, Qt::Horizontal, "Fecha");

    ui->tableViewMediciones->setModel(modelo); //vinculamos modelo y la tabla
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::cargarMediciones()
{
    modelo->setQuery(
        "SELECT id, dispositivo, sensor, valor, unidad, fecha "
        "FROM mediciones "
        "ORDER BY fecha DESC"
        );

    if (modelo->lastError().isValid()) {
        qDebug() << "Error al cargar tabla:"
                 << modelo->lastError().text();
    }
}

void MainWindow::on_pushButtonGuardar_clicked()
{
    QString dispositivo = ui->lineEditDisp->text().trimmed();
    QString sensor = ui->lineEditSensor->text().trimmed();
    double valor = ui->doubleSpinValor->value();
    QString unidad = ui->lineEditUnidad->text().trimmed();

    if (dispositivo.isEmpty() || sensor.isEmpty() || unidad.isEmpty()) {
        qDebug() << "Hay campos vacíos";
        return;
    }

        QSqlQuery query;

    query.prepare(                                          //ACA LLAMAMOS A SQL Y INSERTAMOS LOS NUEVOS
        "INSERT INTO mediciones "                           // DATOS CON TAL DE INGRESARLOS
        "(dispositivo, sensor, valor, unidad) "
        "VALUES (:dispositivo, :sensor, :valor, :unidad)"
        );

        query.bindValue(":dispositivo", dispositivo);
        query.bindValue(":sensor", sensor);
        query.bindValue(":valor", valor);
        query.bindValue(":unidad", unidad);

        if (!query.exec()) {
            qDebug() << "Error al insertar:"
                     << query.lastError().text();
            return;
        }
        qDebug() << "Medición guardada correctamente";

}

void MainWindow::on_pushButtonActualizar_clicked()
{
    cargarMediciones();

    ui->lineEditDisp->clear();              //limpiamos los line edit
    ui->lineEditSensor->clear();
    ui->doubleSpinValor->setValue(0.0);
    ui->lineEditUnidad->clear();
    ui->lineEditDisp->setFocus();
}

