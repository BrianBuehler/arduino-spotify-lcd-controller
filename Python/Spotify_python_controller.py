import serial
import spotipy
import time
from spotipy.oauth2 import SpotifyOAuth
from config import CLIENT_ID, CLIENT_SECRET, REDIRECT_URI, SERIAL_PORT, BAUD_RATE
"""
Spotify Serial Controller

Reads serial commands from Arduino and controls Spotify playback
using the Spotify Web API.
"""

# Arduino Connection

from config import CLIENT_ID, CLIENT_SECRET, REDIRECT_URI, SERIAL_PORT, BAUD_RATE

arduino = serial.Serial(SERIAL_PORT, BAUD_RATE)
time.sleep(2)   # Give Arduino time to reset


# Spotify Authentication
sp = spotipy.Spotify(auth_manager=SpotifyOAuth(
    client_id=CLIENT_ID,
    client_secret=CLIENT_SECRET,
    redirect_uri=REDIRECT_URI,
    scope="user-modify-playback-state user-read-playback-state",
    open_browser=True,
    cache_path=".spotify_cache"
))

print("Listening for Arduino Commands...")

last_song = ""
last_artist = ""
muted = False
last_volume = 50

last_display_check = 0
display_check_delay = 2

while True:
    
    
    # Reads button commands from Arduino and uses spotipy to execute commands
    
    try:
        commands = []
        if arduino.in_waiting > 0:
            

            while arduino.in_waiting > 0:
                cmd = arduino.readline().decode().strip()
                if cmd:
                    commands.append(cmd)
            print("commands waiting:", commands)

            volume_change = 0
            last_action_command = None

            for cmd in commands: #combine repeated commands
                if cmd == "VOLUME_UP":
                    volume_change +=5
                elif cmd == "VOLUME_DOWN":
                    volume_change -=5
                else:
                    last_action_command = cmd
                

            
            print("Last action command:", last_action_command)

            if last_action_command == "NEXT":
                sp.next_track()
                
                print("Next Track")

            elif last_action_command == "PREVIOUS":
                sp.previous_track()
                
                print("Previous Track")

            elif last_action_command == "PLAYPAUSE":
                playback = sp.current_playback()

                if playback and playback["is_playing"]:
                    sp.pause_playback()
                    print("Paused")
                else:
                    sp.start_playback()
                    print("Playing")
            elif last_action_command == "MUTEUNMUTE":
                playback = sp.current_playback()

                if not muted:
                    #saves current spotify volume before muting
                    if playback and playback.get("device"):
                        last_volume = playback["device"]["volume_percent"]
                    
                    sp.volume(0)
                    muted = True
                    print("Muted Spotify")

                    arduino.write(("VOLUME|0\n").encode())

                else:
                    sp.volume(last_volume)
                    muted = False
                    print("Unmuted Spotify to", last_volume)
                    arduino.write((f"VOLUME|{last_volume}\n").encode())
            
            if volume_change != 0:
                playback = sp.current_playback()

                if playback and playback.get("device"):
                    current_volume = playback["device"]["volume_percent"]
                    new_volume = max(0, min(100, current_volume + volume_change))

                    sp.volume(new_volume)
                    print(f"Volume: {current_volume}% -> {new_volume}%")
                    arduino.write((f"VOLUME|{new_volume}\n").encode())

                else:
                    print("No active Spotify device")

    except Exception as e:
        print("Button Error:", e)

    
    # Uses arduino.write to send two lines: the first with the song name, the second with the artist name. 
    # Used to update LCD.
    
    try:
        if time.time() - last_display_check > display_check_delay:
            last_display_check = time.time()

            playback = sp.current_playback()

            if playback and playback["item"]:
                song = playback["item"]["name"]
                artist = playback["item"]["artists"][0]["name"]

                if song != last_song or artist != last_artist:
                    print(f"Now Playing: {song} - {artist}")

                    arduino.write((f"SONG|{song}|{artist}\n").encode())

                    last_song = song
                    last_artist = artist

    except Exception as e:
        print("Display Error:", e)
        display_check_delay = 30

    # Keep the loop from running too fast
    time.sleep(0.05)
    