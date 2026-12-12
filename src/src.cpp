#include <iostream>
#include <string>
using namespace std;

int stack[100];
int n = 100;
int top = -1;

bool isStackEmpty() {
    return top == -1;
}

bool isStackFull() {
    return top == n - 1;
}

int stackSize() {
    return top + 1;
}

void push(int value) {
    if (isStackFull()) {
        cout << "Stack Overflow!" << endl;
    } else {
        top++;
        stack[top] = value;
    }
}

int pop() {
    if (isStackEmpty()) {
        cout << "Stack Underflow!" << endl;
        return -1;
    } else {
        int value = stack[top];
        top--;
        return value;
    }
}

int peek() {
    if (isStackEmpty()) {
        cout << "Stack is empty!" << endl;
        return -1;
    }
    return stack[top];
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "No completed maintenance." << endl;
    } else {
        cout << "Completed maintenance (last one first):" << endl;
        for (int i = top; i >= 0; i--) {
            cout << stack[i] << endl;
        }
    }
}

const int qn = 100;
int queueArr[qn];
int front = -1, rear = -1;

bool isQueueEmpty() {
    return (front == -1);
}

bool isQueueFull() {
    return ((rear + 1) % qn == front);
}

int queueSize() {
    if (isQueueEmpty())
        return 0;
    return ((rear - front + qn) % qn + 1);
}

void enqueue(int value) {
    if (isQueueFull()) {
        cout << "Queue is Full (Overflow)" << endl;
        return;
    }

    if (front == -1) {
        front = 0;
        rear = 0;
    }
    else {
        rear = (rear + 1) % qn;
    }

    queueArr[rear] = value;
}

int dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty (Underflow)" << endl;
        return -1;
    }

    int value = queueArr[front];

    if (front == rear) {
        front = -1;
        rear = -1;
    }
    else {
        front = (front + 1) % qn;
    }

    return value;
}

int getFront() {
    if (isQueueEmpty()) {
        cout << "Queue is Empty" << endl;
        return -1;
    }
    return queueArr[front];
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "No devices waiting." << endl;
        return;
    }

    cout << "Waiting devices: ";
    int i = front;
    while (true) {
        cout << queueArr[i] << " ";
        if (i == rear)
            break;
        i = (i + 1) % qn;
    }
    cout << endl;
}

struct node {
    int planId;
    int assetId;
    string details;
    struct node *next;
};

struct node *head = NULL;

struct node* searchlist(int key) {
    struct node *temp = head;
    while (temp != NULL) {
        if (temp->planId == key)
            return temp;
        temp = temp->next;
    }
    return NULL;
}

void insertatend(int planId, int assetId, string details) {
    struct node *lk = new node;
    lk->planId = planId;
    lk->assetId = assetId;
    lk->details = details;
    lk->next = NULL;

    if (head == NULL) {
        head = lk;
    } else {
        struct node *linkedlist = head;
        while (linkedlist->next != NULL)
            linkedlist = linkedlist->next;
        linkedlist->next = lk;
    }
}

void deletenode(int key) {
    struct node *temp = head, *prev = NULL;
    if (temp != NULL && temp->planId == key) {
        head = temp->next;
        delete temp;
        return;
    }

    while (temp != NULL && temp->planId != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) return;

    prev->next = temp->next;
    delete temp;
}

void printList() {
    struct node *p = head;
    if (p == NULL) {
        cout << "The list is empty" << endl;
        return;
    }
    while (p != NULL) {
        cout << "Plan id: " << p->planId << " | Asset id: " << p->assetId << " | Details: " << p->details << endl;
        p = p->next;
    }
}

void deleteplansofasset(int assetId) {
    struct node *temp = head;
    while (temp != NULL) {
        if (temp->assetId == assetId) {
            int key = temp->planId;
            temp = temp->next;
            deletenode(key);
        } else {
            temp = temp->next;
        }
    }
}

struct Node {
    int data;
    string type;
    string issue;
    string status;
    int priority;
    Node *left, *right;

    Node(int data, string type, string issue, int priority) {
        this->data = data;
        this->type = type;
        this->issue = issue;
        this->status = "Available";
        this->priority = priority;
        left = right = NULL;
    }
};

