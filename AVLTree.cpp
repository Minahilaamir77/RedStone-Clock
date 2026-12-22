#include <iostream>
#include <algorithm>
#include "Event.h"
using namespace std;

struct avlnode {
    Event event;
    avlnode* left;
    avlnode* right;
    int height;
};

class AVLTree {
private:
    avlnode* root;
    int size;

    int getheight(avlnode* root) {
        if (root == NULL) {
            return -1;
        }

        return root->height;
    }

    int getbalance(avlnode* root) {
        if (root == NULL) {
            return 0;
        }

        return getheight(root->left) - getheight(root->right);
    }

    avlnode* createnode(Event event) {
        avlnode* newnode = new avlnode;
        newnode->event = event;
        newnode->left = NULL;
        newnode->right = NULL;
        newnode->height = 0;
        return newnode;
    }

    avlnode* rightrotation(avlnode* fault) {
        avlnode* temp1 = fault->left;
        avlnode* temp2 = temp1->right;

        temp1->right = fault;
        fault->left = temp2;

        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));
        return temp1;
    }

    avlnode* leftrotation(avlnode* fault) {
        avlnode* temp1 = fault->right;
        avlnode* temp2 = temp1->left;

        temp1->left = fault;
        fault->right = temp2;

        fault->height = 1 + max(getheight(fault->left), getheight(fault->right));// updating the height after rotation
        temp1->height = 1 + max(getheight(temp1->left), getheight(temp1->right));
        return temp1;
    }

    avlnode* insertnode(avlnode* root, Event event) {
        if (root == NULL) {
            return createnode(event);
        }

        if (eventBefore(event, root->event)) {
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

    avlnode* findnode(avlnode* root, int id) {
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
        while (root->left != NULL) {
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

    void inorder(avlnode* root) {
        if (root == NULL) {
            return;
        }

        inorder(root->left);
        displayEvent(root->event);
        inorder(root->right);
    }

    void destroy(avlnode* root) {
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

    void insert(Event event) {
        if (findnode(root, event.id) != NULL) {
            return;
        }

        insertFast(event);
    }

    void insertFast(Event event) {
        root = insertnode(root, event);
        size++;
    }

    Event findNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return createEmptyEvent();
        }

        return findminimum(root)->event;
    }

    Event processNext() {
        if (root == NULL) {
            cout << "the tree is empty." << endl;
            return createEmptyEvent();
        }

        avlnode* temp = findminimum(root);
        Event result = temp->event;
        root = deletenode(root, result.tick, result.sequence);
        size--;
        return result;
    }

    bool cancel(int id) {
        avlnode* temp = findnode(root, id);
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
        avlnode* temp = findnode(root, id);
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
