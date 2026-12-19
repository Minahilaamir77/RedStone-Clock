#include<iostream>
using namespace std;

struct events {
    int id;
    long long tick;
    unsigned long long sequence;
    int type;
    int x, y, z;
};

struct node {
    events event;
    node* next;
};

class UnsortedList {
private:

   
    node* head;
    node*tail;
    int size;

public:

    UnsortedList(){
        head=NULL;
    tail=NULL;    };                 // Constructor
    ~UnsortedList(){};                // Destructor

    void insert(){
        node*newnode=new node;
        if(head==NULL){
            head=newnode;
            return;
        }
        node*current=head;
        while(current!=NULL){
current=current->next;
        }
        current->next=newnode;
    }      // Add a new event
     findNext(){
if(head==NULL){
    cout<<"the list is empty "<<endl;
    return;
}
cout<<"The next event to deal with is "<<head->event<<" ";

    }             // Find the event due earliest
    event processNext(){
        if(head==NULL){
    cout<<"the list is empty "<<endl;
    return;
}
if(head->next==NULL){
    cout<<"The next event to deal with is "<<head->event<<" ";
    delete head;
}
    }           // Remove and return the next event
    bool cancel(int id){
        node*current=head;
        while(event->=id){
            current=current->next;
        }
    };             // Remove an event using its ID
    bool reschedule(int id, long long newTick); // Change an event's scheduled tick

    bool isEmpty();                 // Check whether the list is empty
    int getSize();                  // Return the number of events
    void display();                 // Display scheduled events
};