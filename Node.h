#ifndef NODE_H
#define NODE_H

#include "Student.h"

class Node
{
public:
  Node(Student* newStudent);//takes ownership of a student allocated with new; starts with no next node
  ~Node();//deletes this node's student; the rest of the list stays in place

  Node* getNext();//returns the next node, or nullptr at the end of the list
  Student* getStudent();//returns the stored student for use while this node exists
  void setNext(Node* nextNode);//links to nextNode, or ends the list if given nullptr

  Node(const Node&) = delete;//each student belongs to one node
  Node& operator=(const Node&) = delete;

private:
  Student* student;
  Node* next;
};

#endif
