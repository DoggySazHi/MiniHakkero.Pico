#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

void AudioTask(void *pvParameters);

class AudioTaskState {
public:
    static bool playing;
    static uint32_t playbackPosition;

    static void startPlayback() {
        playing = true;
        playbackPosition = 0;
    }

    static void stopPlayback() {
        playing = false;
    }
};

#endif // AUDIO_H