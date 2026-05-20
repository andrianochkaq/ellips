#pragma once
#include <iostream>

using namespace std;

template <typename T>
class List {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;

            Node(const T& d)
            : data(d), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t size;

public:

        class Iterator {
        private:
            Node* current;

        public:
            Iterator(Node* n)
                : current(n) {}

            T& operator*() {
                return current->data;
            }

            Iterator& operator++() {
                current = current->next;
                return *this;
            }

            bool operator!=(const Iterator& other) {
                return current != other.current;
            }

            bool operator==(const Iterator& other) {
                return current == other.current;
            }

            friend class List;
    };

    // КОНСТРУКТОР
    List()
        : head(nullptr), tail(nullptr), size(0) {}

    // ДЕСТРУКТОР
    ~List() {
        Node* cur = head;

        while (cur) {
            Node* tmp = cur;
            cur = cur->next;
            delete tmp;
        }
    }

    // КОНСТРУКТОР КОПІЮВАННЯ
    List(const List& other)
        : head(nullptr), tail(nullptr), size(0) {

        for (Node* cur = other.head; cur; cur = cur->next) {
            push_back(cur->data);
        }
    }

    // MOVE CONSTRUCTOR
    List(List&& other) noexcept
        : head(other.head),
        tail(other.tail),
        size(other.size) {

        other.head = nullptr;
        other.tail = nullptr;
        other.size = 0;
    }

    // COPY OPERATOR
    List& operator=(const List& other) {

        if (this != &other) {

            while (head) {
                Node* tmp = head;
                head = head->next;
                delete tmp;
            }

            tail = nullptr;
            size = 0;

            for (Node* cur = other.head; cur; cur = cur->next) {
                push_back(cur->data);
            }
        }

        return *this;
    }

    // MOVE OPERATOR
    List& operator=(List&& other) noexcept {

        if (this != &other) {

            while (head) {
                Node* tmp = head;
                head = head->next;
                delete tmp;
            }

            head = other.head;
            tail = other.tail;
            size = other.size;

            other.head = nullptr;
            other.tail = nullptr;
            other.size = 0;
        }

        return *this;
    }

    // ДОДАТИ В КІНЕЦЬ
    void push_back(const T& value) {

        Node* n = new Node(value);

        if (!head) {
            head = tail = n;
        }
        else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }

        size++;
    }

    // ПОЧАТОК
    Iterator begin() {
        return Iterator(head);
    }

    // КІНЕЦЬ
    Iterator end() {
        return Iterator(nullptr);
    }

    // ВИДАЛЕННЯ
    void remove(Iterator it) {

        Node* node = it.current;

        if (!node)
            return;

        if (node->prev)
            node->prev->next = node->next;
        else
            head = node->next;

        if (node->next)
            node->next->prev = node->prev;
        else
            tail = node->prev;

        delete node;
        size--;
    }

    // СОРТУВАННЯ
    template <typename Compare>
    void sort(Compare comp) {

        for (Node* i = head; i; i = i->next) {

            for (Node* j = i->next; j; j = j->next) {

                if (comp(j->data, i->data)) {
                    swap(i->data, j->data);
                }
            }
        }
    }

};
//
//SRP — Single Responsibility Principle
//В чому проявляється
//Клас List :займається лише логікою списку.Його відповідальність : керування елементами списку.
//
//
//2. OCP — Open / Closed Principle
//Суть
//Клас :відкритий до розширення;закритий до модифікації.(Сортування через компаратор)
//
//3. DIP — Dependency Inversion Principle.Частково проявляється через :
//template <typename Compare>Список не залежить від конкретного алгоритму порівняння.Він залежить від абстракції :“є функція, яка може порівняти два елементи”.