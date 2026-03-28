#include <iostream>
using namespace std;

int main(int argc, char* argv[]) {
    // argc = argument count 
    // argv = argument values 
    if(argc < 2) {
        cout<<"Usage: ./DevtrackCLI <Username>"<<endl;
    }

    string Username = argv[1];
    cout<<"Fetching activity for user: "<<Username<<endl;
    string data = fetchUserActivity(Username);

    cout<<"\nRaw API Response:\n";
    cout<<data<<endl;
    return 0;
}