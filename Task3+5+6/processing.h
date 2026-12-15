#ifndef PROCESSING_H_
#define PROCESSING_H_

#define FFT_SIZE 1024
#define RADAR_F0_HZ   10.525e9f    /* change to your module's frequency */
#define LIGHT_SPEED   3.0e8f


void Adc_SelectChannel(uint32_t channel, uint32_t sampling);
float Processing_FrequencyToSpeed(float fd);   /* returns m/s */
float Processing_PeakFrequency(float *samples, float fs);
void Adc_AcquireBlock(uint16_t *buf, int n, float fs);

 void adc_process (const uint16_t *adcBuf, float *samples, int n);


#endif /* PROCESSING_H_ */
