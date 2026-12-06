#include <iostream>
#include <cstring>
#include <vector>
using namespace std;

/*
  Project: Studentlist
  Made by: Brady Rozendaal
  Date: 9/15/26
 */

const int NAME_LEN = 50;//max characters (plus null terminator) for a name
const int INPUT_LEN = 20;//max characters (plus null terminator) for a menu command

struct Student
{
  char firstname[NAME_LEN];
  char lastname[NAME_LEN];
  int studentid;
  float GPA;
};

void addStudent(vector<Student> &students)//adds a student to storage
{
  Student newStudent;

  cout << "Enter student first name:\n";
  cin.getline(newStudent.firstname, NAME_LEN);
  if (cin.fail())//name was longer than the buffer; recover the stream instead of corrupting later reads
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
  do//keep asking until the id isn't already taken
    {
      cout << "Enter student id:\n";
      cin >> studentid;
      duplicate = false;
      for (size_t i = 0; i < students.size(); i++)
	{
	  if (students[i].studentid == studentid)
	    {
	      duplicate = true;
	      cout << "That id is already in use. Please enter a different one.\n";
	      break;
	    }
	}
    } while (duplicate);
  newStudent.studentid = studentid;

  float GPA;
  do//keep asking until the GPA is in a valid range
    {
      cout << "Enter student GPA:\n";
      cin >> GPA;
      if (GPA < 0.0f || GPA > 4.0f)
	{
	  cout << "GPA must be between 0.0 and 4.0. Please try again.\n";
	}
    } while (GPA < 0.0f || GPA > 4.0f);
  newStudent.GPA = GPA;
  cin.ignore(1000, '\n');//discard the trailing newline so it isn't read as the next menu command

  students.push_back(newStudent);
  cout << "Student added.\n";
}

void deleteStudent(vector<Student> &students)//removes a student from storage
{
  int id;
  cout << "\nWhat student do you want to delete? Input their id:\n";
  cin >> id;
  cin.ignore(1000, '\n');//discard the trailing newline so it isn't read as the next menu command

  bool found = false;
  vector<Student>::iterator studentit;
  for (studentit = students.begin(); studentit != students.end(); ++studentit)
    {
      if (studentit->studentid == id)
	{
	  students.erase(studentit);
	  found = true;
	  cout << "Student deleted.\n";
	  break;
	}
    }
  if (!found)
    {
      cout << "No student found with that id.\n";
    }
}

void printAll(const vector<Student> &students)//prints all the students stored
{
  if (students.empty())
    {
      cout << "No students stored.\n";
      return;
    }
  vector<Student>::const_iterator studentit;
  for (studentit = students.begin(); studentit != students.end(); ++studentit)
    {
      cout << studentit->firstname << " " << studentit->lastname
	   << " (ID: " << studentit->studentid << ", GPA: " << studentit->GPA << ")\n";
    }
}

char interpretInput(char input[])//interpret the input given by user only with first character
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
      return 'i';//unrecognized command
    }
}


int main()
{
  vector<Student> students;//vector of students to store them
  bool running = true;
  while (running)
    {
      char input[INPUT_LEN] = {0};
      char returnvalue;
      cout << "what would you like to do?(Add, print, delete, quit)\n";
      cin.getline(input, INPUT_LEN);
      if (cin.fail())//command was longer than the buffer; recover the stream
	{
	  cin.clear();
	  cin.ignore(1000, '\n');
	}
      returnvalue = interpretInput(input);
      if (returnvalue == 'a')//add
	{
	  addStudent(students);
	}
      else if (returnvalue == 'p')//print
	{
	  printAll(students);
	}
      else if (returnvalue == 'd')//delete
	{
	  deleteStudent(students);
	}
      else if (returnvalue == 'q')//quit
	{
	  running = false;
	  cout << "Program quitting...";
	}
      else//not understood
	{
	  cout << "Sorry, I didn't understand that command.\n";
	}
    }
  return 0;//terminates
}
