// Tiny AI agent demo for my semester project (AI Agents)
// Tahamid Motin
//
// The point of this is to show the agent loop:
//   look at the goal -> pick a tool -> run it -> look at the result -> repeat
//
// The "brain" here is just if-statement=

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

const string GRADES_FILE = "grades.csv";
const string TODO_FILE = "todo.txt";
const int MAX_STEPS = 6;  

struct Memory {
    bool haveGrades = false;
    vector<double> grades;

    bool haveAverage = false;
    double average = 0;

    bool haveTodo = false;
    string todo;
};

// one decision from the brain
struct Step {
    string tool;     
    string input;    
    string reason;   
};


// ---------- helpers ----------

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), ::tolower);
    return s;
}

bool startsWith(const string& text, const string& prefix) {
    return text.substr(0, prefix.size()) == prefix;
}

string oneDecimal(double x) {
    ostringstream out;
    out.setf(ios::fixed);
    out.precision(1);
    out << x;
    return out.str();
}


// ---------- tools ----------
vector<double> readGrades(const string& category) {
    vector<double> percents;
    ifstream file(GRADES_FILE);
    string line;
    getline(file, line);  

    while (getline(file, line)) {
        stringstream row(line);
        string name, score, outOf;
        getline(row, name, ',');
        getline(row, score, ',');
        getline(row, outOf, ',');

        if (startsWith(toLower(name), toLower(category))) {
            percents.push_back(stod(score) / stod(outOf) * 100);
        }
    }
    return percents;
}

double calculator(const vector<double>& numbers) {
    if (numbers.empty()) {
        return 0;
    }
    double total = 0;
    for (double n : numbers) {
        total += n;
    }
    return round(total / numbers.size() * 10) / 10;  
}

string addTodo(const string& task) {
    ofstream file(TODO_FILE, ios::app);
    file << "- " << task << "\n";
    return "added: " + task;
}


// ---------- the "brain" ----------
Step pickNextStep(string goal, const Memory& memory) {
    goal = toLower(goal);

    // figure out which category the user cares about
    string category = "Quiz";
    if (goal.find("lab") != string::npos) {
        category = "Lab";
    }
    string categoryLower = toLower(category);

    bool wantsAverage = goal.find("average") != string::npos;

    if (wantsAverage && !memory.haveGrades) {
        return {"read_grades", category,
                "I need the " + categoryLower + " scores before I can average anything"};
    }

    if (wantsAverage && !memory.haveAverage) {
        return {"calculator", "", "I have the scores, now I'll average them"};
    }

    bool wantsTodo = goal.find("todo") != string::npos || goal.find("plan") != string::npos;
    if (wantsTodo && !memory.haveTodo) {
        string task;
        if (memory.average < 85) {
            task = "Review " + categoryLower + " material (average is " + oneDecimal(memory.average) + "%)";
        } else {
            task = "Quick review of " + categoryLower + "s, doing fine";
        }
        return {"add_todo", task, "the user wanted a plan so I'll put it on the to-do list"};
    }


    string answer = "Your " + categoryLower + " average is " + oneDecimal(memory.average) + "%.";
    if (memory.haveTodo) {
        answer += " I added \"" + memory.todo + "\" to your to-do list.";
    }
    return {"done", answer, "I have everything the goal asked for"};
}


// ---------- the agent loop ----------

void runAgent(const string& goal) {
    cout << "GOAL: " << goal << "\n\n";
    Memory memory;

    for (int step = 1; step <= MAX_STEPS; step++) {
        Step next = pickNextStep(goal, memory);

        cout << "Step " << step << "\n";
        cout << "  thinking: " << next.reason << "\n";

        if (next.tool == "done") {
            cout << "\nANSWER: " << next.input << "\n";
            return;
        }

        string result;

        if (next.tool == "read_grades") {
            memory.grades = readGrades(next.input);
            memory.haveGrades = true;
            cout << "  action:   read_grades( " << next.input << " )\n";
            result = to_string(memory.grades.size()) + " scores found";
        }
        else if (next.tool == "calculator") {
            memory.average = calculator(memory.grades);
            memory.haveAverage = true;
            cout << "  action:   calculator( " << memory.grades.size() << " scores )\n";
            result = oneDecimal(memory.average);
        }
        else if (next.tool == "add_todo") {
            result = addTodo(next.input);
            memory.todo = next.input;
            memory.haveTodo = true;
            cout << "  action:   add_todo( " << next.input << " )\n";
        }

        cout << "  result:   " << result << "\n\n";
    }

    cout << "hit the step limit, stopping\n";
}


int main(int argc, char* argv[]) {
    string goal = "What's my quiz average? If it's bad, plan some studying on my todo list.";

    if (argc > 1) {
        goal = "";
        for (int i = 1; i < argc; i++) {
            goal += string(argv[i]) + " ";
        }
    }

    runAgent(goal);
    return 0;
}
