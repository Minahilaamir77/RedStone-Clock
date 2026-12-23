#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <string>
#include <limits>
#include <unordered_set>
#if defined(_WIN32)
#include <windows.h>
#include <psapi.h>
#elif defined(__linux__)
#include <unistd.h>
#endif
#include "Event.h"
#include "Unsorted-Linkedlist.cpp"
#include "SortedList.cpp"
#include "AVLTree.cpp"
#include "ResultStack.cpp"
using namespace std;

const string datafile = "data/redstone_events.csv";

vector<Event> events; // master copy of the schedule, always in time order, used for the timeline
UnsortedList unsorted;
SortedList sorted;
AVLTree avl;
ResultStack results;

string structurenames[4] = {"", "unsorted list", "sorted list", "avl tree"};
string activitynames[6] = {"", "schedule event", "find next", "process next", "cancel event", "reschedule event"};
string bigo[4][6] = { // average case, rows are structures and columns are activities
    {"", "", "", "", "", ""},
    {"", "O(1)", "O(n)", "O(n)", "O(n)", "O(n)"},
    {"", "O(n)", "O(1)", "O(1)", "O(n)", "O(n)"},
    {"", "O(log n)", "O(log n)", "O(log n)", "O(n)", "O(n)"}
};

long long readnumber(string message) {
    string line;
    long long number;
    cout << message;

    while (true) {
        if (!getline(cin, line)) exit(0);
        stringstream input(line);
        string extra;

        if ((input >> number) && !(input >> extra)) {
            return number;
        }

        cout << "please enter one valid whole number: ";
    }
}

long long readtick(string message) {
    long long tick = readnumber(message);

    while (tick < 0) {
        cout << "tick cannot be negative. please enter again: ";
        tick = readnumber("");
    }

    return tick;
}

// steady_clock is monotonic, so system clock adjustments do not distort timings.
double timenow() {
    return chrono::duration<double, micro>(chrono::steady_clock::now().time_since_epoch()).count(); // current time in microseconds
}

// Reads the operating system high-water mark for this process in bytes.
size_t memorynow() {
#if defined(_WIN32)
    PROCESS_MEMORY_COUNTERS counters;
    if (GetProcessMemoryInfo(GetCurrentProcess(), &counters, sizeof(counters))) {
        return (size_t)counters.PeakWorkingSetSize;
    }
#elif defined(__linux__)
    ifstream file("/proc/self/status");
    string label;
    while (file >> label) {
        if (label == "VmHWM:") {
            size_t kilobytes;
            string unit;
            if (file >> kilobytes >> unit) return kilobytes * 1024;
            break;
        }
        string rest;
        getline(file, rest);
    }
#endif
    return 0; // memory measurement is unavailable on this platform
}

bool parseCsvNumber(const string& value, long long& number) {
    stringstream input(value);
    string extra;
    return (input >> number) && !(input >> extra);
}

vector<Event> readfile(int amount) {
    vector<Event> data;
    ifstream file(datafile.c_str());

    if (!file.is_open()) {
        cout << "could not open " << datafile << ". Check that the data folder is beside run.bat.\n";
        return data;
    }

    string line;
    getline(file, line); // skipping the heading row
    unordered_set<int> usedids;
    unordered_set<unsigned long long> usedsequences;
    int skipped = 0;

    while ((int)data.size() < amount && getline(file, line)) {
        string fields[9];
        stringstream row(line);
        bool complete = true;

        for (int i = 0; i < 9; i++) {
            if (!getline(row, fields[i], ',')) {
                complete = false;
                break;
            }
        }

        string extra;
        long long values[8];
        if (!complete || getline(row, extra)) {
            skipped++;
            continue;
        }

        bool valid = true;
        for (int i = 0; i < 8; i++) {
            if (!parseCsvNumber(fields[i], values[i])) valid = false;
        }

        if (!valid || values[0] < 1 || values[0] > numeric_limits<int>::max() ||
            values[1] < 0 || values[3] < 1 ||
            values[4] < 1 || values[4] > 20 ||
            values[5] < numeric_limits<int>::min() || values[5] > numeric_limits<int>::max() ||
            values[6] < numeric_limits<int>::min() || values[6] > numeric_limits<int>::max() ||
            values[7] < numeric_limits<int>::min() || values[7] > numeric_limits<int>::max()) {
            skipped++;
            continue;
        }

        if (values[1] > numeric_limits<long long>::max() - getDuration((int)values[4])) {
            skipped++;
            continue;
        }

        int id = (int)values[0];
        unsigned long long sequence = (unsigned long long)values[3];
        if (usedids.count(id) || usedsequences.count(sequence)) {
            skipped++;
            continue;
        }

        Event e = {id, values[1], getDuration((int)values[4]), sequence, (int)values[4],
                   (int)values[5], (int)values[6], (int)values[7]};
        data.push_back(e);
        usedids.insert(id);
        usedsequences.insert(sequence);
    }

    if (skipped > 0) cout << "Skipped " << skipped << " invalid or duplicate CSV rows.\n";
    return data;
}

