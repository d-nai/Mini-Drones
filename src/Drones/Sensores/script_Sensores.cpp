/* Código aquí */
#include "sensores.h"
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>

#define SDA_PIN 8
#define SCL_PIN 9

#define MUESTRAS 1000


long int lastTime = 0;
unsigned long int lastTimeAngulos = 0;

Adafruit_MPU6050 mpu;

calibraciones calibracion;

void iniciarMPU(){
    Wire.begin(SDA_PIN,SCL_PIN);

    if (!mpu.begin(0x68)){
        Serial.println("MPU6050 no encontrado");
        while (1);
    } else {
        Serial.println("MPU6050 encontrado");
    }
}

void leerMPU(float *ax, float *ay, float *az, float *gx, float *gy, float *gz){
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    *ax = a.acceleration.x;
    *ay = a.acceleration.y;
    *az = a.acceleration.z;

    *gx = g.gyro.x;
    *gy = g.gyro.y;
    *gz = g.gyro.z;
}

void estimarPitch(float ax, float ay, float az, float *datosPitch){
    float Pitch = atan2(-ax, sqrt(ay*ay+az*az));
    Pitch = (180*Pitch)/PI;
    
    *datosPitch = Pitch;
}

void estimarRoll(float ay,float az, float *datosRoll){
    float roll = atan2(ay, az);
    roll = (180*roll)/PI;

    *datosRoll = roll;
}

void mostrarDatos(float ax, float ay, float az, float gx, float gy, float gz, float anguloX, float anguloY, float anguloX2, float anguloY2, float anguloZ2){
    if (millis() - lastTime >= 100){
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

        Serial.print("Pitch: ");
        Serial.print(anguloX);
        Serial.print("; Roll: ");
        Serial.println(anguloY);

        Serial.print("Angulo X: ");
        Serial.print(anguloX2);
        Serial.print("; Y: ");
        Serial.print(anguloY2);
        Serial.print("; Z: ");
        Serial.println(anguloZ2);
        lastTime = millis();
    }
}

calibraciones calcularOffset(){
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

void medirAngulo(float *anguloX, float *anguloY, float *anguloZ, float gx, float gy, float gz){
    unsigned long tiempoActual = micros();

    float deltaT = (tiempoActual - lastTimeAngulos) / 1000000.0f;

    if (tiempoActual - lastTimeAngulos >= 4000){

        calibracion.deltaAnguloX = gx * deltaT;
        calibracion.deltaAnguloY = gy * deltaT;
        calibracion.deltaAnguloZ = gz * deltaT;

        *anguloX += calibracion.deltaAnguloX * 180.0f / PI;
        *anguloY += calibracion.deltaAnguloY * 180.0f / PI;
        *anguloZ += calibracion.deltaAnguloZ * 180.0f / PI;

        lastTimeAngulos = tiempoActual;
    }

}

void iniciarAngulos(float *anguloX, float *anguloY, float *anguloZ){
    *anguloX = 0;
    *anguloY = 0;
    *anguloZ = 0;
}

void aplicarOffset(float *gx, float *gy, float *gz, float offsetX, float offsetY, float offsetZ){
    *gx -= offsetX;
    *gy -= offsetY;
    *gz -= offsetZ;
}