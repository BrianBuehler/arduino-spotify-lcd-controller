# Arduino Spotify LCD Controller

A physical Spotify controller built with an Arduino Uno, 16x2 LCD, push buttons, a rotary encoder, and a Python bridge using Spotipy and PySerial.

The controller allows users to play/pause music, skip tracks, go back, mute/unmute, adjust volume, and view the current song and artist on an LCD display. It combines embedded hardware input, serial communication, and Spotify Web API control into one desktop music controller.

## Features

* Play/pause Spotify playback
* Skip to the next track
* Return to the previous track
* Adjust volume using a rotary encoder
* Mute/unmute using the rotary encoder button
* Display the current song and artist on a 16x2 LCD
* Temporarily display volume percentage while adjusting volume
* Send commands from Arduino to Python over USB serial
* Send song, artist, and volume display data from Python back to Arduino
* Includes button debouncing and rotary encoder cooldown logic

## Project Motivation

Spotify controls are usually tied to a phone, keyboard, or on-screen app, which can be inconvenient when multitasking or working on a computer. This project solves that problem by creating a dedicated physical controller for Spotify playback.

Using an Arduino, push buttons, a rotary encoder, an LCD, and a Python connection to the Spotify Web API, the device allows users to control playback, adjust volume, mute/unmute, and view the current song and artist without switching windows or using a phone.

For the gamers out there, you can use this device to mute your songs during lock-in moments. So if you're the last one standing on your team, you can just hit mute by pressing on the rotary encoder module, instead of switching tabs completely or having to do hand gymnastics to press fn + mute. I personally designed this to be good for Valorant, where having an easy mute button is super important.

## Hardware Used

* Arduino Uno
* 16x2 LCD
* 3 normally open push buttons
* Rotary encoder module with push button
* Breadboard
* Jumper wires
* USB cable
* Potentiometer for LCD contrast, if using a standard parallel LCD setup

## Software Used

* Arduino IDE
* Python
* Spotipy
* PySerial
* Spotify Web API
* Visual Studio Code, optional

## Repository Structure

```text
arduino-spotify-lcd-controller/
│
├── README.md
├── requirements.txt
├── .gitignore
├── LICENSE
│
├── arduino/
│   └── spotify_lcd_controller/
│       └── spotify_lcd_controller.ino
│
├── python/
│   ├── spotify_bridge.py
│   └── config_example.py
│
├── wiring/
│   ├── wiring_diagram.png
│   └── wiring_notes.md
│
└── images/
    ├── final_build.jpg
    ├── lcd_display.jpg
    └── breadboard_setup.jpg
```

## Wiring

| Component         | Arduino Pin |
| ----------------- | ----------- |
| Previous button   | D2          |
| Play/Pause button | D3          |
| Next button       | D4          |
| LCD RS            | D7          |
| LCD E             | D8          |
| LCD D4            | D9          |
| LCD D5            | D10         |
| LCD D6            | D11         |
| LCD D7            | D12         |
| Rotary CLK        | A0          |
| Rotary DT         | A1          |
| Rotary SW         | A2          |
| Rotary VCC        | 5V          |
| Rotary GND        | GND         |

The push buttons and rotary encoder switch use Arduino’s internal pull-up resistors with `INPUT_PULLUP`. This means each button connects between its Arduino input pin and GND.

With this setup:

```text
Not pressed = HIGH
Pressed     = LOW
```

## Spotify Developer App Setup

This project uses the Spotify Web API through Spotipy. To control playback from Python, you need to create your own Spotify Developer app.

### 1. Create a Spotify Developer app

1. Go to the Spotify Developer Dashboard.
2. Log in with your Spotify account.
3. Create a new app.
4. Give it a name such as:

```text
Arduino Spotify LCD Controller
```

5. Add a short description, such as:

```text
A local Python app that controls Spotify playback using an Arduino hardware controller.
```

### 2. Add the redirect URI

In the app settings, add this redirect URI:

```text
http://127.0.0.1:8000/callback
```

The redirect URI in the Spotify Developer Dashboard must exactly match the redirect URI used in the Python code. Spotify’s authorization flow requires the registered redirect URI and the code redirect URI to match exactly, including spelling, slashes, and capitalization. Spotipy’s authorization flow also requires a redirect URI to be added in the Spotify app settings.

### 3. Copy your credentials

From the Spotify app page, copy:

```text
Client ID
Client Secret
```

Do not upload your real Client Secret to GitHub.

## Python Setup

### 1. Install Python dependencies

Install the required Python libraries using:

```bash
pip install -r requirements.txt
```

The `requirements.txt` file should contain:

```text
spotipy
pyserial
```

`spotipy` is the Python library used to communicate with the Spotify Web API. `pyserial` is used to communicate with the Arduino over USB serial.

## Configuration File Setup

This project uses a private `config.py` file so API keys are not stored directly in the main Python script.

### 1. Create `config.py`

Inside the `python/` folder, copy:

```text
config_example.py
```

Rename the copy to:

```text
config.py
```

### 2. Fill in your credentials

Your private `config.py` should look like this:

```python
CLIENT_ID = "your_spotify_client_id_here"
CLIENT_SECRET = "your_spotify_client_secret_here"
REDIRECT_URI = "http://127.0.0.1:8000/callback"

SERIAL_PORT = "COM4"
BAUD_RATE = 9600
```

On Windows, the Arduino serial port may be something like `COM3`, `COM4`, or `COM5`. You can check the correct port in the Arduino IDE under:

