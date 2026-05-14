#include <iostream>
using namespace std;

struct Node {
    int data;
    int priority;
    Node* next;
};

class Queue {
    Node* front;
    Node* rear;

public:
    Queue() {
        front = NULL;
        rear = NULL;
    }

    void enqueue(int val, int prio) {
        Node* temp = new Node;
        temp->data = val;
        temp->priority = prio;
        temp->next = NULL;

        if (front == NULL) {
            front = rear = temp;
            return;
        }


        if (prio < front->priority) {
            temp->next = front;
            front = temp;
            return;
        }

        Node* curr = front;
        while (curr->next != NULL && curr->next->priority <= prio) {
            curr = curr->next;
        }

        temp->next = curr->next;
        curr->next = temp;


        if (temp->next == NULL) {
            rear = temp;
        }
    }

    void dequeue() {
        if (front == NULL) {
            cout << "Queue is empty!" << endl;
            return;
        }
        Node* temp = front;
        front = front->next;

        if (front == NULL)
            rear = NULL;

        delete temp;
    }

    int peek() {
        if (front != NULL) return front->data;
        return -1;
    }

    void print() {
        Node* curr = front;
        cout << "\n Queue (element:priority): " << endl;
        while (curr != NULL) {
            cout << curr->data << ":" << curr->priority << "  " << endl;
            curr = curr->next;
        }
        cout << endl;
    }
};

int main() {
    Queue q;

    q.enqueue(10, 3);
    q.enqueue(20, 1);
    q.enqueue(30, 2);
    q.enqueue(40, 1);
    q.enqueue(50, 4);

    q.print();

    cout << "Front: " << q.peek() << endl;

    q.dequeue();
    q.print();
    q.enqueue(60, 1);
    q.enqueue(70, 1);
    q.print();

    return 0;
}
