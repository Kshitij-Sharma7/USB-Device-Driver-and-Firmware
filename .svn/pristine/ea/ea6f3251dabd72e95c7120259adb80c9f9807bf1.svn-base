#include "visualizer.h"

void myCallback(void *userData, Uint8 *stream, int len)
{
	struct AudioData *audio = (struct AudioData *)userData;
	pthread_t th;
	struct wrapper wrap;

	if (audio->length == 0)
		return;

	wrap.stream = stream;
	wrap.audio = audio;

	int error = pthread_create(&th, NULL, visualizerOutput, (void *)&wrap);
	if (error != 0)
		printf("\nThread can't be created : [%s]", strerror(error));

	Uint32 length = (Uint32)len;
	length = (length > wrap.audio->length ? audio->length : length);

	sem_wait(&(wrap.audio->play));

	memset(stream, 0, length);
	SDL_MixAudioFormat(stream, audio->position, audio->format, length, audio->volume); // SDL_MIX_MAXVOLUME

	audio->position += length;
	audio->length -= length;
}

double Get16bitAudioSample(Uint8 *bytebuffer, SDL_AudioFormat format)
{
	Uint16 val = 0x0;

	if (SDL_AUDIO_ISLITTLEENDIAN(format))
		val = (uint16_t)bytebuffer[0] | ((uint16_t)bytebuffer[1] << 8);
	else
		val = ((uint16_t)bytebuffer[0] << 8) | (uint16_t)bytebuffer[1];

	if (SDL_AUDIO_ISSIGNED(format))
		return ((int16_t)val) / 32768.0;

	return val / 65535.0;
}

void *visualizerOutput(void *arg)
{
	struct wrapper *wrap = (struct wrapper *)arg;
	double max[BARS];
	double multiplier;
	double freq_bin[BARS + 1];
	double re, im;
	float freq;
	double magnitude;

	// construct a range of frequencies based on NSAMPLES
	for (int i = 0; i < BARS; i++)
	{
		max[i] = 1.7E-308;
		freq_bin[i] = i * (SAMPLE_RATE / SAMPLE_SIZE) / 2 + i;
	}

	freq_bin[BARS] = SAMPLE_RATE / 2;

	for (int i = 0; i < NSAMPLES; i++)
	{
		// getting values from stream and applying hann windowing function
		multiplier = 0.5 * (1 - cos(2 * M_PI * i / NSAMPLES));

		wrap->audio->in[i][0] = Get16bitAudioSample(
									wrap->stream,
									wrap->audio->format) *
								multiplier;
		wrap->audio->in[i][1] = 0.0;

		wrap->stream += 2;
	}

	fftw_execute(wrap->audio->plan);

	// calculate magnitudes
	for (int j = 0; j < NSAMPLES / 2; j++)
	{
		re = wrap->audio->out[j][0];
		im = wrap->audio->out[j][1];

		magnitude = sqrt((re * re) + (im * im));

		freq = j * ((double)SAMPLE_RATE / NSAMPLES);

		for (int i = 0; i < BARS; i++)
		{
			if ((freq > freq_bin[i]) && (freq <= freq_bin[i + 1]))
				if (magnitude > max[i])
					max[i] = magnitude;
			if (max[i] >= 90)
				max[i] = 90;
		}
	}

	// Initialize myLEDs to 0
	float myLEDs[NUM_LEDs];
	for (int i = 0; i < NUM_LEDs; i++)
		myLEDs[i] = 0.0f;

	// Average multiple <SAMPLES_PER_LED> samples to get <NUM_LEDs> number of LEDs' values
	for (int i = 0; i < NUM_LEDs; i++)
	{
		for (int j = 0; j < SAMPLES_PER_LED; j++)
		{
			myLEDs[i] += max[(i * SAMPLES_PER_LED) + j];
		}
	}

	pthread_mutex_lock(&(wrap->audio->lock));

	// Assign normalized LED vales
	for (int i = 0; i < NUM_LEDs; i++)
		wrap->audio->leds[i] = (int)(myLEDs[i]);

	pthread_mutex_unlock(&(wrap->audio->lock));

	// Print frequency ranges
	system("clear");
	for (int i = 0; i < BARS; i++)
	{
		printf("%2d. [%5.0f - %5.0f Hz] :\n", i + 1, freq_bin[i], freq_bin[i + 1]);
	}

	printf("\n");

	// Draw bars on screen
	for (int i = 0; i < BARS; i++)
	{
		GOTO_XY(i + 1, 30);
		CLREOL;
		// printf("%f",max[i]);
		for (int j = 0; j < (int)max[i]; j++)
		{
			printf("*");
		}
	}

	GOTO_XY(BARS + 1, 0);
	fflush(stdout);

	sem_post(&(wrap->audio->play));
}
