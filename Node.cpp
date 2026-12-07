#include "Node.h"

Node::Node(Student* newStudent)
{
  student = newStudent;
  next = nullptr;
}

Node::~Node()
{
  delete student;
}

Node* Node::getNext()
{
  return next;
}

Student* Node::getStudent()
{
  return student;
}

void Node::setNext(Node* nextNode)
{
  next = nextNode;
}
