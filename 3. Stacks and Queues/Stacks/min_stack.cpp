#include <iostream>
#include <stack>
using namespace std;

class MinStack {
    stack<int> mainStack;
    stack<int> minStack;

public:
    void push(int val) {
        mainStack.push(val);
        if (minStack.empty() || val <= minStack.top()) {
            minStack.push(val);
        }
    }

    void pop() {
        if (mainStack.empty()) return;
        if (mainStack.top() == minStack.top()) {
            minStack.pop();
        }
        mainStack.pop();
    }

    int top() {
        return mainStack.empty() ? -1 : mainStack.top();
    }

    int getMin() {
        return minStack.empty() ? -1 : minStack.top();
    }
};

int main() {
    MinStack ms;
    ms.push(15);
    ms.push(20);
    ms.push(10);
    ms.push(30);

    cout << "Current minimum: " << ms.getMin() << endl; // 10
    ms.pop(); // pop 30
    ms.pop(); // pop 10
    cout << "Minimum after popping: " << ms.getMin() << endl; // 15

    return 0;
}
