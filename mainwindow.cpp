#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QVector4D>
#include <QVector3D>
#include <QMatrix4x4>
#include <QKeyEvent>
#include <QPainter>
#include <QPen>
#include <QMouseEvent>
#include <QTimer>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setFixedSize(400,400);

    // Guardamos los puntos de los vértices en la lista agregándolos al final de ella.
    // Asumimos que el cuboide se encuentra en el centro del plano por lo que la mitad de cada cara queda en el
    // eje positivo y la otra mitad en el negativo de cada dirección.
    // Tomando en cuenta las medidas que se mencionan en el documento de tarea y asumiendo que el eje 'x' es el ancho (horizontal),
    // el eje 'y' el alto (vertical) y el eje 'z' el largo (profundidad):
    //                                                              Para cada punto el valor de sus coordenadas será +- 7.5, 5, 10.
    // Agregamos los vertices de manera que sean primero los de la cara frontal o más cercana si se viera en el plano y luego la del fondo,
    // en sentido horario.
    // En éste caso como agregamos puntos a la lista, el valor 'w' de QVector4D será 1, que nos indica que se trata de un punto.

    vertices.append(QVector4D(7.5, 5, 10, 1));
    vertices.append(QVector4D(7.5, -5, 10, 1));
    vertices.append(QVector4D(-7.5, -5, 10, 1));
    vertices.append(QVector4D(-7.5, 5, 10, 1));

    vertices.append(QVector4D(7.5, 5, -10, 1));
    vertices.append(QVector4D(7.5, -5, -10, 1));
    vertices.append(QVector4D(-7.5, -5, -10, 1));
    vertices.append(QVector4D(-7.5, 5, -10, 1));


    // Sección para la transformación de rotación.

    // Se crea una variable tipo timer para controlar la animación de rotación.
    timerRotacion = new QTimer(this);

    // Se usa el metodo connect para crear una conexión del timer creado con un objeto, en éste caso la ventana actual por medio de
    // una señal que aquí es de tipo Timer y se activa al terminarse el tiempo establecido.
    connect(timerRotacion, &QTimer::timeout, this, [=]() {
        // Verificamos si no se ha rotado completamente sobre el eje.
        if (anguloActual < anguloMaximo) {
            anguloActual += 5.0f; // Se rota 5 grados por cada frame o actualización de pantalla.

            // Nos aseguramos de que el ángulo de rotación no pase más de 360 grados y genere conflictos.
            // Al dar la vuelta completa se manda la señal de detener el timer para que no siga rotando.
            if (anguloActual >= anguloMaximo) {
                anguloActual = anguloMaximo;
                timerRotacion->stop();

                if (anguloActual >= 360.0f) {
                    anguloActual -= 360.0f;
                    anguloMaximo -= 360.0f;
                }
            }
            this->update(); // Se actualiza la pantalla para mostrar la nueva ubicación de los puntos.
        }
    });

}



MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::paintEvent(QPaintEvent *event) {

    QPainter painter(this);
    painter.fillRect(this->rect(), Qt::black);

    QPen pen(Qt::white);
    pen.setWidth(3);
    painter.setPen(pen);


    // Se crean las matrices de transformación de la línea de renderizado.
    // QMatrix4x4 nos permite representar una matriz de transformación de 4x4 en el espacio 3D.
    // Con ésta podemos multiplicar vectores homogéneos y aplicar transformaciones como la rotación.

    // Matriz E. Volumen del mundo -> Volumen de cámara.

    // Con el método lookAt de QMatrix4x4 podemos convertir a coordenadas de cámara.
    QMatrix4x4 matrizE;
    if (orientacion == 1) {
        matrizE.lookAt(QVector3D(30, 30, 40), QVector3D(0, 0, 0), QVector3D(0, 1, 0));
    } else {
        matrizE.lookAt(QVector3D(-30, -10, 30), QVector3D(0, 0, 0), QVector3D(0, 1, 0));
    }

    // Matriz P. Volumen de cámara -> Plano de proyección.

    // Con perspective de QMatrix4x4 se multiplica la matriz por otra que aplica una proyección de perspectiva.
    // Con ortho de QMatrix4x4 se multiplica la matriz por otra que aplica una proyección ortográfica.
    QMatrix4x4 matrizP;
    if (perspectiva) {
        matrizP.perspective(45.0f, 1.0f, 0.1f, 100.0f);
    } else {
        matrizP.ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
    }

    // Matriz con la que se aplica la rotación de los puntos.

    // Matriz M. Permite hacer transformaciones de objetos en el volumen del mundo.
    QMatrix4x4 matrizM;
    matrizM.setToIdentity(); // Establecemos la matriz como una matriz identidad.

    // Con rotate de QMatrix4x4 se multiplica la matriz por otra que rota las coordenadas de acuerdo a un cuaternon normalizado especificado.
    matrizM.rotate(anguloActual, QVector3D(0.0f, 1.0f, 0.0f)); // Hacemos que rote sobre el eje y.


    // Realizamos la multiplicación de matrices en el orden correspondiente para obtener la transformación.
    QMatrix4x4 transformacion = matrizP * matrizE * matrizM;


    // Se realiza el dibujado de los puntos de los vértices transformados en nuestro dispositivo, en éste caso la ventana actual.
    for (int i = 0; i < vertices.size(); ++i) {

        QVector4D puntoTransformado = transformacion * vertices[i];
        // Se aplica una homogeneización a los puntos.
        float xNormalizado = puntoTransformado.x() / puntoTransformado.w();
        float yNormalizado = puntoTransformado.y() / puntoTransformado.w();

        // Se realiza el mapeo a la ventana de 400x400.
        float pixelX = (xNormalizado + 1.0f) * 0.5f * 400.0f;
        float pixelY = (1.0f - yNormalizado) * 0.5f * 400.0f;

        painter.drawPoint(pixelX, pixelY);
    }
}



    // Para controlar la vista de perspectiva y orientación de los vértices se utilizan eventos de mouse.
    // Cuando se hace clic con el botón izquierdo se cambia la perspectiva de la cámara.
    // Cuando se hace clic con el botón derecho se cambia la orientación edl cuboide.

void MainWindow::mousePressEvent(QMouseEvent *event){

    if(event->button() == Qt::LeftButton){
        perspectiva = !perspectiva;
        event->accept();
    } else if(event->button() == Qt::RightButton){        
        orientacion = !orientacion;
        event->accept();
    }

    this->update();

}


    // Para controlar la rotación de los vértices del cuboide se utilza un evento de teclas.
    // Cuando se presiona la tecla de la barra espaciadora el cuboide gira 90 grados sobre el eje y en 16 milisegundos.
    // La rotación es independiente de la perspectiva u orientación.

void MainWindow::keyPressEvent(QKeyEvent *event) {

    if (event->key() == Qt::Key_Space) {
        anguloMaximo += 90.0f;

        if (!timerRotacion->isActive()) {
            timerRotacion->start(16);
        }
    }
    this->update();
}



