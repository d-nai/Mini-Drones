#ifndef SENSORES_H
#define SENSORES_H

struct DatosMPU {
    float ax,ay,az;
    float gx,gy,gz;
    float pitch, roll, yaw;
    float anguloX, anguloY, anguloZ;
};

struct calibraciones {
    float offsetX,offsetY,offsetZ;
    float deltaAnguloX, deltaAnguloY, deltaAnguloZ;
};

void iniciarMPU();
void iniciarAngulos(float *anguloX, float *anguloY, float *anguloZ);

void leerMPU(float *ax, float *ay, float *az, float *gx, float *gy, float *gz);

void estimarPitch(float ax, float ay, float az, float *datosPitch);
void estimarRoll(float ay,float az, float *datosRoll);
void estimarRotacion(float *anguloX, float *anguloY, float *anguloZ, float gx, float gy, float gz);

void mostrarDatos(float ax, float ay, float az, float gx, float gy, float gz, float anguloX2, float anguloY2, float anguloZ2);

calibraciones calcularOffset();
void aplicarOffset(float *gx, float *gy, float *gz, float offsetX, float offsetY, float offsetZ);

#endif