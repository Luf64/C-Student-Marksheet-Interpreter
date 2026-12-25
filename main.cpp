// *********************************************************
// Program: TT8L_G10_BryanYeohTeckHongL_HoongSiangEng_PhuaYewZhian_RyanTan.cpp
// Course: CCP6114 Programming Fundamentals
// Lecture Class: TC2L
// Tutorial Class: TT8L
// Trimester: 2630
// Member_1: 262UC252CH | BRYAN YEOH TECK HONG  | bryanyeoh2007@gmail.com | 018-3250096
// Member_2: 262UC251WR | PHUA YEW ZHIAN  | yewzhianphua@gmail.com |
// Member_3: 262UC251RR | RYAN TAN CHIAN REN | ryantancr@gmail.com | 011-37468534
// Member_4: 262UC251G8 | HOONG SIANG ENG  | xiangdidi@gmail.com | 011-12145077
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
#include <filesystem>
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
void createFile(Marksheet& sheet, const string& statement);
void showMarkbook(Marksheet& sheet);
void createMarksheet(Marksheet& sheet, string statement);
void showMarksheet(Marksheet& sheet);
void insertRow(Marksheet& variable, const string& statement);
void printMarksheet(Marksheet& variable);
void writeOutputFile(const Marksheet& sheet);
bool is_Blank(char B);
void executeStatement(Marksheet& sheet,string statement);
void addOutput(Marksheet& sheet, const string& text);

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
        if (line.empty()==false && line.back()=='\r'){
            line.pop_back();
        }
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
    if (statement.empty()==false){
        addOutput(sheet,"Error, missing semicolon: " + statement);
    }
    writeOutputFile(sheet);
    return 0;
}

void createFile(Marksheet& sheet, const string& statement) {
    const string keyword = "CREATE FILE ";
    size_t pos = statement.find(keyword);

    if (pos == string::npos) {
        addOutput(sheet, "Error: Invalid CREATE FILE statement.");
        return;
    }

    string fileName = statement.substr(pos + keyword.length());

    // 去掉末尾的分号、空格、换行符
    while (!fileName.empty() &&
           (fileName.back() == ';' || fileName.back() == ' ' ||
            fileName.back() == '\r' || fileName.back() == '\t')) {
        fileName.pop_back();
    }

    // 去掉开头的空格
    size_t firstChar = fileName.find_first_not_of(" \t");
    if (firstChar != string::npos) {
        fileName = fileName.substr(firstChar);
    }

    if (fileName.empty()) {
        addOutput(sheet, "Error: Output filename is missing.");
        return;
    }

    sheet.outputFileName = fileName;
}

void showMarkbook(Marksheet& sheet){
    addOutput(sheet,filesystem::absolute(sheet.markbookName).string());
}
void createMarksheet(Marksheet& sheet, string statement)
{
  if (sheet.isCreated == true) //test if marksheet is already created or not
  {
      addOutput(sheet, "Error, marksheet exists.");
      return;
  }
  size_t start = 16; //start position is after CREATE MARKSHEET
  size_t end = statement.find('(', start);
  if (end == string::npos)
  {
      addOutput(sheet,"Error, invalid marksheet name.");
      return;
  }
  while (start< end && is_Blank(statement[start])){
    start++;
  }
  while(end> start && is_Blank(statement[end-1])){
    end--;
  }
  string name  = statement.substr(start, end-start);
  if (name.empty())
  {
      addOutput(sheet,"Error, missing marksheet name.");
      return;
  }
  size_t pos = statement.find('{');
  size_t endPos = statement.find('}');
  if (pos == string::npos || endPos == string::npos || pos >= endPos)
  {
      addOutput(sheet,"Error, invalid column definitions.");
      return;
  }
  pos++;
  while (pos < endPos) // accurately find where the columns start and stops in fileInput.ms
  {
      size_t q1 = statement.find ('"',pos);
      if (q1 == string::npos || q1 >= endPos){
        break;
      }
      size_t q2 = statement.find ('"',q1+1);
      if (q2 == string::npos || q2 >= endPos){
        break;
      }
      size_t colon = statement.find (':',q2+1);
      if (colon == string::npos || colon >= endPos){
        break;
      }
      size_t q3 = statement.find ('"',colon+1);
      if (q3 == string::npos || q3 >= endPos){
        break;
      }
      size_t q4 = statement.find ('"',q3+1);
      if (q4 == string::npos || q4 >= endPos){
        break;
      }
      string columnName = statement.substr(q1+1, q2-q1-1);
      string columnType = statement.substr(q3+1, q4-q3-1);
      sheet.colName.push_back(columnName);
      sheet.colType.push_back(columnType);
      pos = q4+1;
  }
  if (sheet.colName.empty())
  {
      addOutput(sheet,"Error, no columns found.");
      return;
  }
  if (sheet.colName.size() > MAX_COLUMNS)
      {
          sheet.colName.clear();
          sheet.colType.clear();
          addOutput(sheet,"Error, maximum 10 columns allowed.");
          return;
      }
  for (size_t i = 0; i < sheet.colType.size(); i++) // check if column type is correct or not
    {
        if (sheet.colType[i] != "str" &&
            sheet.colType[i] != "int")
                {
                    sheet.colName.clear();
                    sheet.colType.clear();
                    addOutput(sheet,"Error, invalid data type.");
                    return;
                }
    }
    sheet.sheetName = name;
    sheet.isCreated = true;
}

