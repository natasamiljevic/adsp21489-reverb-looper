#include "ADDS_21479_EzKit.h"
#include "reverb.h"

#define GAIN 0.7f
#define COMB_BUF_MAX 2098
#define AP1_DELAY 240
#define AP2_DELAY 82
#define ONLY_WET 0

/* Reverb buffers in internal SRAM */
#pragma section("seg_reverb")
static float comb_buffer[MAX_COMBS][COMB_BUF_MAX] = {{0}};

#pragma section("seg_reverb")
static float ap1_buffer[AP1_DELAY] = {0};

#pragma section("seg_reverb")
static float ap2_buffer[AP2_DELAY] = {0};

static const int comb_lengths[4] = {1426, 1781, 1973, 2098};
static int comb_index[MAX_COMBS] = {0};
static int ap1_index = 0;
static int ap2_index = 0;
static int active_combs = ACTIVE_COMBS;

void reverb_set_comb_count(int n)
{
    if (n >= 1 && n <= MAX_COMBS)
    {
        active_combs = n;
    }
}

void reverb_reset(void)
{
    int i, j;
    for (i = 0; i < MAX_COMBS; i++)
    {
        comb_index[i] = 0;
        for (j = 0; j < COMB_BUF_MAX; j++)
        {
            comb_buffer[i][j] = 0.0f;
        }
    }
    for (j = 0; j < AP1_DELAY; j++)
    {
        ap1_buffer[j] = 0.0f;
    }
    for (j = 0; j < AP2_DELAY; j++)
    {
        ap2_buffer[j] = 0.0f;
    }
    ap1_index = 0;
    ap2_index = 0;
}

static float allpass(float input, float *buffer, int *index, int length)
{
    float delayed = buffer[*index];
    float output = delayed - GAIN * input;
    buffer[*index] = input + GAIN * output;
    (*index)++;
    if (*index >= length)
    {
        *index = 0;
    }
    return output;
}

float reverb_process(float input)
{
    float sum = 0.0f;
    float delayed;
    float ap;
    int k, idx, length;

    for (k = 0; k < active_combs; k++)
    {
        length = comb_lengths[k % 4];
        idx = comb_index[k];
        delayed = comb_buffer[k][idx];
        comb_buffer[k][idx] = input + GAIN * delayed;
        sum += delayed;
        idx++;
        if (idx >= length)
        {
            idx = 0;
        }
        comb_index[k] = idx;
    }
    sum /= (float)active_combs;
    ap = allpass(sum, ap1_buffer, &ap1_index, AP1_DELAY);
    return allpass(ap, ap2_buffer, &ap2_index, AP2_DELAY);
}

void process_AD1939_samples(uint32_t iid, void *handlerarg)
{
    float input;
    float wet;
    float output;

    Receive_ADC_Samples();
    input = Left_Channel_In1;
    wet = reverb_process(input);

#if ONLY_WET
    output = 0.8f * wet;
#else
    output = 0.5f * input + 0.5f * wet;
#endif

    if (output > 1.0f)
    {
        output = 1.0f;
    }
    if (output < -1.0f)
    {
        output = -1.0f;
    }

    Left_Channel_Out1 = output;
    Right_Channel_Out1 = output;
    Left_Channel_Out2 = 0.0f;
    Right_Channel_Out2 = 0.0f;
    Left_Channel_Out3 = 0.0f;
    Right_Channel_Out3 = 0.0f;
    Left_Channel_Out4 = 0.0f;
    Right_Channel_Out4 = 0.0f;
    Transmit_DAC_Samples();
}
