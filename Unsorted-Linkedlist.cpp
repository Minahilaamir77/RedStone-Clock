
#include <iostream>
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
            tail = newnode;
        }

        size++;
    }

    Event findNext() {
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0, 0}; // Added duration field.
        }

        node* current = head;
        node* earliest = head;

        
        while (current != NULL) {// current will traverse all the nodes
            //previous is the prev node of current
            //earliest shows the latest smallest tick node 
            //tick is like a timer tht never stops and 
            //is used as a referance for other tasks


            if (current->event.tick < earliest->event.tick ||
                (current->event.tick == earliest->event.tick &&
                 current->event.sequence < earliest->event.sequence)) {

                earliest = current;
            }

            current = current->next;
        }

        return earliest->event;  // Return without removing the event.
    }

    Event processNext() {//the event to be dealt with a.k.a delete 
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return Event{-1, 0, 0, 0, 0, 0, 0, 0}; 
        }

        node* current = head;
        node* previous = NULL;
        node* earliest = head;
        node* earliestPrevious = NULL;

        while (current != NULL) {  // Find the earliest event and remember the node before it.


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

    bool cancel(int id) {//deleting the event before it starts the tick process
        node* current = head;
        node* previous = NULL;

        while (current != NULL) {

            if (current->event.id == id) {

                // Skip the node that needs to be removed.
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

        while (current != NULL) {

            if (current->event.id == id) {

                current->event.tick = newTick;  // Change when the event is scheduled.

                return true;
            }

            current = current->next;
        }

        return false;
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

        while (current != NULL) {        // Display events in their current insertion order.


            cout << "ID: " << current->event.id
                 << " | Tick: " << current->event.tick
                 << " | Duration: " << current->event.duration
                 << " | Completion Tick: " << current->event.tick + current->event.duration
                 << " | Sequence: " << current->event.sequence
                 << " | Type: " << current->event.type
                 << " | Position: (" << current->event.x
                 << ", " << current->event.y
                 << ", " << current->event.z << ")"
                 << endl;

            current = current->next;
        }
    }
};
