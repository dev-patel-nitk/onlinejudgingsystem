#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <unordered_map>
#include <queue>
#include <set>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <ctime>
#include <chrono>
#include <cstdio>
using namespace std;
#define RESET "\033[0m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define BOLD "\033[1m"
struct TestCase {
    string input;
    string expectedOutput;
};

struct Problem {
    int id;
    string title;
    string difficulty; // Easy, Medium, Hard
    string category;    // Array, LinkedList, Tree, Graph, DP
    vector<string> concepts; // 🌳 New: Concepts/Tags for better indexing
    string description;
    vector<TestCase> testCases;
    int timeLimitMs;
    vector<int> prerequisites; // Problem IDs to solve first
    int points;
};

struct Submission {
    int problemId;
    string username;
    string verdict; // AC, WA, TLE, CE
    time_t timestamp;
    int timeTaken; // in ms
};

struct User {
    string username;
    string passwordHash; // 🔒 New: For password protection
    int totalScore;
    int problemsSolved;
    set<int> solvedProblems;
    // Note: submissionHistory is complex to persist, keeping in-memory for simplicity.
    queue<Submission> submissionHistory; 
    
    User() : totalScore(0), problemsSolved(0) {}
};

// ==================== DATABASE (In-Memory + Persistence) ====================

class Database {
public:
    const string USER_FILE = "users.dat"; // 💾 For persistence
    
    // Problem Repository
    unordered_map<int, Problem> problemMap;
    vector<Problem> problemList;
    map<string, vector<int>> categoryIndex;
    
    // User Management
    unordered_map<string, User> users;
    
    // Leaderboard
    set<pair<int, string>, greater<pair<int, string>>> leaderboard; 
    
    // Concept Index
    unordered_map<string, set<int>> conceptProblemIndex; // 🌳 New
    
    void initProblems() {
        // Clear previous data
        problemList.clear();
        problemMap.clear();
        categoryIndex.clear();
        conceptProblemIndex.clear();

        // Problem Data with Concepts
        // Easy - Array Problems
        problemList.push_back({
            1, "Two Sum", "Easy", "Array",
            {"Hashing", "Two Pointers", "Basic Arithmetic"}, // 🌳 Concepts
            "Given an array and target, return indices of two numbers that sum to target.\nInput: n, array[n], target\nOutput: index1 index2",
            {
                {"3\n2 7 11\n9", "0 1"},
                {"2\n3 3\n6", "0 1"}
            },
            1000, {}, 10
        });
        
        problemList.push_back({
            2, "Maximum Subarray Sum", "Easy", "Array",
            {"Kadane's Algorithm", "Dynamic Programming", "Greedy"}, // 🌳 Concepts
            "Find the maximum sum of contiguous subarray (Kadane's Algorithm).\nInput: n, array[n]\nOutput: max_sum",
            {
                {"5\n-2 1 -3 4 -1", "4"},
                {"8\n-2 -3 4 -1 -2 1 5 -3", "7"},
                {"1\n5", "5"}
            },
            1000, {}, 15
        });
        
        // Easy - String
        problemList.push_back({
            3, "Valid Palindrome", "Easy", "String",
            {"Two Pointers", "String Manipulation", "Basic Arithmetic"}, // 🌳 Concepts
            "Check if a string is palindrome (ignore non-alphanumeric, case-insensitive).\nInput: string\nOutput: YES or NO",
            {
                {"racecar", "YES"},
                {"hello", "NO"},
                {"A man a plan a canal Panama", "YES"}
            },
            1000, {}, 10
        });
        
        // Medium - LinkedList
        problemList.push_back({
            4, "Reverse Linked List", "Medium", "LinkedList",
            {"Pointers", "Iteration", "Recursion"}, // 🌳 Concepts
            "Given a linked list as array, reverse it.\nInput: n, array[n]\nOutput: reversed array",
            {
                {"5\n1 2 3 4 5", "5 4 3 2 1"},
                {"3\n10 20 30", "30 20 10"},
                {"1\n42", "42"}
            },
            1500, {}, 20
        });
        
        // Medium - Tree
        problemList.push_back({
            5, "Binary Tree Level Order", "Medium", "Tree",
            {"BFS", "Queue", "Tree Traversal"}, // 🌳 Concepts
            "Print level order traversal of binary tree.\nInput: n (nodes), then n values, then structure\nOutput: level order",
            {
                {"3\n1 2 3", "1 2 3"},
                {"7\n1 2 3 4 5 6 7", "1 2 3 4 5 6 7"},
                {"1\n10", "10"}
            },
            2000, {4}, 25
        });
        
        // Hard - DP
        problemList.push_back({
            6, "Longest Increasing Subsequence", "Hard", "DP",
            {"Dynamic Programming", "LIS", "Binary Search"}, // 🌳 Concepts
            "Find length of longest increasing subsequence.\nInput: n, array[n]\nOutput: length",
            {
                {"6\n10 9 2 5 3 7", "3"},
                {"8\n0 8 4 12 2 10 6 14", "4"},
                {"1\n7", "1"}
            },
            2000, {2}, 30
        });
        
        // Hard - Graph
        problemList.push_back({
            7, "Shortest Path (Dijkstra)", "Hard", "Graph",
            {"Dijkstra", "Graph Traversal", "Priority Queue", "Greedy"}, // 🌳 Concepts
            "Find shortest path in weighted graph.\nInput: V E, then E edges (u v w), source\nOutput: distances from source",
            {
                {"4 4\n0 1 1\n1 2 2\n0 2 5\n2 3 1\n0", "0 1 3 4"},
                {"3 3\n0 1 4\n0 2 2\n2 1 1\n0", "0 3 2"},
                {"2 1\n0 1 10\n0", "0 10"}
            },
            3000, {5}, 40
        });
        
        // Store in hash map, category index, and concept index
        for (auto& p : problemList) {
            problemMap[p.id] = p;
            categoryIndex[p.category].push_back(p.id);
            for (const string& concept : p.concepts) { // 🌳 Update
                conceptProblemIndex[concept].insert(p.id);
            }
        }
    }
    
