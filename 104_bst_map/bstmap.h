#ifndef BSTMAP_H
#define BSTMAP_H
#include <stdexcept>

#include "map.h"

template <typename K, typename V>
class BstMap : public Map<K, V> {
 private:
  class Node {
   public:
    K key;
    V value;
    Node* left;
    Node* right;
    Node() : key(K()), value(V()), left(NULL), right(NULL) {};
    Node(const K& k, const V& v, Node* l = NULL, Node* r = NULL) : key(k), value(v), left(l), right(r) {}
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
    Node* newNode = new Node(current->key, current->value);
    newNode->left = copyTree(current->left);
    newNode->right = copyTree(current->right);
    return newNode;
  }

  Node* addHelper(Node* current, const K& key, const V& value) {
    if (current == NULL) {
      Node* ans = new Node(key, value);
      size++;
      return ans;
    }
    if (key < current->key) {
      Node* newLeft = addHelper(current->left, key, value);
      current->left = newLeft;
    } else if (key > current->key) {
      Node* newRight = addHelper(current->right, key, value);
      current->right = newRight;
    } else {
      current->value = value;
      return current;
    }
    return current;
  }

  Node* removeHelper(Node* current, const K& key) {
    if (current == NULL) return NULL;
    if (key < current->key) {
      current->left = removeHelper(current->left, key);
    } else if (key > current->key) {
      current->right = removeHelper(current->right, key);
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
      } else {                                        // case 3: 有两个子节点
        Node* minNode = findMinNode(current->right);  // 找到右子树的最小值节点
        current->key = minNode->key;                  // 用找到的节点替换当前节点
        current->value = minNode->value;
        current->right = removeHelper(current->right, minNode->key);  // 删除右子树中的最小值节点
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
  BstMap() : root(NULL), size(0) {}

  virtual ~BstMap() { destroy(root); }

  BstMap(const BstMap& rhs) : root(NULL), size(0) {
    root = copyTree(rhs.root);
    size = rhs.size;
  }

  BstMap& operator=(const BstMap& rhs) {
    if (this != &rhs) {
      destroy(root);
      root = copyTree(rhs.root);
      size = rhs.size;
    }
    return *this;
  }

  virtual void add(const K& key, const V& value) { root = addHelper(root, key, value); }

  virtual void remove(const K& key) { root = removeHelper(root, key); }

  virtual const V& lookup(const K& key) const throw(std::invalid_argument) {
    Node* current = root;
    while (current != NULL) {
      if (key == current->key) {
        return current->value;
      } else if (key < current->key) {
        current = current->left;
      } else {
        current = current->right;
      }
    }
    throw std::invalid_argument("Key not found");
  }
};
#endif