vector<Event> generate(int amount) {
    vector<Event> data;
    long long tick = 0;

    for (int i = 0; i < amount; i++) { // random events with increasing ticks
        tick += rand() % 9 + 1;
        int type = rand() % 20 + 1;
        Event e = {i + 1, tick, getDuration(type), (unsigned long long)(i + 1), type,
                   rand() % 1000, rand() % 256, rand() % 1000};
        data.push_back(e);
    }

    return data;
}

// Each structure receives the same events; setup time is kept outside the timed operations.
void fillstructures(const vector<Event>& data, UnsortedList& u, SortedList& s, AVLTree& a) {
    u.clear();
    s.clear();
    a.clear();

    for (int i = 0; i < (int)data.size(); i++) { // data is already in time order so the sorted list can attach at the end
        u.insertFast(data[i]);
        s.insertFast(data[i]);
        a.insertFast(data[i]);
    }
}

int findindex(int id) {
    for (int i = 0; i < (int)events.size(); i++) {
        if (events[i].id == id) return i;
    }

    return -1;
}

double runactivity(int structure, int activity, int id, long long tick, Event newevent, Event& result) {
    double start = timenow(); // only the structure operation is between start and end

    if (structure == 1) {
        if (activity == 1) unsorted.insertFast(newevent);
        if (activity == 2) result = unsorted.findNext();
        if (activity == 3) result = unsorted.processNext();
        if (activity == 4) unsorted.cancel(id);
        if (activity == 5) unsorted.reschedule(id, tick);
    }
    else if (structure == 2) {
        if (activity == 1) sorted.insertOrderedFast(newevent);
        if (activity == 2) result = sorted.findNext();
        if (activity == 3) result = sorted.processNext();
        if (activity == 4) sorted.cancel(id);
        if (activity == 5) sorted.reschedule(id, tick);
    }
    else {
        if (activity == 1) avl.insertFast(newevent);
        if (activity == 2) result = avl.findNext();
        if (activity == 3) result = avl.processNext();
        if (activity == 4) avl.cancel(id);
        if (activity == 5) avl.reschedule(id, tick);
    }

    static volatile int used; // using the result so the compiler cannot skip the search
    used = result.id;
    (void)used;

    return timenow() - start;
}

void showtimeline() {
    if (events.empty()) return;

    int limit = min((int)events.size(), 10);
    long long first = events[0].tick;
    long long last = first;

    for (int i = 0; i < limit; i++) { // finding where the last of these events finishes
        last = max(last, events[i].tick + events[i].duration);
    }

    long long busyuntil = first;
    cout << "\n---------- timeline of the next " << limit << " events (tick " << first << " to " << last << ") ----------\n";

    for (int i = 0; i < limit; i++) {
        Event e = events[i];
        int start = (int)((e.tick - first) * 40 / (last - first)); // scaling the ticks to 40 characters
        int length = (int)(e.duration * 40 / (last - first));
        if (length < 1) length = 1;

        cout << "#" << left << setw(8) << e.id << "|" << string(start, ' ') << string(length, '=')
             << string(max(0, 41 - start - length), ' ') << "| " << e.tick << " -> " << e.tick + e.duration
             << "  " << getEventType(e.type);

        if (i > 0 && e.tick < busyuntil) cout << "  (overlap)";
        if (i > 0 && e.tick > busyuntil) cout << "  (gap of " << e.tick - busyuntil << ")";
        cout << "\n";

        busyuntil = max(busyuntil, e.tick + e.duration);
    }
}