    void addUser(const string& username, const string& password) {
        if (users.find(username) == users.end()) {
            users[username] = User();
            users[username].username = username;
            users[username].passwordHash = password; // 🔒 Store password
        }
    }
    
    void updateLeaderboard(const string& username) {
        // Remove old entry
        auto it = leaderboard.begin();
        while (it != leaderboard.end()) {
            if (it->second == username) {
                it = leaderboard.erase(it);
                break;
            }
            ++it;
        }
        // Add new entry
        leaderboard.insert({users[username].totalScore, username});
    }

    // 💾 New: Save user data to file
    void saveUsers() {
        ofstream userFile(USER_FILE);
        if (!userFile.is_open()) {
            cerr << RED << "Error: Could not open user file for saving!\n" << RESET;
            return;
        }

        userFile << users.size() << "\n";
      // 🔄 C++11/14 Compatible Loop
for (auto const& pair : users) {
    const string& name = pair.first; // Not strictly needed, but included for clarity
    const User& user = pair.second;
    userFile << user.username << "\n";
    userFile << user.passwordHash << "\n"; // 🔒 Save password
    userFile << user.totalScore << "\n";
    userFile << user.problemsSolved << "\n";
    
    // Solved Problems (list of IDs)
    userFile << user.solvedProblems.size();
    for (int pid : user.solvedProblems) {
        userFile << " " << pid;
    }
    userFile << "\n";
    // NOTE: Submission history is not saved for simplicity.
}
        userFile.close();
        cout << GREEN << "💾 User data saved successfully.\n" << RESET;
    }

