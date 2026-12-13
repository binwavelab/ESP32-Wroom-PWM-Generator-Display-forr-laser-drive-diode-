
#define INIT_h

//File dedicato a variabili programma TC
#define MAX_FQT 4000

#define SET_DIR( DA , DB , DR ) if ( DA < DB ) DR = 1 ; else DR = -1 ;
#define HYPOT2(x,y)  (sq(x)+sq(y))

#define SET_TO(x,y)  if( x > y  ) x = y-1 ;
#define HYPOT(x,y)  sqrt(HYPOT2(x,y))

#define SIGN(a) ((a>0)-(a<0))
#define WITHIN(V,L,H) ((V) >= (L) && (V) <= (H))
#define M_VH(V,L ) ( (V) < (L) ) 
#define M_VLX(V ) ( (V) > (1) )
#define M_VLY(V ) ( (V) > (1) )
#define V_TO_END(a,d) (((a < d) a++) && 1)
//#define V_TO_INIT(a,d) (a > d) a--
#define SBI(A,B) (A |= (1 << (B)))

#define SET_MAX( a , b  ) if ( a > b ) a = b-1 ;
#define SET_MIN( a , b  ) if ( a < b ) a = b+1 ;

#define SET_INCTEMP( a , b  , c ) c = (int)( abs(a - b) * 10 ) 

#define SET_PWM( a , b  , c , d ) if ( a > b ) c +=d  ; else c -= d ;


#define CLAMP_0_255(a) (((a) < 0) ? 0 : (((a) > 255) ? 255 : (a)))



struct Button {
  const uint32_t PIN;
  uint32_t numberKeyPresses;
  volatile bool pressed;

};


//cella termica Tec_controller
struct Data_temp{
      int idx 		 ;   //indice cella
      int Temp_probe ;   //temperatura sonda                     temp_probe
      int Temp_fq    ;   //frequenza                             fq_set
      int Temp_dt    ;   //frequenza                             fq_set

} ;

//scheda  di potenza e segnale di campionamento
struct Power_drive{
      int idx        ;   //indice cella
      int PW_Amp     ;   //potenza di gain 
      int PW_fq      ;	 //Frequenza scheda Potenza
      int PW_dt      ;   //Duty_cycle scheda potenza (DT)
      int Sig_fq     ;   //Frequenza Segnale
      int Sig_dt     ;   //Segnale (DT)
      
    
};


volatile uint32_t pin_select = 0 ;
uint32_t temp_indx = 0 ;
//int * ptemp_indx = &temp_indx ;
String SEL_TC_xxx    = "";       //temperature selector for display page and select   
String SEL_TC_xxx_lp = "";		//temperature selector in loop control 
volatile bool TC_selection = false ;  // keybord interrupt  
volatile bool Temp_probe_ready = false ;
volatile int temp_tcdio = 0;
volatile int temp_tcres = 0;


//setting PWM Register 
//const int TC1_PWMFreq = 270; /* 5 KHz  ping 17*/
/*const int TC1_PWMChannel = 0;
const int TC1_PWMResolution = 8;
const int TC1_MAX_DUTY_CYCLE = (int)(pow(2, TC1_PWMResolution) - 1);
*/
const int TC2_PWMFreq = 270; /* 10 KHz pin g 4 */
const int TC2_PWMChannel = 2;
const int TC2_PWMResolution = 8;
const int TC2_MAX_DUTY_CYCLE = (int)(pow(2, TC2_PWMResolution) - 1);


const int TC3_PWMFreq = 40000; /* 57 KHz ping 2*/
const int TC3_PWMChannel = 4;
const int TC3_PWMResolution = 8;
const int TC3_MAX_DUTY_CYCLE = (int)(pow(2, TC3_PWMResolution) - 1);

const int TC4_PWMFreq = 30000; /* 57 KHz ping 5*/
const int TC4_PWMChannel = 6;
const int TC4_PWMResolution = 8;
const int TC4_MAX_DUTY_CYCLE = (int)(pow(2, TC4_PWMResolution) - 1);

/*const int pins[]     = {17, 4, 2, 5};  // GPIO17, GPIO4, GPIO2, GPIO5
const int channels[] = {0, 2, 4, 6};
*/
/*test funzionante 
 * TC1 0  gpio 17
 * TC4 6  gpio 5

const int ADC_RESOLUTION = 4095; /* 12-bit */



//system arg loop temperatura 
int temp_loop = 0 ;

volatile int LBO_tc_setting ;
 

int  Sign_dw , Power_dw , Temp_tec ;

//contatore tempo 
static long int lastTime = 0; //tempo del contatore lettura sonda termica Diodo 
long int warmTime = 0 ; //tempo di riscaldamento 

//potensa 60 watt per secondo 

//parametri globali per display and touch relazione 
int Touch_idx = 0;
int display_page = 0 ;
int touch_select = 0;
int temp_pwmchan  = 0 ;
int chan = 1 ;

//variables to keep track of the timing of recent interrupts
unsigned long button_time = 0;  
unsigned long last_button_time = 0; 


//variabili di calcolo ntc 
int ThermistorPin = 0;
int Vo;
float R1 = 44000;
float  R2, T;
double logR2 ;
float c1 = 1.009249522e-03, c2 = 2.378405444e-04, c3 = 2.019202697e-07;

int inc_c = 10 ;
int inc_d = 10 ;




//Parametri globali sonde TC e PWM ;
/*struct data_temperature{
  int temp_fq;
  int temp_stc ;
  int temp_rtc ;
  int temp_rtc_old ; 
  int delta_temp_tc ;
  int delta_temp_td ;
  int tmp_c = 0 ;
  int wt_dec = 0 ;
  double delta_w_cool  = 1.002 ;
  double warm_watt = 1.002 ; 
  double wtd = 1.002 ;
  bool cooling_power_available = false ;
  bool continuing_cooling = false ;
  
} dtr ;
*/
