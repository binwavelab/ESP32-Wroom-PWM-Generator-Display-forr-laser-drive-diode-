
/*
 * 
 *  programma di gestione Laser drive 808nm  
    per microcontroller ESP32 woorm 32-s
    programma gestione frequenze PWM DAC A B
     

    arduino infoboard ESP 32_Woorom
		BN: Unknown board
		VID: 10C4
		PID: EA60
		SN: Upload any sketch to obtain it
     
     
	settings hardware micro for groramming

		921600 |  CPUfrq. 40MHZ |  FLASH FREQ 80MHZ | FLASHMODE DIO | ,FLASH SIZE 4MB 
		PARTITION SCHEME Defalt 4MB / PSRAM ENABLE

    RIferimenti ADC porte 

		ADC_6db 3.3 Volt 4.700 ohm 100kntc
  
  
   * 
   ADC_11db: The input voltage of ADC will be attenuated,
   extending the range of measurement to up to approx. 
   2600 mV. (1V input = ADC reading of 1575).
    analogSetPinAttenuation(pin, attenuation): sets the input attenuation for the specified pin. 
                                                The default is ADC_11db. Attenuation values are the same from previous function.
    adcAttachPin(pin): Attach a pin to ADC (also clears any other analog mode that could be on).
                        Returns TRUE or FALSE result.
    adcStart(pin), adcBusy(pin) and resultadcEnd(pin):
                    starts an ADC convertion on attached pin’s bus.
                    Check if conversion on the pin’s ADC bus is currently
                    running (returns TRUE or FALSE). Get the result of the
                    conversion: returns 16-bit integer
    * 
*/
#include <Arduino.h>

#include "esp_system.h"

#include <algorithm>
#include <utility>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <map>

#include "tools.h"
#include "init.h"
#include <math.h>




#define MAX_DISP_PAGE 6

#define MIN_FQT 100


//Define DAC PORT
#define DAC_CH1 25
#define DAC_CH2 26

using namespace std;



//Button BUT_SEL_DW   = { 12,   0,     false };   //GPIO33   26
Button BUT_SEL_UP   = { 14,   0,     false };   //GPIO35   25
Button BUT_DEC      = { 35,   0,     false };   //GPIO32   14
Button BUT_INC      = { 33,   0,     false };   //GPIO35   14


//Set constant gpio for  PWM channel  
/*const int GP_PWMCH1 = 17; 
const int GP_PWMCH2 = 4;  // Cool
const int GP_PWMCH3 = 2;  // Diode 
const int GP_PWMCH4 = 5;  // not used*/
//const int GP_PWMCH1 = 17; 
const int GP_PWMCH2 = 4;  // Cool
const int GP_PWMCH3 = 2;  // Diode 
const int GP_PWMCH4 = 5;  // not used


volatile int interruptCounter;  //for counting interrupt
int totalInterruptCounter;    //total interrupt counting
int LED_STATE=LOW;
hw_timer_t * tim_clock = NULL; 



//Defining Inerrupt function with IRAM_ATTR for faster access
void IRAM_ATTR timetic() {      
//portENTER_CRITICAL_ISR(&timerMux);
    Temp_probe_ready = true ;

}


//increment value for lcd disply PWM FRWQUENCY 
void IRAM_ATTR isr(void* arg) {
    Button* s = static_cast<Button*>(arg); 
	pin_select = s->PIN  ;

}


void setup() {

	Serial.begin(115200);
	//configura canali PWM
	/*test funzionante 
 * TC1 0  gpio 17
 * TC4 6  gpio 5
 * */
	//ledcSetup(TC1_PWMChannel, TC1_PWMFreq, TC1_PWMResolution);
	ledcSetup(TC2_PWMChannel, TC2_PWMFreq, TC2_PWMResolution);
	ledcSetup(TC3_PWMChannel, TC3_PWMFreq, TC3_PWMResolution);
	ledcSetup(TC4_PWMChannel, TC4_PWMFreq, TC4_PWMResolution);
	//assegna le porte PWM ai relativi canali interni 
	//ledcAttachPin(GP_PWMCH1, TC1_PWMChannel);
	ledcAttachPin(GP_PWMCH2, TC2_PWMChannel);

	ledcAttachPin(GP_PWMCH3, TC3_PWMChannel);
	ledcAttachPin(GP_PWMCH4, TC4_PWMChannel);

	//assegna i canali come porte Digitali di uscita 
	//pinMode( GP_PWMCH2 , OUTPUT );
	//pinMode( GP_PWMCH3  ,OUTPUT );

	//avvia il display 
	display.init();
	display.setContrast(255);
	display.setFont(ArialMT_Plain_16);
	delay(300);

	//configura GPIO per Tastiera keyboard
	pinMode(BUT_SEL_UP.PIN, INPUT_PULLUP);
	//pinMode(BUT_SEL_UP.PIN , INPUT);
	pinMode(BUT_INC.PIN, INPUT_PULLUP);
	pinMode(BUT_DEC.PIN, INPUT_PULLUP);
  
	//imposta interrupt pulsanti keyboard 
	//attachInterrupt(BUT_SEL.PIN, isr, &BUT_INC , HIGH);
	attachInterruptArg(BUT_INC.PIN, isr, &BUT_INC , RISING);
	attachInterruptArg(BUT_DEC.PIN, isr, &BUT_DEC , RISING);
	//attachInterruptArg(BUT_SEL_DW.PIN, isr, &BUT_SEL_DW , RISING);
	attachInterruptArg(BUT_SEL_UP.PIN, isr, &BUT_SEL_UP , RISING);
	
	
	//imposta timer campionamento valori 

	/*tim_clock = timerBegin(0, 80, true);            // tim_clock 0, prescalar: 80, UP counting
	// Attach timetic function to our tim_clock.
	timerAttachInterrupt(tim_clock , &timetic , true);
	// Set alarm to call timetic function every second (value in microseconds).
	// Repeat the alarm (third parameter)
	timerAlarmWrite(tim_clock, 1000000, true);
	// Start an alarm
	timerAlarmEnable(tim_clock);
	*/
	


}


