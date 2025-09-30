#include<vector>

struct User {
	string username;
	string password;
	vector<string> permissions;
	User* next;

	User(const string& u,const string& p,const vector<string>& perms = {"view"}) {
		username = u;
		password = p;
		permissions = perms;
		next = nullptr;
	}
};

bool authorize(User* head, const string& username,const string& action){
	User* user= findUser(head,username);
	if(user == nullptr){
		return false;
	}
	for(const string& permission: user->permissions){
		if(permission== action){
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
