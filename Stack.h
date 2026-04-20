#pragma once

#include <iostream>

using namespace std;

template <typename T>

// ÎÁÚßÂËÅÍÈÅ ÊËÀÑÑÀ// 

class Stack
{
public:
    Stack() : top(nullptr), size(0) {}
    ~Stack() {
        Clear();
    }
    bool IsEmpty() const { return size == 0; }
    void Clear();
    void Push(T value);
    void Pop();
    T& Top();
    void Print() const;
    size_t GetSize() { return size; }
private:
    struct Node {
        T data;
        Node* pNext;
        Node(T value = 0.0, Node* nxt = nullptr) {
            this->data = value;
            this->pNext = nxt;
        }
    };
    Node* top;
    size_t size = 0;
};

template <typename T>
void Stack<T>::Clear() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->pNext;
        delete temp;
    }
    size = 0;
}

template <typename T>
void Stack<T>::Push(T value) {
    Node* newNode = new Node(value, top);
    top = newNode;
    size++;
}

template <typename T>
void Stack<T>::Pop() {
    if (IsEmpty()) {
        return;
    }
    Node* current = top;
    top = top->pNext;
    delete current;
    size--;
}

template <typename T>
T& Stack<T>::Top() {
    if (IsEmpty()) {
        throw runtime_error("Stack is empty!");
    }
    return top->data;
}

template <typename T>
void Stack<T>::Print() const {
    if (IsEmpty()) {
        cout << "Stack is empty!" << endl;
        return;
    }
    Node* current = top;
    cout << "Stack: ";
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->pNext;
    }
    cout << endl;
}
