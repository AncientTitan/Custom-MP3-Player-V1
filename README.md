# Custom MP3 Player V1

A custom-built, portable MP3 player powered by an ESP32 and a DFPlayer Mini. This repository contains the source code, photos, videos, documentation and other project files related to the development of my DIY music player.

## Project Overview

The goal of this project is to build a compact, offline music player with physical controls, a display, speaker output and wired headphone connectivity.

The ESP32 acts as the main controller, while the DFPlayer Mini handles MP3 decoding and playback.

## Components Used

| Component | Purpose |
|---|---|
| DOIT ESP32 DevKit V1 | Main microcontroller |
| DFPlayer Mini (MP3-TF-16P) | MP3 decoding and playback |
| 4Ω 3W Speaker | Audio output |
| TRRS Audio Jack Breakout Board | Wired headphone connection |
| 0.96-inch OLED Display | User interface |
| Potentiometer | Volume control |
| 4 Pushbuttons | Playback and navigation controls |
| Perfboard | Permanent circuit assembly |
| 3D-Printed Case | Final enclosure |

## How It Works

### 1. ESP32 — Main Controller

The ESP32 acts as the brain of the project. It:
- Communicates with the DFPlayer Mini through serial communication (TX and RX).
- Reads the potentiometer to determine the desired volume.
- Detects button inputs and manages playback controls.
- Sends information to the OLED display.

### 2. DFPlayer Mini — Audio Playback

The DFPlayer Mini is responsible for playing the music files.

- Contains a built-in MP3 decoder and microSD card slot.
- Communicates with the ESP32 through serial communication.
- Drives the speaker through its SPK1 and SPK2 outputs.
- Provides DAC_L, DAC_R and GND connections for audio output to the TRRS breakout board.

The music files are stored on a microSD card. The player uses numbered filenames such as `0001.mp3`, `0002.mp3` and so on.

A song-to-filename mapping list is used to associate the numbered files with their actual song titles, allowing the OLED to display the selected song name.

### 3. OLED Display — User Interface

The 0.96-inch OLED displays:
- Current song title.
- Selected song.
- Playback status.
- Current volume level.

### 4. Potentiometer — Volume Control

The potentiometer acts as a physical volume knob. The ESP32 reads its analog value and translates it into a volume command for the DFPlayer Mini.

### 5. Pushbuttons — Navigation and Playback

The player uses four buttons:

| Button | Function |
|---|---|
| Play/Pause | Starts or pauses playback; pressing again resumes it |
| Select | Selects the highlighted song |
| Up | Moves upwards through the song list |
| Down | Moves downwards through the song list |

The player also automatically moves to the next song when the current track finishes.

## System Architecture

The main components communicate as follows:

```text
              ┌─────────────────┐
              │      ESP32      │
              │ Main Controller│
              └────────┬────────┘
                       │
          ┌────────────┼────────────┐
          │            │            │
          ▼            ▼            ▼
        OLED      Potentiometer   Buttons
       Display     Volume Input   Controls
                       │
                       ▼
              ┌─────────────────┐
              │  DFPlayer Mini  │
              │   MP3 Decoder   │
              └────────┬────────┘
                       │
                ┌──────┴──────┐
                ▼             ▼
             Speaker      TRRS Jack
                          Breakout
```

## Challenges Faced

### 1. Speaker Crackling at High Volume

**Problem:** The speaker produced crackling and distortion at higher volume levels.

**Solutions tried:**
- Reduced the speaker wire length.
- Added a 470µF capacitor across the DFPlayer Mini's VCC and GND connections.

### 2. Unresponsive Buttons and Potentiometer

**Problem:** Button inputs sometimes took too long to register, and the controls did not always respond consistently.

**Solution:**
- Replaced blocking `delay()` calls with non-blocking `millis()` timing.
- Improved button handling using an object-oriented programming (OOP) approach.

## Repository Contents

This repository is intended to contain:

- Arduino source code.
- Circuit diagrams and wiring references.
- Photos of the hardware and assembly.
- Videos demonstrating the player.
- Project documentation and development notes.
- Case CAD file

## Project Status

**Version:** V1

The project uses an ESP32 and DFPlayer Mini architecture, with an OLED interface and physical controls. Hardware testing and assembly are part of the development process.

---

*Built as a DIY electronics and embedded-systems project.*