void loaddata() {
    cout << "\n1. load from csv\n2. generate random events\n";
    int choice = (int)readnumber("choose: ");
    if (choice != 1 && choice != 2) return;

    long long requested = readnumber("how many events (e.g. 500, 10000, 100000): ");
    if (requested < 1 || requested > 100000) {
        cout << "enter a value from 1 to 100000.\n";
        return;
    }
    int amount = (int)requested;

    vector<Event> data = choice == 1 ? readfile(amount) : generate(amount);

    if (data.empty()) {
        cout << "could not read " << datafile << ", keep it in the same folder as the program.\n";
        return;
    }

    if (choice == 1 && (int)data.size() != amount) {
        cout << "requested " << amount << " events but only found " << data.size()
             << " valid records. The existing schedule was not changed.\n";
        return;
    }

    events = data;
    sort(events.begin(), events.end(), eventBefore);
    fillstructures(events, unsorted, sorted, avl);
    cout << events.size() << " events loaded into all three structures.\n";
    showtimeline();
}

void performactivity() {
    if (events.empty()) {
        cout << "load events first.\n";
        return;
    }

    cout << "\n1. unsorted list\n2. sorted list\n3. avl tree\n4. compare all three\n";
    int choice = (int)readnumber("choose structure: ");
    if (choice < 1 || choice > 4) return;

    cout << "\n1. schedule event\n2. find next\n3. process next\n4. cancel event\n5. reschedule event\n";
    int activity = (int)readnumber("choose activity: ");
    if (activity < 1 || activity > 5) return;

    int id = 0;
    long long tick = 0;
    Event newevent = createEmptyEvent();
    Event result = createEmptyEvent();

    if (activity == 4 || activity == 5) {
        long long enteredid = readnumber("event id: ");
        if (enteredid < 1 || enteredid > numeric_limits<int>::max()) {
            cout << "invalid event id.\n";
            return;
        }
        id = (int)enteredid;

        if (findindex(id) == -1) {
            cout << "event not found.\n";
            return;
        }
    }

    if (activity == 5) {
        tick = readtick("new tick: ");
        int index = findindex(id);
        if (tick > numeric_limits<long long>::max() - events[index].duration) {
            cout << "tick is too large; completion tick would overflow.\n";
            return;
        }
    }

    if (activity == 1) {
        int maxid = 0;

        for (int i = 0; i < (int)events.size(); i++) { // new id is one more than the biggest id
            maxid = max(maxid, events[i].id);
        }

        for (int i = 1; i <= 20; i++) {
            cout << i << ". " << getEventType(i) << " (" << getDuration(i) << " ticks)\n";
        }

        if (maxid == numeric_limits<int>::max()) {
            cout << "cannot schedule another event: event id limit reached.\n";
            return;
        }
        newevent.id = maxid + 1;
        newevent.sequence = (unsigned long long)maxid + 1;
        newevent.type = (int)readnumber("event type: ");

        if (newevent.type < 1 || newevent.type > 20) {
            cout << "invalid type.\n";
            return;
        }

        newevent.duration = getDuration(newevent.type);
        newevent.tick = readtick("starting tick: ");
        if (newevent.tick > numeric_limits<long long>::max() - newevent.duration) {
            cout << "tick is too large; completion tick would overflow.\n";
            return;
        }
        long long coordinate = readnumber("x: ");
        if (coordinate < numeric_limits<int>::min() || coordinate > numeric_limits<int>::max()) {
            cout << "coordinate is outside the supported range.\n";
            return;
        }
        newevent.x = (int)coordinate;
        coordinate = readnumber("y: ");
        if (coordinate < numeric_limits<int>::min() || coordinate > numeric_limits<int>::max()) {
            cout << "coordinate is outside the supported range.\n";
            return;
        }
        newevent.y = (int)coordinate;
        coordinate = readnumber("z: ");
        if (coordinate < numeric_limits<int>::min() || coordinate > numeric_limits<int>::max()) {
            cout << "coordinate is outside the supported range.\n";
            return;
        }
        newevent.z = (int)coordinate;
    }

    int records = events.size();
    cout << "\n" << activitynames[activity] << " on " << records << " events\n";

    for (int s = 1; s <= 3; s++) { // all three do the activity so they stay the same, only the chosen ones are shown
        double time = runactivity(s, activity, id, tick, newevent, result);

        if (choice == 4 || choice == s) {
            cout << left << setw(16) << structurenames[s] << setw(12) << bigo[s][activity]
                 << fixed << setprecision(3) << time << " us\n";
            results.push(activitynames[activity], structurenames[s], bigo[s][activity], records, time);
        }
    }

    if (activity == 2 || activity == 3) displayEvent(result);

    if (activity == 1) events.push_back(newevent); // same change in the master copy
    if (activity == 3) events.erase(events.begin() + findindex(result.id));
    if (activity == 4) events.erase(events.begin() + findindex(id));
    if (activity == 5) events[findindex(id)].tick = tick;

    sort(events.begin(), events.end(), eventBefore);
    showtimeline();
}

