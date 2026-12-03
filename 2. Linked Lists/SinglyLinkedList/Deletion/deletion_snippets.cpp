#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) {
        data = val;
        next = nullptr;
    }
};

void deleteBeginning(Node*& head) {
    // TODO: Implement deletion at the beginning
    Node* temp = head;
    if(head==NULL){
        cout<<"List empty";
        return;
    }
    head = head->next;
    delete temp;
    

}

void deleteEnd(Node*& head) {
    Node* temp = head;
    if(head==NULL){
        cout<<"List empty";
        return;
    }
    if(head->next == NULL){
        delete head;
        head = NULL;
        return;
    }
    while(temp->next->next!=NULL){
        temp = temp->next;
    }
    
    delete temp->next;
    temp->next = NULL;
}

void deletePosition(Node*& head, int pos) {
    if(pos<1||head==NULL){
        cout<<"Invalid position or empty list";
        return;
    }
    if(pos==1){
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    Node *temp = head;
    for(int i = 1;i<pos-1&&temp!=NULL;i++){
        temp = temp->next;
    }
    if(temp==NULL||temp->next == NULL){
        cout<<"Position out of bounds";
        return;
    }
    Node* nodeToDelete = temp->next;
    temp->next = temp->next->next;
    delete nodeToDelete;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != nullptr) {
        cout << temp->data << " -> ";
        temp = temp->next;
    }
    cout << "NULL" << endl;
}

int main() {
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);

    cout << "Initial List: ";
    printList(head);

    deleteBeginning(head);
    cout << "After deleteBeginning: ";
    printList(head);

    deleteEnd(head);
    cout << "After deleteEnd: ";
    printList(head);

    deletePosition(head, 2);
    cout << "After deletePosition(2): ";
    printList(head);

    return 0;
}
