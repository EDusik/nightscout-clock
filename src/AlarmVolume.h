#ifndef AlarmVolume_h
#define AlarmVolume_h

// An alarm's volume level, from 1 to 10 (maximum). The buzzer has no volume control: a shorter
// pulse in each period of the tone sounds quieter, and half the period is the loudest it can be.
constexpr int ALARM_VOLUME_MAX = 10;

// A missing or unknown level must never make an alarm quieter.
constexpr int alarmVolumeOrMax(int level) {
    return level >= 1 && level <= ALARM_VOLUME_MAX ? level : ALARM_VOLUME_MAX;
}

// The pulse length for a level, in 1/1024 of the period. Each level is about 3 dB louder than the one
// below. Loudness does not grow evenly with the pulse, so most levels are far below half the period.
constexpr unsigned short ALARM_VOLUME_DUTIES[ALARM_VOLUME_MAX] = {12, 18,  25,  37,  53,
                                                                  76, 111, 164, 250, 511};

constexpr unsigned short alarmVolumeDuty(int level) {
    return ALARM_VOLUME_DUTIES[alarmVolumeOrMax(level) - 1];
}

#endif
