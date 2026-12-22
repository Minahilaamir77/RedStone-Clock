
#include <iostream>
#include <algorithm>
#include "Event.h"
using namespace std;

struct node {
    Event event;
    node* left;
    node* right;
    int height;
};

class AVLTree {
private:
    node* root;
    int size;

    int getheight(node* root) {
        if (root == NULL) {
            return -1;
        }

        return root->height;
    }

    int getbalance(node* root) {
        if (root == NULL) {
            return 0;
        }

        return getheight(root->left) - getheight(root->right);
    }

    node* createnode(Event event) {
        node* newnode = new node;

        newnode->event = event;
        newnode->left = NULL;
        newnode->right = NULL;
        newnode->height = 0;

        return newnode;
    }

    node* rightrotation(node* fault) {
        node* temp1 = fault->left;
        node* temp2 = temp1->right;

        temp1->right = fault;
        fault->left = temp2;


        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));

        return temp1;
    }

    node* leftrotation(node* fault) {
        node* temp1 = fault->right;
        node* temp2 = temp1->left;

        temp1->left = fault;
        fault->right = temp2;

        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));

        return temp1;
    }

    node* insertnode(node* root, Event event) {
        if (root == NULL) {
            return createnode(event);
        }

        if (event.tick < root->event.tick || // inserting according to tick and sequence
            (event.tick == root->event.tick &&
             event.sequence < root->event.sequence)) {

            root->left = insertnode(root->left, event);
        }

        else if (event.tick > root->event.tick ||
                 (event.tick == root->event.tick &&
                  event.sequence > root->event.sequence)) {

            root->right = insertnode(root->right, event);
        }

        else {
            return root;
        }

        root->height = 1 + max(getheight(root->left), getheight(root->right)); // updating height after insertion


        int balance = getbalance(root);


        if (balance > 1 &&// ll case
            (event.tick < root->left->event.tick ||
             (event.tick == root->left->event.tick &&
              event.sequence < root->left->event.sequence))) {

            return rightrotation(root);
        }


        if (balance < -1 &&// rr case
            (event.tick > root->right->event.tick ||
             (event.tick == root->right->event.tick &&
              event.sequence > root->right->event.sequence))) {

            return leftrotation(root);
        }


        if (balance > 1) { // rl case
            root->left = leftrotation(root->left);
            return rightrotation(root);
        }

        if (balance < -1) { // rl case
            root->right = rightrotation(root->right);
            return leftrotation(root);
        }

        return root;
    }

    node* findnode(node* root, int id) {
        if (root == NULL) {
            return NULL;
        }

        if (root->event.id == id) {
            return root;
        }

        node* temp = findnode(root->left, id);

        if (temp != NULL) {
            return temp;
        }

        return findnode(root->right, id);
    }

    node* findminimum(node* root) {
        while (root->left != NULL) {
            root = root->left;
        }

        return root;
    }

    node* deletenode(node* root, long long tick, unsigned long long sequence) {
        if (root == NULL) {
            return NULL;
        }

        // searching for the event using tick and sequence
        if (tick < root->event.tick ||
            (tick == root->event.tick && sequence < root->event.sequence)) {

            root->left = deletenode(root->left, tick, sequence);
        }

        else if (tick > root->event.tick ||
                 (tick == root->event.tick && sequence > root->event.sequence)) {

            root->right = deletenode(root->right, tick, sequence);
        }

        else {
            if (root->left == NULL && root->right == NULL) {  // leaf node
                delete root;
                return NULL;
            }


            else if (root->left == NULL) {// only right child
                node* temp = root->right;
                delete root;
                return temp;
            }


            else if (root->right == NULL) { // only left child
                node* temp = root->left;
                delete root;
                return temp;
            }

            else {
                node* temp = findminimum(root->right);// two children

                root->event = temp->event;

                root->right = deletenode(root->right,
                                         temp->event.tick,
                                         temp->event.sequence);
            }
        }

        if (root == NULL) {
            return NULL;
        }

        root->height = 1 + max(getheight(root->left), getheight(root->right));// updating height after deletion


        int balance = getbalance(root);


        if (balance > 1 && getbalance(root->left) >= 0) {// ll case
            return rightrotation(root);
        }


        if (balance > 1 && getbalance(root->left) < 0) {
            root->left = leftrotation(root->left);
            return rightrotation(root);
        }

        if (balance < -1 && getbalance(root->right) <= 0) {// rr case
            return leftrotation(root);
        }

        if (balance < -1 && getbalance(root->right) > 0) {// rl case

            root->right = rightrotation(root->right);
            return leftrotation(root);
        }

        return root;
    }

    void inorder(node* root) {
        if (root == NULL) {
            return;
        }

        inorder(root->left);

        cout << "id: " << root->event.id
             << " | tick: " << root->event.tick
             << " | duration: " << root->event.duration
             << " | completion tick: " << root->event.tick + root->event.duration
             << " | sequence: " << root->event.sequence
             << " | type: " << static_cast<int>(root->event.type)
             << endl;

        inorder(root->right);
    }

    void destroy(node* root) {
        if (root == NULL) {
            return;
        }

        destroy(root->left);
        destroy(root->right);
        delete root;
    }

public:

    AVLTree() {
        root = NULL;
        size = 0;
    }

    ~AVLTree() {
        destroy(root);
    }

    void insert(Event event) {
        if (findnode(root, event.id) != NULL) {
            return;
        }

        root = insertnode(root, event);
        size++;
    }

    Event findNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return Event{-1, 0, 0, 0, EventType::CropGrowth};
        }

        node* temp = findminimum(root);

        return temp->event;
    }

    Event processNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return Event{-1, 0, 0, 0, EventType::CropGrowth};
        }

        node* temp = findminimum(root);
        Event result = temp->event;

        root = deletenode(root, result.tick, result.sequence);
        size--;

        return result;
    }

    bool cancel(int id) {
        node* temp = findnode(root, id);

        if (temp == NULL) {
            return false;
        }

        long long tick = temp->event.tick;
        unsigned long long sequence = temp->event.sequence;

        root = deletenode(root, tick, sequence);
        size--;

        return true;
    }

    bool reschedule(int id, long long newTick) {
        node* temp = findnode(root, id);

        if (temp == NULL) {
            return false;
        }

        Event event = temp->event;

        cancel(id);

        event.tick = newTick;
        insert(event);

        return true;
    }

    bool isEmpty() {
        return root == NULL;
    }

    int getSize() {
        return size;
    }

    void display() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return;
        }

        cout << "\nscheduled events:\n";
        inorder(root);
    }
};
