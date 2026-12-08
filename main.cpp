#include <iostream>
#include <string>
#include <fstream>
using namespace std;

/* Function needed
  Read, Output and Write file
  Create markbook and view markbook name
  Create marksheet and view marksheet name
  Marksheet: Student name, Student ID, Subject, Marks
  Marksheet Datas types: str, int (Max 10 columns)
  Insert student row to marksheet then view in csv mode
  Update/ Drop student rows and view marksheet
  Count and output length of student rows in the marksheet
*/

const int MAX_COLUMNS = 10;
const int STUDENT_NAME_MAX_LENGTH = 50;
const intSTUDENT_ID_MAX_LENGTH = 10;

int main (){
    if (! file_exists("Markbook.csv")){
        ofstream markbook_file("Markbook.csv");
        markbook_file << "Student Name, Student ID, Subject, Marks"<< endl;
        markbook_file.close();
    }



