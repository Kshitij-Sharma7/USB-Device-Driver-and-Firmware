#include "playback.h"

// find_device - Looks for a symbolic link of USB device at location 'DRIVER_PATH' and concatinates device address to *dir, if found.
int find_device(char *dir, const int size)
{
	DIR *dp;
	struct dirent *entry;
	struct stat statbuf;

	// init device_path buffer with DRIVER_PATH
	int num = snprintf(dir, size, "%s", DRIVER_PATH);
	if (num > size)
	{
		printf("find_device [DRIVER_PATH] path buffer overflow\n");
		return -1;
	}

	int found = 0;

	// Open Driver Directory
	if ((dp = opendir(dir)) == NULL)
	{
		printf("find_device [opendir(dir) failed] cannot open directory %s\n", dir);
		return -1;
	}
	else
	{
		printf("Driver directory %s\n", dir);
	}

	// Go through the contents of the Driver Directory
	while ((entry = readdir(dp)) != NULL)
	{

		char fpath[PATH_SIZE] = "";
		num = snprintf(fpath, PATH_SIZE, "%s/%s", dir, entry->d_name);
		if (num > PATH_SIZE)
		{
			printf("find_device [fpath] path buffer overflow\n");
			return -1;
		}

		lstat(fpath, &statbuf);

		// Found a directory, but ignore ., .. and module
		if (strcmp(".", entry->d_name) == 0 || strcmp("..", entry->d_name) == 0 || strcmp("module", entry->d_name) == 0)
			continue;

		// If it is a symbolic link that is not named module, we have our device
		if (S_ISLNK(statbuf.st_mode))
		{
			found = 1;
			num = snprintf(dir, size, "%s/", fpath);
			if (num > PATH_SIZE)
			{
				printf("find_device [device_path] path buffer overflow\n");
				return -1;
			}
			break;
		}
	}

	closedir(dp);

	// If after going through the driver, the device was not found
	if (found == 0)
	{
		printf("find_device [found == 0]: No Device found at %s\n", dir);
		return -1;
	}

	return 0;
}

int init_song_playback(struct PlaybackData *player)
{

	int rc;

	rc = sem_init(&(player->audio.play), 0, 0);
	if (rc != 0)
	{
		perror("init_song_playback [sem_init]:");
		return -1;
	}

	rc = pthread_mutex_init(&(player->audio.lock), NULL);
	if (rc != 0)
	{
		perror("init_song_playback [mutex_init]:");
		return -1;
	}

	// memory allocation for the arrays
	player->audio.in = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * NSAMPLES);
	player->audio.out = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * NSAMPLES);

	// planning the forward discrete fourier transformation in 1 dimension
	player->audio.plan = fftw_plan_dft_1d(NSAMPLES,
										  player->audio.in,
										  player->audio.out,
										  FFTW_FORWARD, FFTW_MEASURE);

	// Init Music Player (SDL)
	rc = SDL_Init(SDL_INIT_AUDIO);

	if (rc < 0)
	{

		printf("init_song_playback [SDL_Init] %s\n", SDL_GetError());

		int rc;
		rc = sem_destroy(&(player->audio.play));
		if (rc != 0)
		{
			perror("init_song_playback [sem_destroy]:");
		}

		rc = pthread_mutex_destroy(&(player->audio.lock));
		if (rc != 0)
		{
			perror("init_song_playback [mutex_destroy]:");
		}

		return -1;
	}

	return 0;
}

int setup_audio_file(struct PlaybackData *player, const char *music_file_name)
{

	// load WAV file
	if (SDL_LoadWAV(music_file_name, &(player->wav_spec), &(player->wav_buffer), &(player->wav_length)) == NULL)
	{
		printf("setup_audio_file [SDL_LoadWAV] %s\n", SDL_GetError());

		int rc;
		rc = sem_destroy(&(player->audio.play));
		if (rc != 0)
		{
			perror("setup_audio_file [sem_destroy]:");
		}

		rc = pthread_mutex_destroy(&(player->audio.lock));
		if (rc != 0)
		{
			perror("setup_audio_file [mutex_destroy]:");
		}

		SDL_Quit();

		return -1;
	}

	player->audio.position = player->wav_buffer;
	player->audio.length = player->wav_length;
	player->audio.format = player->wav_spec.format;
	player->audio.volume = SDL_MIX_MAXVOLUME;

	player->wav_spec.callback = myCallback;
	player->wav_spec.userdata = &(player->audio);

	return 0;
}

int play_audio_on_device(struct PlaybackData *player)
{

	player->device = SDL_OpenAudioDevice(NULL, 0, &(player->wav_spec), &(player->obtained), SDL_AUDIO_ALLOW_ANY_CHANGE);

	if (player->device == 0)
	{
		printf("play_audio_on_device [SDL_OpenAudioDevice]: %s\n", SDL_GetError());

		int rc;

		rc = sem_destroy(&(player->audio.play));
		if (rc != 0)
		{
			perror("play_audio_on_device [sem_destroy]:");
		}

		rc = pthread_mutex_destroy(&(player->audio.lock));
		if (rc != 0)
		{
			perror("play_audio_on_device [mutex_destroy]:");
		}

		SDL_FreeWAV(player->wav_buffer);
		SDL_Quit();
		return -1;
	}

	SDL_PauseAudioDevice(player->device, 0);

	return 0;
}

void cleanup(struct PlaybackData *player)
{
	// fttw cleanup
	fftw_destroy_plan(player->audio.plan);
	fftw_cleanup();
	fftw_free(player->audio.in);
	fftw_free(player->audio.out);

	// SDL cleanup
	SDL_CloseAudioDevice(player->device);
	SDL_FreeWAV(player->wav_buffer);
	SDL_Quit();

	int rc;

	rc = sem_destroy(&(player->audio.play));
	if (rc != 0)
	{
		perror("cleanup [sem_destroy]:");
	}

	rc = pthread_mutex_destroy(&(player->audio.lock));
	if (rc != 0)
	{
		perror("cleanup [mutex_destroy]:");
	}
}
