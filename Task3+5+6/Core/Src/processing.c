#include "main.h"          /* first, so the device/FPU defines exist before arm_math.h */
#include "processing.h"
#include "arm_math.h"
#include <math.h>
extern ADC_HandleTypeDef hadc1;

#define PI_F 3.14159265f

/* CMSIS-DSP configuration instance used to perform the real-valued FFT. */
static arm_rfft_fast_instance_f32 fft;

/* Workspace containing the FFT output data. */
static float fftOut[FFT_SIZE];

/* Stores magnitudes for the frequency bins being analysed. */
static float mag[FFT_SIZE / 2];

/* Ensures the FFT configuration is initialised only once. */
static uint8_t initDone = 0;

/* Configure which ADC input channel is used for the next acquisition. */
void Adc_SelectChannel(uint32_t channel, uint32_t sampling)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    sConfig.Channel      = channel;
    sConfig.Rank         = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = sampling;
    sConfig.SingleDiff   = ADC_SINGLE_ENDED;
    sConfig.OffsetNumber = ADC_OFFSET_NONE;
    sConfig.Offset       = 0;
    HAL_ADC_ConfigChannel(&hadc1, &sConfig);
}

/* Convert raw ADC readings to floating-point samples and remove the DC offset.
 * Subtracting the average centres the sampled waveform approximately around zero.
 */
 void adc_process (const uint16_t *adcBuf, float *samples, int n){
 float mean = 0.0f;

    for (int i = 0; i < n; i++) {
        samples[i] = (float)adcBuf[i];
        mean += samples[i];
    }
    mean /= (float)n;

    for (int i = 0; i < n; i++)
        samples[i] -= mean;

 }

/* samples: FFT_SIZE values with DC removed (this buffer is overwritten by the FFT) */
/* Find the strongest frequency component in a block of DC-removed samples.
 * fs is the sampling frequency in samples per second (Hz).
 * The FFT operation uses the samples buffer as its input.
 */
float Processing_PeakFrequency(float *samples, float fs)
{
    float maxVal;
    uint32_t maxIdx;

    if (!initDone) {
        arm_rfft_fast_init_f32(&fft, FFT_SIZE);
        initDone = 1;
    }

    arm_rfft_fast_f32(&fft, samples, fftOut, 0);
    arm_cmplx_mag_f32(fftOut, mag, FFT_SIZE / 2);
    mag[0] = 0.0f;                          /* ignore DC */
    arm_max_f32(mag, FFT_SIZE / 2, &maxVal, &maxIdx);

    return (float)maxIdx * fs / FFT_SIZE;
}

// convert frequency obtained into speed
/* Convert Doppler frequency to radial speed using v = fd * c / (2 * f0).
 * LIGHT_SPEED is the speed of light and RADAR_F0_HZ is the transmitted
 * radar frequency. The returned speed is in metres per second (m/s).
 */
float Processing_FrequencyToSpeed(float fd)
{
    return fd * LIGHT_SPEED / (2.0f * RADAR_F0_HZ);   /* m/s */
}


/* Acquire n ADC readings at approximately fs samples per second.
 * The DWT cycle counter is used to space the samples at regular intervals.
 */
void Adc_AcquireBlock(uint16_t *buf, int n, float fs)
{
    uint32_t period = (uint32_t)((float)SystemCoreClock / fs);   /* cycles per sample */

    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    DWT->CYCCNT = 0;
    DWT->CTRL  |= DWT_CTRL_CYCCNTENA_Msk;

    uint32_t next = DWT->CYCCNT;
    for (int i = 0; i < n; i++) {
        HAL_ADC_Start(&hadc1);
        HAL_ADC_PollForConversion(&hadc1, 10);
        buf[i] = (uint16_t)HAL_ADC_GetValue(&hadc1);
        HAL_ADC_Stop(&hadc1);

        next += period;
        while ((int32_t)(DWT->CYCCNT - next) < 0) { }   /* wait for next sample slot */
    }
}
