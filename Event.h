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
    return "Minecraft event type " + to_string(type);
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
