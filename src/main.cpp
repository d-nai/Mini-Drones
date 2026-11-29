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
Objetivos objetivos;

extern calibraciones calibracion;

void setup(){
    Serial.begin(115200);

    iniciarMPU();
    iniciarMotores(pinHelice1, pinHelice2, pinHelice3, pinHelice4);
    iniciarAngulos(&datosDron.anguloX, &datosDron.anguloY, &datosDron.anguloZ);
    iniciarObjetivos(&objetivos.anguloX, &objetivos.anguloY, &objetivos.anguloZ, &objetivos.gx, &objetivos.gy, &objetivos.gz);
    
    calibracion = calcularOffset();
    Serial.println("Calibrando, NO MOVER");

    

}

void loop(){

    leerMPU(&datosDron.ax, &datosDron.ay, &datosDron.az, &datosDron.gx, &datosDron.gy, &datosDron.gz);

    aplicarOffset(&datosDron.gx, &datosDron.gy, &datosDron.gz, calibracion.offsetX, calibracion.offsetY, calibracion.offsetZ);

    estimarPitch(datosDron.ax, datosDron.ay, datosDron.az, &datosDron.pitch);
    estimarRoll(datosDron.ay, datosDron.az, &datosDron.roll);

    medirAngulo(&datosDron.anguloX, &datosDron.anguloY, &datosDron.anguloZ, datosDron.gx, datosDron.gy, datosDron.gz);

    mostrarDatos(datosDron.ax, datosDron.ay, datosDron.az, datosDron.gx, datosDron.gy, datosDron.gz, datosDron.pitch, datosDron.roll, datosDron.anguloX, datosDron.anguloY, datosDron.anguloZ);


}