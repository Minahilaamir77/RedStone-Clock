
#pragma once

enum class EventType {
    CropGrowth,
    FurnaceComplete,
    WeatherChange
};

struct Event {
    int id;
    long long tick;
    unsigned long long sequence;
    EventType type;
};
