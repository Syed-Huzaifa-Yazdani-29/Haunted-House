#include <iostream>
#include <string>
#include <conio.h>
#include <stack>
#include <queue>
using namespace std;

struct TreeNode {
    string description;
    TreeNode* left;
    TreeNode* right;

    TreeNode(string desc) {
        description = desc;
        left = nullptr;
        right = nullptr;
    }
};

stack<string> pathHistory;
queue<string> eventQueue;

void playHauntedHouse(TreeNode* currentRoom) {
    if (currentRoom == nullptr) {
        cout << "You are lost in the haunted house! Game over." << endl;
        return;
    }

    pathHistory.push(currentRoom->description);

    eventQueue.push("You feel a cold breeze...");
    eventQueue.push("You hear footsteps in the distance...");
    eventQueue.push("A shadow moves across the wall...");

    if (currentRoom->description.find("cased") != string::npos || 
        currentRoom->description.find("exited") != string::npos) {
        cout << currentRoom->description << endl;

        cout << "\n\nYour Path History (LIFO - Stack):" << endl;
        while (!pathHistory.empty()) {
            cout << " -> " << pathHistory.top() << endl;
            pathHistory.pop();
        }

        cout << "\nRemaining Events (FIFO - Queue):" << endl;
        while (!eventQueue.empty()) {
            cout << " - " << eventQueue.front() << endl;
            eventQueue.pop();
        }
        return;
    }

    cout << currentRoom->description << endl;

    if (!eventQueue.empty()) {
        cout << "[Event]: " << eventQueue.front() << endl;
        eventQueue.pop();
    }

    int ch = _getch();
    if (ch == 0 || ch == 224) {
        switch (_getch()) {
            case 75:
                playHauntedHouse(currentRoom->left);
                break;
            case 77:
                playHauntedHouse(currentRoom->right);
                break;
            case 72:
                if (!pathHistory.empty()) {
                    cout << "\nBacktracking... Last room removed from history." << endl;
                    pathHistory.pop();
                }
                playHauntedHouse(currentRoom);
                break;
            default:
                cout << "Invalid choice! Try again." << endl;
                playHauntedHouse(currentRoom);
                break;
        }
    }
}

int main() {
    TreeNode* start = new TreeNode("You are at the entrance of a spooky haunted house. Do you want to go left or right?");
    start->left = new TreeNode("You entered a dark hallway. You hear strange noises. Left or right?");
    start->right = new TreeNode("You see a staircase going up. Left or right?");

    start->left->left = new TreeNode("You encounter a ghost! Left or right?");
    start->left->left->right = new TreeNode("You have entered a cased room! Game over !");
    start->left->right = new TreeNode("You found a key. Left or right?");
    start->left->right->right = new TreeNode("You found a door at left and window at right. Left or right?");
    start->left->right->right->left = new TreeNode("Entered a cased room.Game over !!");
    start->left->right->right->right = new TreeNode("Encountered a ghost outside.Game over !!");

    start->right->left = new TreeNode("You reach the attic. Left or right?");
    start->right->left->left = new TreeNode("You have discovered hidden room ! Left or right ?");
    start->right->left->left->right = new TreeNode("You have exited the house successfully !");

    start->right->right = new TreeNode("You encounter a vampire! Left or right?");
    start->right->right->right = new TreeNode("You have entered a cased room! game over !");

    playHauntedHouse(start);

    return 0;
}
