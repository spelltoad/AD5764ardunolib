#ifndef AD5764_H_
#define AD5764_H_

#define DAC_A   0
#define DAC_B   1
#define DAC_C   2
#define DAC_D   3
#define DAC_ALL 4

class AD5764 {
  public:
  AD5764();
  ~AD5764();

  void SetupAD5764(int sclk, int miso, int mosi, int cs);
  void SetDataRegister(uint16_t vout, int dac_channel);
  void Load();
  void Clear();
  void ReadData();

  private:
  int _sclk, _miso, _mosi, _cs;
};

#endif
