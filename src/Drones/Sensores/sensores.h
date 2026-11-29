#ifndef SENSORES_H
#define SENSORES_H

struct DatosMPU {
    float ax,ay,az;
    float gx,gy,gz;
    float anguloX, anguloY;
};

struct calibraciones {
    float offsetX,offsetY,offsetZ;
};

void iniciarMPU();
DatosMPU leerMPU();

float estimarRotacionX(float ax,float az);
float estimarRotacionY(float ay,float az);

void mostrarDatos(float ax, float ay, float az, float gx, float gy, float gz, float anguloX, float anguloY);

calibraciones calcularOffset();
#endif