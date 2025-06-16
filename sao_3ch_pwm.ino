/*
*   CC-BY joo 2025
*
*   simple 3CH pwm light scripts for LED noodle badges, it uses a "software PWM" using a 
*   timer. Brightness goes from 0 to 100, values under 0 result in 0 light, results over 
*   100 are simply always on. 
*
*   compatible with the shitty add-on standard (SAO)
*
*   under tools: set "millis()/micros() - Disabled (saves flash)"
*
*   upload using modded UART "Programmer: "SerialUPDI-Slow: 57600" - shortcut: ctrl + shift + U
*
*   choose one of the following defines according to the correct badge
*/

#define GHOSTBADGE
//#define NAMEBADGE
//#define CATBADGE

int led = 4;  // the PWM pin the LED is attached to
char pwmleds[3] = { 4, 0, 1 };

// the setup routine runs once when you press reset:
void setup() {
  pinMode(pwmleds[0], OUTPUT);
  pinMode(pwmleds[1], OUTPUT);
  pinMode(pwmleds[2], OUTPUT);

  // Setup timer for software PWM
  TCA0.SINGLE.CTRLA = TCA_SINGLE_CLKSEL_DIV8_gc | TCA_SINGLE_ENABLE_bm;
  TCA0.SINGLE.INTCTRL = TCA_SINGLE_OVF_bm;
  TCA0.SINGLE.PER = 0x0CB6;
  TCA0.SINGLE.CTRLB = TCA_SINGLE_WGMODE_NORMAL_gc;
}

// Simple fade effect
#ifdef NAMEBADGE
int brightness[3] = { 60, 120, 180 };
void fadeout(unsigned char id) {
  brightness[id]++;
  if (brightness[id] > 180) {
    brightness[id] = 10;
  }
}
#else
int brightness[3] = { 0, 60, 120 };
void fadeout(unsigned char id) {
  brightness[id]--;
  if (brightness[id] < -240) {
    brightness[id] = 120;
  }
}
#endif



// the loop routine runs over and over again forever:
void loop() {
#ifdef GHOSTBADGE
  int i;
  for (i = 0; i < (3); i++) {
    fadeout(i);
  }
  delayMicroseconds(1400);
#endif

#ifdef NAMEBADGE
  int i;

  for (i = 0; i < (90 * 4); i++) {
    brightness[0] = 100 - (i >> 2);
    brightness[1] = 100;
    brightness[2] = 100;
    delay(15);
  }

  for (i = 0; i < 90; i++) {
    brightness[0] = 10 + i;
    brightness[1] = 100;
    brightness[2] = 100;
    delay(15);
  }

  for (i = 0; i < (80 * 2); i++) {
    delay(15);
  }

  for (i = 0; i < 80; i++) {
    brightness[0] = 100;
    brightness[1] = 100 - i;
    brightness[2] = 100 - i;
    delay(5);
  }

  for (i = 0; i < 80; i++) {
    brightness[0] = 100;
    brightness[1] = 20 + i;
    brightness[2] = 20 + i;
    delay(2);
  }
#endif


#ifdef CATBADGE
  brightness[0] = 65;
  brightness[1] = 0;
  brightness[2] = 0;
  for (int i = 0; i < 500; i++) {  // delay wrapped in for loop, for long delays crash the AVR
    delay(15);
  }

  brightness[0] = 0;
  brightness[1] = 80;
  brightness[2] = 0;
  for (int i = 0; i < 4; i++) {
    delay(15);
  }

  brightness[0] = 0;
  brightness[1] = 0;
  brightness[2] = 110;
  for (int i = 0; i < 8; i++) {
    delay(15);
  }

  brightness[0] = 0;
  brightness[1] = 80;
  brightness[2] = 0;
  for (int i = 0; i < 3; i++) {
    delay(15);
  }
#endif
}

// Timer ISR for software PWM
ISR(TCA0_OVF_vect) {
  TCA0.SINGLE.INTFLAGS = TCA_SINGLE_OVF_bm;
  static int counter = 0;
  counter++;
  (counter > 100) ? (counter = 0) : 0;  // 100 steps for PWM

  for (int i = 0; i < 3; i++) {
#ifdef GHOST
    int comp = brightness[i] / 10;
    if (comp > 0) {
      comp = (comp * comp);  // square value for more of a natural after-glow on the Ghost Badge
    }
#endif
    if (brightness[i] < counter) {
      digitalWrite(pwmleds[i], LOW);  //brightness[id]
    } else {
      digitalWrite(pwmleds[i], HIGH);
    }
  }
}