    // 💾 New: Load user data from file
    void loadUsers() {
        ifstream userFile(USER_FILE);
        if (!userFile.is_open()) return; // No file or error, start fresh

        size_t numUsers;
        if (!(userFile >> numUsers)) return;
        userFile.ignore(); // Consume newline

        for (size_t i = 0; i < numUsers; ++i) {
            User user;
            
            getline(userFile, user.username);
            getline(userFile, user.passwordHash); // 🔒 Load password
            if (!(userFile >> user.totalScore)) break;
            if (!(userFile >> user.problemsSolved)) break;
            
            size_t numSolved;
            if (!(userFile >> numSolved)) break;
            for(size_t j=0; j<numSolved; ++j) {
                int pid;
                if (!(userFile >> pid)) break;
                user.solvedProblems.insert(pid);
            }
            userFile.ignore(); // Consume newline after solved PIDs
            
            users[user.username] = user;
            // Rebuild leaderboard
            leaderboard.insert({user.totalScore, user.username});
        }
        userFile.close();
        cout << GREEN << "💾 Loaded " << users.size() << " existing users.\n" << RESET;
    }
};

// ==================== ONLINE JUDGE SYSTEM ====================

class OnlineJudge {
private:
    Database db;
    string currentUser;
    const string TEMP_DIR = "./temp/";
    
    void setupDirs() {
        // Create temporary directories for compilation and testing
        system(("mkdir -p " + TEMP_DIR).c_str());
    }
    
    void cleanup() {
        // Remove temporary files and executable
        system(("rm -f " + TEMP_DIR + "*").c_str());
    }
    
    void header() {
        cout << CYAN << BOLD;
        cout << "\n╔═══════════════════════════════════════════════╗\n";
        cout << "║    DSA ONLINE JUDGING SYSTEM                  ║\n";
        cout << "║    By: Dev Patel                              ║\n";
        cout << "║        Aditya Shyam                           ║\n";
        cout << "║        Shubh Thakkar                          ║\n";
        cout << "╚═══════════════════════════════════════════════╝\n";
        cout << RESET;
    }
    
    void login() {
        cout << YELLOW << "\nEnter username: " << RESET;
        string username;
        getline(cin, username);

        if (db.users.find(username) == db.users.end()) {
            cout << RED << "User not found! Please register first.\n" << RESET;
            currentUser = "";
            return;
        }

        cout << YELLOW << "Enter password: " << RESET; // 🔒 New
        string password;
        getline(cin, password);

        if (db.users[username].passwordHash != password) {
            cout << RED << "Incorrect password!\n" << RESET;
            currentUser = "";
            return;
        }

        currentUser = username;
        cout << GREEN << "✓ Welcome back, " << currentUser << "!\n" << RESET;
    }
    
    void registerUser() {
        cout << YELLOW << "\nEnter new username: " << RESET;
        string username;
        getline(cin, username);

        if (db.users.find(username) != db.users.end()) {
            cout << RED << "Username already exists! Please login instead.\n" << RESET;
            currentUser = "";
            return;
        }

        cout << YELLOW << "Enter new password: " << RESET; // 🔒 New
        string password;
        getline(cin, password);
        
        db.addUser(username, password);
        currentUser = username;
        
        cout << GREEN << "✓ Account created and logged in as " << currentUser << "!\n" << RESET;
    }
    
    void switchUser() {
        currentUser = "";  // Logout current
        cout << YELLOW << BOLD << "\n=== SWITCH USER ===" << RESET << "\n";
        cout << "1. Login to existing account\n";
        cout << "2. Register new account\n";
        cout << "Choice: " << RESET;
        int ch;
        cin >> ch;
        cin.ignore();
        if (ch == 1) {
            login();
        } else if (ch == 2) {
            registerUser();
        } else {
            cout << RED << "Invalid choice. Staying with previous user (if any).\n" << RESET;
            return;
        }
        if (currentUser.empty()) {
            cout << RED << "Switch failed. Some features may not work until you switch successfully.\n" << RESET;
        }
    }
    
