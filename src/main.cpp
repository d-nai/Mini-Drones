/* Código principal */
#include "Drones/Comunicacion/comunicaciones.h"
#include "Drones/GestionErrores/errores.h"
#include "Drones/Motores/motores.h"
#include "Drones/Sensores/sensores.h"
#include <Arduino.h>
#include <Wire.h>

#define pinHelice1 3
#define pinHelice2 4
#define pinHelice3 5
#define pinHelice4 6

DatosMPU datosDron{};

extern calibraciones calibracion;

void setup(){
    Serial.begin(115200);

    iniciarMPU();
    iniciarMotores(pinHelice1, pinHelice2, pinHelice3, pinHelice4);

    calibracion = calcularOffset();
    Serial.println("Calibrando, NO MOVER");

    datosDron.anguloX = 0;
    datosDron.anguloY = 0;
    datosDron.anguloZ = 0;
}

void loop(){

    leerMPU(&datosDron.ax, &datosDron.ay, &datosDron.az, &datosDron.gx, &datosDron.gy, &datosDron.gz);
    datosDron.gx -= calibracion.offsetX;
    datosDron.gy -= calibracion.offsetY;
    datosDron.gz -= calibracion.offsetZ;

    datosDron.pitch = estimarPitch(datosDron.ax, datosDron.ay, datosDron.az);
    datosDron.roll = estimarRoll(datosDron.ay, datosDron.az);

    medirAngulo(&datosDron.anguloX, &datosDron.anguloY, &datosDron.anguloZ, datosDron.gx, datosDron.gy, datosDron.gz);

    mostrarDatos(datosDron.ax, datosDron.ay, datosDron.az, datosDron.gx, datosDron.gy, datosDron.gz, datosDron.pitch, datosDron.roll, datosDron.anguloX, datosDron.anguloY, datosDron.anguloZ);


}