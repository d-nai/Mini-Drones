/* Código aqui */
#include "PID.h"
#include <Arduino.h>

#define pitchMax 5
#define rollMax 5
#define vYaw 1

void iniciarObjetivos(float *anguloX, float *anguloY, float *anguloZ, float *gx, float *gy, float *gz){
    *anguloX = 0;
    *anguloY = 0;
    *anguloZ = 0;
    *gx = 0;
    *gy = 0;
    *gz = 0;
}

void cambiarObjetivo(Movimientos movimientos, float *pitchObjetivo, float *rollObjetivo, float *vYawObjetivo){
    if (movimientos.avanzarAdelante){
        *pitchObjetivo = pitchMax;
    } else if (movimientos.retroceder){
        *pitchObjetivo = -pitchMax;
    } else if (movimientos.avanzarDerecha){
        *rollObjetivo = rollMax;
    } else if (movimientos.avanzarIzquierda){
        *rollObjetivo = -rollMax;
    } else if (movimientos.girarDerecha){
        *vYawObjetivo = vYaw;  
    } else if (movimientos.girarIzquierda){
        *vYawObjetivo = -vYaw;
    } else {
        *pitchObjetivo = 0;
        *rollObjetivo = 0;
        *vYawObjetivo = 0;
    }
}

Errores medirError(float medicionPitch, float medicionRoll, float medicionYaw, float medicionGx, float medicionGy, float medicionGz, Objetivos objetivos){
    Errores errores;
    
    errores.pitch = objetivos.pitch - medicionPitch;
    errores.roll = objetivos.roll - medicionRoll;
    errores.yaw = objetivos.yaw - medicionYaw;
    errores.gx = objetivos.gx - medicionGx;
    errores.gy = objetivos.gy - medicionGy;
    errores.gz = objetivos.gz - medicionGz;

    return errores;
}