

//tick =so like a timer tht never stops and is used as a referance for other tasks#include <iostream>
#include "Event.h"
using namespace std;

struct node {
    Event event;
    node* next;
};

class UnsortedList {
private:
    node* head;
    node* tail;
    int size;

public:

    UnsortedList() {
        head = NULL;
        tail = NULL;
        size = 0;  // Initialise the list as empty.
    }

    ~UnsortedList() {
        node* current = head;

        while (current != NULL) {
            node* temp = current;
            current = current->next;
            delete temp;  // Free all remaining nodes.
        }
    }

    void insert(Event event) {
        node* newnode = new node;

        newnode->event = event; 
        newnode->next = NULL;

        if (head == NULL) {
            head = newnode;
            tail = newnode;  // First node is both head and tail.
        }
        else {
            tail->next = newnode;  // Attach at the end.
            tail = newnode;        // Update tail.
        }

        size++;
    }id

    Event findNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0};
        }

        node* current = head;
        node* earliest = head;

        while (current != NULL) {

            if (current->event.tick < earliest->event.tick ||
                (current->event.tick == earliest->event.tick &&
                 current->event.sequence < earliest->event.sequence)) {

                earliest = current;
            }

            current = current->next;
        }

        return earliest->event;
    }

    Event processNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0};//give default values
        }

        node* current = head;
        node* previous = NULL;
        node* earliest = head;
        node* earliestPrevious = NULL;

        while (current != NULL) {

            if (current->event.tick < earliest->event.tick ||
                (current->event.tick == earliest->event.tick &&
                 current->event.sequence < earliest->event.sequence)) {

                earliest = current;
                earliestPrevious = previous;
            }

            previous = current;
            current = current->next;
        }

        Event result = earliest->event;  // Save before deleting the node.

        if (earliestPrevious == NULL) {
            head = earliest->next;
        }
        else {
            earliestPrevious->next = earliest->next;
        }

        if (earliest == tail) {
            tail = earliestPrevious;
        }

        delete earliest;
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

    bool reschedule(int id, long long newTick);
    bool isEmpty();
    int getSize();
    void display();
};