Node* root = NULL;

Node* insert(Node* root, int data, string type, string issue, int priority) {
    if (root == NULL)
        return new Node(data, type, issue, priority);

    if (data < root->data)
        root->left = insert(root->left, data, type, issue, priority);
    else
        root->right = insert(root->right, data, type, issue, priority);

    return root;
}

Node* search(Node* root, int key) {
    if (root == NULL) return NULL;

    if (root->data == key) return root;

    if (key > root->data)
        return search(root->right, key);
    else
        return search(root->left, key);
}

Node* getSuccessor(Node* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

Node* delNode(Node* root, int x) {
    if (root == NULL)
        return root;

    if (root->data > x)
        root->left = delNode(root->left, x);
    else if (root->data < x)
        root->right = delNode(root->right, x);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* succ = getSuccessor(root);
        root->data = succ->data;
        root->type = succ->type;
        root->issue = succ->issue;
        root->status = succ->status;
        root->priority = succ->priority;
        root->right = delNode(root->right, succ->data);
    }
    return root;
}

void showDevice(Node* node) {
    cout << node->data << " | " << node->type << " | " << node->issue << " | " << node->status << " | Priority: " << node->priority << endl;
}

void inorderTraversal(Node* root) {
    if (root == NULL)
        return;

    inorderTraversal(root->left);
    showDevice(root);
    inorderTraversal(root->right);
}