    void mainMenu() {
        while (true) {
            if (currentUser.empty()) {
                cout << RED << "\nNot logged in. Please switch user to continue.\n" << RESET;
                switchUser();
                if (currentUser.empty()) continue;
            }
            cout << "\n" << CYAN << BOLD << "=== MAIN MENU ===" << RESET << "\n";
            cout << "1. Browse Problems\n";
            cout << "2. Submit Solution\n";
            cout << "3. View Leaderboard\n";
            cout << "4. My Progress\n";
            cout << "5. Recommended Problems\n";
            cout << "6. Switch User\n";
            cout << "0. Exit\n";
            cout << BOLD << "Choice: " << RESET;
            
            int choice;
            cin >> choice;
            cin.ignore();
            
            switch (choice) {
                case 1: browseProblems(); break;
                case 2: submitSolution(); break;
                case 3: viewLeaderboard(); break;
                case 4: viewProgress(); break;
                case 5: recommendProblems(); break;
                case 6: switchUser(); break;
                case 0: 
                    cout << CYAN << "\nThank you for using OJ System! 💻\n" << RESET;
                    db.saveUsers(); // 💾 Save data before exiting
                    cleanup();
                    return;
                default: 
                    cout << RED << "Invalid choice!\n" << RESET;
            }
        }
    }
    
    void browseProblems() {
        // ... (rest of the browseProblems logic remains the same)
        cout << "\n" << MAGENTA << "=== PROBLEM REPOSITORY ===" << RESET << "\n";
        cout << "Filter by: 1. All  2. Category  3. Difficulty\n";
        cout << "Choice: ";
        int filter;
        cin >> filter;
        cin.ignore();
        
        vector<Problem> toShow;
        
        if (filter == 1) {
            toShow = db.problemList;
        } else if (filter == 2) {
            cout << "Categories: Array, LinkedList, Tree, Graph, DP, String\nEnter: ";
            string cat;
            getline(cin, cat);
            if (db.categoryIndex.find(cat) != db.categoryIndex.end()) {
                for (int id : db.categoryIndex[cat]) {
                    toShow.push_back(db.problemMap[id]);
                }
            } else {
                cout << RED << "Category not found!\n" << RESET;
                return;
            }
        } else if (filter == 3) {
            cout << "Difficulty: Easy, Medium, Hard\nEnter: ";
            string diff;
            getline(cin, diff);
            for (auto& p : db.problemList) {
                if (p.difficulty == diff) toShow.push_back(p);
            }
        }
        
        cout << "\n" << BOLD << "ID   Title                            Difficulty    Category       Points\n" << RESET;
        cout << "─────────────────────────────────────────────────────────────────────\n";
        for (auto& p : toShow) {
            string color = (p.difficulty == "Easy") ? GREEN : 
                           (p.difficulty == "Medium") ? YELLOW : RED;
            bool solved = !currentUser.empty() && db.users[currentUser].solvedProblems.count(p.id);
            string mark = solved ? string(GREEN) + "✓" + RESET : " ";
            
            printf("%s%-4d %-30s %s%-10s%s  %-12s  %d\n", 
                   mark.c_str(), p.id, p.title.c_str(), 
                   color.c_str(), p.difficulty.c_str(), RESET, 
                   p.category.c_str(), p.points);
        }
        
        cout << "\nEnter problem ID to view (0 to go back): ";
        int pid;
        cin >> pid;
        cin.ignore();
        
        if (pid > 0 && db.problemMap.count(pid)) {
            viewProblem(pid);
        }
    }
    
