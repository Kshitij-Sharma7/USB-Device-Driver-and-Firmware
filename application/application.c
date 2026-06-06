#include "playback.h"
#include <fcntl.h>

// concatinate file name to the device path
int nConcat(char *dest, int size, char *device_path, char *file_name)
{
	dest[0] = '\0';
	int num = snprintf(dest, size, "%s%s", device_path, file_name);

	if (num > size)
	{
		printf("ERROR [%s] path buffer overflow\n", file_name);
		return -1;
	}

	return 0;
}

int main(int argc, char *argv[])
{
	char device_path[PATH_SIZE] = "/sys/bus/usb/drivers/teensy";						// Holds path for Teensy device
	char path_buffer[PATH_SIZE] = "/sys/bus/usb/drivers/teensy/1-9:1.0";						// Holds paths for button and LEDs
	char music_file_name[MUSIC_FILENAME_SIZE] = "/home/rtslab1/Documents/group03/devices/application";					// Holds the name of the music file
	int fd_red, fd_green, fd_yellow, fd_button, fd_pot;				// To open different files

	int button_val, pot_val;							// Store read values at every iteration
	int leds[NUM_LEDs];
	int error;

	struct PlaybackData p;
	struct PlaybackData *player = &p;

	// Get song to play from the command line arguments

	if(argc !=2) 
	{
		printf("ERROR[%d] Incorrect number of command line arguments\n",argc);
		printf("\n----Following Are The Command Line Arguments Passed----\n");
        	for (int i = 0; i < argc; i++)
            		printf("\nargv[%d]: %s", i, argv[i]);
		printf("\n\n----Usage-----------------------------------------------\n");
		printf("./application.x \"<Music File Name.wav>\"\n");
		printf("\n\n--------------------------------------------------------\n");

		exit(1);
	}
	else
	{
		strncpy(music_file_name, argv[1], MUSIC_FILENAME_SIZE);
	}

	// Finds the first device at DRIVER_PATH and copies the path in device_path buffer
	error = find_device(device_path, PATH_SIZE);
	if (error != 0)
	{
		printf("Terminating...\n");
		return -1;
	}

	// setup audio player
	error = init_song_playback(player);
	if (error != 0)
	{
		printf("Terminating...\n");
		return -1;
	}

	error = setup_audio_file(player, music_file_name);
	if (error != 0)
	{
		printf("Terminating...\n");
		return -1;
	}

	error = play_audio_on_device(player);
	if (error != 0)
	{
		printf("Terminating...\n");
		return -1;
	}

/**********************************************************************************************
					TODO 2 Begin
	- Concatinate red LED's file name to 'device_path' and open red LED's file in fd_red.
	  Note: Please don't modify 'device_path', since it would be used later in code.
		You can use nConcat() function defined above
	- Open similarly files of green and yellow LEDs and in 'fd_green' and 'fd_yellow' respectively.
	- Then, open files of button and potentiometer in 'fd_button' and 'fd_pot' respectively.
***********************************************************************************************/
	// --- RED LED ---
    // Create the full path: "/sys/bus/usb/drivers/teensy/.../red"
    nConcat(path_buffer, PATH_SIZE, device_path, "red");
    // Open the file for Writing Only (O_WRONLY) because we are sending data TO the LED
    fd_red = open(path_buffer, O_WRONLY);
    if (fd_red < 0) {
        perror("Error opening red LED file");
        return -1;
    }

    // --- GREEN LED ---
    nConcat(path_buffer, PATH_SIZE, device_path, "green");
    fd_green = open(path_buffer, O_WRONLY);
    if (fd_green < 0) {
        perror("Error opening green LED file");
        return -1;
    }

    // --- YELLOW LED ---
    nConcat(path_buffer, PATH_SIZE, device_path, "yellow");
    fd_yellow = open(path_buffer, O_WRONLY);
    if (fd_yellow < 0) {
        perror("Error opening yellow LED file");
        return -1;
    }

    // --- BUTTON ---
    nConcat(path_buffer, PATH_SIZE, device_path, "button");
    // Open the file for Reading Only (O_RDONLY) because we are getting data FROM the button
    fd_button = open(path_buffer, O_RDONLY);
    if (fd_button < 0) {
        perror("Error opening button file");
        return -1;
    }

    // --- POTENTIOMETER ---
    nConcat(path_buffer, PATH_SIZE, device_path, "pot");
    fd_pot = open(path_buffer, O_RDONLY);
    if (fd_pot < 0) {
        perror("Error opening potentiometer file");
        return -1;
    }
/**********************************************************************************************
					TODO 2 End
***********************************************************************************************/
	
	//Playback loop	
	while (!SDL_QuitRequested()) 
	{
		
/**********************************************************************************************
					TODO 3 Begin
	- Read from the potentiometer and store the value in 'pot_val'.
	- Use pread(), to read from the beginning each time.
	- Alternatively, you can use lseek() before read to start from the begining.
***********************************************************************************************/
	char pot_buf[16] = {0}; // Buffer to hold the incoming text
    
    // pread reads from a specific offset (0 = beginning of file) without moving the file pointer
    if (pread(fd_pot, pot_buf, sizeof(pot_buf) - 1, 0) > 0) {
        pot_val = atoi(pot_buf); // Convert the string to an integer
    } else {
        pot_val = 0; // Fallback in case of a read error
    }
/**********************************************************************************************
					TODO 3 End
***********************************************************************************************/

		// Volume Control

		player->audio.volume = (int)((pot_val / 255.0) * SDL_MIX_MAXVOLUME);

		// Send led values as intensity to Teensy device

		pthread_mutex_lock(&(player->audio.lock));
		// Assign normalized LED vales
		for (int i = 0; i < NUM_LEDs; i++)
			leds[i] = player->audio.leds[i];

		pthread_mutex_unlock(&(player->audio.lock));
		
/**********************************************************************************************
					TODO 4 Begin
	- Write one element of 'leds[]' to red LED.
***********************************************************************************************/	
	char red_buf[16];
    // Convert integer to string
    snprintf(red_buf, sizeof(red_buf), "%d", leds[0]); 
    // Write string to the file at offset 0
    pwrite(fd_red, red_buf, strlen(red_buf), 0);
/**********************************************************************************************
					TODO 4 End
***********************************************************************************************/



/**********************************************************************************************
					TODO 5 Begin
	- Write one element of 'leds[]' to yellow LED.
***********************************************************************************************/
	char yellow_buf[16];
    snprintf(yellow_buf, sizeof(yellow_buf), "%d", leds[1]);
    pwrite(fd_yellow, yellow_buf, strlen(yellow_buf), 0);
/**********************************************************************************************
					TODO 5 End
***********************************************************************************************/



/**********************************************************************************************
					TODO 6 Begin
	- Write one element of 'leds[]' to green LED.
***********************************************************************************************/
	char green_buf[16];
    snprintf(green_buf, sizeof(green_buf), "%d", leds[2]);
    pwrite(fd_green, green_buf, strlen(green_buf), 0);
/**********************************************************************************************
					TODO 6 End
***********************************************************************************************/


		// Keep audio paused if button is pressed		
		do
		{
/**********************************************************************************************
					TODO 7 Begin
	- Read from the button and store the value in 'button_val'.
	- Use pread(), to read from the beginning each time.
	- Alternatively, you can use lseek() before read to start from the begining.
***********************************************************************************************/
	char btn_buf[16] = {0};
    
    if (pread(fd_button, btn_buf, sizeof(btn_buf) - 1, 0) > 0) {
        button_val = atoi(btn_buf);
    } else {
        button_val = 0; // Assume not pressed on error
    }
/**********************************************************************************************
					TODO 7 End
***********************************************************************************************/
			SDL_PauseAudioDevice(player->device, 1);

		} while (button_val == 0);
		SDL_PauseAudioDevice(player->device, 0);

		SDL_Delay(10);
	}

/**********************************************************************************************
					TODO 8 Begin
		- Close the leds, button and potentiometer files.
***********************************************************************************************/
	close(fd_red);
    close(fd_yellow);
    close(fd_green);
    close(fd_button);
    close(fd_pot);
/**********************************************************************************************
					TODO 8 End
***********************************************************************************************/

	// cleanup audio player
	cleanup(player);

	return 0;
}

