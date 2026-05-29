#include <iostream>
using namespace std;

struct AVLNode
{
    string tag;
    int count;
    int height;
    AVLNode* left;
    AVLNode* right;
};

int getHeight(AVLNode* node)
{
    if (node == NULL)
    {
        return 0;
    }
    return node->height;
}

int getBalance(AVLNode* node)
{
    if (node == NULL)
    {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

AVLNode* rightRotate(AVLNode* y)
{
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

AVLNode* leftRotate(AVLNode* x)
{
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLNode* insertHashtag(AVLNode* node, string tag)
{
    if (node == NULL)
    {
        AVLNode* newNode = new AVLNode();
        newNode->tag = tag;
        newNode->count = 1;
        newNode->left = newNode->right = NULL;
        newNode->height = 1;
        return newNode;
    }

    if (tag == node->tag)
    {
        node->count++;
        return node;
    }
    else if (tag < node->tag)
    {
        node->left = insertHashtag(node->left, tag);
    }
    else
    {
        node->right = insertHashtag(node->right, tag);
    }
    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && tag < node->left->tag)
    {
       return rightRotate(node);
    }

    if (balance < -1 && tag > node->right->tag)
    {
        return leftRotate(node);
    }

    if (balance > 1 && tag > node->left->tag)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && tag < node->right->tag)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void displayTrending(AVLNode* root)
{
    if (root != NULL)
    {
        displayTrending(root->left);
        cout << "#" << root->tag << " -> " << root->count << endl;
        displayTrending(root->right);
    }
}

int main()
{
    AVLNode* root = NULL;
    int choice;
    string tag;

    do
    {
        cout << "1. Add Hashtag"<<endl;
        cout << "2. Display Trending Topics"<<endl;
        cout << "0. Exit"<<endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter hashtag: ";
            cin >> tag;
            root = insertHashtag(root, tag);
            break;

        case 2:
            cout << "\nTrending Topics (Alphabetical Order):"<<endl;
            displayTrending(root);
            break;
        }
    } while (choice != 0);

    return 0;
}
