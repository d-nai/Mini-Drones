#ifndef ERRORES_H
#define ERRORES_H

struct Objetivos{
    float anguloX, anguloY, anguloZ;
    float gx, gy, gz;
};

void iniciarObjetivos(float *anguloX, float *anguloY, float *anguloZ, float *gx, float *gy, float *gz);

#endif