void showMarksheet(Marksheet& sheet)
{
    //Display name of the current marksheet
    if (sheet.isCreated == false)
    {
        addOutput(sheet,"Error, no marksheet exists.");
        return;
    }

    addOutput(sheet, sheet.sheetName);
}


// Inserts a new student row into the marksheet from an INSERT statement
// Input: variable (the marksheet data), statement (the INSERT command text)
// Output: adds the row to variable.row, or prints an error if invalid
void insertRow(Marksheet& variable, const string& statement) {
    // stop if marksheet is not created yet
    if (!variable.isCreated) {
        addOutput(variable,"Error: Marksheet not created.");
        return;
    }

    // find '[' and ']' in statement
    size_t start = statement.find('[');
    size_t end = statement.find(']');
    if (start == string::npos || end == string::npos || end <= start) {
        addOutput(variable,"Error: Invalid INSERT format.");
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
        addOutput(variable,"Error: Column count does not match.");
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
                addOutput(variable,"Error: Invalid string value.");
                return;
            }
            // remove the opening and closing quotes
            newRow[i] = val.substr(1, val.size() - 2);
        }
        else if (variable.colType[i] == "int") {
            // integer value must contain only digits (optional '-' at front)
            if (val.empty()) {
                addOutput(variable,"Error: Invalid integer value.");
                return;
            }
            size_t j = 0;
            if (val[0] == '-') {
                if (val.size() == 1) {
                    addOutput(variable,"Error: Invalid integer value.");
                    return;
                }
                j = 1;
            }
            for (; j < val.size(); j++) {
                if (val[j] < '0' || val[j] > '9') {
                    addOutput(variable,"Error: Invalid integer value.");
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
void printMarksheet(Marksheet& variable) {
    // stop if marksheet is not created yet
    if (!variable.isCreated || variable.colName.empty()) {
        addOutput(variable,"Error: Marksheet not created.");
        return;
    }

    // print column letters: -,A,B,C,...
    cout << "-";
    for (size_t i = 0; i < variable.colName.size(); i++) {
        cout << "," << char('A' + i);
    }
    cout << "\n";

    // print column names on row 0
    string line;
    for (size_t i=0; i< variable.colName.size();i++){
        if (i>0){
            line+=",";
        }
        line += variable.colName[i];
    }
    cout<<"0,"<< line << "\n";
    variable.outputLine.push_back(line);

    // print each student row starting from row 1
    for (size_t r = 0; r < variable.row.size(); r++) {
        line = "";
        for (size_t c = 0; c < variable.row[r].size(); c++) {
            if (c>0){
                line += ",";
            }
            line+=variable.row[r][c];
        }
        cout <<(r+1)<<","<<line<< "\n";
        variable.outputLine.push_back(line);
    }

    // Store marksheet in CSV format into outputLine (NO column letters or row numbers)
    string headerLine = "";
    for (size_t i = 0; i < variable.colName.size(); i++) {
        headerLine += variable.colName[i];
        if (i + 1 < variable.colName.size()) {
            headerLine += ",";
        }
    }
    variable.outputLine.push_back(headerLine);

    for (size_t r = 0; r < variable.row.size(); r++) {
        string dataLine = "";
        for (size_t c = 0; c < variable.row[r].size(); c++) {
            dataLine += variable.row[r][c];
            if (c + 1 < variable.row[r].size()) {
                dataLine += ",";
            }
        }
        variable.outputLine.push_back(dataLine);
    }
}

// Write all buffered lines in sheet.outputLine to sheet.outputFileName
void writeOutputFile(const Marksheet& sheet) {
    if (sheet.outputFileName.empty()) {
        cout << "Error: Output file not created (missing CREATE FILE).\n";
        return;
    }

    ofstream outFile(sheet.outputFileName);
    if (!outFile.is_open()) {
        cout << "Error: Could not open output file " << sheet.outputFileName << "\n";
        return;
    }

    for (size_t i = 0; i < sheet.outputLine.size(); i++) {
        outFile << sheet.outputLine[i] << "\n";
    }

    outFile.close();
}

//Return True when char == (space, tab, line) end
bool is_Blank(char B){
    return B == ' '||B == '\t' || B == '\r'|| B == '\n';
}
void executeStatement(Marksheet& sheet,string statement){
    cout<< "> "<< statement<< endl;
    sheet.outputLine.push_back("> "+ statement);
    if (statement.find("CREATE FILE")==0){
        createFile(sheet, statement);
    }
    else if (statement.find("MARKBOOKS")==0){
        showMarkbook(sheet);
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
        addOutput(sheet,"Error: Unknown statement.");
    }
}

void addOutput(Marksheet& sheet, const string& text){
    cout<< text<< endl;
    sheet.outputLine.push_back(text);
}
