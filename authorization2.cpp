#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct User {
    string username;
    string password;
    vector<string> permissions;
    User* next;

    User(const string& u, const string& p, const vector<string>& perms = {"view"}) {
        username = u;
        password = p;
        permissions = perms;
        next = nullptr;
    }
};

User* findUser(User* head, const string& username) {
    User* current = head;
    while (current != nullptr) {
        if (current->username == username) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool authorize(User* head, const string& username, const string& action) {
    User* user = findUser(head, username);
    if (user == nullptr) {
        return false;
    }
    for (const string& permission : user->permissions) {
        if (permission == action) {
            return true;
        }
    }
    return false;
}

bool insertUser(User*& head, const string& username, const string& password, const vector<string>& permissions = {"view"}) {
    User* current = head;
    while (current != nullptr) {
        if (current->username == username) {
            return false;
        }
        current = current->next;
    }
    User* newUser = new User(username, password, permissions);
    newUser->next = head;
    head = newUser;
    return true;
}

int main() {
    User* head = nullptr;
    
    insertUser(head, "admin", "admin123", {"view", "edit", "delete"});
    insertUser(head, "editor", "editor123", {"view", "edit"});
    insertUser(head, "viewer", "viewer123", {"view"});
    
    cout << "Admin can delete: " << authorize(head, "admin", "delete") << endl;
    cout << "Editor can delete: " << authorize(head, "editor", "delete") << endl;
    cout << "Viewer can view: " << authorize(head, "viewer", "view") << endl;
    cout << "Viewer can edit: " << authorize(head, "viewer", "edit") << endl;
    
    return 0;
}