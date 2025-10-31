#include <iostream>
using namespace std;

class Node {
public:
    int patientID;
    Node* prev;
    Node* next;

    Node(int id) {
        patientID = id;
        prev = next = NULL;
    }
};

class Emergency {
    Node* head;
    Node* tail;

public:
    Emergency() {
        head = tail = NULL;
    }

    void insertAtBeginning(int id) {
        Node* newNode = new Node(id);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        cout << "serious patient " << id << " added first.";
    }

    void insertAtEnd(int id) {
        Node* newNode = new Node(id);
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        cout << "Patient " << id << " added at the end."<<endl;
    }

    void insertAtPosition(int id, int pos) {
        if (pos <= 1) {
            insertAtBeginning(id);
            return;
        }

        Node* newNode = new Node(id);
        Node* temp = head;
        int index = 1;

        while (temp && index < pos - 1) {
            temp = temp->next;
            index++;
        }

        if (!temp) {
            cout << "adding patient at the end."<<endl;
            insertAtEnd(id);
            return;
        }

        if (!temp->next) {
            insertAtEnd(id);
        } else {
            newNode->next = temp->next;
            newNode->prev = temp;
            temp->next->prev = newNode;
            temp->next = newNode;
            cout << "Patient " << id << " placed at position " << pos << " ";
        }
    }

    void deleteFromBeginning() {
        if (!head) {
            cout << "No patient to remove.";
            return;
        }

        Node* temp = head;
        if (head == tail) {
            head = tail = NULL;
        } else {
            head = head->next;
            head->prev = NULL;
        }

        cout << "Patient " << temp->patientID << " treated and removed.";
        delete temp;
    }

    void showForward() {
        Node* temp = head;
        cout << "emergency (Front to End): ";
        while (temp) {
            cout << temp->patientID << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void showBackward() {
        Node* temp = tail;
        cout << "emergency (End to Front): ";
        while (temp) {
            cout << temp->patientID << " ";
            temp = temp->prev;
        }
        cout << endl;
    }

    int headID() { return head ? head->patientID : -1; }
    int tailID() { return tail ? tail->patientID : -1; }
};

int main() {
    Emergency q;

    q.insertAtEnd(101);
    q.insertAtEnd(102);
    q.insertAtBeginning(200);
    q.insertAtPosition(150, 2);
    q.deleteFromBeginning();
    q.insertAtEnd(300);

    cout << "Final Queue:";
    q.showForward();
    q.showBackward();

    cout <<   "Head: " << q.headID();
    cout <<   "Tail: " << q.tailID() << endl;

    return 0;
}


