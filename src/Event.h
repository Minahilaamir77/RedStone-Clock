#ifndef EVENT_H
#define EVENT_H

#include <iostream>
#include <string>
using namespace std;

struct Event {
    int id;
    long long tick;
    long long duration;
    unsigned long long sequence;
    int type;
    int x, y, z;
};

inline Event createEmptyEvent() {
    return Event{-1, 0, 0, 0, 0, 0, 0, 0}; // returned when there is no event to process
}

inline string getEventType(int type) {
    string names[21] = {"unknown", // names of the 20 minecraft actions, position in the array is the type number
        "repeater pulse", "redstone torch toggle", "piston extend", "comparator update", "observer pulse",
        "dispenser fire", "dropper fire", "hopper transfer", "stone button press", "wooden button press",
        "water flow", "lava flow", "tnt fuse", "cook beef in furnace", "cook beef in smoker",
        "smelt iron in blast furnace", "brew potion", "eat food", "creeper fuse", "ender pearl cooldown"};

    if (type < 1 || type > 20) {
        return names[0];
    }

    return names[type];
}

inline long long getDuration(int type) {
    long long ticks[21] = {1, // fixed time of each action in game ticks (20 ticks = 1 second), same order as the names
        2, 2, 2, 2, 2,
        4, 4, 8, 20, 30,
        5, 30, 80, 200, 100,
        100, 400, 32, 30, 20};

    if (type < 1 || type > 20) {
        return ticks[0];
    }

    return ticks[type];
}

inline bool eventBefore(Event a, Event b) { // compares events using tick first and sequence if their ticks are equal
    if (a.tick != b.tick) {
        return a.tick < b.tick;
    }

    return a.sequence < b.sequence;
}

inline void displayEvent(Event event) {
    cout << "id: " << event.id
         << " | tick: " << event.tick
         << " | duration: " << event.duration
         << " | completion tick: " << event.tick + event.duration
         << " | sequence: " << event.sequence
         << " | type: " << getEventType(event.type)
         << " | position: (" << event.x
         << ", " << event.y
         << ", " << event.z << ")" << endl;
}

#endif
