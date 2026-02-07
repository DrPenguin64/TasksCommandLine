// TaskCommandLine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <fstream> 
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <chrono>
#include <sstream>


//todo: Load settings file, including savePath
const std::string settingsPath = "tasks.config";
std::string savePath = "save.csv";

bool fileExists(const std::string& filename) {
    std::ifstream file(filename);
    return file.is_open();
}

std::vector<std::string> myParse(std::string s)
{
    std::vector<std::string> parsed;
    bool writingQuote = false;
    std::string current = "";
    for (int i = 0; i < s.size(); i++)
    {
        char c = s[i];
        if (c == '"' || c == '\'') // handle these
        {
            if (!writingQuote) { writingQuote = true; continue; }
            else {//end word
                writingQuote = false;
                parsed.push_back(current);
                current.clear();
                continue;
            }
        }
        else if ((c == ' ' || c==',') && !writingQuote) {
            if (current != "") parsed.push_back(current);
            current.clear(); continue;
        }//endword
        else if (i == s.size() - 1) { current += c; parsed.push_back(current); break; } // also end word

        current += c;
    }
    return parsed;
}


void LoadConfig()
{
    std::string filename = settingsPath;
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Failed to open file.\n";
        return;
    }
    std::string line;
    int line_ct = 0;
    while (std::getline(file, line)) {           // read line by line
        std::vector<std::string> fields;
        std::istringstream ss(line);
        std::string field;
        std::cout << "reading config...\n";
        std::vector<std::string> _out = myParse(line);
        //std::cout << _out[0] << " " << _out[1] << "\n";
        if (_out[0] == "savePath") {
            std::cout << "savePath set to " << _out[1] << "\n";
            savePath = _out[1];
        }
    }
    std::cout << "Config loaded.\n\n\n";
    file.close();
}

void WriteConfig()
{
    std::string filename = settingsPath;

    std::ofstream file(filename); // creates file if it doesn't exist
    if (!file) {
        std::cerr << "Failed to open config file for writing.\n";
        return;
    }

    // write something
    file << "savePath," << savePath << "\n";
    
    file.close();
    std::cout << "Done.\n";
}

struct Task
{
    public:
        std::string description;
        std::string dueDate;
        std::string dueTime; // optional
    
        Task(std::string desc, std::string _dueDate = "", std::string _dueTime = "")
        {
            this->description = desc;
            this->dueDate = _dueDate;
            this->dueTime = _dueTime;
        }
};

class TasksManager
{
    private:
        
    public:
        std::vector<Task*> tasks;
        // File IO
        //void LoadFromFile(std::string path) = 0;

        //void WriteToTile(std::string outputPath) = 0;

        // Sort
        //void SortByDueDate() = 0;

        // Display
        void DisplayTasks()
        {
            std::cout << " \t" << "description\t" << "dueDate\n";
            for (int i = 0; i < tasks.size(); i++)
            {
                std::cout << i << ".\t" << tasks[i]->description << "\t" << tasks[i]->dueDate << "\n";
            }
        }

        void PrintTask(int i)
        {
            std::cout << i << ".\t" << tasks[i]->description << "\t" << tasks[i]->dueDate << "\n";
        }

        // Add/delete/complete
        void CreateTask(std::string desc, std::string _dueDate = "", std::string _dueTime = "")
        {
            Task* t = new Task(desc, _dueDate, _dueTime);
            tasks.push_back(t);
        }

        void DeleteTask(int index)
        {
            delete tasks[index]; // destroy the Task
            tasks.erase(tasks.begin() + index);
        }

        void Clear()
        {
            for (int i = 0; i < this->tasks.size(); i++)
            {
                delete tasks[i]; // destroy the Task
            }
            tasks.clear();
        }

        bool TryDeleteTask(std::string desc)
        {
            //std::cout << "try delete for:\n";
            //std::cout << desc << "\n";
            for (int i = 0; i < tasks.size(); i++)
            {
                if (tasks[i]->description==(desc))
                {
                    //found
                    DeleteTask(i);
                    return true;
                }
            }
            return false;
        }

