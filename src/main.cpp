/* Código principal */
#include "Drones/Comunicacion/comunicaciones.h"
#include "Drones/GestionErrores/PID.h"
#include "Drones/Motores/motores.h"
#include "Drones/Sensores/sensores.h"
#include <Arduino.h>
#include <Wire.h>

#define pinHelice1 3 //     H1           H2
#define pinHelice2 4 //        \       /
//                        <---  cuerpo
#define pinHelice3 5 //        /       \                     //
#define pinHelice4 6 //     H3           H4 

DatosMPU datosDron{};
Objetivos objetivos;
Movimientos movimientos;
Errores errores;

extern calibraciones calibracion;

void setup(){
    Serial.begin(115200);

    iniciarMPU();
    iniciarMotores(pinHelice1, pinHelice2, pinHelice3, pinHelice4);
    iniciarAngulos(&datosDron.anguloX, &datosDron.anguloY, &datosDron.anguloZ);
    iniciarObjetivos(&objetivos.pitch, &objetivos.roll, &objetivos.yaw, &objetivos.gx, &objetivos.gy, &objetivos.gz);
    
    Serial.println("Calibrando, NO MOVER");
    calibracion = calcularOffset();
    Serial.println("Calibracion terminada");
    
}

void loop(){
    leerMPU(&datosDron.ax, &datosDron.ay, &datosDron.az, &datosDron.gx, &datosDron.gy, &datosDron.gz);

    aplicarOffset(&datosDron.gx, &datosDron.gy, &datosDron.gz, calibracion.offsetX, calibracion.offsetY, calibracion.offsetZ);

    estimarRotacion(&datosDron.pitch, &datosDron.roll, &datosDron.yaw, datosDron.gx, datosDron.gy, datosDron.gz);

    cambiarObjetivo(movimientos, &objetivos.pitch, &objetivos.roll, &objetivos.gz);

    errores = medirError(datosDron.pitch, datosDron.roll, datosDron.yaw, datosDron.gx, datosDron.gy, datosDron.gz, objetivos);

    mostrarDatos(datosDron.ax, datosDron.ay, datosDron.az, datosDron.gx, datosDron.gy, datosDron.gz, datosDron.pitch, datosDron.roll, datosDron.yaw);
}