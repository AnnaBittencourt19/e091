#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
volatile unsigned char esteira1 = 0b10100001;
volatile unsigned char esteira2 = 0b00000000;
volatile unsigned char esteira1_processando = 0;
volatile unsigned char esteira2_pronta = 0;

int main(void) {
  DDRD |= (1 << PD4) | (1 << PD5);
  DDRD &= ~(1 << PD2);
  PORTD |= (1 << PD2);
  DDRB &= ~(1 << PB0);
  PORTB |= (1 << PB0);
  EICRA |= (1 << ISC01);
  EIMSK |= (1 << INT0);
  PCICR |= (1 << PCIE0);
  PCMSK0 |= (1 << PCINT0);
  sei();

  for (;;) {
    _delay_ms(10);
  }
}
ISR(INT0_vect) {
  if (!esteira1_processando && esteira1 != 0) {
    esteira1_processando = 1;
    unsigned char peca_na_ultima_posicao = esteira1 & 0b00000001;
    esteira1 >>= 1;

    if (peca_na_ultima_posicao == 1) {
      PORTD |= (1 << PD4);
      esteira2 <<= 1;
      esteira2 |= 0b00000001;
      _delay_ms(500);
      PORTD &= ~(1 << PD4);
    }

    if (esteira1 == 0) {
      esteira2_pronta = 1;
    }
    esteira1_processando = 0;
  }
}

ISR(PCINT0_vect) {
  if (!((PINB >> PB0) & 1) && esteira2_pronta && esteira2 != 0) {
    unsigned char peca_na_primeira_posicao = esteira2 & 0b00000001;
    esteira2 >>= 1;
    if (peca_na_primeira_posicao == 1) {
      PORTD |= (1 << PD5);
      _delay_ms(500);
      PORTD &= ~(1 << PD5);
    }
  }
}