    void viewProblem(int pid) {
        // ... (viewProblem logic remains the same)
        Problem& p = db.problemMap[pid];
        cout << "\n" << CYAN << BOLD << "Problem #" << p.id << ": " << p.title << RESET << "\n";
        cout << "Difficulty: " << ((p.difficulty == "Easy") ? GREEN : 
                                       (p.difficulty == "Medium") ? YELLOW : RED)
              << p.difficulty << RESET << " | ";
        cout << "Category: " << BLUE << p.category << RESET << " | ";
        cout << "Points: " << MAGENTA << p.points << RESET << "\n";
        cout << "Concepts: ";
        for (const string& c : p.concepts) {
            cout << c << " ";
        }
        cout << "\n";
        cout << "Time Limit: " << p.timeLimitMs << "ms\n\n";
        cout << p.description << "\n\n";
        
        if (!p.prerequisites.empty()) {
            cout << YELLOW << "Prerequisites: ";
            for (int pre : p.prerequisites) {
                cout << "#" << pre << " ";
            }
            cout << RESET << "\n\n";
        }
        
        cout << BLUE << "Sample Test Case:\n" << RESET;
        cout << "Input:\n" << p.testCases[0].input << "\n";
        cout << "Output:\n" << p.testCases[0].expectedOutput << "\n";
    }
    
    void submitSolution() {
        if (currentUser.empty()) {
            cout << RED << "Please login first!\n" << RESET;
            return;
        }
        cout << "\n" << YELLOW << "Enter Problem ID: " << RESET;
        int pid;
        cin >> pid;
        cin.ignore();
        
        if (!db.problemMap.count(pid)) {
            cout << RED << "Invalid problem ID!\n" << RESET;
            return;
        }
        
        cout << YELLOW << "Enter path to your C++ solution file: " << RESET;
        string filepath;
        getline(cin, filepath);
        
        evaluateSubmission(pid, filepath);
    }
    
    void evaluateSubmission(int pid, const string& filepath) {
        Problem& prob = db.problemMap[pid];
        
        cout << BLUE << "\n=== EVALUATING SUBMISSION ===" << RESET << "\n";
        
        // Compile
        string exePath = TEMP_DIR + "sol_" + to_string(pid);
        string compileCmd = "g++ -std=c++17 -O2 " + filepath + " -o " + exePath + " 2>&1";
        
        cout << "⏳ Compiling...\n";
        int compileResult = system(compileCmd.c_str());
        
        if (compileResult != 0) {
            cout << RED << "✗ Compilation Error (CE)\n" << RESET;
            recordSubmission(pid, "CE", 0);
            return;
        }
        
        cout << GREEN << "✓ Compiled successfully\n" << RESET;
        
        // Run test cases
        int passed = 0;
        bool tle = false;
        
        for (size_t i = 0; i < prob.testCases.size(); i++) {
            cout << "\nTest " << (i+1) << "/" << prob.testCases.size() << ": ";
            
            string inputFile = TEMP_DIR + "input.txt";
            string outputFile = TEMP_DIR + "output.txt";
            
            ofstream inp(inputFile);
            inp << prob.testCases[i].input;
            inp.close();
            
            // Run with timing
            auto start = chrono::high_resolution_clock::now();
            // Note: In a real OJ, resource limits are enforced more strictly.
            string runCmd = exePath + " < " + inputFile + " > " + outputFile + " 2>&1";
            int runResult = system(runCmd.c_str());
            auto end = chrono::high_resolution_clock::now();
            int elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count();
            
            if (elapsed > prob.timeLimitMs) {
                cout << RED << "TLE (" << elapsed << "ms)\n" << RESET;
                tle = true;
                break;
            }
            
            ifstream out(outputFile);
            string actualOutput((istreambuf_iterator<char>(out)), istreambuf_iterator<char>());
            
            auto trim = [](string s) {
                s.erase(0, s.find_first_not_of(" \n\r\t"));
                s.erase(s.find_last_not_of(" \n\r\t") + 1);
                return s;
            };
            
            if (trim(actualOutput) == trim(prob.testCases[i].expectedOutput)) {
                cout << GREEN << "✓ PASSED" << RESET << " (" << elapsed << "ms)\n";
                passed++;
            } else {
                cout << RED << "✗ Wrong Answer\n" << RESET;
                // cout << "Expected: " << prob.testCases[i].expectedOutput << "\n";
                // cout << "Got: " << actualOutput << "\n"; // Hiding full output for security/simplicity
                break;
            }
        }
        
        // Final verdict
        string verdict;
        if (tle) {
            verdict = "TLE";
            cout << "\n" << RED << "Verdict: Time Limit Exceeded\n" << RESET;
        } else if (passed == prob.testCases.size()) {
            verdict = "AC";
            cout << "\n" << GREEN << BOLD << "🎉 Verdict: Accepted (AC)\n" << RESET;
            
            // Update user stats
            if (!db.users[currentUser].solvedProblems.count(pid)) {
                db.users[currentUser].solvedProblems.insert(pid);
                db.users[currentUser].problemsSolved++;
                db.users[currentUser].totalScore += prob.points;
                db.updateLeaderboard(currentUser);
                
                cout << GREEN << "+" << prob.points << " points earned!\n" << RESET;
            }
        } else {
            verdict = "WA";
            cout << "\n" << YELLOW << "Verdict: Wrong Answer (" << passed << "/" 
                  << prob.testCases.size() << " passed)\n" << RESET;
        }
        
        recordSubmission(pid, verdict, 0);
    }
    void recordSubmission(int pid, const string& verdict, int timeTaken) {
        Submission sub = {pid, currentUser, verdict, time(0), timeTaken};
        db.users[currentUser].submissionHistory.push(sub);
    }
    
