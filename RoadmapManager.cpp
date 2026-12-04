
#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

// Console colors
#define CYAN   "\033[36m"
#define YELLOW "\033[33m"
#define GREEN  "\033[32m"
#define BLUE   "\033[34m"
#define PURPLE "\033[35m"
#define RED    "\033[31m"
#define RESET  "\033[0m"

// Topic structure
struct Topic {
    int id;
    string name;
    string category;
    string difficulty;
    string status;
};

class RoadmapManager {

private:

    vector<Topic> topics;

    unordered_map<string, int> topicIndex;
    unordered_map<int, int> idIndex;
    unordered_map<int, vector<int>> graph;

    // Add topic
    void addTopic(int id, string name,
                  string category, string difficulty) {

        Topic t = {
            id, name, category, difficulty, "Not Started"
        };

        idIndex[id] = topics.size();
        topicIndex[name] = id;
        topics.push_back(t);
    }

    // Recursive DFS
    void dfs(int id, vector<bool>& visited,
             vector<int>& order) {

        int index = idIndex[id];

        if (visited[index])
            return;

        visited[index] = true;

        for (int prerequisite : graph[id]) {
            dfs(prerequisite, visited, order);
        }

        order.push_back(id);
    }

    // Search topic
    int searchTopic(string name) {

        if (topicIndex.find(name) == topicIndex.end())
            return -1;

        return topicIndex[name];
    }

