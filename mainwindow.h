#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPaintEvent>
#include <QVector4D>
#include <QVector3D>
#include <QMatrix4x4>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QTimer>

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

private:
    Ui::MainWindow *ui;
    // Declaramos las variables para controlar la perspectiva y la orientación de la cámara.
    bool perspectiva = true;
    bool orientacion = true;
    // Se declara un vector de vectores 4D para almacenar los vértices del cuboide.
    // QVector4D nos permite guardar un vector homogéneo que nos indica un punto o dirección en el espacio 3D.
    // Guarda la posición x,y,z y un valor 'w' que nos indica si se trata de un punto (w = 1) o un vector/dirección (w = 0).
    QVector<QVector4D> vertices;

    // Variables para la animación de rotación de los puntos.
    QTimer *timerRotacion; // Usamos QTimer para crear un temporizador que actualice la ventana varias veces dentro de
                            // de un tiempo definido para simular el efecto de movimiento.
    // Variables para controlar el ángulo de rotación de los puntos.
    float anguloActual = 0.0f;
    float anguloMaximo = 0.0f;

protected:
    void paintEvent(QPaintEvent *event) override;
    // Declaramos los eventos para controlar el uso de las teclas y los botonos del mouse.
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;


};
#endif // MAINWINDOW_H
