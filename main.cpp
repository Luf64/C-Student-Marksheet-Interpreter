#include <iostream>
#include <string>
#include <fstream>
#include <vector>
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

struct Marksheet{
  string markbookName;
  string outputFileName;
  string sheetName;
  vector<string> outputLine;
  bool isCreated = 0;
  vector<string> colName;
  vector<string> colType;
  vector<vector<string>> row;  
};
int main (){
    Marksheet variable;
    variable.markbookName = "fileInput.ms";
    ifstream inputFile(variable.markbookName);
    if (!inputFile){
      cout<<"Error: File "<< variable.markbookName << "not found.\n";
      return 1;
    }
    //Read and call here, my part (Phua)
    writeOutputFile(variable);
    return 0;
}

void createFile(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}

void showMarkbook(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}

void createMarksheet(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}

void showMarksheet(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}

void insertRow(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}
void printMarksheet(){
  cout<<"writeOutputFile function called\n";// change inside and also & variable
}
void writeOutputFile(const Marksheet& variable){
  cout<<"writeOutputFile function called\n";
}
