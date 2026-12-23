#include <iostream>
#include "Event.h"
using namespace std;

struct unsortednode { // one node holds the event and a pointer to the next node
    Event event;
    unsortednode* next;
};

class UnsortedList {
private:
    unsortednode* head;
    unsortednode* tail;
    int size;

    unsortednode* findnode(int id) { // searching the list one node at a time for this id
        unsortednode* current = head;

        while (current != NULL) {
            if (current->event.id == id) {
                return current;
            }

            current = current->next;
        }

        return NULL;
    }

public:

    UnsortedList() {
        head = NULL;
        tail = NULL;
        size = 0;  // Initialise the list as empty.
    }

    ~UnsortedList() {
        clear();
    }

    void clear() {
        unsortednode* current = head;

        while (current != NULL) {
            unsortednode* temp = current;
            current = current->next;
            delete temp;  // Free all remaining nodes.
        }

        head = NULL;
        tail = NULL;
        size = 0;
    }

    void insert(Event event) {
        if (findnode(event.id) != NULL) {// avoid inserting the same event twice
            return;
        }

        insertFast(event);
    }

    void insertFast(Event event) {
        unsortednode* newnode = new unsortednode;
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
            return createEmptyEvent(); // Added duration field.
        }

        unsortednode* current = head;
        unsortednode* earliest = head;

        while (current != NULL) {// current will traverse all the nodes
            //previous is the prev node of current
            //earliest shows the latest smallest tick node 
            //tick is like a timer tht never stops and 
            //is used as a referance for other tasks

            if (eventBefore(current->event, earliest->event)) {
                earliest = current;
            }

            current = current->next;
        }

        return earliest->event;  // Return without removing the event.
    }

    Event processNext() {//the event to be dealt with a.k.a delete 
        if (head == NULL) {
            cout << "The list is empty." << endl;
            return createEmptyEvent();
        }

        unsortednode* current = head;
        unsortednode* previous = NULL;
        unsortednode* earliest = head;
        unsortednode* earliestPrevious = NULL;

        while (current != NULL) {  // Find the earliest event and remember the node before it.

            if (eventBefore(current->event, earliest->event)) {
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
        unsortednode* current = head;
        unsortednode* previous = NULL;

        while (current != NULL) {

            if (current->event.id == id) {

                if (previous == NULL) {  // Skip the node that needs to be removed.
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
        unsortednode* current = findnode(id); // the list has no order so only the tick has to change

        if (current != NULL) {
            current->event.tick = newTick;  // Change when the event is scheduled.
            return true;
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

        unsortednode* current = head;
        cout << "\nScheduled Events:\n";

        while (current != NULL) {        // Display events in their current insertion order.
            displayEvent(current->event);
            current = current->next;
        }
    }
};