    // Pause before returning to menu
    void pauseScreen() {

        cout << "\n";
        cout << YELLOW << "Press Enter to continue..." << RESET;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

public:

    // Load predefined topics
    void loadTopics() {

        addTopic(0, "C++ Basics", "Programming", "Easy");
        addTopic(1, "Arrays", "DSA", "Easy");
        addTopic(2, "Searching", "DSA", "Easy");
        addTopic(3, "Sorting", "DSA", "Medium");
        addTopic(4, "Binary Search", "DSA", "Medium");
        addTopic(5, "Linked List", "DSA", "Medium");
        addTopic(6, "Stack", "DSA", "Easy");
        addTopic(7, "Queue", "DSA", "Easy");
        addTopic(8, "Trees", "DSA", "Medium");
        addTopic(9, "Graphs", "DSA", "Hard");
        addTopic(10, "Recursion", "Programming", "Medium");
        addTopic(11, "Dynamic Programming", "DSA", "Hard");

        // Prerequisite graph
        graph[1] = {0};
        graph[2] = {1};
        graph[3] = {1};
        graph[4] = {2};
        graph[5] = {0};
        graph[6] = {0};
        graph[7] = {0};
        graph[8] = {10};
        graph[9] = {8, 10};
        graph[11] = {10};
    }

    // Display all topics
    void showTopics() {

        cout << "\n" << CYAN;
        cout << "================ SMART LEARNING ROADMAP ================\n";
        cout << RESET;

        cout << "+------+------------------------+------------------+------------+------------------+\n";

        cout << "| " << YELLOW << left << setw(4) << "ID" << RESET
             << " | " << YELLOW << setw(22) << "Topic" << RESET
             << " | " << YELLOW << setw(16) << "Category" << RESET
             << " | " << YELLOW << setw(10) << "Difficulty" << RESET
             << " | " << YELLOW << setw(16) << "Status" << RESET
             << " |\n";

        cout << "+------+------------------------+------------------+------------+------------------+\n";

        for (const Topic& t : topics) {

            string statusColor = RED;

            if (t.status == "Completed")
                statusColor = GREEN;
            else if (t.status == "In Progress")
                statusColor = YELLOW;

            cout << "| " << BLUE << left << setw(4) << t.id << RESET
                 << " | " << GREEN << setw(22) << t.name << RESET
                 << " | " << setw(16) << t.category
                 << " | " << PURPLE << setw(10) << t.difficulty << RESET
                 << " | " << statusColor << setw(16) << t.status << RESET
                 << " |\n";
        }

        cout << "+------+------------------------+------------------+------------+------------------+\n";
    }

    // Find learning roadmap
    void findLearningPath() {

        string name;

        cout << "\nEnter topic name: ";
        getline(cin >> ws, name);

        int target = searchTopic(name);

        if (target == -1) {
            cout << RED << "\nTopic not found!\n" << RESET;
            return;
        }

        vector<bool> visited(topics.size(), false);
        vector<int> order;

        dfs(target, visited, order);

        cout << "\n" << CYAN;
        cout << "YOUR LEARNING ROADMAP\n";
        cout << "=====================\n";
        cout << RESET;

        for (int id : order) {
            int index = idIndex[id];

            cout << GREEN << topics[index].name
                 << RESET << "\n";
        }
    }

    // Update progress
    void updateProgress() {

        string name;

        cout << "\nEnter topic name: ";
        getline(cin >> ws, name);

        int id = searchTopic(name);

        if (id == -1) {
            cout << RED << "\nTopic not found!\n" << RESET;
            return;
        }

        cout << "\n1. Not Started\n";
        cout << "2. In Progress\n";
        cout << "3. Completed\n";

        cout << "Choose status: ";

        int choice;

        if (!(cin >> choice)) {

            if (cin.eof()) {
                cout << "\nInput ended.\n";
                return;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << RED << "Invalid input!\n" << RESET;
            return;
        }

        int index = idIndex[id];

        if (choice == 1)
            topics[index].status = "Not Started";

        else if (choice == 2)
            topics[index].status = "In Progress";

        else if (choice == 3)
            topics[index].status = "Completed";

        else {
            cout << RED << "Invalid choice!\n" << RESET;
            return;
        }

        cout << GREEN << "\nProgress updated successfully!\n" << RESET;
    }

    // Progress dashboard
    void dashboard() {

        int completed = 0;
        int inProgress = 0;
        int pending = 0;

        for (const Topic& t : topics) {

            if (t.status == "Completed")
                completed++;

            else if (t.status == "In Progress")
                inProgress++;

            else
                pending++;
        }

        double percentage =
            (completed * 100.0) / topics.size();

        cout << "\n" << CYAN;
        cout << "========== PROGRESS DASHBOARD ==========\n";
        cout << RESET;

        cout << GREEN << "Completed   : " << completed << RESET << "\n";
        cout << YELLOW << "In Progress : " << inProgress << RESET << "\n";
        cout << RED << "Not Started : " << pending << RESET << "\n";

        cout << "\nTotal Topics: " << topics.size();

        cout << "\nOverall Progress: "
             << fixed << setprecision(2)
             << percentage << "%\n";
    }

    // Main menu
    void menu() {

        while (true) {

            cout << "\n" << CYAN;
            cout << "====================================\n";
            cout << "       SMART LEARNING ROADMAP\n";
            cout << "====================================\n";
            cout << RESET;

            cout << "1. View All Topics\n";
            cout << "2. Find Learning Roadmap\n";
            cout << "3. Update Progress\n";
            cout << "4. View Dashboard\n";
            cout << "5. Exit\n";

            cout << "\nEnter your choice: " << flush;

            int choice;

            if (!(cin >> choice)) {

                if (cin.eof()) {
                    cout << "\nInput ended. Program stopped.\n";
                    return;
                }

                cin.clear();
                cin.ignore(
                    numeric_limits<streamsize>::max(), '\n'
                );

                cout << RED << "\nInvalid input!\n" << RESET;
                pauseScreen();
                continue;
            }

            switch (choice) {

                case 1:
                    showTopics();
                    pauseScreen();
                    break;

                case 2:
                    findLearningPath();
                    pauseScreen();
                    break;

                case 3:
                    updateProgress();
                    pauseScreen();
                    break;

                case 4:
                    dashboard();
                    pauseScreen();
                    break;

                case 5:
                    cout << GREEN;
                    cout << "\nThank you for using Smart Learning Roadmap!\n";
                    cout << RESET;
                    return;

                default:
                    cout << RED << "\nInvalid choice!\n" << RESET;
                    pauseScreen();
            }
        }
    }
};

// Main function
int main() {

    RoadmapManager manager;

    manager.loadTopics();

    manager.menu();

    return 0;
}
