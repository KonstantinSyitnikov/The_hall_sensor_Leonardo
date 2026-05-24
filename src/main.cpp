#include <Arduino.h>
#include <Joystick.h>


const int axisX = A0;
const int axisY = A1;
const int axisZ = A2;
const  float FILTER = 0.2; // Сглаживание пока проверим по одной оси потом применим для остальных 

float smoothingX = 512.0; // сглаживание по каждой оси 
float smoothingY = 512.0;
float smoothingZ = 512.0; 

Joystick_ Joystick(
    JOYSTICK_DEFAULT_REPORT_ID,       //  ID  шестнадцатиричн
    JOYSTICK_TYPE_JOYSTICK,
    0,     // кнопки
    0,     // POV
    true,  // X ось
    true,  // Y ось
    true,  // Z ось
    false, false, false, false, false, false, false, false // ХЗ потом разберемся. тут есть педаль тормоза ! 
);

void setup() {

  pinMode(axisX, INPUT); // аналоговый вход А0
  pinMode(axisY, INPUT); // аналоговый вход А1
  pinMode(axisZ, INPUT); // аналоговый вход А2
  
  Joystick.begin();
  
  Joystick.setXAxisRange(0, 1023); // максимальное значение что бы что то  
  Joystick.setYAxisRange(0, 1023);
  Joystick.setZAxisRange(0, 1023);
 
}

void loop() {
  // чтение данных с датчиков 
  int sensorValueX = analogRead(axisX);
  int sensorValueY = analogRead(axisY);
  int sensorValueZ = analogRead(axisZ);

  // сглаживание сигналов для X онли
  smoothingX = (smoothingX * 0,8) + (sensorValueX * FILTER);
  smoothingY = (smoothingY * 0,8) + (sensorValueY * FILTER);
  smoothingZ = (smoothingZ * 0,8) + (sensorValueZ * FILTER);

  int finalX = map((int)smoothingX, 5, 400, 0, 1023); // макс (400 это когда магнит прям возле датчика замени на свое число) мин (5 когда магнит только начинает воздействовать) для оси X Y Z
  int finalY = map((int)smoothingY, 5, 400, 0, 1023); // макс мин для оси Y 
  int finalZ = map((int)smoothingZ, 5, 400, 0, 1023); // макс мин для оси Z
  
  // отправляем 
  Joystick.setXAxis(finalX);
  Joystick.setYAxis(finalY);
  Joystick.setZAxis(finalZ);

  // задержка для стабильности
  delay(10);
}

/*
// Отдельный проект для проверки занчения 
// по педалям это зависит от магнитов 
// 1 проверяем ось X подключаем на вход A0 первый датчик записываем самое нижнее значение при приближении магнита себе на листике записываем
// 2 проверяем ось X записываем на листик максимальное значение 
// должно получится как то так оп: 148 оп: 152 оп: 165
// 3 повторить для оси Y A1 тоже самое 
// 4 повторить для оси Z A2 
// 5 подставить свои данные в основном коде в это место 
//  int finalX = map((int)smoothingX, 5, 400, 0, 1023); // макс (400 это когда магнит прям возле датчика замени на свое число) мин (5 когда магнит только начинает воздействовать) для оси X Y Z
//  int finalY = map((int)smoothingY, 5, 400, 0, 1023); // макс мин для оси Y 
//  int finalZ = map((int)smoothingZ, 5, 400, 0, 1023); // макс мин для оси Z




void setup() {
  Serial.begin(9600);
}

void loop() {
  Serial.print("оп: ");
  Serial.println(analogRead(A0)); // cмотрим реальные цифры для оси X A0 для У поменять на А1 для Z на А2
  delay(100);
}
*/