// *********************************************************
// Program: TT8L_G10_BryanYeohTeckHongL_HoongSiangEng_PhuaYewZhian_RyanTan.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT8L
// Trimester: 2630
// Member_1: 262UC252CH | BRYAN YEOH TECK HONG  | bryanyeoh2007@gmail.com | 018-3250096
// Member_2: 262UC251WR | PHUA YEW ZHIAN  | yewzhianphua@gmail.com |
// Member_3: 262UC251RR | RYAN TAN CHIAN REN | ryantancr@gmail.com | 011-37468534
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
#include <sstream>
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
void createMarksheet(Marksheet& variable, string statement);
void showMarksheet(Marksheet& variable);
void insertRow(Marksheet& variable, const string& statement);
void printMarksheet(const Marksheet& variable);
void writeOutputFile(const Marksheet& sheet);
bool is_Blank(char B);
void executeStatement(Marksheet& sheet,string statement);

int main (){
    Marksheet sheet;
    sheet.markbookName = "fileInput.ms";
    ifstream inputFile(sheet.markbookName);
    if (!inputFile)
    {
      cout<<"Error: File "<< sheet.markbookName << "not found.\n";
      return 1;
    }
    cout << "Input file opened successfully \n";
    string line, statement;
    while (getline(inputFile,line)){
        if (line.empty()){
            continue;
        }
        if (! statement.empty()){
            statement += '\n';
        }
        statement +=line;
        if (line.find(';')!= string::npos){
            executeStatement(sheet,statement);
            statement.clear();
        }
    }
    writeOutputFile(sheet);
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
  string name = statement.substr(start, end - start);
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


// Inserts a new student row into the marksheet from an INSERT statement
// Input: variable (the marksheet data), statement (the INSERT command text)
// Output: adds the row to variable.row, or prints an error if invalid
void insertRow(Marksheet& variable, const string& statement) {
    // stop if marksheet is not created yet
    if (!variable.isCreated) {
        cout << "Error: Marksheet not created.\n";
        return;
    }

    // find '[' and ']' in statement
    size_t start = statement.find('[');
    size_t end = statement.find(']');
    if (start == string::npos || end == string::npos || end <= start) {
        cout << "Error: Invalid INSERT format.\n";
        return;
    }

    // cut out the text inside [...] and split by ','
    string content = statement.substr(start + 1, end - start - 1);
    vector<string> newRow;
    stringstream ss(content);
    string item;
    while (getline(ss, item, ',')) {
        newRow.push_back(item);
    }

    // check if value count matches number of columns
    if (newRow.size() != variable.colName.size()) {
        cout << "Error: Column count does not match.\n";
        return;
    }
    // check each value matches its column type ("str" or "int")
    for (size_t i = 0; i < newRow.size(); i++) {
        string val = newRow[i];

        // remove extra spaces at the start and end
        while (!val.empty() && (val[0] == ' ' || val[0] == '\t')) {
            val.erase(0, 1);
        }
        while (!val.empty() && (val[val.size() - 1] == ' ' || val[val.size() - 1] == '\t')) {
            val.erase(val.size() - 1, 1);
        }

        if (variable.colType[i] == "str") {
            // string value must start and end with double quotes
            if (val.size() < 2 || val[0] != '"' || val[val.size() - 1] != '"') {
                cout << "Error: Invalid string value.\n";
                return;
            }
            // remove the opening and closing quotes
            newRow[i] = val.substr(1, val.size() - 2);
        }
        else if (variable.colType[i] == "int") {
            // integer value must contain only digits (optional '-' at front)
            if (val.empty()) {
                cout << "Error: Invalid integer value.\n";
                return;
            }
            size_t j = 0;
            if (val[0] == '-') {
                if (val.size() == 1) {
                    cout << "Error: Invalid integer value.\n";
                    return;
                }
                j = 1;
            }
            for (; j < val.size(); j++) {
                if (val[j] < '0' || val[j] > '9') {
                    cout << "Error: Invalid integer value.\n";
                    return;
                }
            }
            newRow[i] = val;
        }
    }
    // add the new row into variable.row
    variable.row.push_back(newRow);
}

// Prints the marksheet on screen with column letters (A, B, C...) and row numbers (0, 1, 2...)
// Input: variable (the marksheet data)
// Output: displays the table on screen, or an error if no marksheet exists
void printMarksheet(const Marksheet& variable) {
    // stop if marksheet is not created yet
    if (!variable.isCreated || variable.colName.empty()) {
        cout << "Error: Marksheet not created.\n";
        return;
    }

    // print column letters: -,A,B,C,...
    cout << "-";
    for (size_t i = 0; i < variable.colName.size(); i++) {
        cout << "," << char('A' + i);
    }
    cout << "\n";

    // print column names on row 0
    cout << "0";
    for (size_t i = 0; i < variable.colName.size(); i++) {
        cout << "," << variable.colName[i];
    }
    cout << "\n";

    // print each student row starting from row 1
    for (size_t r = 0; r < variable.row.size(); r++) {
        cout << (r + 1);
        for (size_t c = 0; c < variable.row[r].size(); c++) {
            cout << "," << variable.row[r][c];
        }
        cout << "\n";
    }
}

void writeOutputFile(const Marksheet& sheet){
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
        insertRow(sheet, statement);
    }
    else if(statement.find ("PRINT")==0){
        printMarksheet(sheet);
    }
    else{
        cout<<"Error: Unknown statement.\n"<< endl;
    }
}
