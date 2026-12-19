
#pragma once

enum class EventType {
    CropGrowth,
    FurnaceComplete,
    WeatherChange
};

struct Event {
    int id;
    long long tick;       // Start tick
    long long duration;   // How long the event takes
    unsigned long long sequence;
    EventType type;
};
