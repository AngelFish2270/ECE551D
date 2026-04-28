#ifndef BSTSET_H
#define BSTSET_H

#include <stdexcept>

#include "set.h"

template <typename T>
class BstSet : public Set<T> {
 private:
  class Node {
   public:
    T data;
    Node* left;
    Node* right;
    Node() : data(T()), left(NULL), right(NULL) {};
    Node(const T& t, Node* l = NULL, Node* r = NULL) : data(t), left(l), right(r) {}
  };
  Node* root;
  size_t size;

  void destroy(Node* current) {
    if (current != NULL) {
      destroy(current->left);
      destroy(current->right);
      delete current;
    }
  }

  Node* copyTree(const Node* current) {
    if (current == NULL) {
      return NULL;
    }
    Node* newNode = new Node(current->data);
    newNode->left = copyTree(current->left);
    newNode->right = copyTree(current->right);
    return newNode;
  }

  Node* addHelper(Node* current, const T& data) {
    if (current == NULL) {
      Node* ans = new Node(data);
      size++;
      return ans;
    }
    if (data < current->data) {
      Node* newLeft = addHelper(current->left, data);
      current->left = newLeft;
    } else if (data > current->data) {
      Node* newRight = addHelper(current->right, data);
      current->right = newRight;
    } else {
      return current;
    }
    return current;
  }

  Node* removeHelper(Node* current, const T& data) {
    if (current == NULL) return NULL;
    if (data < current->data) {
      current->left = removeHelper(current->left, data);
    } else if (data > current->data) {
      current->right = removeHelper(current->right, data);
    } else {                        // 找到要删除的节点
      if (current->left == NULL) {  // case 1: 无左子节点
        Node* temp = current->right;
        delete current;
        size--;
        return temp;
      } else if (current->right == NULL) {  // case 2: 无右子节点
        Node* temp = current->left;
        delete current;
        size--;
        return temp;
      } else {                                                         // case 3: 有两个子节点
        Node* minNode = findMinNode(current->right);                   // 找到右子树的最小值节点
        current->data = minNode->data;                                 // 用找到的节点替换当前节点
        current->right = removeHelper(current->right, minNode->data);  // 删除右子树中的最小值节点
      }
    }
    return current;
  }

  Node* findMinNode(Node* node) const {
    while (node != NULL && node->left != NULL) {
      node = node->left;
    }
    return node;
  }

 public:
  BstSet() : root(NULL), size(0) {}

  virtual ~BstSet() { destroy(root); }

  BstSet(const BstSet& rhs) : root(NULL), size(0) {
    root = copyTree(rhs.root);
    size = rhs.size;
  }

  BstSet& operator=(const BstSet& rhs) {
    if (this != &rhs) {
      destroy(root);
      root = copyTree(rhs.root);
      size = rhs.size;
    }
    return *this;
  }

  virtual void add(const T& data) { root = addHelper(root, data); }

  virtual void remove(const T& data) { root = removeHelper(root, data); }

  virtual bool contains(const T& data) const {
    Node* current = root;
    while (current != NULL) {
      if (data == current->data) {
        return true;
      } else if (data < current->data) {
        current = current->left;
      } else {
        current = current->right;
      }
    }
    return false;
  }
};
#endif
