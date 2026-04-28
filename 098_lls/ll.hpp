#ifndef __LL_HPP__
#define __LL_HPP__

#include <assert.h>

#include <algorithm>
#include <cstdlib>
#include <exception>
using namespace std;

template <typename T>
class LinkedList {
 private:
  class Node {
   public:
    T data;
    Node* next;
    Node* prev;
    Node() : data(0), next(NULL), prev(NULL) {};
    Node(T d, Node* n, Node* p) : data(d), next(n), prev(p) {};
  };
  Node* head;
  Node* tail;
  int size;

 public:
  LinkedList() : head(NULL), tail(NULL), size(0) {}
  LinkedList(const LinkedList& rhs) : head(NULL), tail(NULL), size(0) {
    Node* current = rhs.head;
    while (current != NULL) {
      addBack(current->data);
      current = current->next;
    }
  }
  LinkedList& operator=(const LinkedList& rhs) {
    if (this != &rhs) {
      LinkedList temp(rhs);
      swap(head, temp.head);
      swap(tail, temp.tail);
      swap(size, temp.size);
    }
    return *this;
  }
  ~LinkedList() {
    while (head != NULL) {
      Node* temp = head->next;
      delete head;
      head = temp;
    }
  }

  void addFront(const T& item) {
    Node* newNode = new Node(item, head, NULL);
    if (head != NULL) {
      head->prev = newNode;
    } else {
      tail = newNode;
    }
    head = newNode;
    size++;
  }
  void addBack(const T& item) {
    Node* newNode = new Node(item, NULL, tail);
    if (tail != NULL) {
      tail->next = newNode;
    } else {
      head = newNode;
    }
    tail = newNode;
    size++;
  }
  bool remove(const T& item) {
    Node* current = head;
    while (current != NULL) {
      if (current->data == item) {
        if (current->prev != NULL) {
          current->prev->next = current->next;
        } else {
          head = current->next;
        }
        if (current->next != NULL) {
          current->next->prev = current->prev;
        } else {
          tail = current->prev;
        }
        delete current;
        size--;
        return true;
      }
      current = current->next;
    }
    return false;
  }

  class LinkedListException : public std::exception {
   public:
    virtual const char* what() const throw() { return "The requested item does not exist."; }
  };
  T& operator[](int index) { return const_cast<T&>(static_cast<const LinkedList&>(*this)[index]); }
  const T& operator[](int index) const {
    if (index < 0 || index >= size) {
      throw LinkedListException();
    }
    Node* current = head;
    for (int i = 0; i < index && current != NULL; i++) {
      current = current->next;
    }
    if (current == NULL) {
      throw LinkedListException();
    }
    return current->data;
  }
  int find(const T& item) const {
    Node* current = head;
    int index = 0;
    while (current != NULL) {
      if (current->data == item) {
        return index;
      }
      current = current->next;
      index++;
    }
    return -1;
  }
  int getSize() const { return size; }
  void reverse() {
    Node* prev = NULL;
    while (head->next) {
      Node* temp = head->next;
      head->next = prev;
      prev = head;
      head = temp;
    }
    head->next = prev;
  }
};

#endif
