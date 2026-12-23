#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

struct resultnode {
    string activity;
    string structure;
    string bigo;
    int records;
    double time; // in microseconds
    resultnode* next;
};

class ResultStack {
private:
    resultnode* top;

public:

    ResultStack() {
        top = NULL;
    }

    ~ResultStack() {
        clear();
    }

    void clear() {
        while (top != NULL) { // popping every node
            resultnode* temp = top;
            top = top->next;
            delete temp;
        }
    }

    void push(string activity, string structure, string bigo, int records, double time) {
        resultnode* newnode = new resultnode; // newest result goes on the top
        newnode->activity = activity;
        newnode->structure = structure;
        newnode->bigo = bigo;
        newnode->records = records;
        newnode->time = time;
        newnode->next = top;
        top = newnode;
    }

    void display() {
        if (top == NULL) {
            cout << "no results saved yet." << endl;
            return;
        }

        cout << "\nsaved results (newest first):\n";
        cout << left << setw(22) << "activity" << setw(16) << "structure"
             << setw(12) << "big-o" << setw(10) << "events" << "time (us)\n";

        for (resultnode* current = top; current != NULL; current = current->next) { // going from top to bottom without popping
            cout << left << setw(22) << current->activity << setw(16) << current->structure
                 << setw(12) << current->bigo << setw(10) << current->records
                 << fixed << setprecision(3) << current->time << "\n";
        }
    }

    void save(string filename) {
        ofstream file(filename.c_str()); // writing the stack into a csv so it can be graphed in excel
        file << "activity,structure,big_o,events,time_us\n";

        for (resultnode* current = top; current != NULL; current = current->next) {
            file << current->activity << "," << current->structure << "," << current->bigo << ","
                 << current->records << "," << current->time << "\n";
        }
    }
};
