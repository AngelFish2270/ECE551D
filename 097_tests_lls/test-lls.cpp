#include <assert.h>

#include <cstdlib>
#include <iostream>

#include "il.hpp"

class Tester {
 public:
  // testing for default constructor is done for you
  void testDefCtor() {
    IntList il;
    assert(il.head == NULL);
    assert(il.tail == NULL);
    assert(il.getSize() == 0);
  }
  // example of another method you might want to write
  void testAddFront() {
    IntList list;
    list.addFront(1);
    assert(list.head->data == 1);
    assert(list.head->prev == nullptr);
    assert(list.head->next == nullptr);
    assert(list.tail->data == 1);
    assert(list.tail->prev == nullptr);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 1);
    list.addFront(2);
    assert(list.head->data == 2);
    assert(list.head->prev == nullptr);
    assert(list.head->next->data == 1);
    assert(list.tail->data == 1);
    assert(list.tail->prev->data == 2);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 2);
    list.addFront(3);
    assert(list.head->data == 3);
    assert(list.head->prev == nullptr);
    assert(list.head->next->data == 2);
    assert(list.tail->data == 1);
    assert(list.tail->prev->data == 2);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 3);
  }

  void testAddBack() {
    IntList list;
    list.addBack(1);
    assert(list.head->data == 1);
    assert(list.head->prev == nullptr);
    assert(list.head->next == nullptr);
    assert(list.tail->data == 1);
    assert(list.tail->prev == nullptr);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 1);
    list.addBack(2);
    assert(list.head->data == 1);
    assert(list.head->prev == nullptr);
    assert(list.head->next->data == 2);
    assert(list.tail->data == 2);
    assert(list.tail->prev->data == 1);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 2);
    list.addBack(3);
    assert(list.head->data == 1);
    assert(list.head->prev == nullptr);
    assert(list.head->next->data == 2);
    assert(list.tail->data == 3);
    assert(list.tail->prev->data == 2);
    assert(list.tail->next == nullptr);
    assert(list.getSize() == 3);
  }

  void testCopyConstructor() {
    IntList list1;
    IntList list2(list1);
    assert(list2.head == nullptr);
    assert(list2.tail == nullptr);
    assert(list2.getSize() == 0);
    IntList list3;
    list3.addBack(1);
    list3.addBack(2);
    list3.addBack(3);
    IntList list4(list3);
    assert(list4.getSize() == 3);
    assert(list4[0] == 1);
    assert(list4[1] == 2);
    assert(list4[2] == 3);
    assert(list3.head != list4.head);
    assert(list3.tail != list4.tail);
    list3.addBack(4);
    assert(list3.getSize() == 4);
    assert(list4.getSize() == 3);
  }

  void testAssignmentOperator() {
    IntList list1;
    list1.addBack(1);
    list1.addBack(2);
    list1 = list1;
    assert(list1.getSize() == 2);
    assert(list1[0] == 1);
    assert(list1[1] == 2);
    IntList list2;
    IntList list3;
    list3.addBack(3);
    list3.addBack(4);
    list3 = list2;
    assert(list3.getSize() == 0);
    assert(list3.head == nullptr);
    assert(list3.tail == nullptr);
    list3.addBack(5);
    list3.addBack(6);
    list2 = list3;
    assert(list2.getSize() == 2);
    assert(list2[0] == 5);
    assert(list2[1] == 6);
    IntList list4;
    list4.addBack(7);
    list4.addBack(8);
    list4.addBack(9);
    IntList list5;
    list5.addBack(10);
    list5 = list4;
    assert(list5.getSize() == 3);
    assert(list5[0] == 7);
    assert(list5[1] == 8);
    assert(list5[2] == 9);
    list4.addBack(11);
    assert(list4.getSize() == 4);
    assert(list5.getSize() == 3);
  }

  void testDestructor() {
    for (int i = 0; i < 10; i++) {
      IntList list;
      for (int j = 0; j < 100; j++) {
        list.addBack(j);
      }
    }
    IntList* list1 = new IntList();
    for (int i = 0; i < 5; i++) {
      list1->addBack(i);
    }
    IntList list2(*list1);
    delete list1;
    assert(list2.getSize() == 5);
    for (int i = 0; i < 5; i++) {
      assert(list2[i] == i);
    }
  }

  void testRemove() {
    IntList list1;
    assert(list1.remove(1) == false);
    assert(list1.getSize() == 0);
    IntList list2;
    list2.addBack(1);
    assert(list2.remove(1) == true);
    assert(list2.getSize() == 0);
    assert(list2.head == nullptr);
    assert(list2.tail == nullptr);
    IntList list3;
    list3.addBack(1);
    list3.addBack(2);
    list3.addBack(3);
    assert(list3.remove(1) == true);
    assert(list3.getSize() == 2);
    assert(list3[0] == 2);
    assert(list3[1] == 3);
    assert(list3.head->data == 2);
    assert(list3.head->prev == nullptr);
    IntList list4;
    list4.addBack(1);
    list4.addBack(2);
    list4.addBack(3);
    assert(list4.remove(3) == true);
    assert(list4.getSize() == 2);
    assert(list4[0] == 1);
    assert(list4[1] == 2);
    assert(list4.tail->data == 2);
    assert(list4.tail->next == nullptr);
    IntList list5;
    list5.addBack(1);
    list5.addBack(2);
    list5.addBack(3);
    assert(list5.remove(2) == true);
    assert(list5.getSize() == 2);
    assert(list5[0] == 1);
    assert(list5[1] == 3);
    assert(list5.head->next == list5.tail);
    assert(list5.tail->prev == list5.head);
    IntList list6;
    list6.addBack(1);
    list6.addBack(2);
    assert(list6.remove(3) == false);
    assert(list6.getSize() == 2);
    IntList list7;
    list7.addBack(1);
    list7.addBack(2);
    list7.addBack(1);
    list7.addBack(3);
    assert(list7.remove(1) == true);
    assert(list7.getSize() == 3);
    assert(list7[0] == 2);
    assert(list7[1] == 1);
    assert(list7[2] == 3);
    IntList list8;
    list8.addBack(1);
    list8.addBack(2);
    list8.addBack(3);
    list8.addBack(4);
    assert(list8.remove(2) == true);
    assert(list8.remove(4) == true);
    assert(list8.remove(1) == true);
    assert(list8.getSize() == 1);
    assert(list8[0] == 3);
  }
};

int main(void) {
  Tester t;
  t.testDefCtor();
  t.testAddFront();
  t.testAddBack();
  t.testCopyConstructor();
  t.testAssignmentOperator();
  t.testDestructor();
  t.testRemove();
  return EXIT_SUCCESS;
}
