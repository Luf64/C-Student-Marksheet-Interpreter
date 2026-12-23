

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

//void
void createFile();
void showMarkbook();
void createMarksheet();
void showMarksheet(Marksheet& variable, string statement);
void insertRow();
void printMarksheet();
void writeOutputFile(const Marksheet& variable);
string trim (string text);
bool is_Blank(char B);
void executeStatement(Marksheet& sheet,string statement);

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
    string line, statement;
    while (getline(inputFile,line)){
        line = trim(line);
        if (line.empty()){
            continue;
        }
        if (! statement.empty()){
            statement += '\n';
        }
        statement +=line;
        if (statement.back() == ';'){
            executeStatement(variable,statement);
            statement.clear();
        }
    }
    writeOutputFile(variable);
    return 0;
}

void createFile(){
  cout<<"createFile function called\n";
}
void showMarkbook(){
  cout<<"x function called\n";
}
void createMarksheet(Marksheet& variable, string statement)
{
  if (variable.isCreated == true) //test if marksheet is already created or not
  {
      cout << " Error, marksheet exists" << endl;
      return;
  }
  size_t start = 16; //start position is after CREATE MARKSHEET
  size_t end = statement.find('(', start);
  if (end == string::npos)
  {
      cout << "Error, invalid marksheet name. \n";
      return;
  }
  string name = trim(statement.substr(start, end - start));
  if (name.empty())
  {
      cout << "Error, missing marksheet name. \n";
      return;
  }
  size_t pos = statement.find('{');
  size_t endPos = statement.find('}');
  if (pos == string::npos || endPos == string::npos || pos >= endPos)
  {
      cout << "Error, invalid column definitions. \n";
      return;
  }
  pos++;
  while (pos < endPos) // accurately find where the columns start and stops in fileInput.ms
  {
      size_t q1 = statement.find ('"',pos);
      if (q1 == string::npos || q1 >= endPos)
        break;

      size_t q2 = statement.find ('"',q1+1);
      if (q2 == string::npos || q2 >= endPos)
        break;

        size_t colon = statement.find (':',q2+1);
      if (colon == string::npos || colon >= endPos)
        break;

        size_t q3 = statement.find ('"',colon+1);
      if (q3 == string::npos || q3 >= endPos)
        break;

        size_t q4 = statement.find ('"',q3+1);
      if (q4 == string::npos || q4 >= endPos)
        break;

        string columnName = statement.substr(q1+1, q2-q1-1);
        string columnType = statement.substr(q3+1, q4-q3-1);
        variable.colName.push_back(columnName);
        variable.colType.push_back(columnType);
        pos = q4+1;
  }
  if (variable.colName.empty())
  {
      cout << "Error, no columns found. \n";
      return;
  }
  if (variable.colName.size() > MAX_COLUMNS)
      {
          variable.colName.clear();
          variable.colType.clear();
          cout << "Error, maximum 10 columns allowed. \n";
          return;
      }
  for (int i = 0; i < variable.colType.size(); i++) // check if column type is correct or not
    {
        if (variable.colType[i] != "str" &&
            variable.colType[i] != "int")
                {
                    variable.colName.clear();
                    variable.colType.clear();
                    cout << "Error, invalid data type. \n";
                    return;
                }
    }
    variable.sheetName = name;
    variable.isCreated = true;
    cout << "Marksheet created sucessfully \n";
}

void showMarksheet(Marksheet& variable) // test display to make sure createMarksheet works, replace later
{
    if (variable.isCreated == false)
    {
        cout << "Error, no marksheet exists.\n";
        return;
    }

    cout << "\nMarksheet Name: " << variable.sheetName << endl;
    cout << "-----------------------------------\n";

    for (int i = 0; i < variable.colName.size(); i++)
    {
        cout << variable.colName[i] << " : "
             << variable.colType[i] << endl;
    }

    cout << "-----------------------------------\n";
}


void insertRow(){
  cout<<"a function called\n";
}
void printMarksheet(){
  cout<<"b function called\n";
}
void writeOutputFile(const Marksheet& variable){
  cout<<"c function called\n";
}

//Return True when char == (space, tab, line) end
bool is_Blank(char B){
    return B == ' '||B == '\t' || B == '\r'|| B == '\n';
}
void executeStatement(Marksheet& sheet,string statement){
    cout<< "> "<< statement<< endl;
    sheet.outputLine.push_back("> "+ statement);
    if (statement.find("CREATE FILE")==0){
        createFile();
    }
    else if (statement.find("MARKBOOKS")==0){
        showMarkbook();
    }
    else if (statement.find("CREATE MARKSHEET")==0){
        createMarksheet(sheet, statement);
    }
    else if (statement.find("MARKSHEET") ==0){
        showMarksheet(sheet);
    }
    else if(statement.find("INSERT INTO")==0){
        insertRow();
    }
    else if(statement.find ("PRINT")==0){
        printMarksheet();
    }
    else{
        cout<<"Error: Unknown statement.\n"<< endl;
    }
}
string trim(string text){
    int start = 0;
    int end = text.size();
    while (start< end && is_Blank(text[start])){
        start++;
    }
    while (end> start && is_Blank(text[end-1])){
        end--;
    }
    return text.substr(start, end-start);
}

