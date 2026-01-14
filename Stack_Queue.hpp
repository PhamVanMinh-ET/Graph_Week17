#pragma once

template <class T>
class Stack {
	T* data;
	int capacity;
	int top{ -1 };

public:
	Stack(int size = 100) : capacity(size), data(new T[size]) {};
	~Stack() { delete[] data; }
public:

	void Push(const T& value) { data[++top] = value; }

	T Pop() { return data[top--]; }

	T& Peek() { return data[top]; }

	bool IsEmpty() const { return top < 0; }

	bool IsFull() const { return Count() == capacity; }

	int Count() const { return top + 1; }
};

template <class T>
class Queue {
	T* data;
	int capacity;
	int front{ 0 }, rear{ 0 };
	int count;
public:
	Queue(int size = 100) : capacity(size), data(new T[size]), count(0) {};
	~Queue() { delete[] data; }
public:
	bool IsEmpty() const{ return count == 0; }

	T Front() const { return data[front]; }
	T Rear() const { return data[rear]; }

	void Enqueue(const T& value) {
		data[rear] = value;
		++rear;
		if (rear == capacity) rear = 0;
		count++;
	}

	T Dequeue() {
		int f = front;
		if (++front == capacity) front = 0;
		count--;
		return data[f];
	}
	// IsEmpty, IsFull (Queue quay vòng), Count
};