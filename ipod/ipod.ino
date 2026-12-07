#include "DFRobotDFPlayerMini.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// DFPlayer
HardwareSerial mySerial(2);
DFRobotDFPlayerMini player;

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Potentiometer
#define POT_PIN 34

// Buttons
#define PLAY_BUTTON 13
#define SELECT_BUTTON 14
#define UP_BUTTON 33
#define DOWN_BUTTON 32

// Playlist
String songNames[] = {
  "Self Aware",
  "Dracula",
  "Sweater Weather",
  "Baby Doll",
  "Love Me Not",
  "Loser",
  "Flower in a Hurricane",
  "Hymn for the weekend",
  "Shape of you",
  "Centuries",
  "Summer of '69",
  "Snowman",
  "Ainsi bas la vida Slowed",
  "Megalovania",
  "Hopes and Dreams",
  "Megalovania Hardtekk",
  "Aliquima",
  "Guerreiro",
  "Golden Brown x Love Story",
  "Heavenly Jumpstyle",
  "Lava Chicken",
  "Legends Never Die",
  "Pigstep",
  "Chaos Construct",
  "Playful Massacre",
  "Battle under broken sky",
  "Deadlock",
  "Knights Templar",
  "Crusader",
  "Rugada",
  "No Batidao",
  "Baila Lento"
  "Billie Jean",
  "Beat it",
  "End of a beggining",
  "Sunflower",
  "Dancin'",
  "I placed a bed",
  "Aether",
  "Sword & Shield",
  "Skybase",
  "Eenie Meenie mo miner"
};

const int songCount = sizeof(songNames) / sizeof(songNames[0]);

// Song tracking
int currentSong = 0;
int selectedSong = 0;
bool isPlaying = true;

// Volume
int currentVolume = 20;
int previousVolume = -1;

// Button structure
struct Button {
  int pin;
  bool lastReading;
  bool stableState;
  unsigned long lastChange;
};

Button playBtn   = {PLAY_BUTTON, HIGH, HIGH, 0};
Button selectBtn = {SELECT_BUTTON, HIGH, HIGH, 0};
Button upBtn     = {UP_BUTTON, HIGH, HIGH, 0};
Button downBtn   = {DOWN_BUTTON, HIGH, HIGH, 0};

const unsigned long debounceDelay = 50;

// Detect one press per button press
bool pressed(Button &button) {
  bool reading = digitalRead(button.pin);

  if (reading != button.lastReading) {
    button.lastChange = millis();
    button.lastReading = reading;
  }

  if (millis() - button.lastChange >= debounceDelay) {
    if (reading != button.stableState) {
      button.stableState = reading;

      if (button.stableState == LOW) {
        return true;
      }
    }
  }

  return false;
}

// OLED display
void updateDisplay() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("ESP32 MUSIC PLAYER");

  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print("Playing: ");
  display.println(songNames[currentSong]);

  display.setCursor(0, 32);
  display.println("SELECT SONG:");

  display.setCursor(0, 43);
  display.print("> ");
  display.println(songNames[selectedSong]);

  display.setCursor(0, 56);
  display.print(isPlaying ? "PLAYING" : "PAUSED");
  display.print(" Vol:");
  display.print(currentVolume);

  display.display();
}

void setup() {
  Serial.begin(115200);

  // Button setup
  pinMode(PLAY_BUTTON, INPUT_PULLUP);
  pinMode(SELECT_BUTTON, INPUT_PULLUP);
  pinMode(UP_BUTTON, INPUT_PULLUP);
  pinMode(DOWN_BUTTON, INPUT_PULLUP);

  // OLED setup
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not detected!");
    while (true) delay(1000);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 10);
  display.println("Starting...");
  display.display();

  // DFPlayer setup
  mySerial.begin(9600, SERIAL_8N1, 26, 27);

  if (!player.begin(mySerial)) {
    Serial.println("DFPlayer not detected!");
    while (true) delay(1000);
  }

  Serial.println("DFPlayer ready!");

  player.volume(20);
  player.playMp3Folder(1);

  updateDisplay();
}

void loop() {

  // AUTOMATIC NEXT SONG
  if (player.available()) {
    int type = player.readType();
    int value = player.read();

    if (type == DFPlayerPlayFinished) {

      currentSong++;

      // Return to first song after last song
      if (currentSong >= songCount) {
        currentSong = 0;
      }

      selectedSong = currentSong;

      player.playMp3Folder(currentSong + 1);

      isPlaying = true;

      Serial.print("Now playing: ");
      Serial.println(songNames[currentSong]);

      updateDisplay();
    }
  }

  // UP: browse previous song
  if (pressed(upBtn)) {
    selectedSong--;

    if (selectedSong < 0) {
      selectedSong = songCount - 1;
    }

    updateDisplay();
  }

  // DOWN: browse next song
  if (pressed(downBtn)) {
    selectedSong++;

    if (selectedSong >= songCount) {
      selectedSong = 0;
    }

    updateDisplay();
  }

  // SELECT: play highlighted song
  if (pressed(selectBtn)) {
    currentSong = selectedSong;

    player.playMp3Folder(currentSong + 1);
    isPlaying = true;

    updateDisplay();
  }

  // PLAY/PAUSE
  if (pressed(playBtn)) {
    if (isPlaying) {
      player.pause();
      isPlaying = false;
    } else {
      player.start();
      isPlaying = true;
    }

    updateDisplay();
  }

  // Potentiometer volume
  int potValue = analogRead(POT_PIN);
  int newVolume = map(potValue, 0, 4095, 0, 30);

  if (newVolume != previousVolume) {
    currentVolume = newVolume;
    player.volume(currentVolume);
    previousVolume = newVolume;

    updateDisplay();
  }

  delay(5);
}

