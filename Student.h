#ifndef STUDENT_H
#define STUDENT_H

const int NAME_LEN = 50;//space for a name, including the null terminator

class Student
{
public:
  char firstname[NAME_LEN];//student first name
  char lastname[NAME_LEN];//student last name
  int studentid;//id of student
  float GPA;//student gpa
};

#endif