```text
Tools → Port
```

### 3. Keep `config.py` private

The real `config.py` file should not be uploaded to GitHub. The repo should only include:

```text
config_example.py
```

Your `.gitignore` should include:

```gitignore
python/config.py
.spotify_cache
python/.spotify_cache
**/.spotify_cache
```

## Spotify Cache File

Spotipy creates a local cache file, usually named:

```text
.spotify_cache
```

This file stores authentication token information so you do not have to log in every time the script runs.

Do not upload `.spotify_cache` to GitHub.

If you change your Spotify Client ID, Client Secret, or redirect URI, you may need to delete `.spotify_cache` and re-authenticate.

## Running the Project

### 1. Upload the Arduino code

Open this file in the Arduino IDE:

```text
arduino/spotify_lcd_controller/spotify_lcd_controller.ino
```

Select the correct board and port:

```text
Tools → Board → Arduino Uno
Tools → Port → your Arduino port
```

Then upload the code to the Arduino.

### 2. Start Spotify

Open Spotify on your computer and start playing a song manually once. This helps make sure Spotify has an active playback device for the API to control.

### 3. Run the Python bridge

From the project folder, run:

```bash
python python/spotify_bridge.py
```

The first time you run the script, a browser window should open and ask you to approve Spotify access. After approving, the Python script will connect to the Arduino and begin listening for button and rotary encoder commands.

## How It Works

The Arduino handles physical input and LCD output. The Python script handles Spotify control.

### Arduino to Python commands

The Arduino sends commands over USB serial:

| Command       | Action                         |
| ------------- | ------------------------------ |
| `PREVIOUS`    | Go to previous track           |
| `PLAYPAUSE`   | Play or pause current playback |
| `NEXT`        | Skip to next track             |
| `VOLUME_UP`   | Increase Spotify volume        |
| `VOLUME_DOWN` | Decrease Spotify volume        |
| `MUTEUNMUTE`  | Toggle mute/unmute             |

### Python to Arduino display messages

Python sends display messages back to the Arduino:

| Message format | Purpose    |                                                            |                                                  |
| -------------- | ---------- | ---------------------------------------------------------- | ------------------------------------------------ |
| `SONG          | song title | artist name`                                               | Updates the LCD with the current song and artist |
| `VOLUME        | number`    | Temporarily displays the current Spotify volume percentage |                                                  |

Using labeled messages like `SONG|...` and `VOLUME|...` prevents the Arduino from confusing song titles, artist names, and volume values.

## LCD Behavior

The LCD normally displays:

```text
Song Title
Artist Name
```

When the rotary encoder changes volume, the LCD temporarily displays:

```text
Volume:
75%
```

After a short delay, the Arduino automatically returns to the saved song and artist display using `millis()` instead of `delay()`. This allows the controller to keep responding to button and encoder inputs while the temporary volume screen is showing.

## Debouncing and Rotary Encoder Cooldown

Mechanical buttons can accidentally trigger multiple times from one press because of electrical bouncing. To prevent this, the Arduino code uses debounce timing with `millis()`.

The rotary encoder also has a cooldown so it does not send too many volume commands too quickly. This helps prevent serial command backlog and reduces the number of Spotify API requests.

## Preventing Spotify Rate Limits

The Python script should not call Spotify’s `current_playback()` function too quickly. Calling the Spotify API too many times in a short period can cause rate/request limit errors.

To avoid this, the script checks the current song only every few seconds instead of every loop. Button and encoder inputs are still checked frequently, but Spotify display updates are slowed down to avoid unnecessary API requests.

## Common Issues

### `invalid_client`

This usually means the Spotify Client ID or Client Secret is wrong, outdated, or does not match the cached login token.

Fixes:

1. Check that `CLIENT_ID` and `CLIENT_SECRET` are correct in `config.py`.
2. Make sure the redirect URI matches exactly.
3. Delete `.spotify_cache`.
4. Run the script again and log in through the browser.

### `No active Spotify device`

This usually means Spotify is not currently open or playing on a controllable device.

Fixes:

1. Open Spotify on your computer.
2. Play a song manually once.
3. Run the Python script again.

### LCD does not show song/artist

Check that Python is sending this format:

```text
SONG|song title|artist name
```

The Arduino code expects the message to start with `SONG|`.

### Volume changes are delayed

This can happen if the Arduino sends volume commands faster than Python can process them.

Fixes:

1. Use rotary encoder cooldown in Arduino.
2. Combine repeated volume commands in Python before calling the Spotify API.
3. Avoid unnecessary `time.sleep()` delays after commands.

## Challenges and Fixes

During development, several issues had to be solved:

* Button bouncing caused repeated inputs, so debounce logic was added.
* The rotary encoder sent too many commands at once, so a cooldown system was added.
* Python could fall behind when many serial commands were sent quickly, so repeated volume commands were combined before calling the Spotify API.
* Spotify API rate limits were avoided by reducing how often the script checks the current song.
* LCD display state was managed using `millis()` instead of `delay()` so the screen could show volume temporarily without freezing the controls.
* Spotify credentials were moved into a private `config.py` file to avoid exposing API keys on GitHub.

## Future Improvements

* Add a custom 3D-printed enclosure
* Create a soldered or PCB version instead of a breadboard prototype
* Add playlist selection controls
* Add a larger display for more detailed track information
* Add better cable management
* Add status icons for play, pause, mute, and volume

## License

This project is licensed under the MIT License.
