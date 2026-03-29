#define G1 3
#define G2 4
#define MAX_COUNT 500    // (16 MHz / SW_FREQ) / 2
#define NO_OF_PULSES 160 // 16 kHz / 50 Hz = 320; 320 / 2 = 160 pulses in one half-cycle 

int lookUp[NO_OF_PULSES] =
   {
     0,    10,    20,    29,    39,    49,    59,
    69,    78,    88,    98,   107,   117,   126,
   136,   145,   155,   164,   173,   182,   191,
   200,   209,   218,   227,   236,   244,   253,
   261,   270,   278,   286,   294,   302,   310,
   317,   325,   332,   339,   347,   354,   360,
   367,   374,   380,   387,   393,   399,   405,
   410,   416,   421,   426,   431,   436,   441,
   446,   450,   454,   458,   462,   466,   469,
   472,   476,   478,   481,   484,   486,   488,
   490,   492,   494,   495,   497,   498,   498,
   499,   500,   500,   500,   500,   500,   499,
   498,   498,   497,   495,   494,   492,   490,
   488,   486,   484,   481,   478,   476,   472,
   469,   466,   462,   458,   454,   450,   446,
   441,   436,   431,   426,   421,   416,   410,
   405,   399,   393,   387,   380,   374,   367,
   360,   354,   347,   339,   332,   325,   317,
   310,   302,   294,   286,   278,   270,   261,
   253,   244,   236,   227,   218,   209,   200,
   191,   182,   173,   164,   155,   145,   136,
   126,   117,   107,    98,    88,    78,    69,
    59,    49,    39,    29,    20,    10 };

volatile bool positiveHalf = true;
volatile bool gateOn = false;
  
void setup()
{
  DDRB = DDRB | 0b00111111;  // Set digital pin13 (PB5) to digital pin 8 (PB0) as output.
  PORTB = 0;
  TCCR1A = 0b10000000;       // Set OC1A (pin D9) on Compare Match; Disconnect OC1B (pin D10); PWM, Phase and Frequency Correct (Mode 8);
  TCCR1B = 0b00010001;       // PWM, Phase and Frequency Correct (Mode 8); Clock Select = System clock (No Prescaling) [Ref. Data Sheet, p. 132]
  ICR1 = MAX_COUNT;          // Period for 16MHz crystal, for a switching frequency of 16 kHz for 320 subdevisions per 50 Hz sin wave cycle.
  PORTB |= bit(G1);
  OCR1A = lookUp[0];
  TIMSK1 = 0b00000001;       // TOIE1 = 1: Overflow Interrupt Enable
  sei();                     // Enable global interrupts.
}

void loop()
{
  if (gateOn)
  {
    if (positiveHalf)
    {
      PORTB = (PORTB | bit(G1)) & ~bit(G2);
    }
    else
    {
      PORTB = (PORTB | bit(G2)) & ~bit(G1);
    }
  }
  else
  {
    PORTB = PORTB & ~(bit(G1) | bit(G2));
  }
}

ISR(TIMER1_OVF_vect)
{
  static int i = 1;

  if (i >= NO_OF_PULSES)
  { 
    i = 0;
    gateOn = true;
  }
  
  OCR1A = lookUp[i];
  
  if (i == NO_OF_PULSES - 1)
  {
    positiveHalf = !positiveHalf;
    gateOn = false;
  }
  
  i++;
}