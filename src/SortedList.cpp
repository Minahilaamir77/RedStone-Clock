#include <iostream>
#include "Event.h"
using namespace std;

struct sortednode { // one node holds the event and a pointer to the next node
    Event event;
    sortednode* next;
};

class SortedList {
private:
    sortednode* head;
    sortednode* tail;
    int size;

public:

    SortedList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    ~SortedList() {
        clear();
    }

    void clear() {
        sortednode* current = head; // deleting the nodes one by one from the start

        while (current != NULL) {
            sortednode* temp = current;
            current = current->next;
            delete temp;
        }

        head = NULL;
        tail = NULL;
        size = 0;
    }

    void insert(Event event) {
        sortednode* check = head; // checking if this id is already in the list

        while (check != NULL) {
            if (check->event.id == event.id) {
                return;
            }

            check = check->next;
        }

        sortednode* newnode = new sortednode;
        newnode->event = event;
        newnode->next = NULL;

        // Find the correct position using tick and sequence.
        if (head == NULL || eventBefore(event, head->event)) {
            newnode->next = head;
            head = newnode;

            if (tail == NULL) {
                tail = newnode;
            }
        }
        else {
            sortednode* current = head;

            while (current->next != NULL && !eventBefore(event, current->next->event)) { // walking forward until the next event is later than the new one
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

    // Inserts a known-new event in order without spending time checking duplicate IDs.
    void insertOrderedFast(Event event) {
        sortednode* newnode = new sortednode;
        newnode->event = event;
        newnode->next = NULL;

        if (head == NULL || eventBefore(event, head->event)) {
            newnode->next = head;
            head = newnode;
            if (tail == NULL) tail = newnode;
        }
        else {
            sortednode* current = head;
            while (current->next != NULL && !eventBefore(event, current->next->event)) {
                current = current->next;
            }
            newnode->next = current->next;
            current->next = newnode;
            if (newnode->next == NULL) tail = newnode;
        }
        size++;
    }

    void insertFast(Event event) {
        sortednode* newnode = new sortednode; // attaches at the end, so only use it when events already come in time order
        newnode->event = event;
        newnode->next = NULL;

        if (head == NULL) {
            head = newnode;
            tail = newnode;
        }
        else {
            tail->next = newnode;
            tail = newnode;
        }

        size++;
    }

    Event findNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return createEmptyEvent();
        }

        return head->event; // head is always the earliest event
    }

    Event processNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return createEmptyEvent(); // Added duration field.
        }

        sortednode* temp = head; // removing the head and moving head to the next node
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
        sortednode* current = head;
        sortednode* previous = NULL;

        while (current != NULL) { // searching by id while remembering the previous node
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
        sortednode* current = head; // first finding the event and keeping a copy of it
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

        sortednode* current = head;
        cout << "\nScheduled Events:\n";

        while (current != NULL) {
            displayEvent(current->event);
            current = current->next;
        }
    }
};
