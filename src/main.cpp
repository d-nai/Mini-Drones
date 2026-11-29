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

float anguloX = 0, anguloY = 0, anguloZ = 0;

extern calibraciones calibracion;

void setup(){
    Serial.begin(115200);

    iniciarMPU();
    iniciarMotores(pinHelice1, pinHelice2, pinHelice3, pinHelice4);

    calibracion = calcularOffset();
    Serial.println("Calibrando, NO MOVER");
}

void loop(){

    DatosMPU datos = leerMPU();
    datos.gx -= calibracion.offsetX;
    datos.gy -= calibracion.offsetY;
    datos.gz -= calibracion.offsetZ;

    datos.pitch = estimarPitch(datos.ax,datos.ay,datos.az);
    datos.roll = estimarRoll(datos.ay,datos.az);

    medirAngulo(&anguloX, &anguloY, &anguloZ, datos.gx, datos.gy, datos.gz);

    mostrarDatos(datos.ax, datos.ay, datos.az, datos.gx, datos.gy, datos.gz, datos.pitch, datos.roll, anguloX, anguloY, anguloZ);


}