#define TOOLS_h


#include <string>
#include <Wire.h>  // Only needed for Arduino 1.6.5 and earlier
#include "SSD1306Wire.h" // legacy include: `#include "SSD1306.h"`
#include "OLEDDisplayUi.h"


//reference pin /home/alexxx/.arduino15/packages/esp32/hardware/esp32/1.0.6/libraries/Wire/src/Wire.h:
//reference pin /home/alexxx/.arduino15/packages/esp32/hardware/esp32/1.0.6/variants/esp32/pins_arduino.h 


SSD1306Wire display(0x3c, SDA, SCL);   // ADDRESS, SDA, SCL  -  SDA and SCL usually populate automatically based on your board's pins_arduino.h e.g. https://github.com/esp8266/Arduino/blob/master/variants/nodemcu/pins_arduino.h
// SH1106Wire display(0x3c, SDA, SCL);
OLEDDisplayUi ui ( &display );
#define BL 10 


void Display_Diode(String pwm , String tem1 , String tem2 ){

      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      //String text_tcxx = "LASER " +  temp ;
      String text_write = "LAS 975 \n " + tem1 +  " - " + tem2  + "\n PWM  " +  pwm  ;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
    
    }

void  Display_Pw(String page , String Amp , String FQ , String DT ){

      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      //String text_tcxx = ch   + " P1 CL "  +  temp  + "\n" + "S-> Tc° " +  tem + "\n PWM  " +  pwm;
      String text_write = page + " POWER " + Amp + "\n" + "Freq  "   +  FQ + "\n Dt   " +  DT;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
      //delay(2000);

    }
    
void  Display_Sig(String page ,  String FQ , String DT ){

      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      //String text_tcxx = ch   + " P1 CL "  +  temp  + "\n" + "S-> Tc° " +  tem + "\n PWM  " +  pwm;
      String text_write = page + " Signal " + "\n" + "Freq  "   +  FQ + "\n Dt   " +  DT;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
      //delay(2000);

    }
    
    

void  Display_TC(String page , String probe , String TFQ , String TDT ){

      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      //String text_tcxx = ch   + " P1 CL "  +  temp  + "\n" + "S-> Tc° " +  tem + "\n PWM  " +  pwm;
      String text_write = page + "Temp " + probe + "\n" + "Freq  "   +  TFQ + "\n Dt   " +  TDT;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
      //delay(2000);

    }
    


    
    void display_PwGain(String page , String GainA , String Volt_a){
	//relativo a CL_yag
      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      String text_write = page + " PWR Gain "  +  GainA  + "\n" + "     "  + "\n Vol. "  +  Volt_a;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
      //delay(2000);

    }
    
    
 
    void display_probe(String t1 , String t2 , String t3 ){

      String text_write = "diod " + t1 + " \n "
                           "lbo " + t2 + " \n " +
                            "bbo " + t3  ;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();

    }

//primitive LCD sequence script
    void print_LCD(String temp  ){

      //display.setTextAlignment(TEXT_ALIGN_CENTER);
      
      String text_write = temp  ;
      display.clear();
      display.drawString(0 , 0 , text_write );
      display.drawLogBuffer(0, 0);
      display.display();
      delay(300);

    }
