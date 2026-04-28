#include "node.h"

Node* buildTree(uint64_t* counts) {
  // WRITE ME!
  priority_queue_t pq;
  for (int i = 0; i < 257; i++) {  // 所有节点加入队列
    if (counts[i] > 0) {
      pq.push(new Node(i, counts[i]));
    }
  }
  while (pq.size() > 1) {
    Node* node1 = pq.top();
    pq.pop();
    Node* node2 = pq.top();
    pq.pop();
    pq.push(new Node(node1, node2));
  }
  return pq.top();
}
