#pragma once

#include <iostream>

using namespace std;

template <typename T>

// ќЅЏя¬Ћ≈Ќ»≈  Ћј——ј// 

class List
{
public:
    List() {
        this->head = nullptr;
        this->tail = nullptr;
        size = 0;
    }
    ~List() {
        Clear();
    }

    bool IsEmpty() const;
    void Clear();
    void PushBack(T value);
    void PushFront(T value);
    void PopBack();
    void PopFront();
    size_t GetSize() const { return size; }
    void Print() const;

private:
    struct Node {
        T data;
        Node* pNext;
        Node* pPrev;

        Node(T value = 0.0, Node* nxt = nullptr, Node* prv = nullptr) {
            this->data = value;
            this->pNext = nxt;
            this->pPrev = prv;
        }
    };

    Node* head;
    Node* tail;
    size_t size;
};


// –≈јЋ»«ј÷»я ћ≈“ќƒќ¬ //

template <typename T>
bool List<T>::IsEmpty() const {
    if (size == 0) {
        return true;
    }
    else {
        return false;
    }
}

template <typename T>
void List<T>::Clear() {
    while (head != nullptr) {              //удалить список
        Node* temp = head;
        head = head->pNext;
        delete temp;
    }
    tail = nullptr;
    size = 0;
}

template <typename T>
void List<T>::PushBack(T value) {                  //добавить в конец
    Node* newNode = new Node(value);
    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        tail->pNext = newNode;
        newNode->pPrev = tail;
        tail = newNode;
    }
    size++;
}

template <typename T>
void List<T>::PushFront(T value) {                       // добавить в начало
    Node* newNode = new Node(value);
    if (head == nullptr) {
        head = tail = newNode;
    }
    else {
        head->pPrev = newNode;
        newNode->pNext = head;
        head = newNode;
    }
    size++;
}


template <typename T>
void List<T>::PopBack() {                 // удалить конце
    if (IsEmpty()) { 
        return;
    }
    if (size == 1) {
        delete head;
        head = tail = nullptr;
        size = 0;
    }
    else {
        Node* cur = tail;
        tail = tail->pPrev;
        tail->pNext = nullptr;
        delete cur;
        size--;
    }
}

template <typename T>
void List<T>::PopFront() {                  //удалить начало
    if (IsEmpty()) {
        return;
    }
    if (size == 1) {
        delete head;
        head = tail = nullptr;
        size = 0;
    }
    else {
        Node* cur = head;
        head = head->pNext;
        head->pPrev = nullptr;
        delete cur;
        size--;
    }
}

template <typename T>
void List<T>::Print()const {                             //вывести элементы
    if (IsEmpty()) {
        cout << "List is empty!" << endl;
        return;
    }
    Node* current = head;
    while (current != 0) {
        cout << current->data << '\t';
        current = current->pNext;
    }
    cout << endl;
}