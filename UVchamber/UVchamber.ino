// отключить поддержку pressFor/holdFor/stepFor и счётчик степов (экономит 2 байта оперативки)
#define EB_NO_FOR

// отключить обработчик событий attach (экономит 2 байта оперативки)
#define EB_NO_CALLBACK

// отключить счётчик энкодера [VirtEncoder, Encoder, EncButton] (экономит 4 байта оперативки)
#define EB_NO_COUNTER

// отключить буферизацию энкодера (экономит 2 байта оперативки)
#define EB_NO_BUFFER

/*
  Настройка таймаутов для всех классов
  - Заменяет таймауты константами, изменить их из программы (SetXxxTimeout()) будет нельзя
  - Настройка влияет на все объявленные в программе кнопки/энкодеры
  - Экономит 1 байт оперативки на объект за каждый таймаут
  - Показаны значения по умолчанию в мс
  - Значения не ограничены 4000мс, как при установке из программы (SetXxxTimeout())
*/
#define EB_DEB_TIME 50      // таймаут гашения дребезга кнопки (кнопка)
#define EB_CLICK_TIME 500   // таймаут ожидания кликов (кнопка)
#define EB_HOLD_TIME 600    // таймаут удержания (кнопка)
#define EB_STEP_TIME 200    // таймаут импульсного удержания (кнопка)
#define EB_FAST_TIME 30     // таймаут быстрого поворота (энкодер)
#define EB_TOUT_TIME 1000   // таймаут действия (кнопка и энкодер)

#include <EncButton.h>
#include <Arduino.h>
#include <TM1637Display.h>


#define CLK 5 // D1
#define DIO 13 // D7
#define S1 12 // D6
#define S2 14 // D5
#define SW 16 // D0
#define RELEOUT 4 // D2

TM1637Display display(CLK, DIO);
EncButton enc(S1, S2, SW);

uint8_t stop[] = { 0x6d, 0x78, 0x3f, 0x73};
uint8_t err[] = {0x00, 0x79, 0x50, 0x50};
uint8_t done[] = {0x5e, 0x5c, 0x54, 0x79};

int i;
int goal = 0;
bool inExp = false;
int last_exp = 0;

void setup() {
  enc.setEncType(EB_STEP4_LOW);
  display.setBrightness(0x0f);
  pinMode(RELEOUT, OUTPUT); 
  digitalWrite(RELEOUT, LOW);
  Serial.begin(9600);
}

void loop() {
  enc.tick();

  if (inExp == false && enc.click() == false){
    // Если не происходит засветка, и если не нажата кнопка
    // Меню задачи времени
    if (enc.right()){
      if (enc.fast()){
        goal -= 10;
      } else {
        goal -= 1;
      }
      display.showNumberDec(goal, false);
    }

    if (enc.left()){
      if (enc.fast()){
        goal += 10;  
      } else {
        goal += 1;
      }
      display.showNumberDec(goal, false);
    }

  } else if (inExp == false && enc.click()){
    // Запуск таймера
    if (goal < 0){
      goal = last_exp;
      display.setSegments(err);
    } else {
      inExp = true;
      last_exp = goal;
      goal = goal*1000 + millis();
      digitalWrite(RELEOUT, HIGH);
    }

  } else if (inExp == true && enc.click() == false){
    // Отсчет времени во время засветки

    display.showNumberDec((goal - millis())/1000, false);

    // Завершение таймера
    if (millis() > goal){
      inExp = false;
      goal = last_exp;
      digitalWrite(RELEOUT, LOW);
      display.setSegments(done);
    }


  } else if (inExp == true && enc.click()){
    // Прерывание засветки
    
    goal = last_exp;
    inExp = false;
    digitalWrite(RELEOUT, LOW);
    display.setSegments(stop);
  }

}
