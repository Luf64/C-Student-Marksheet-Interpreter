// *********************************************************
// Program: TT8L_G10_BryanYeohTeckHongL_HoongSiangEng_PhuaYewZhian_RyanTan.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT8L
// Trimester: 2630
// Member_1: 262UC252CH | BRYAN YEOH TECK HONG  | bryanyeoh2007@gmail.com | 018-3250096
// Member_2: 262UC251WR | PHUA YEW ZHIAN  | yewzhianphua@gmail.com |
// Member_3: 262UC251RR | RYAN TAN CHIAN REN | ryantancr@gmail.com | PHONE
// Member_4: 262UC251G8 | HOONG SIANG ENG  | xiangdidi@gmail.com | PHONE
// *********************************************************
// Task Distribution
// BRYAN YEOH TECK HONG:   MARKBOOKS, CREATE MARKSHEET, MARKSHEETS, str/int types, 10-column limit
// PHUA YEW ZHIAN: Read .ms file, split into statements, call the right function for each.
// RYAN TAN CHIAN REN: INSERT, PRINT on screen (with A,  B, C and row numbers)
// HOONG SIANG ENG: CREATE FILE, store output in a vector, write the output file (no letters or row numbers)
// *********************************************************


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
    if (!inputFile)
    {
      cout<<"Error: File "<< variable.markbookName << "not found.\n";
      return 1;
    }

    cout << "Input file opened successfully \n";
    //Read and call here, my part (Phua)
    //writeOutputFile(variable);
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