void preorderTraversal(Node* root) {
    if (root == NULL)
        return;

    showDevice(root);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

int countNodes(Node* root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void copyToArray(Node* root, int ids[], int priorities[], int &i) {
    if (root == NULL)
        return;

    copyToArray(root->left, ids, priorities, i);
    ids[i] = root->data;
    priorities[i] = root->priority;
    i++;
    copyToArray(root->right, ids, priorities, i);
}

void bubbleSort(int ids[], int priorities[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (priorities[j] < priorities[j + 1]) {
                swap(priorities[j], priorities[j + 1]);
                swap(ids[j], ids[j + 1]);
            }
        }
    }
}

void displayByPriority(Node* root) {
    int ids[100], priorities[100];
    int i = 0;

    if (root == NULL) {
        cout << "No devices\n";
        return;
    }

    copyToArray(root, ids, priorities, i);
    bubbleSort(ids, priorities, i);

    for (int j = 0; j < i; j++) {
        showDevice(search(root, ids[j]));
    }
}

int main() {
    int choice, id, priority, planId;
    string type, issue, details;
    Node* d;
    struct node* p;

    do {
        cout << "\n================================\n";
        cout << "   DEVICE MAINTENANCE SCHEDULER\n";
        cout << "================================\n\n";
        cout << "1. Add New Device\n";
        cout << "2. Delete Device\n";
        cout << "3. Search Device\n";
        cout << "4. Display All Devices\n";
        cout << "5. Add Device to Maintenance Queue\n";
        cout << "6. View Waiting Devices\n";
        cout << "7. Process Next Device\n";
        cout << "8. View Completed Maintenance\n";
        cout << "9. Undo Last Completed Maintenance\n";
        cout << "10. Add Maintenance Plan\n";
        cout << "11. Delete Maintenance Plan\n";
        cout << "12. Search Maintenance Plan\n";
        cout << "13. Display All Maintenance Plans\n";
        cout << "14. Display Devices Sorted by Priority\n";
        cout << "15. Display BST Traversals\n";
        cout << "16. Exit\n\n";
        cout << "Enter Your Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1:
                cout << "Enter asset id: ";
                cin >> id;
                if (id <= 0)
                    cout << "Invalid asset id\n";
                else if (search(root, id) != NULL)
                    cout << "Error: Asset ID already exists!\n";
                else if (countNodes(root) == 100)
                    cout << "Device list is full\n";
                else {
                    cout << "Enter device type: ";
                    getline(cin >> ws, type);
                    cout << "Enter issue: ";
                    getline(cin >> ws, issue);
                    cout << "Enter priority (1 = Low, 2 = Medium, 3 = High): ";
                    cin >> priority;
                    if (priority < 1 || priority > 3)
                        cout << "Invalid priority\n";
                    else {
                        root = insert(root, id, type, issue, priority);
                        cout << "Device added\n";
                    }
                }
                break;
            case 2:
                cout << "Enter asset id: ";
                cin >> id;
                d = search(root, id);
                if (d == NULL)
                    cout << "Device not found!\n";
                else if (d->status == "Waiting")
                    cout << "Device is waiting in the queue, cannot delete it\n";
                else {
                    deleteplansofasset(id);
                    root = delNode(root, id);
                    cout << "Device deleted\n";
                }
                break;
            case 3:
                cout << "Enter asset id: ";
                cin >> id;
                d = search(root, id);
                if (d == NULL)
                    cout << "Device not found!\n";
                else
                    showDevice(d);
                break;
            case 4:
                if (root == NULL)
                    cout << "No devices\n";
                else
                    inorderTraversal(root);
                break;
            case 5:
                cout << "Enter asset id: ";
                cin >> id;
                d = search(root, id);
                if (d == NULL)
                    cout << "Device not found!\n";
                else if (d->status == "Waiting")
                    cout << "Device is already waiting!\n";
                else if (isQueueFull())
                    cout << "Queue is Full (Overflow)\n";
                else {
                    enqueue(id);
                    d->status = "Waiting";
                    cout << "Device added to the queue\n";
                }
                break;
            case 6:
                displayQueue();
                if (!isQueueEmpty()) {
                    cout << "Next device: " << getFront() << endl;
                    cout << "Total waiting: " << queueSize() << endl;
                }
                break;
            case 7:
                if (isQueueEmpty())
                    cout << "No devices waiting\n";
                else if (isStackFull())
                    cout << "Stack is Full, cannot service more devices\n";
                else {
                    id = dequeue();
                    d = search(root, id);
                    if (d == NULL)
                        cout << "Device not found!\n";
                    else {
                        d->status = "Completed";
                        push(id);
                        cout << "Maintenance finished for device " << id << endl;
                    }
                }
                break;
            case 8:
                displayStack();
                if (!isStackEmpty()) {
                    cout << "Last completed: " << peek() << endl;
                    cout << "Total completed: " << stackSize() << endl;
                }
                break;
            case 9:
                if (isStackEmpty())
                    cout << "No completed service to undo\n";
                else if (isQueueFull())
                    cout << "Queue is Full, cannot undo\n";
                else {
                    id = pop();
                    d = search(root, id);
                    if (d == NULL || d->status != "Completed")
                        cout << "Cannot undo this service\n";
                    else {
                        d->status = "Waiting";
                        enqueue(id);
                        cout << "Service undone, device is waiting again\n";
                    }
                }
                break;
            case 10:
                cout << "Enter plan id: ";
                cin >> planId;
                if (planId <= 0)
                    cout << "Invalid plan id\n";
                else if (searchlist(planId) != NULL)
                    cout << "Plan id already registered\n";
                else {
                    cout << "Enter asset id: ";
                    cin >> id;
                    if (search(root, id) == NULL)
                        cout << "Device not found!\n";
                    else {
                        cout << "Enter plan details: ";
                        getline(cin >> ws, details);
                        insertatend(planId, id, details);
                        cout << "Plan added\n";
                    }
                }
                break;
            case 11:
                cout << "Enter plan id: ";
                cin >> planId;
                if (searchlist(planId) == NULL)
                    cout << "Plan not found\n";
                else {
                    deletenode(planId);
                    cout << "Plan deleted\n";
                }
                break;
            case 12:
                cout << "Enter plan id: ";
                cin >> planId;
                p = searchlist(planId);
                if (p == NULL)
                    cout << "Plan not found\n";
                else
                    cout << "Plan id: " << p->planId << " | Asset id: " << p->assetId << " | Details: " << p->details << endl;
                break;
            case 13:
                printList();
                break;
            case 14:
                displayByPriority(root);
                break;
            case 15:
                if (root == NULL)
                    cout << "No devices\n";
                else {
                    cout << "Inorder:\n";
                    inorderTraversal(root);
                    cout << "Preorder:\n";
                    preorderTraversal(root);
                }
                break;
            case 16:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid Choice! Please try again.\n";
        }
    } while (choice != 16);

    return 0;
}