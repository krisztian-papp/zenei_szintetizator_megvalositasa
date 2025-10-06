#include <MIDI.h> 



   
#define GATE 2
#define LED 4



uint8_t midiNote = 0;


MIDI_CREATE_DEFAULT_INSTANCE();


const uint16_t cv[61] = {
 0,  68, 137,  205,  273,  341,  410,  478,  546,  614,  683,  751,
 819,  887,  956,  1024, 1092, 1161, 1229, 1297, 1365, 1434, 1502, 1570,
 1638, 1707, 1775, 1843, 1911, 1980, 2048, 2116, 2185, 2253, 2321, 2389,
 2458, 2526, 2594, 2662, 2731, 2799, 2867, 2935, 3004, 3072, 3140, 3209,
 3277, 3345, 3413, 3482, 3550, 3618, 3686, 3755, 3823, 3891, 3959, 4028, 4095

};



void setup() {
  
  pinMode (GATE, OUTPUT);
  pinMode (LED, OUTPUT);  
  
  DAC_Init(); 
  

  MIDI.begin(MIDI_CHANNEL_OMNI);
}

void loop() { 
  	if (MIDI.read()) {
    switch (MIDI.getType()) {
      case midi::NoteOn:
        digitalWrite(LED,HIGH);
        digitalWrite(GATE,HIGH);
        midiNote = MIDI.getData1() - 24;
        if (((midiNote < 0) || (midiNote >= 61))) break;
        DAC_Transmit(cv[midiNote]);
        break ;
      case midi::NoteOff:
        digitalWrite(LED,LOW);
        digitalWrite(GATE,LOW);
        break;
      default:
        break ;
    }
  }
}


void DAC_Init(){

  DDRB |= (1 << PINB5) | (1 << PINB3) | (1 <<PINB2);

  PORTB |= (1 << PINB2);

  SPCR = (1 << SPE) | (1 << MSTR);

}

void DAC_Transmit(uint16_t adat){

PORTB &= ~(1 << PINB2);

uint8_t adatcsomag1 = 0b00110000 | (adat >> 8);

SPDR = adatcsomag1;
while(!(SPSR & (1 << SPIF)) );

uint8_t adatcsomag2 = (adat & 0b0000000011111111 );

SPDR = adatcsomag2;
while(!(SPSR & (1 << SPIF)) );


PORTB |= (1 << PINB2);

}

