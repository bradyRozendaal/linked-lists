#include <iostream>
#include "Node.h"
using namespace std;

const int INPUT_LEN = 20;

void addStudent(Node* &students)
{
  Student newStudent = {};

  cout << "Enter student first name:\n";
  cin.getline(newStudent.firstname, NAME_LEN);
  if (cin.fail())
    {
      cin.clear();
      cin.ignore(1000, '\n');
    }

  cout << "Enter student last name:\n";
  cin.getline(newStudent.lastname, NAME_LEN);
  if (cin.fail())
    {
      cin.clear();
      cin.ignore(1000, '\n');
    }

  int studentid;
  bool duplicate;
  do
    {
      cout << "Enter student id:\n";
      cin >> studentid;
      duplicate = false;
      for (Node* current = students; current != nullptr; current = current->getNext())
	{
	  if (current->getStudent()->studentid == studentid)
	    {
	      duplicate = true;
	      cout << "That id is already in use. Please enter a different one.\n";
	      break;
	    }
	}
    } while (duplicate);
  newStudent.studentid = studentid;

  float GPA;
  do
    {
      cout << "Enter student GPA:\n";
      cin >> GPA;
      if (GPA < 0.0f || GPA > 4.0f)
	{
	  cout << "GPA must be between 0.0 and 4.0. Please try again.\n";
	}
    } while (GPA < 0.0f || GPA > 4.0f);
  newStudent.GPA = GPA;
  cin.ignore(1000, '\n');

  Node* newNode = new Node(new Student(newStudent));
  if (students == nullptr)
    {
      students = newNode;
    }
  else
    {
      Node* last = students;
      while (last->getNext() != nullptr)
        {
          last = last->getNext();
        }
      last->setNext(newNode);
    }
  cout << "Student added.\n";
}

void deleteStudent(Node* &students)
{
  int id;
  cout << "\nWhat student do you want to delete? Input their id:\n";
  cin >> id;
  cin.ignore(1000, '\n');

  Node* previous = nullptr;
  for (Node* current = students; current != nullptr; current = current->getNext())
    {
      if (current->getStudent()->studentid == id)
        {
          if (previous == nullptr)
            {
              students = current->getNext();
            }
          else
            {
              previous->setNext(current->getNext());
            }
          delete current;
          cout << "Student deleted.\n";
          return;
        }
      previous = current;
    }
  cout << "No student found with that id.\n";
}

void printAll(Node* students)
{
  if (students == nullptr)
    {
      cout << "No students stored.\n";
      return;
    }
  for (Node* current = students; current != nullptr; current = current->getNext())
    {
      Student* studentit = current->getStudent();
      cout << studentit->firstname << " " << studentit->lastname
	   << " (ID: " << studentit->studentid << ", GPA: " << studentit->GPA << ")\n";
    }
}

char interpretInput(char input[])
{
  if (input[0] == 'a' || input[0] == 'A')
    {
      return 'a';
    }
  else if (input[0] == 'p' || input[0] == 'P')
    {
      return 'p';
    }
  else if (input[0] == 'd' || input[0] == 'D')
    {
      return 'd';
    }
  else if (input[0] == 'q' || input[0] == 'Q')
    {
      return 'q';
    }
  else
    {
      return 'i';
    }
}


int main()
{
  Node* students = nullptr;
  bool running = true;
  while (running)
    {
      char input[INPUT_LEN] = {0};
      char returnvalue;
      cout << "what would you like to do?(Add, print, delete, quit)\n";
      cin.getline(input, INPUT_LEN);
      if (cin.fail())
	{
	  cin.clear();
	  cin.ignore(1000, '\n');
	}
      returnvalue = interpretInput(input);
      if (returnvalue == 'a')
	{
	  addStudent(students);
	}
      else if (returnvalue == 'p')
	{
	  printAll(students);
	}
      else if (returnvalue == 'd')
	{
	  deleteStudent(students);
	}
      else if (returnvalue == 'q')
	{
	  running = false;
	  cout << "Program quitting...";
	}
      else
	{
	  cout << "Sorry, I didn't understand that command.\n";
	}
    }
  while (students != nullptr)
    {
      Node* next = students->getNext();
      delete students;
      students = next;
    }
  return 0;
}
