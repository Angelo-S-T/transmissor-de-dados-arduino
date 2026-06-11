#include <VirtualWire.h>
#include <LiquidCrystal.h> // inclui a biblioteca do display

LiquidCrystal lcd(12, 11, 5, 4, 3, 2); // inicia a biblioteca e seleciona pinos de conexão

struct Pacote {
int val1;
byte val2;
};

Pacote dado;

uint8_t buf[sizeof(dado)];
uint8_t buflen = sizeof(dado);

void setup()
{
  lcd.begin(16, 2);
  lcd.clear();

  vw_set_rx_pin(8);
  vw_setup(2000);
  vw_rx_start();
}

void loop()
{

  if ( vw_have_message() )
  {
    vw_get_message(buf, &buflen);
    memcpy(&dado, buf, buflen);

    float tensao1 = (dado.val1 * 15.0) / 1023.0;

    float tensao2 = (dado.val2 * 5.0) / 255.0;
    
    lcd.setCursor(0,0);
    lcd.print("POT01 = ");
    lcd.print(tensao1);
    lcd.print("V   ");

    lcd.setCursor(0,1);
    lcd.print("POT02 = ");
    lcd.print(tensao2);
    lcd.print("V   ");
  }
}