    void viewLeaderboard() {
        // ... (viewLeaderboard logic remains the same)
        cout << "\n" << MAGENTA << BOLD << "=== LEADERBOARD ===" << RESET << "\n";
        cout << "Rank  Username              Score    Problems Solved\n";
        cout << "─────────────────────────────────────────────────────\n";
        
        int rank = 1;
        for (auto& entry : db.leaderboard) {
            string username = entry.second;
            User& u = db.users[username];
            string highlight = (username == currentUser) ? CYAN : "";
            printf("%s%-5d %-20s  %-7d  %d%s\n", 
                   highlight.c_str(), rank++, username.c_str(), 
                   u.totalScore, u.problemsSolved, RESET);
            if (rank > 10) break; // Top 10
        }
    }
    
    void viewProgress() {
        // ... (viewProgress logic remains the same)
        if (currentUser.empty()) {
            cout << RED << "Please login first!\n" << RESET;
            return;
        }
        User& u = db.users[currentUser];
        cout << "\n" << CYAN << BOLD << "=== MY PROGRESS ===" << RESET << "\n";
        cout << "Username: " << BOLD << currentUser << RESET << "\n";
        cout << "Total Score: " << MAGENTA << u.totalScore << RESET << "\n";
        cout << "Problems Solved: " << GREEN << u.problemsSolved << RESET << "/" << db.problemList.size() << "\n\n";
        
        cout << YELLOW << "Solved Problems:\n" << RESET;
        for (int pid : u.solvedProblems) {
            Problem& p = db.problemMap[pid];
            cout << GREEN << "✓ " << RESET << "#" << p.id << " " << p.title 
                 << " (" << p.points << " pts)\n";
        }
        
        cout << "\n" << YELLOW << "Recent Submissions:\n" << RESET;
        queue<Submission> temp = u.submissionHistory;
        int count = 0;
        // Invert queue to show newest first (a stack would be better, but we stick to queue for history)
        vector<Submission> history;
        while (!temp.empty()) { history.push_back(temp.front()); temp.pop(); }
        reverse(history.begin(), history.end());

        for (auto& s : history) {
             if (count >= 5) break;
             Problem& p = db.problemMap[s.problemId];
             string vColor = (s.verdict == "AC") ? GREEN : 
                             (s.verdict == "WA") ? YELLOW : RED;
             cout << vColor << s.verdict << RESET << " - #" << s.problemId 
                   << " " << p.title << "\n";
             count++;
        }
    }
    
