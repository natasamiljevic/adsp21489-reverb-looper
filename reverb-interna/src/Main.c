/*********************************************************************************

 Copyright(c) 2012 Analog Devices, Inc. All Rights Reserved.

 This software is proprietary and confidential.  By using this software you agree
 to the terms of the associated Analog Devices License Agreement.

 *********************************************************************************/
/*This project is a talk-through example using the onboard AD1939 to acquire
 * and output an audio stream. The digital audio data is available for processing
 * in the file SPORT1_isr.c. The block size is 256 samples per audio channel.
 * The output on OUT2 is delayed and the user can expect to hear an echo effect.
 */

#include "ADDS_21479_EzKit.h"
#include "reverb.h"
#include <cycle_count.h>
#include <stdio.h>

#define TEST_SAMPLES 48000
#define TEST_CONFIGS 5

volatile float * DelayLine;
volatile int Index  = 0;

/* Variables for cycle measurement */
volatile float test_output = 0.0f;

volatile unsigned long total_cycles[TEST_CONFIGS];
volatile float cycles_per_sample[TEST_CONFIGS];

static const int comb_counts[TEST_CONFIGS] = {
    1, 2, 4, 8, 12
};

/* Measure reverb processing cycles */
void measure_reverb_scaling(void)
{
    cycle_t start_count;
    cycle_t final_count;

    int i, j;
    float input = 0.1f;

    printf("\nINTERNAL RAM - REVERB MEASUREMENTS\n");
    printf("Test samples: %d\n", TEST_SAMPLES);

    for (i = 0; i < TEST_CONFIGS; i++)
    {
        /* Prepare reverb for measurement */
        reverb_reset();
        reverb_set_comb_count(comb_counts[i]);

        /* Start cycle measurement */
        START_CYCLE_COUNT(start_count);

        for (j = 0; j < TEST_SAMPLES; j++)
        {
            test_output = reverb_process(input);
        }

        /* Stop cycle measurement */
        STOP_CYCLE_COUNT(final_count, start_count);

        /* Store measurement results */
        total_cycles[i] = (unsigned long)final_count;

        cycles_per_sample[i] =
            (float)final_count / (float)TEST_SAMPLES;

        /* Print measurement results */
        printf("\nComb filters = %d\n", comb_counts[i]);

        PRINT_CYCLES("Total cycles: ", final_count);

        printf("Cycles per sample: %.2f\n",
               cycles_per_sample[i]);
    }

    /* Restore normal reverb configuration */
    reverb_reset();
    reverb_set_comb_count(ACTIVE_COMBS);

    printf("\nMeasurements completed.\n");
    printf("Audio processing starts.\n");
}

void	main()
{
	volatile int count=0;

	/* Initialize managed drivers and/or services at the start of main(). */
	adi_initComponents();

	/* Initialize SHARC PLL*/
	initPLL();

    /* Measure reverb cycles */
    measure_reverb_scaling();

	/* Initialize DDR2 SDRAM controller to access memory */
	//initExternalMemory();

	/* Initialize DAI because the SPORT and SPI signals need to be routed */
    InitDAI();

    /* This function will configure the AD1939 codec on the 21469 EZ-KIT */
    init1939viaSPI();

    /* Turn on SPORT0 TX and SPORT1 RX for Multichannel Operation */
	enable_SPORT01_MCM_mode();


	/* Install and enable a handler for the SPORT1 Receiver interrupt.*/
	adi_int_InstallHandler(ADI_CID_P3I,process_AD1939_samples,0,true);


	/* Enable multichannel operation (SPORT mode and DMA in standby and ready) */
	*pSPMCTL0 |= MCEA;
	*pSPMCTL1 |= MCEA;

	//SinTableInit();

	/* Set up small delay buffer */
//	DelayLine = (float *) 0x000C4000;
	//DelayLine =(float *) malloc(DELAYLINESIZE * sizeof(float));

	for (;;)
	  {
		if(count==10)
			puts("Talkthrough is running successfully");
		count++;
    	asm("idle;");
      }
}

