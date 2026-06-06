# Installing SDL2 (Simple DirectMedia Layer) Library on Ubuntu 16.04 LTS for Audio Playback

We intend to use ALSA(Advanced Linux Sound Architecture) as our Audio Backend of choice so we need to install it before we build SDL2.
We'll go ahead and also install other tools required to build SDL library later.
```
sudo apt install build-essential cmake git libasound2-dev libaudio-dev libx11-dev libxext-dev

```

Now we can clone the repository to get the source code for SDL2 and checkout the required version
```
git clone https://github.com/libsdl-org/SDL.git -b SDL2
cd SDL
git checkout release-2.0.4
```

We can now build the library according to [instructions](https://wiki.libsdl.org/SDL2/Installation)
```
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . --config Release
sudo make install
```

# Installing FFTW3 for visualization
```
sudo apt-get install libfftw3-dev
```
