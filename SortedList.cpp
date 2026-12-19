
#include <iostream>
#include "Event.h"
using namespace std;

struct node {
    Event event;
    node* next;
};

class SortedList {
private:
    node* head;
    node* tail;
    int size;

public:

    SortedList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    ~SortedList() {
        node* current = head;

        while (current != NULL) {
            node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void insert(Event event) {
        node* newnode = new node;

        newnode->event = event;
        newnode->next = NULL;

        // Find the correct position using tick and sequence.
        if (head == NULL ||
            event.tick < head->event.tick ||
            (event.tick == head->event.tick &&
             event.sequence < head->event.sequence)) {

            newnode->next = head;
            head = newnode;

            if (tail == NULL) {
                tail = newnode;
            }
        }
        else {
            node* current = head;

            while (current->next != NULL &&
                   (current->next->event.tick < event.tick ||
                   (current->next->event.tick == event.tick &&
                    current->next->event.sequence < event.sequence))) {

                current = current->next;
            }

            newnode->next = current->next;
            current->next = newnode;

            if (newnode->next == NULL) {
                tail = newnode;
            }
        }

        size++;
    }

    Event findNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0, 0};
        }

        return head->event;
    }

    Event processNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0, 0}; // Added duration field.
        }

        node* temp = head;
        Event result = head->event;

        head = head->next;
        delete temp;
        size--;

        if (head == NULL) {
            tail = NULL;
        }

        return result;
    }

    bool cancel(int id) {
        node* current = head;
        node* previous = NULL;

        while (current != NULL) {

            if (current->event.id == id) {

                if (previous == NULL) {
                    head = current->next;
                }
                else {
                    previous->next = current->next;
                }

                if (current == tail) {
                    tail = previous;
                }

                delete current;
                size--;

                if (head == NULL) {
                    tail = NULL;
                }

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    bool reschedule(int id, long long newTick) {
        node* current = head;
        Event temp;
        bool found = false;

        while (current != NULL) {

            if (current->event.id == id) {
                temp = current->event;
                found = true;
                break;//exits the loop
            }

            current = current->next;
        }

        if (!found) {
            return false;
        }

        cancel(id);//as it maintains a chronological order so we delete and reinsert

        temp.tick = newTick;
        insert(temp);

        return true;
    }

    bool isEmpty() {
        return head == NULL;
    }

    int getSize() {
        return size;
    }

    void display() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return;
        }

        node* current = head;

        cout << "\nScheduled Events:\n";

        while (current != NULL) {

            cout << "ID: " << current->event.id
                 << " | Tick: " << current->event.tick
                 << " | Duration: " << current->event.duration
                 << " | Completion Tick: " << current->event.tick + current->event.duration
                 << " | Sequence: " << current->event.sequence
                 << " | Type: " << current->event.type
                 << " | Position: (" << current->event.x
                 << ", " << current->event.y
                 << ", " << current->event.z
                 << ")" << endl;

            current = current->next;
        }
    }
};
