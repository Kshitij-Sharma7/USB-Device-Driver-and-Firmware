#include "visualizer.h"
#include <termios.h> // kbhit()

#include <fcntl.h> // kbhit()
#include <sys/stat.h>
#include <errno.h>

// USB
#define DRIVER_PATH "/sys/bus/usb/drivers/teensy/" // TODO 1 - Change driver path if not correct

// String/Array Sizes
#define MUSIC_FILENAME_SIZE 100
#define CURRENT_DIRECTORYNAME_SIZE 200
#define DATA_BUFFER_SIZE 20
#define PATH_SIZE 100

struct PlaybackData
{
	SDL_AudioSpec wav_spec;
	SDL_AudioSpec obtained;
	SDL_AudioDeviceID device;
	SDL_Window *win;
	SDL_Event event;
	Uint8 *wav_buffer;
	Uint32 wav_length;
	struct AudioData audio;
};

int find_device(char *dir, const int size);
int init_song_playback(struct PlaybackData *p);
int setup_audio_file(struct PlaybackData *p, const char *m);
int play_audio_on_device(struct PlaybackData *p);
void cleanup(struct PlaybackData *p);
