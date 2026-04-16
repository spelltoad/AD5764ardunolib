#include <SPI.h>
#include <AD5764.h>

const int PIN_MISO = 27;
const int PIN_MOSI = 17;
const int PIN_CLK = 16;
const int PIN_SYNC = 4;

AD5764 dac;
String rx;

void setup() {
  Serial.begin(115200);
  dac.SetupAD5764(PIN_CLK, PIN_MISO, PIN_MOSI, PIN_SYNC);
  Serial.println("LensDAC ready");
}

uint16_t voltageToCode(float v)
{
    return (uint16_t)((v + 5.0) * 65536.0 / 10.0);
}

void rampVoltage(float v_start, float v_end)
{
    float step = 0.05;
    if (v_start > v_end) step = -step;
    for(float v = v_start; fabs(v - v_end) > fabs(step); v += step)
    {
        dac.SetDataRegister(voltageToCode(v), DAC_C);
        delay(100);
    }

    dac.SetDataRegister(voltageToCode(v_end), DAC_C);
}

void rampFullRange(uint16_t stepDelay)
{
  for (uint32_t code = 0x8000; code <= 0xFFFF; code++)
  {
    dac.SetDataRegister((uint16_t)code, DAC_C);
    delay(stepDelay);
  }
}

void processCommand(String cmd) {
  cmd.trim();

  if (cmd == "*IDN?")
  {
    Serial.println("LensDAC,AD5764,1.0");
    return;
  }
  if (cmd.startsWith("VOLT "))
  {
    int ch;
    float val;
    if (sscanf(cmd.c_str(), "VOLT %d,%f", &ch, &val) == 2)
    {
      dac.SetDataRegister(voltageToCode(val), ch);
      Serial.println("OK");
    }
    return;
  }

  Serial.println("ERR");
}

void loop() {
  // Decide whether to run a debug using rampFullRange or activate a constant read of SCPI command

  // while(Serial.available())
  // {
  //     char c = Serial.read();
  //     if(c == '\n')
  //     {
  //         processCommand(rx);
  //         rx = "";
  //     }
  //     else
  //     {
  //         rx += c;
  //     }
  // }

  Serial.println("Ramp initiated");
  rampFullRange(1);
  delay(5000);
}