/* appunti note 9/11/2026
 * dac cnversione a utin8_t  
 * frequenze init 40000 hz per cnali tc4 tc3 
 * frqeunza        270 kz per canali tc1 tc2 
 * sistemata resistenza Digitale scorrimento pagina dw up su motherboard con 2700kohm
 * agginto step down su scheda 
 * sitemati frequenze di inserimento e variazione dt fq per canali tc3 tc4 
 * sitemato impaginazione lcd 
 * collegamento terra di lm358 a terra dello schermo esp32 
    (NON FUNZIONANTE) --->	aggiunta macro massimo minimo per dac
 */

void loop() {
	

  
  int di , tmp ;
  // imposta variabili di controllo di scheda Power e temperature 
  // Data_temp Tec Controller 
					// indx Temp   Freq  Dty 
  Data_temp pdt = {  2 ,  10   , 270  , 30 } ; 
  
  // Parametri del Power drive Modulo 
  //                  indx -Gein    -PW Fq - PW Dt - Sig Fq - Sig Dt -
  Power_drive ppd = {  1 ,  170  ,   5000  ,  150   ,  30000   , 200 } ;
  
  std::map<String,Data_temp> Temp_mem;
  
  std::map<String,Power_drive> Power_mem;
  
  Temp_mem["Tec_Drive"]   = pdt ;
  
  Power_mem[  "Power_Drive"] = ppd ;  
  
  
	Temp_mem.find("Tec_Drive")->second.Temp_probe = 10; 
	Temp_mem.find("Tec_Drive")->second.Temp_fq 	= 500 ;
	Temp_mem.find("Tec_Drive")->second.Temp_dt 	= 20 ;
  

  
  print_LCD("YAG System \n LASER TEC \n Version 1.2 ");
  delay(500);

  //setup pwm ch 1 2 
  //ledcWrite(TC1_PWMChannel, 100);  //sign drive
  ledcWrite(TC2_PWMChannel, 100);  //power drive
  ledcWrite(TC3_PWMChannel, 100);  //temp TEC
  ledcWrite(TC4_PWMChannel, 100);  //temp TEC
  
  
  
     while(1){

      //seleziona pagina Display Rolla a DX o SX
		delay(100);
      
      //Reset page display 
      if(display_page >= MAX_DISP_PAGE){
		  display_page = 0 ;
		  
		}
		  if(display_page <= 0){
		  display_page = 0;
		  
		}
		
		//switch keybord button 
		  switch (pin_select) {
		  case 14:
			display_page++;
			break;

		  case 33:
			Touch_idx = -10;
			TC_selection = true;
			break;

		  case 35:
			Touch_idx = +10;
			TC_selection = true;
			break;
		}  
		temp_indx = pin_select ;
		pin_select = 0 ;
      

        //Impostazioni variabili pagina da contatore Touch_idx + - 
      switch(display_page){

          case 0://imposta Power Gain  
          //Display_Pw 
          
          if(TC_selection){
                Power_mem.find("Power_Drive")->second.PW_Amp += Touch_idx / 5 ;
                TC_selection = false ;
                Touch_idx = 0 ; }
           
          di = 0;
          tmp = Power_mem.find("Power_Drive")->second.PW_Amp ;
          CLAMP_0_255(tmp);
          Power_mem.find("Power_Drive")->second.PW_Amp = tmp;
          
          Display_Pw(String(display_page)  , 
					String(Power_mem.find("Power_Drive")->second.PW_Amp) ,
					  String( Power_mem.find("Power_Drive")->second.PW_fq) ,
					   String( Power_mem.find("Power_Drive")->second.PW_dt) );
          display.clear();
          
          
          delay(100);
          dacWrite(DAC_CH2, (uint8_t)Power_mem.find("Power_Drive")->second.PW_Amp );
          delay(50); 
           


          break ;
          
          case 1 : //imposta Pw FQ TC3 (Power Frequence) 
            if(TC_selection){
                Power_mem.find("Power_Drive")->second.PW_fq += Touch_idx * 100 ;
                TC_selection = false ;
                Touch_idx = 0 ; 
                ledcWrite( TC3_PWMChannel, 0 );
				tmp = Power_mem.find("Power_Drive")->second.PW_fq ;
				ledcSetup(TC3_PWMChannel, tmp, TC3_PWMResolution);
				delay(150); 
				tmp = Power_mem.find("Power_Drive")->second.PW_dt;     
				ledcWrite( TC3_PWMChannel, tmp );
				delay(50);
            
            }
                
            Display_Pw(String(display_page)  , 
					String(Power_mem.find("Power_Drive")->second.PW_Amp) ,
					  String( Power_mem.find("Power_Drive")->second.PW_fq) ,
					   String( Power_mem.find("Power_Drive")->second.PW_dt) );
            display.clear();
            
            delay(100);
            
            
            
          break ;
          
          
          case 2 : //imposta Sig FQ TC4 (signal Frequence)
            if(TC_selection){
                Power_mem.find("Power_Drive")->second.Sig_fq += Touch_idx * 50 ;
                TC_selection = false ;
                Touch_idx = 0 ;
                ledcWrite( TC4_PWMChannel, 0 );
				tmp = Power_mem.find("Power_Drive")->second.Sig_fq ;
				ledcSetup(TC4_PWMChannel, tmp, TC4_PWMResolution);
				delay(150); 
				tmp = Power_mem.find("Power_Drive")->second.Sig_dt;     
				ledcWrite( TC4_PWMChannel, tmp );
				delay(50);
            
            }
                
            Display_Sig(String(display_page) , 
							String(Power_mem.find("Power_Drive")->second.Sig_fq) ,
								String(Power_mem.find("Power_Drive")->second.Sig_dt)  );
            display.clear();
             
            delay(100);
            
            
          break ;
            
          case 3 : //imposta PW dt  TC3 (Power Duty cicle)
            if(TC_selection){
                Power_mem.find("Power_Drive")->second.PW_dt += Touch_idx ;
                TC_selection = false ;
                Touch_idx = 0 ; }
				Display_Pw(String(display_page)  , 
						String(Power_mem.find("Power_Drive")->second.PW_Amp) ,
						  String( Power_mem.find("Power_Drive")->second.PW_fq) ,
						   String( Power_mem.find("Power_Drive")->second.PW_dt) );    
            
            display.clear();
            
            
            delay(100);
            
            tmp = Power_mem.find("Power_Drive")->second.PW_dt;
            ledcWrite( TC3_PWMChannel, tmp  );
            
            delay(50); 

          break ;
          
         case 4 : //imposta Sig Dt TC4 (Signal Duty cicle)
            if(TC_selection){
                Power_mem.find("Power_Drive")->second.Sig_dt += Touch_idx ;
                TC_selection = false ;
                Touch_idx = 0 ; }
                
            Display_Sig(String(display_page) , 
							String(Power_mem.find("Power_Drive")->second.Sig_fq) ,
								String(Power_mem.find("Power_Drive")->second.Sig_dt)  ); 
            display.clear();       
            delay(100);
            
            tmp = Power_mem.find("Power_Drive")->second.Sig_dt ;
            ledcWrite( TC4_PWMChannel, tmp  ); 
            
            delay(50);      
            
            break ;
          

          case 5:// imposta in map temperatura termostato T1
            if(TC_selection){
                Temp_mem.find("Tec_Drive")->second.Temp_dt += Touch_idx ;
                TC_selection = false ;
                Touch_idx = 0 ;}
                
				Display_TC(String(display_page) ,
						String(Temp_mem.find("Tec_Drive")->second.Temp_probe) , 
							String(Temp_mem.find("Tec_Drive")->second.Temp_fq) ,
								String(Temp_mem.find("Tec_Drive")->second.Temp_dt )  );     
                
            display.clear();
                    
            delay(100);
            //tmp = Temp_mem.find("Tec_Drive")->second.Temp_dt ;
            //ledcWrite( TC1_PWMChannel, tmp  ); 
		    delay(50);
             
          break ;
          
        }  
     
     
     
			Serial.print( " temp tc data " );

			Serial.println( Temp_mem.find("Tec_Drive")->second.Temp_probe ); 
			Serial.println( Temp_mem.find("Tec_Drive")->second.Temp_fq 	) ;
			Serial.println( Temp_mem.find("Tec_Drive")->second.Temp_dt 	) ;
			Serial.println( temp_indx 	) ;
			Serial.print( "\n" );

			Serial.println( "---Power Data----" );

			Serial.println( Power_mem.find("Power_Drive")->second.PW_Amp ); 
			Serial.println( Power_mem.find("Power_Drive")->second.PW_fq 	) ;
			Serial.println( Power_mem.find("Power_Drive")->second.PW_dt 	) ;
			Serial.println( Power_mem.find("Power_Drive")->second.Sig_fq); 
			Serial.println( Power_mem.find("Power_Drive")->second.Sig_dt 	) ;
			Serial.print( "\n" );



			Serial.println( "------------------" );

			Serial.println();
            
            
            
            //legge variabile tempo 
            
             
  

    } //fine while 






























}
