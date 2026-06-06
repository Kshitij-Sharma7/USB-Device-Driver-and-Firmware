#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <fftw3.h>
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <getopt.h>
#include <pthread.h>
#include <semaphore.h>

#include <unistd.h> // for usleep
#include <dirent.h> // for directory operations
#include <string.h> // for string operations

// LEDs
#define NUM_LEDs 3
#define SAMPLES_PER_LED 6
#define LED_MAX 180.0f

// Frequency Spectrum
#define SCALING_FACTOR 130.0f
#define SAMPLE_SIZE 256
#define SAMPLE_RATE 44100
#define BARS 24
#define NSAMPLES 2048

// PI
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Macros
#define GOTO_XY(line, char) printf("\x1B[%d;%dH", line, char)
#define CLREOL printf("\x1B[K")

struct AudioData
{
	Uint8 *position;
	Uint32 length;
	SDL_AudioFormat format;
	fftw_plan plan;
	fftw_complex *in;
	fftw_complex *out;
	int volume;
	int leds[NUM_LEDs];
	sem_t play;
	pthread_mutex_t lock;
};

struct wrapper
{
	Uint8 *stream;
	struct AudioData *audio;
};

void myCallback(void *, Uint8 *, int);
double Get16bitAudioSample(Uint8 *, SDL_AudioFormat);
void *visualizerOutput(void *);
#endif
