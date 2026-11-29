/* Código aquí */
#include "sensores.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>

#define SDA_PIN 8
#define SCL_PIN 9

#define MUESTRAS 1000

long int lastTime = 0;

Adafruit_MPU6050 mpu;

void iniciarMPU(){
    Wire.begin(SDA_PIN,SCL_PIN);

    if (!mpu.begin(0x68)){
        Serial.println("MPU6050 no encontrado");
        while (1);
    } else {
        Serial.println("MPU6050 encontrado");
    }
}

DatosMPU leerMPU(){
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    DatosMPU datos;

    datos.ax = a.acceleration.x;
    datos.ay = a.acceleration.y;
    datos.az = a.acceleration.z;

    datos.gx = g.gyro.x;
    datos.gy = g.gyro.y;
    datos.gz = g.gyro.z;

    return datos;
}

float estimarRotacionX(float ax,float az){
    float anguloX = atan2(ax, az);
    anguloX = (180*anguloX)/PI;
    return anguloX;
}

float estimarRotacionY(float ay,float az){
    float anguloY = atan2(ay, az);
    anguloY = (180*anguloY)/PI;
    return anguloY;
}

void mostrarDatos(float ax, float ay, float az, float gx, float gy, float gz, float anguloX, float anguloY){
    if (millis() - lastTime >= 500){
        Serial.print("Acceleration X: ");
        Serial.print(ax);
        Serial.print(", Y: ");
        Serial.print(ay);
        Serial.print(", Z: ");
        Serial.print(az);
        Serial.println(" m/s^2");

        Serial.print("Gyro X: ");
        Serial.print(gx);
        Serial.print(", Y: ");
        Serial.print(gy);
        Serial.print(", Z: ");
        Serial.print(gz);
        Serial.println(" rad/s");

        Serial.print("ROTACION X: ");
        Serial.print(anguloX);
        Serial.print("; Y: ");
        Serial.println(anguloY);
        lastTime = millis();
    }
}

calibraciones calcularOffset(){
    calibraciones calibracion;

    sensors_event_t a, g, temp;
    

    float sumax = 0, sumay = 0, sumaz = 0;

    for (int i = 0; i < MUESTRAS; i++){
    mpu.getEvent(&a, &g, &temp);

        sumax += g.gyro.x;
        sumay += g.gyro.y;
        sumaz += g.gyro.z;

        delay(4);
    }

    calibracion.offsetX = sumax/MUESTRAS;
    calibracion.offsetY = sumay/MUESTRAS;
    calibracion.offsetZ = sumaz/MUESTRAS;

    return calibracion;
}