    void recommendProblems() {
    if (currentUser.empty()) {
        cout << RED << "Please login first to get recommendations!\n" << RESET;
        return;
    }
    User& u = db.users[currentUser];
    cout << "\n" << BLUE << BOLD << "=== RECOMMENDED PROBLEMS (Concept-Based) ===" << RESET << "\n";
    
    vector<Problem> recommended;
    unordered_map<string, int> solvedConceptCounts;
    
    // 1. Count solved concepts
    for (int pid : u.solvedProblems) {
        if (db.problemMap.count(pid)) {
            for (const string& concept : db.problemMap[pid].concepts) {
                solvedConceptCounts[concept]++;
            }
        }
    }
    
    bool hasSolvedProblems = !u.solvedProblems.empty();

    // 2. Filter: Unsolved, prerequisites met
    for (auto& p : db.problemList) {
        if (u.solvedProblems.count(p.id)) continue; 
        
        // Check prerequisites
        bool canAttempt = true;
        for (int pre : p.prerequisites) {
            if (!u.solvedProblems.count(pre)) {
                canAttempt = false;
                break;
            }
        }
        if (!canAttempt) continue;

        // 🌳 FIX: Recommendation Logic 🌳
        // If the user has solved problems, recommend based on relevant concepts.
        // If the user has NOT solved problems (new user), recommend anything without prerequisites.
        
        bool relevantConcept = false;
        if (hasSolvedProblems) {
            for (const string& concept : p.concepts) {
                if (solvedConceptCounts[concept] > 0) { 
                    relevantConcept = true;
                    break;
                }
            }
        } else {
            // New user fallback: recommend any problem with no prerequisites
            relevantConcept = p.prerequisites.empty();
        }
        
        if (relevantConcept) {
            recommended.push_back(p);
        }
    }
    
    // 3. Sort: Most solved concept -> lowest difficulty -> lowest points
    sort(recommended.begin(), recommended.end(), [&](const Problem& a, const Problem& b) {
        map<string, int> diffVal = {{"Easy", 1}, {"Medium", 2}, {"Hard", 3}};
        
        // Use concept score for sorting only if the user has solved problems
        if (hasSolvedProblems) {
            int maxConceptA = 0;
            for (const string& concept : a.concepts) {
                maxConceptA = max(maxConceptA, solvedConceptCounts[concept]);
            }
            int maxConceptB = 0;
            for (const string& concept : b.concepts) {
                maxConceptB = max(maxConceptB, solvedConceptCounts[concept]);
            }
            if (maxConceptA != maxConceptB) return maxConceptA > maxConceptB; 
        }

        int diffA = diffVal[a.difficulty];
        int diffB = diffVal[b.difficulty];
        if (diffA != diffB) return diffA < diffB; // Priority: Easier first

        return a.points < b.points; // Tie-break: Lower points first
    });
    
    if (recommended.empty()) {
        cout << YELLOW << "Great job! You've completed all problems based on concepts you've touched.\n" << RESET;
        return;
    }
    
    cout << "Based on your progress, try these:\n\n";
    int shown = 0;
    for (auto& p : recommended) {
        string color = (p.difficulty == "Easy") ? GREEN : 
                       (p.difficulty == "Medium") ? YELLOW : RED;
        cout << "#" << p.id << " " << BOLD << p.title << RESET 
             << " [" << color << p.difficulty << RESET << "] - " 
             << p.points << " pts\n";
        if (++shown >= 5) break; 
    }
}
public:
    OnlineJudge() {
        setupDirs();
        db.initProblems();
        db.loadUsers();
    }
    
    void run() {
        header();
        cout << YELLOW << BOLD << "\n=== GET STARTED ===" << RESET << "\n";
        cout << "1. Login to existing account\n";
        cout << "2. Register new account\n";
        cout << "Choice: " << RESET;
        int choice;
        cin >> choice;
        cin.ignore();
        
        if (choice == 1) {
            login();
        } else if (choice == 2) {
            registerUser();
        } else {
            cout << RED << "Invalid choice. Exiting.\n" << RESET;
            return;
        }
        
        if (currentUser.empty()) {
            cout << RED << "Failed to authenticate. Exiting.\n" << RESET;
            return;
        }
        mainMenu();
    }
};

int main() {
    OnlineJudge oj;
    oj.run();
    return 0;
}