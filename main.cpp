#include <iostream>
#include <mutex>

struct Node {
    int value;
    Node* next;
    std::mutex* node_mutex;

    Node(int val) : value(val), next(nullptr), node_mutex(new std::mutex) {}
};

class FineGrainedQueue {
public:
    Node* head;

    FineGrainedQueue() {
        head = new Node(0); 
        head->next = new Node(1);
        head->next->next = new Node(2);
        head->next->next->next = new Node(3);
    }

    void insertIntoMiddle(int value, int pos) {
        if (!head) return;

        Node* prev = head;
        Node* curr = head->next;

        prev->node_mutex->lock();
        if (curr) curr->node_mutex->lock();

        int index = 1;
        while (curr && index < pos) {
            prev->node_mutex->unlock();
            prev = curr;
            curr = curr->next;
            if (curr) curr->node_mutex->lock();
            index++;
        }

        Node* newNode = new Node(value);
        newNode->next = curr;
        prev->next = newNode;

        prev->node_mutex->unlock();
        if (curr) curr->node_mutex->unlock();
    }

    void print() {
        Node* curr = head->next;
        while (curr) {
            std::cout << curr->value << " ";
            curr = curr->next;
        }
        std::cout << std::endl;
    }
};

int main() {

    setlocale(LC_ALL, "Russian");

    FineGrainedQueue queue;

    std::cout << "Исходный список: ";
    queue.print();

    queue.insertIntoMiddle(99, 2); 
    std::cout << "После вставки 99: ";
    queue.print();

    queue.insertIntoMiddle(77, 10);
    std::cout << "После вставки 77: ";
    queue.print();

    return 0;
}