        int GetIndexOf(std::string desc)
        {
            for (int i = 0; i < tasks.size(); i++)
            {
                if (tasks[i]->description == (desc))
                {
                    //found
                    return i;
                    //return true;
                }
            }
            return -1;
        }

        bool indexInRange(int ind)
        {
            if (ind >= 0 && ind < tasks.size()) return true;
            else return false;
        }

        void Move(int index_og, int targetInd)
        {
            if (index_og == targetInd) return;
            // Copy the task ptr
            Task* ptr = tasks[index_og]; // copies the pointer
            int newIndexOfOg;
            if (targetInd > index_og) newIndexOfOg = index_og; // insertion wont affect
            else newIndexOfOg = index_og + 1;

            tasks.erase(tasks.begin() + index_og);
            tasks.insert(tasks.begin() + targetInd, ptr);


            //DeleteTask(newIndexOfOg);
            // done
        }

        void PrintToday();

        void PrintTomorrow();

        void SaveTo(std::string path)
        {
            std::string filename = savePath;

            if (fileExists(filename)) {
                char choice;
                std::cout << "File already exists. Overwrite? (y/n): ";
                std::cin >> choice;
                if (choice != 'y' && choice != 'Y') {
                    std::cout << "Aborting.\n";
                    return;
                }
            }
            else {
                //std::cout << "File does not exist. It will be created.\n";
            }

            std::ofstream file(filename); // creates file if it doesn't exist
            if (!file) {
                std::cerr << "Failed to open file for writing.\n";
                return;
            }

            // write something
            file << "index," << "description," << "dueDate\n";
            for (int i = 0; i < tasks.size(); i++)
            {
                file << i << "," << tasks[i]->description << "," << tasks[i]->dueDate << "\n";
            }
            //this->
            /*
            file << "Name,Score,Level\n";
            file << "Alice,100,5\n";
            file << "Bob,200,7\n";
            */

            file.close();
            std::cout << "Saved to " << path << ".\n";
        }

        void LoadFrom(std::string path)
        {
            std::string filename = path;
            std::ifstream file(filename);

            if (!file.is_open()) {
                std::cerr << "Failed to open file.\n";
                return;
            }

            this->tasks.clear();
            std::string line;
            int line_ct = 0;
            while (std::getline(file, line)) {           // read line by line
                std::vector<std::string> fields;
                std::istringstream ss(line);
                std::string field;
                if (line_ct == 0) { line_ct += 1;  continue; }

                // For making task
                int _index;
                std::string _desc, _dueDate, _dueTime;

                int i = 0;

                while (std::getline(ss, field, ',')) {   // split by comma
                    fields.push_back(field);
                }

                // Example: print the fields
                for (const auto& f : fields) {
                    //std::cout << "[" << f << "] ";
                    if (i == 0) { _index = i;}
                    else if (i == 1) { _desc = f; }
                    else if (i == 2) { _dueDate = f; }
                    else if (i == 3) { _dueTime = f; }
                    i++;
                }
                //std::cout << "\n";
                // create object
                this->CreateTask(_desc, _dueDate, _dueTime);
                line_ct++;
            }
            std::cout << "Loaded.\n\n\n";
            file.close();
        }

};

// returns succeeeded? (1 if true), number
std::vector<int> tryParseNumber(std::string s)
{
    try {
        int value = std::stoi(s);  // convert string to int
        // valid
        return { 1, value };
    }
    catch (const std::invalid_argument&) {
        return { 1 };
    }
}

bool parseNumber(std::string s, int& mod)
{
    try {
        int value = std::stoi(s);  // convert string to int
        // valid
        mod = value;
        return true;
    }
    catch (const std::invalid_argument&) {
        return false;
    }
}

bool str_StartsWith(std::string line, std::string startsWith)
{
    if (line.size() >= startsWith.size() && line.compare(0, startsWith.size(), startsWith) == 0) {
        return true;
    }
    return false;
}

std::vector<std::string> splitBy(std::string line, std::string _splitby)
{
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string word;

    while (iss >> word) {  // extracts space-separated words
        tokens.push_back(word);
    }

    // print tokens
    for (const auto& w : tokens) {
        std::cout << "[" << w << "]\n";
    }
    return tokens;
}

