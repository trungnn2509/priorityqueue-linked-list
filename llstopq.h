//
// Created by Administrator on 6/18/2026.
//

#ifndef PQLLS_LLSTOPQ_H
#define PQLLS_LLSTOPQ_H
#include <bits/stdc++.h>
using namespace std;
template <typename T>
struct Node {
    T data;
    Node* next;
    Node(T val): data(val), next(NULL) {}
};
template <typename T>
class LLpriorityqueue {
    private:
    Node<T>* head;
    int size;
    public:
    LLpriorityqueue(): head(NULL), size(0) {}
    ~LLpriorityqueue() {
        while (head != NULL) {
            pop();
        }
    }
    int sizeofpq(){return size;}
    bool isempty(){return head == NULL;}
    void push(T val) {
        Node<T>* new_node = new Node<T>(val);
        if (head==NULL || val > head->data) { new_node->next = head; head = new_node; }
        else {
            Node<T>* temp = head;
            while (temp->next != NULL&&temp->next->value>= val) {
                temp = temp->next;
            }
            new_node->next = temp->next;
            temp->next = new_node;
        }
        size++;
    }
    void pop() {
        if (isempty()) { return;}
        Node<T>* temp = head;
        head = head->next;
        delete temp;
        size--;
    }
    T top() {
        if (isempty()) { return NULL; }
        return head->data;
    }
    void travel() {
        if (isempty()) { return; }
        Node<T>* temp = head;
        while (temp->next != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
    }
    bool remove(T value) {
        if (isempty()) { return false; }
        if (value==head->data) {
            Node<T>* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        Node<T>* curr = head;
        while (curr->next != NULL && curr->next->data != value) {
            curr = curr->next;
        }
        if (curr->next->data == value) {
            Node<T>* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            size--;
            return true;
        }
        return false;
    }
    void merge (const LLpriorityqueue<T>& other) {
        if (this == &other) {  return; }
        Node<T>* curr1 = head;
        Node<T>* curr2 = other.head;
        Node<T>* newhead = NULL;
        Node<T>* tail = NULL;
        while (curr1 != NULL && curr2 != NULL) {
            Node<T>* temp = NULL;
            if (curr1->data >= curr2->data) {
                temp = curr1;
                curr1 = curr1->next;
            }
            else {
                temp = new Node<T>(curr2->data);
                curr2 = curr2->next;
            }
            if (newhead==NULL) {
                newhead = temp;
                tail = newhead;
            }
            else {
                tail->next = temp;
                tail = tail->next;
            }
        }
        if (curr1 != NULL) {
            if (newhead == NULL) { newhead = curr1; }
            else { tail->next = curr1; }
        }
        if (curr2 != NULL) {
            while (curr2 != NULL) {
                Node<T>* newnode = new Node<T>(curr2->data);
                if (newhead==NULL) {
                    newhead = newnode;
                    tail = newnode;
                }
                else {
                    tail->next = newnode;
                    tail = tail->next;
                }
                curr2 = curr2->next;
            }
        }
        head = newhead;
        size += other.sizeofpq();
    }
};
#endif //PQLLS_LLSTOPQ_H