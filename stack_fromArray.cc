#include <iostream>
#include <array>
#include <stdexcept>

using namespace std;

template <typename T, size_t Capacity>
class Stack {
private:
    array<T, Capacity> elements{};
    size_t topIndex = 0;  // Points to next free slot

public:
    bool isEmpty() const {
        return topIndex == 0;
    }

    bool isFull() const {
        return topIndex == Capacity;
    }

    size_t size() const {
        return topIndex;
    }

    constexpr size_t capacity() const {
        return Capacity;
    }

    void push(const T& value) {
        if (isFull()) {
            throw overflow_error("Stack overflow: cannot push into a full stack.");
        }
        elements[topIndex++] = value;
    }

    T pop() {
        if (isEmpty()) {
            throw underflow_error("Stack underflow: cannot pop from an empty stack.");
        }
        return elements[--topIndex];
    }

    const T& peek() const {
        if (isEmpty()) {
            throw underflow_error("Stack is empty: nothing to peek.");
        }
        return elements[topIndex - 1];
    }

    void display() const {
        if (isEmpty()) {
            cout << "[empty]" << endl;
            return;
        }

        cout << "Top -> ";
        for (size_t i = topIndex; i > 0; --i) {
            cout << elements[i - 1];
            if (i > 1) {
                cout << " | ";
            }
        }
        cout << " <- Bottom" << endl;
    }
};

int main() {
    try {
        // Example 1: stack of integers
        Stack<int, 5> intStack;
        intStack.push(10);
        intStack.push(20);
        intStack.push(30);

        cout << "Integer stack:" << endl;
        intStack.display();
        cout << "Top element: " << intStack.peek() << endl;
        cout << "Popped: " << intStack.pop() << endl;
        cout << "Size after pop: " << intStack.size() << "\n\n";

        // Example 2: stack of strings
        Stack<string, 3> stringStack;
        stringStack.push("apple");
        stringStack.push("banana");

        cout << "String stack:" << endl;
        stringStack.display();
        cout << "Top element: " << stringStack.peek() << endl;

        // Demonstrate overflow
        stringStack.push("cherry");
        // Next line will throw overflow_error
        // stringStack.push("date");

    } catch (const exception& ex) {
        cerr << "Error: " << ex.what() << endl;
    }

    return 0;
}
