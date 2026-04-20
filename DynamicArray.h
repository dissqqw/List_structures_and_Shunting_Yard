#pragma once
#include <iostream>

using namespace std;

template <typename T>

// ОБЪЯВЛЕНИЕ КЛАССА//

class DynamicArray
{
public:
	DynamicArray() {               // конструктор
		arr = nullptr;
		size = 0;
		capacity = 0;
	}

	DynamicArray(size_t size) {               // конструктор
		arr = nullptr;
		this->size = 0;
		this->capacity = size;
	}

	~DynamicArray() {             // деструктор
		delete[] arr;
	}

	void PushBack(const T &elem);
	void PopBack();
	void PrintArray();
	T& operator[](size_t index);
	void remove(size_t index);
	size_t GetSize() const;


private:
	T *arr;
	size_t size;        // сколько элементов заполнено в массиве
	size_t capacity;    // сколько свободного места для заполнения

	void resize() {
		size_t new_capacity = (capacity == 0) ? 4 : capacity * 2;   //расширение свободного места в два раза
		T* newArr = new T[new_capacity];

		for (size_t i = 0; i < size; i++) {
			newArr[i] = arr[i];
		}

		delete[] arr;
		arr = newArr;
		capacity = new_capacity;
	}
};


// РЕАЛИЗАЦИЯ МЕТОДОВ //


template <typename T>
void DynamicArray<T>::PushBack(const T &elem) {          //добавление элемента
	if (size == capacity) {
		resize();
	}
	arr[size] = elem;
	size++;
}

template <typename T>
void DynamicArray<T>::PopBack() {               //удаление последнего элемента
	if (size > 0) {
		size--;
	}
}

template <typename T>
void DynamicArray<T>::PrintArray() {                //вывод эл-ов массива
	for (int i = 0; i < size; i++) {
		cout << arr[i] << '\t';
	}
	cout << endl;
}

template <typename T>
T& DynamicArray<T>::operator[](size_t index) {             //обращение по индексу как в обычных массивах
	return arr[index];
}

template <typename T>
void DynamicArray<T>::remove(size_t index) {                 //удаление по индексу
	if (index >= size) {
		return;
	}
	// сдвиг лементов вправо
	for (size_t i = index; i < size - 1; i++) {
		arr[i] = arr[i + 1];
	}
	size--;
}

template <typename T>
size_t DynamicArray<T>::GetSize() const {    
	return size;
}