#ifndef STUDENT_H
#define STUDENT_H

/*
  Project: Studentlist
  Made by: Brady Rozendaal
  Date: 9/15/26
 */

const int NAME_LEN = 50;//space for a name, including the null terminator

//One student record. Names are stored directly in the record.
class Student
{
public:
  char firstname[NAME_LEN];
  char lastname[NAME_LEN];
  int studentid;
  float GPA;
};

#endif
