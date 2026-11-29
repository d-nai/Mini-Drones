#ifndef SENSORES_H
#define SENSORES_H

struct DatosMPU {
    float ax,ay,az;
    float gx,gy,gz;
    float pitch, roll;
};

struct calibraciones {
    float offsetX,offsetY,offsetZ;
    float deltaAnguloX, deltaAnguloY, deltaAnguloZ;
};

void iniciarMPU();
DatosMPU leerMPU();

float estimarPitch(float ax, float ay, float az);
float estimarRoll(float ay, float az);

void mostrarDatos(float ax, float ay, float az, float gx, float gy, float gz, float anguloX, float anguloY, float anguloX2, float anguloY2, float anguloZ2);

calibraciones calcularOffset();
void medirAngulo(float *anguloX, float *anguloY, float *anguloZ, float gx, float gy, float gz);
#endif