// The same seeded operation choices are replayed for each structure at every input size.
void benchmark() {
    vector<Event> data = readfile(100000);

    if (data.size() < 100000) {
        cout << "need " << datafile << " with 100000 events in the same folder.\n";
        return;
    }

    int sizes[5] = {500, 10000, 25000, 50000, 100000};
    const int rounds = 1700; // 6 operations in a round so 10200 mixed operations

    cout << "\naverage time of one operation in microseconds, this can take a few minutes\n";
    ofstream memoryfile("benchmark_memory.csv");
    if (!memoryfile) {
        cout << "could not create benchmark_memory.csv\n";
        return;
    }
#if defined(_WIN32)
    const char* memoryplatform = "Windows";
#elif defined(__linux__)
    const char* memoryplatform = "Linux";
#else
    const char* memoryplatform = "Unsupported";
#endif
    memoryfile << "events,structure,platform,process_peak_working_set_mb,node_storage_estimate_mb\n";

    for (int i = 0; i < 5; i++) {
        int n = sizes[i];
        vector<Event> part(data.begin(), data.begin() + n);
        long long check[4] = {0, 0, 0, 0};

        cout << "\n===== " << n << " events =====\n";

        int finalsize[4] = {0, 0, 0, 0};

        for (int s = 1; s <= 3; s++) {
            UnsortedList u;
            SortedList so;
            AVLTree a;

            if (s == 1) for (int j = 0; j < n; j++) u.insertFast(part[j]); // filling is not timed
            if (s == 2) for (int j = 0; j < n; j++) so.insertFast(part[j]);
            if (s == 3) for (int j = 0; j < n; j++) a.insertFast(part[j]);

            size_t peakmemory = memorynow(); // start measuring after this structure is built
            double total[6] = {0, 0, 0, 0, 0, 0};
            srand(1); // same random ids and ticks for every structure

            for (int r = 0; r < rounds; r++) {
                int moveid = rand() % n + 1;
                int cancelid = rand() % n + 1;
                long long movetick = rand() % (part[n - 1].tick + 1);
                long long nexttick = rand() % (part[n - 1].tick + 1);
                double start;
                Event e;

                start = timenow();
                if (s == 1) e = u.findNext();
                if (s == 2) e = so.findNext();
                if (s == 3) e = a.findNext();
                total[2] += timenow() - start;
                size_t sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;
                check[s] += e.id; // using the result so the search is not skipped

                start = timenow();
                if (s == 1) e = u.processNext();
                if (s == 2) e = so.processNext();
                if (s == 3) e = a.processNext();
                total[3] += timenow() - start;
                sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;

                check[s] += e.id;
                e.tick = nexttick; // the processed event repeats later, like a redstone clock

                start = timenow();
                if (s == 1) u.insertFast(e);
                if (s == 2) so.insertOrderedFast(e);
                if (s == 3) a.insertFast(e);
                total[1] += timenow() - start;
                sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;

                start = timenow();
                if (s == 1) u.reschedule(moveid, movetick);
                if (s == 2) so.reschedule(moveid, movetick);
                if (s == 3) a.reschedule(moveid, movetick);
                total[5] += timenow() - start;
                sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;

                start = timenow();
                if (s == 1) u.cancel(cancelid);
                if (s == 2) so.cancel(cancelid);
                if (s == 3) a.cancel(cancelid);
                total[4] += timenow() - start;
                sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;

                start = timenow(); // putting the cancelled event back so the size stays n
                if (s == 1) u.insertFast(part[cancelid - 1]);
                if (s == 2) so.insertOrderedFast(part[cancelid - 1]);
                if (s == 3) a.insertFast(part[cancelid - 1]);
                total[1] += timenow() - start;
                sampled = memorynow();
                if (sampled > peakmemory) peakmemory = sampled;
            }

            finalsize[s] = s == 1 ? u.getSize() : s == 2 ? so.getSize() : a.getSize();
            int nodesize = s == 1 ? sizeof(unsortednode) : s == 2 ? sizeof(sortednode) : sizeof(avlnode);
            double all = 0;
            size_t currentmemory = memorynow();
            if (currentmemory > peakmemory) peakmemory = currentmemory;
            double nodes_mb = (double)n * nodesize / (1024.0 * 1024.0);
            if (peakmemory > 0) {
                memoryfile << n << ",\"" << structurenames[s] << "\"," << memoryplatform << ","
                           << fixed << setprecision(3) << (double)peakmemory / (1024.0 * 1024.0)
                           << "," << nodes_mb << "\n";
            }

            cout << "\n" << structurenames[s] << "  (node memory " << fixed << setprecision(2)
                 << nodes_mb << " MB; process peak working set "
                 << (peakmemory > 0 ? (double)peakmemory / (1024.0 * 1024.0) : 0.0) << " MB)\n";

            for (int op = 1; op <= 5; op++) {
                int count = op == 1 ? rounds * 2 : rounds; // schedule runs twice in a round
                double average = total[op] / count;
                all += total[op];

                cout << "  " << left << setw(20) << activitynames[op] << setw(12) << bigo[s][op]
                     << setprecision(3) << average << "\n";
                results.push(activitynames[op], structurenames[s], bigo[s][op], n, average);
            }

            cout << "  total for all operations: " << all / 1000 << " ms\n";
            results.push("mixed total", structurenames[s], "-", n, all);
        }

        if (finalsize[1] != n || finalsize[2] != n || finalsize[3] != n) {
            cout << "ERROR: a structure changed size during the benchmark.\n";
        }

        if (check[1] != check[2] || check[2] != check[3]) {
            cout << "ERROR: the structures processed different events.\n";
        }
    }

    results.save("benchmark_results.csv");
    memoryfile.close();
    cout << "\nTiming results saved in benchmark_results.csv";
    cout << "\nMemory results saved in benchmark_memory.csv";
    cout << "\nMemory values are OS-reported process peak working-set readings. Node storage estimates are structure-specific; process peak is shared by the benchmark process and must not be treated as isolated per-structure RAM.\n";
}

