#include <iostream>
#include <algorithm>
#include "Event.h"
using namespace std;

struct avlnode { // one node holds the event, its two children and its height
    Event event;
    avlnode* left;
    avlnode* right;
    int height;
};

class AVLTree {
private:
    avlnode* root;
    int size;

    int getheight(avlnode* root) { // height of a node, empty node counts as -1
        if (root == NULL) {
            return -1;
        }

        return root->height;
    }

    int getbalance(avlnode* root) { // left height minus right height, more than 1 or less than -1 means unbalanced
        if (root == NULL) {
            return 0;
        }

        return getheight(root->left) - getheight(root->right);
    }

    avlnode* createnode(Event event) {
        avlnode* newnode = new avlnode; // making a new leaf node for the event
        newnode->event = event;
        newnode->left = NULL;
        newnode->right = NULL;
        newnode->height = 0;
        return newnode;
    }

    avlnode* rightrotation(avlnode* fault) {
        avlnode* temp1 = fault->left; // left child moves up and the unbalanced node goes to its right
        avlnode* temp2 = temp1->right;

        temp1->right = fault;
        fault->left = temp2;

        // The old root moved down, so update it before calculating the new root height.
        // The old root moved down, so update it before calculating the new root height.
        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));
        return temp1;
    }

    avlnode* leftrotation(avlnode* fault) {
        avlnode* temp1 = fault->right; // right child moves up and the unbalanced node goes to its left
        avlnode* temp2 = temp1->left;

        temp1->left = fault;
        fault->right = temp2;

        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));
        return temp1;
    }

    avlnode* insertnode(avlnode* root, Event event) {
        if (root == NULL) { // empty spot found so the new node goes here
            return createnode(event);
        }

        if (eventBefore(event, root->event)) { // earlier events go left and later events go right
            root->left = insertnode(root->left, event);
        }
        else if (eventBefore(root->event, event)) {
            root->right = insertnode(root->right, event);
        }
        else {
            return root;
        }

        root->height = 1 + max(getheight(root->left), getheight(root->right)); // updating height after insertion
        int balance = getbalance(root);

        // Balance tells which side is heavy; the inserted key tells which rotation is needed.
        if (balance > 1 && eventBefore(event, root->left->event)) {// ll case
            return rightrotation(root);
        }

        if (balance < -1 && eventBefore(root->right->event, event)) {// rr case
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

    avlnode* findnode(avlnode* root, int id) { // tree is arranged by tick not id, so we may have to visit every node
        if (root == NULL) {
            return NULL;
        }

        if (root->event.id == id) {
            return root;
        }

        avlnode* temp = findnode(root->left, id);
        if (temp != NULL) {
            return temp;
        }

        return findnode(root->right, id);
    }

    avlnode* findminimum(avlnode* root) {
        while (root->left != NULL) { // leftmost node is the earliest event
            root = root->left;
        }

        return root;
    }

    avlnode* deletenode(avlnode* root, long long tick, unsigned long long sequence) {
        if (root == NULL) {
            return NULL;
        }

        // searching for the event using tick and sequence
        if (tick < root->event.tick || (tick == root->event.tick && sequence < root->event.sequence)) {
            root->left = deletenode(root->left, tick, sequence);
        }
        else if (tick > root->event.tick || (tick == root->event.tick && sequence > root->event.sequence)) {
            root->right = deletenode(root->right, tick, sequence);
        }
        else {
            if (root->left == NULL && root->right == NULL) {  // leaf node
                delete root;
                return NULL;
            }
            else if (root->left == NULL) {// only right child
                avlnode* temp = root->right;
                delete root;
                return temp;
            }
            else if (root->right == NULL) { // only left child
                avlnode* temp = root->left;
                delete root;
                return temp;
            }
            else {
                avlnode* temp = findminimum(root->right);// two children
                root->event = temp->event;
                root->right = deletenode(root->right, temp->event.tick, temp->event.sequence);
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

    void inorder(avlnode* root) { // left, node, right prints the events in time order
        if (root == NULL) {
            return;
        }

        inorder(root->left);
        displayEvent(root->event);
        inorder(root->right);
    }

    void destroy(avlnode* root) { // deleting both children first and then the node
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
        clear();
    }

    void clear() {
        destroy(root);
        root = NULL;
        size = 0;
    }

    void insert(Event event) { // checks the id first so the same event is not added twice
        if (findnode(root, event.id) != NULL) {
            return;
        }

        insertFast(event);
    }

    void insertFast(Event event) { // adds without the id check, used when the id is already new
        root = insertnode(root, event);
        size++;
    }

    Event findNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return createEmptyEvent();
        }

        return findminimum(root)->event;
    } // earliest event is returned without removing it

    Event processNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return createEmptyEvent();
        }

        avlnode* temp = findminimum(root); // taking out the earliest event and returning it
        Event result = temp->event;
        root = deletenode(root, result.tick, result.sequence);
        size--;
        return result;
    }

    bool cancel(int id) {
        avlnode* temp = findnode(root, id); // first finding the event by id to get its tick and sequence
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
        avlnode* temp = findnode(root, id); // take a copy, remove the old one, change the tick and insert again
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