// 

int main()
{

    TasksManager manager;
    LoadConfig();
    manager.LoadFrom(savePath);

    while (true)
    {
        manager.DisplayTasks();
        std::string _input;
        std::cout << "\n";
        std::getline(std::cin, _input);

        int asNumber;

        if (parseNumber(_input, asNumber)) // succeeded
        {
            // Out of range
            if (asNumber < 0 || asNumber >= manager.tasks.size())
            {
                std::cout << "Task '" << asNumber << "' does not exist.\n";
                continue;
            }
            // Otherwise, enter menu for that
            bool _continue = true;
            while (_continue)
            {
                int taskSelected = asNumber;
                std::cout << "\n\n\n\n----------------------------------\n";
                manager.PrintTask(taskSelected);
                std::cout << "----------------------------------\n";
                std::cout << "What would you like to do?\n";
                std::cout << "0.Delete\n" << "1.\Rename\n" << "2.Due\n" << "3.\Back\n";
                _input.clear();
                //std::cout << ">";
                std::getline(std::cin, _input);
                int asInt;
                if (parseNumber(_input, asInt))
                {
                    if (asInt < 0 || asInt > 3) { std::cout << "Option not recognized.\n"; continue; }
                    // else
                    if (asInt == 0)
                    {
                        std::cout << "Deleted.\n";
                        break;
                    }
                    else if (asInt == 1)
                    {
                        _input.clear();
                        //std::cout << ">";
                        std::getline(std::cin, _input);
                        manager.tasks[taskSelected]->description = _input;
                        std::cout << "Updated.\n";
                    }
                    else if (asInt == 2)
                    {
                        _input.clear();
                        //std::cout << ">";
                        std::getline(std::cin, _input);
                        manager.tasks[taskSelected]->dueDate = _input;
                        std::cout << "Updated.\n";
                    }
                    else if (asInt == 3)
                    {
                        // return to main menu
                        _continue = false;
                        continue;
                    }
                }
            }

        }
        else if (str_StartsWith(_input, "del") || str_StartsWith(_input, "delete"))
        {
            std::size_t index = _input.find(' '); // find first space
            if (index == std::string::npos || _input.size() == index + 1)std::cout << "Invalid syntax.\nUse 'del [#]' or 'del [whole task name]'.\n\n\n";
            else { //succeded
                // if is int
                int _result;
                // they passed as index
                if (parseNumber(_input.substr(index + 1, _input.size()), _result))
                {
                    manager.DeleteTask(_result);
                    std::cout << "Deleted.\n";
                    std::cout << "----------------------------------------------\n\n\n";
                    continue;// return to loop
                }
                else
                {
                    bool result = manager.TryDeleteTask(_input.substr(index + 1, _input.size()));
                    if (result) {
                        std::cout << "Deleted.\n";
                        std::cout << "----------------------------------------------\n\n\n";
                        continue;// return to loop
                    }
                    else std::cout << "Could not find task.\n";
                }
            }
        }
        else if (str_StartsWith(_input, "add") || str_StartsWith(_input, "task") || str_StartsWith(_input, "create"))
        {
            std::size_t index = _input.find(' '); // find first space
            if (index == std::string::npos || _input.size() == index + 1)std::cout << "Invalid syntax.\nUse 'add [task]'.\n\n\n";
            else
            {
                manager.CreateTask(_input.substr(index + 1, _input.size()));
                std::cout << "Task '" << _input.substr(index + 1, _input.size()) << "' added.\n";
            }
        }
        else if (str_StartsWith(_input, "order") || str_StartsWith(_input, "move"))
        {
            //'move 0 0' or 'move "longname " 0'
            std::vector<std::string> out = myParse(_input);

            std::cout << "\n\n\n";

            if (out.size() != 3) { std::cout << "Invalid syntax.\n\n\n\n"; continue; }

            int indexOfTask;
            std::vector<int> _result = tryParseNumber(out[1]);
            if (_result.size() == 2) indexOfTask = _result[1];
            else
            {
                // its the desc
                int _ind = manager.GetIndexOf(out[1]);
                if (_ind == -1) { std::cout << "Invalid task name.\n\n\n\n"; continue; }
                else {
                    indexOfTask = _ind;
                }
            }
            // Now try to parse targetIndex
            int targetIndex;
            std::vector<int> _result2 = tryParseNumber(out[2]);
            if (_result2.size() == 2) targetIndex = _result2[1];
            else { std::cout << "Invalid syntax. Use 'move [task] [targetIndex]'\n\n\n\n"; continue; }

            if (manager.indexInRange(indexOfTask) && manager.indexInRange(targetIndex)) manager.Move(indexOfTask, targetIndex);
            else { std::cout << "Error: index out of range.\n\n\n\n"; continue; }
        }
        else if (str_StartsWith(_input, "setDue") || str_StartsWith(_input, "schedule"))
        { // schedule [task
            std::vector<std::string> out = myParse(_input);
            if (out.size() != 3) { std::cout << "Invalid syntax. Use 'schedule [task|id] [duedate]'\n\n\n\n"; continue; }

            int indexOfTask;
            std::vector<int> _result = tryParseNumber(out[1]);
            if (_result.size() == 2) indexOfTask = _result[1];
            else
            {
                // its the desc
                int _ind = manager.GetIndexOf(out[1]);
                if (_ind == -1) { std::cout << "Invalid task name.\n\n\n\n"; continue; }
                else {
                    indexOfTask = _ind;
                }
            }
            // Get the date
            std::string _date = out[2];

            manager.tasks[indexOfTask]->dueDate = _date;
            std::cout << "Due date updated.\n";

        }
        else if (str_StartsWith(_input, "saveas"))
        {
            std::vector<std::string> out = myParse(_input);
            if (out.size() != 2) {std::cout << "Invalid syntax. Use 'saveas [path.csv]'\n\n\n\n"; continue;}
            manager.SaveTo(out[1]);
            savePath = out[1];
            // Update config
            WriteConfig();
        }
        else if (str_StartsWith(_input, "save"))
        {
            manager.SaveTo(savePath);
        }
        else if (str_StartsWith(_input, "getpath") || _input == "path" || _input == "file" || _input == "fileName")
        {
            std::cout << "File path is " << savePath << "\n";
            //manager.SaveTo(savePath);
        }
        else if (str_StartsWith(_input, "path"))
        {
            std::vector<std::string> out = myParse(_input);
            if (out[1] == "=" || out[1] == "set" || out[1] == "setto")
            {
                savePath = out[2];
                
            }
            else
            {
                savePath = out[1];
                // todo check is valid path
            }
            WriteConfig();
            std::cout << "File path set to " << savePath << ".\n";
        }
        else if (str_StartsWith(_input, "setpath"))
        {
            std::vector<std::string> out = myParse(_input);
            if (out.size() != 2) { std::cout << "Invalid syntax. Use 'setpath [path.csv]'\n\n\n\n"; continue; }
            savePath = out[1];
            WriteConfig();
            std::cout << "File path set to " << savePath << ".\n";
            //manager.SaveTo(savePath);
        }
        else if (str_StartsWith(_input, "load"))
        {
            std::vector<std::string> out = myParse(_input);
            if (out.size() != 2) { std::cout << "Invalid syntax. Use 'load [path.csv]'\n\n\n\n"; continue; }
            manager.LoadFrom(out[1]);

        }
        else if (str_StartsWith(_input, "help"))
        {
            std::cout << "-------------------------------------\n";
            std::cout << "Commands:\n";
            std::cout << "del [task|id]\n";
            std::cout << "add [task]\n";
            std::cout << "move [task|id] [ind]\n";

            std::cout << "load [sometasks.csv]\n";
            std::cout << "saveas [sometasks.csv]\n";
            std::cout << "save\n";
            std::cout << "-------------------------------------\n";
        }
        else if (_input == "clear")
        {
            manager.Clear();
        }
        else // assume add
        {
            if (_input == "" || _input == " ") continue;
            manager.CreateTask(_input);
            //std::cout << "Task '" << _input << "' added.\n";
        }
        //std::getline(std::cin, _input);
        //std::cout << "-------------------------------------\n\n\n";
    }


    // file closes automatically when it goes out of scope
    return 0;
}