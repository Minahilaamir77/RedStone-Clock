#include <iostream>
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

public:

    AVLTree() {
        root = NULL;
        size = 0;
    }

    ~AVLTree() {

    }

};