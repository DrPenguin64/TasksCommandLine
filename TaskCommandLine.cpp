// TaskCommandLine.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <chrono>
#include <sstream>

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
        else if (c == ' ' && !writingQuote) { 
            if (current != "") parsed.push_back(current); 
            current.clear(); continue;
        }//endword
        else if (i == s.size() - 1) { current += c; parsed.push_back(current); break; } // also end word

        current += c;
    }
    return parsed;
}

int main()
{
    /*std::ofstream file("output.txt");  // opens (and truncates) the file

    if (!file) {
        // failed to open
        return 1;
    }*/

    TasksManager manager;
    manager.CreateTask("Kill myself");
    manager.CreateTask("Kill myself again");
    manager.CreateTask("Kill myself a third time");
    manager.CreateTask("Kill myself a fourth time");

    while (true)
    {
        manager.DisplayTasks();
        std::string _input;
        std::cout << "\n\n";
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
                std::cout << "Task '" << _input.substr(index + 1, _input.size()) << " added.\n";
            }
        }
        else if (str_StartsWith(_input, "order") || str_StartsWith(_input, "move"))
        {
            //'move 0 0' or 'move "longname " 0'
            std::vector<std::string> out = myParse(_input);

            /*
            std::cout << "parsed:\n";
            for (std::string s : out)
            {
                std::cout << s << ",";
            }*/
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
    }


    // file closes automatically when it goes out of scope
    return 0;
}