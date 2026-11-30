#ifndef PID_H
#define PID_H

struct Errores{
    float pitch, roll, yaw;
    float gx, gy, gz;
};

struct Movimientos{
    bool avanzarAdelante = false;
    bool retroceder = false;
    bool avanzarDerecha = false;
    bool avanzarIzquierda = false;
    bool girarDerecha = false;
    bool girarIzquierda = false;
};

struct Objetivos{
    float pitch, roll, yaw;
    float gx, gy, gz;
};

void iniciarObjetivos(float *anguloX, float *anguloY, float *anguloZ, float *gx, float *gy, float *gz);

void cambiarObjetivo(Movimientos movimientos, float *pitch, float *roll, float *yaw);

Errores medirError(float pitch, float roll, float yaw, float gx, float gy, float gz, Objetivos objetivos);



#endif