void report() {
    cout << "\nproblem: a minecraft world has thousands of timed actions waiting,\n"
         << "the game must always know which one happens next.\n";

    cout << "\nactivity            unsorted    sorted      avl tree\n";

    for (int a = 1; a <= 5; a++) {
        cout << left << setw(20) << activitynames[a] << setw(12) << bigo[1][a]
             << setw(12) << bigo[2][a] << bigo[3][a] << "\n";
    }

    cout << "space               O(n)        O(n)        O(n)\n";
    cout << "\nunsorted list: adding is instant, but finding the next event checks every node.\n";
    cout << "sorted list: next event is at the head, but adding has to walk to the right place.\n";
    cout << "avl tree: adding and processing stay fast as data grows, but it uses more memory,\n"
         << "          needs rotations and searching by id still visits the nodes one by one.\n";
    cout << "\nverdict: the avl tree is best for running the clock (schedule and process).\n"
         << "with many cancel and reschedule operations on big data its id search makes it slower.\n";
}

int main() {
    int choice;

    do {
        cout << "\n========== REDSTONE CLOCK ==========\n";
        cout << "events loaded: " << events.size() << "\n";
        cout << "1. load events\n";
        cout << "2. perform an activity\n";
        cout << "3. show timeline\n";
        cout << "4. run benchmark\n";
        cout << "5. show saved results\n";
        cout << "6. big-o, pros and cons\n";
        cout << "0. exit\n";
        choice = (int)readnumber("choose: ");

        if (choice == 1) loaddata();
        else if (choice == 2) performactivity();
        else if (choice == 3) showtimeline();
        else if (choice == 4) benchmark();
        else if (choice == 5) results.display();
        else if (choice == 6) report();
        else if (choice != 0) cout << "invalid choice.\n";

    } while (choice != 0);

    results.save("saved_results.csv"); // keeping the stack even after closing
    return 0;
}
