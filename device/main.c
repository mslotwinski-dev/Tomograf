#include <avr/io.h>
#include <stdio.h>  // Dla funkcji sprintf
#include <util/delay.h>

#define F_CPU 16000000UL
#define BAUDRATE 9600
#define MYUBRR F_CPU / 16 / BAUDRATE - 1

// Inicjalizacja UART
void uart_init(unsigned int ubrr) {
  UBRR0H = (unsigned char)(ubrr >> 8);
  UBRR0L = (unsigned char)ubrr;
  UCSR0B = (1 << TXEN0);                   // Włącz nadajnik
  UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // Format 8n1
}

// Wysyłanie jednego znaku
void uart_transmit(unsigned char data) {
  while (!(UCSR0A & (1 << UDRE0)));  // Czekaj na pusty bufor
  UDR0 = data;
}

// Wysyłanie całego ciągu znaków (string)
void uart_print(char* s) {
  while (*s) uart_transmit(*s++);
}

// Inicjalizacja ADC (jak wcześniej)
void adc_init() {
  ADMUX = (1 << REFS0);
  ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
}

uint16_t adc_read(uint8_t ch) {
  ADMUX = (ADMUX & 0xF8) | (ch & 0x07);
  ADCSRA |= (1 << ADSC);
  while (ADCSRA & (1 << ADSC));
  return ADC;
}

int main(void) {
  char buffer[10];
  uart_init(MYUBRR);
  adc_init();

  while (1) {
    uint16_t val = adc_read(0);

    sprintf(buffer, "%d\r\n", val);

    uart_print(buffer);
    _delay_ms(250);
  }
}