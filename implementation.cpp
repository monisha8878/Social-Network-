#include <iostream>
#include <vector> 
#include <string>
#include <unordered_map>
#include <queue>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <chrono>
#include <ctime> 
using namespace std;

int getCurrentTime() {
    return static_cast<int>(
        chrono::duration_cast<chrono::seconds>(
            chrono::system_clock::now().time_since_epoch()
        ).count()
    );
}
string lower(string i){
    
    transform(i.begin(), i.end(), i.begin(), ::tolower);
    return i;
}
void menu(){
    
cout << "------------------------------ WELCOME TO SOCIAL NETWORK ------------------------------" << endl;
cout << "========================================================================================" << endl;
cout << "=============================== AVAILABLE MENU OPERATIONS ==============================" << endl;
cout << endl;

cout << "  ADD_USER <USERNAME>" << endl;
cout << "    -> Create your account on SocialNet!" << endl;
cout << "       An empty profile will be created for you with 0 posts and 0 friends." << endl;
cout << "       NOTE: Usernames are NOT case-sensitive — 'elsa' and 'ELSA' refer to the same user." << endl;
cout << endl;

cout << "  ADD_FRIEND <USERNAME1> <USERNAME2>" << endl;
cout << "    -> Connect two users as friends." << endl;
cout << endl;

cout << "  LIST_FRIENDS <USERNAME>" << endl;
cout << "    -> Displays all your existing friends." << endl;
cout << endl;

cout << "  SUGGEST_FRIENDS <USERNAME> <N>" << endl;
cout << "    -> Suggests up to N potential friends based on mutual connections." << endl;
cout << endl;

cout << "  DEGREES_OF_SEPARATION <USERNAME1> <USERNAME2>" << endl;
cout << "    -> Display the number of connections separating two users." << endl;
cout << endl;

cout << "  ADD_POST <USERNAME> \"<CONTENT>\"" << endl;
cout << "    -> Add a new post!" << endl;
cout << "       The post will automatically store your system's local time as the timestamp." << endl;
cout << endl;

cout << "  OUTPUT_POSTS <USERNAME> <N>" << endl;
cout << "   -> Displays your latest N posts in reverse chronological order." << endl;
cout << endl;

cout << "  END" << endl;
cout << "    -> Exit the program safely." << endl;
cout << endl;

    // Continue with your interactive command loop here
    // ...
}
class User; //forward dec 
 
struct postNode{
    friend class User;
    
    string content; 
    int key_time;
    public: 
    postNode* left; 
    postNode* right; 
    int height;
   
    postNode(string content="",int time=-1,int height =0,postNode* l=nullptr,postNode* r=nullptr ){
        this->content=content;
        this->key_time=time;
        this->height=height;
        this->left=l;
        this->right=r;
    }
    string getContent()const{
        return this->content;
    }
    int getTime(){
        return this->key_time;
        
        
    }


};
class userPosts{
    friend class User;
    friend class SocialNet;
    private: 
       
    postNode* root; 
    int getHeight(postNode* N){
      
        if(!N) return -1;
        return N->height;
        
    }
    postNode* rightRotate(postNode* X){
        postNode* y=X->left; 
        
        postNode* temp=y->right;
        y->right=X; 
        X->left=temp;
        X->height=1+max(getHeight(X->left), getHeight(X->right));

        y->height=1+max(getHeight(y->left), getHeight(y->right));
        return y;

    }
    postNode* leftRotate(postNode* X){
        postNode* y=X->right;        
        postNode* temp=y->left;
        y->left=X; 
        X->right=temp;
        X->height=1+max(getHeight(X->left), getHeight(X->right));

        y->height=1+max(getHeight(y->left), getHeight(y->right));
        
        return y;

    }
    int getBalance(postNode* X){
        if(X){
            return getHeight(X->left)-getHeight(X->right);
        }
        return 0;
    }
    postNode* reBalance(postNode* X){
        if(getBalance(X)>1&& getBalance(X->left)>0){
            X=rightRotate(X);
        }
        else if(getBalance(X)<-1 && getBalance(X->right)<0){
            X=leftRotate(X);
        }
        else if(getBalance(X)>1&& getBalance(X->left)<0){
            X->left=leftRotate(X->left);
            X=rightRotate(X);
        }
        else if (getBalance(X)<-1 && getBalance(X->right)>0){
            X->right=rightRotate(X);
            X=leftRotate(X);
        }
        return X;
    }
     void deleteTree(postNode* node) {
        if (!node) return;
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
    
    public: 
    postNode* insertPost(postNode* root,string content,int time){
    if (root == nullptr) return new postNode(content,time); 

    if (time < root->key_time) 
        root->left = insertPost(root->left, content,time); 
    else if (time > root->key_time) 
        root->right = insertPost(root->right, content,time); 
    else 
        return root; 

    
    root->height = 1 + max(getHeight(root->left),getHeight(root->right)); 

 
    int balance = getBalance(root); 


    
    return reBalance(root); 


    }

   void revinorder(postNode* root,vector <postNode*> &in){
        if(!root) return;
        revinorder(root->right,in);
        in.push_back(root); 
        revinorder(root->left,in);
        
    }
    userPosts():root(nullptr){} //constructor 
    ~userPosts() {
        deleteTree(root);
    }
};


class User{ 
    friend class SocialNet;
    private: 
    string username;
    userPosts posts;
    vector <User*> friends; //not case sensitive;
    // userposts implementations
    void outputPosts(string username,int n){
       if(n<=0){ 
        cout<<"Please enter Valid number of posts"<<endl;
        return;}
       vector <postNode*> in; 
       posts.revinorder(this->posts.root,in);

       for(int i =0 ; i < n&& i < in.size(); i ++){
        time_t timestamp = in[i]->getTime();
        struct tm* timeinfo = localtime(&timestamp);
        char buffer[80];
        strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", timeinfo);
        cout << in[i]->getContent() << " @" << buffer << endl;
        
       }
       if(n-in.size()>0)cout<<"There are no more posts from the user. "<<endl;
       return;
    }
    public: 
    const string getUsername(User* user){
        return user->username;
    }
    
    User(string username=" " ){
        this->username=username;
       
    }
    

};

//implementation of graph 

class SocialNet{
    
    private:
    unordered_map <string,User*> name_map;

    unordered_map <User*,vector<User*> >graph;
    
    unordered_map<string, unordered_map<string, int>> depmap; 
    //map of friend depths of all users 
    void calculateDegreesForUser(string username){
    // BFS from this user to find degrees of friends
   
        vector<string> visited;  
        //cout<<"-------------------------3"<<endl;
        queue<pair<User*,int>> fs;//storing each user with degree
        
        User* user1= name_map[username];
        visited.push_back(user1->username);  
        depmap[user1->username][user1->username]=0;
        fs.push({user1,0});
        //cout<<"-------------------4"<<endl;
        
        
        while(!fs.empty()){
            
            auto current = fs.front();
            User* curUser = current.first;
            int curDeg = current.second;

            
            fs.pop();  
            for(auto i : graph[curUser]){
               // cout<<"--------------------------5"<<endl;
                
                bool alreadyVisited = false;
                for(auto v : visited){
                    if(v == i->username){
                        alreadyVisited = true;
                        break;
                    }
                }
                if(!alreadyVisited){
                    visited.push_back(i->username);
                    int dep=curDeg+1;
                    depmap[user1->username][i->username]=dep;
                    fs.push({i,dep});
                   // cout<<"-----------------------6"<<endl;
                    
                    
                    
                }  
            }
            
            
        }
    }
    void updateAllDegrees(){
        depmap.clear(); // Clear old data
        for(auto& pair : graph){
            User* user = pair.first;
            calculateDegreesForUser(user->username);
        }
    }
    public:
    void addUser(string username){
        username=lower(username);
        if (name_map.find(username) != name_map.end()) {
        cout << "The username '" << username << "' already exists. Please choose a different username." << endl;
        return;
        }

        User* user1= new User(username);
        graph.insert({user1,{}});
        name_map.insert({username,user1});
        calculateDegreesForUser(username);
    
    
        cout<<username<<" Successfully added to Social Network."<<endl;
    }
    void addFriend(string username1,string username2){


         if(name_map.find(username1) == name_map.end()||name_map.find(username2)==name_map.end()) {
            cout<< "One or all of the usernames is/are incorrect. Verify each username ."<<endl;
            return;
         }
    
        User* user1= name_map[username1];
        User* user2= name_map[username2];
        if(find(graph[user1].begin(), graph[user1].end(),(user2))!=graph[user1].end())
        {cout<<"Users are already friends"<<endl;
            return;}
        if(find(graph[user2].begin(), graph[user2].end(),(user1))!=graph[user2].end())
        {cout<<"Users are already friends"<<endl;
            return;}

        graph[user1].push_back(user2);  
        graph[user2].push_back(user1);
        cout<<"Friendship established between "<<username1<<" and "<< username2 <<" successfully."<<endl;
    }
    void listFriends(string username){
   

        vector <string> friends;
        if(name_map.find(username)==name_map.end()){
            cout<<"No user found. "<<endl; 
            return;
        }
        cout<<"-----------------------------------------"<<endl;
        cout<<"Friends of "<< username<< " are : "<<endl;
        User* user1=name_map[username];
        for(auto i : graph[user1]){
            friends.push_back(i->username);
        }
        for(string &i :friends){
            transform(i.begin(), i.end(), i.begin(), ::tolower);

        }
        sort(friends.begin(), friends.end());
        for(string i : friends){
            cout<<i<<endl;
        }
        cout<<"--------------------------------------"<<endl;
    }
    void suggestFriend(string username, int N){
    

    depmap[username].clear();
    if(name_map.find(username)==name_map.end()){
    cout<<"No user found. "<<endl; 
    return;
    }
    if(N<=0) {
        cout<<"Enter a valid number. Try again. "<<endl;
        return;
    }
    
    calculateDegreesForUser(username);
    //cout<<"----------------1"<<endl;
    vector<pair<string,int>> mutuals; 
    //int i = 0 ;
    cout<<"---------------------FRIEND SUGESSTIONS----------------"<<endl;
    for (auto &entry : depmap[username]) {
    //cout<<"----------------------------------10"<<endl;
    string otherUser = entry.first;
    int degree = entry.second;

    // Include everyone beyond direct friends (degree > 1)
    if (degree >1) {
        mutuals.push_back({otherUser, degree});
    }
    }
    sort(mutuals.begin(), mutuals.end(),
    [](const pair<string, int> &a, const pair<string, int> &b) {
        if (a.second != b.second) return a.second < b.second;
        return a.first < b.first;
    }); 
    int count = 0;
    for (auto &p : mutuals) {
        if (count >= N) break;
        cout << p.first << " (degree " << p.second << ")" << endl;
        count++;
    }
    cout<<"No more friend suggestions available."<<endl; 



    //cout<<"------------------------------------------------------------"<<endl;
}
    void degreesOfSeperation(string username1, string username2){
    

        if(name_map.find(username1)==name_map.end()||name_map.find(username2)==name_map.end()){
            cout<<"Enter Valid Usernames."<<endl;
            return;
        }
        updateAllDegrees();
        cout<<"Degree of seperation of the 2 users are : "<< depmap[username1][username2]<<endl;
    }

    void insertPost(string username, string content, int time) {
    
    
    if (name_map.find(username) == name_map.end()) {
        cout << "No user found." << endl;
        return;
    }
    User* user = name_map[username];
    user->posts.root = user->posts.insertPost(user->posts.root, content, time); 
    time_t timestamp = time;
        struct tm* timeinfo = localtime(&timestamp);
        char buffer[80];
        strftime(buffer, 80, "%Y-%m-%d %H:%M:%S", timeinfo);
        
    cout << "Post added for " << username << " at time " << buffer << endl;
    }
    void outputPosts(string username, int n) {
   
    if (name_map.find(username) == name_map.end()) {
        cout << "No user found." << endl;
        return;
    }
    User* user = name_map[username];
    cout << "Latest " << n << " posts by " << username << ":" << endl;
    user->outputPosts(username, n);
    }

};

int main(){
    menu();

    cout << "Enter commands (type END to finish):\n";

    SocialNet sn; 
    string line;
    while (getline(cin, line)) {
        //if (line == "END") break;
        
        stringstream ss(line);
        string command;
        ss >> command;
        
        if (command == "ADD_USER") {
            cout<<"====================================="<<endl;

            string username;
            ss >> username;
            username=lower(username);
            if(username.empty()) {cout<<"No user entered"<<endl;continue;}
            sn.addUser(username);
            cout<<"====================================="<<endl;

        }
        else if (command=="ADD_FRIEND"){
            cout<<"====================================="<<endl;

            string username1; 
            ss>>username1; 
            string username2; 
            ss>>username2;
            username1=lower(username1);
            username2=lower(username2);
            if(username1.empty()||username2.empty()){cout<<"Invalid Input. Try again."<<endl; continue;}
            if((username1)==(username2)){cout<<"Invalid friendship from user to themself. Try again."<<endl; continue;}
            sn.addFriend(username1,username2);
            cout<<"====================================="<<endl;

        }
        else if (command == "LIST_FRIENDS") {
            cout<<"====================================="<<endl;

            string username; 
            ss>>username;
            username=lower(username); 
            if(username.empty()) {cout<<"No user entered"<<endl; continue;}

            sn.listFriends(username);
            cout<<"====================================="<<endl;

        }
        else if (command == "SUGGEST_FRIENDS") {
            cout<<"====================================="<<endl;

            string username;
            ss >> username;
            username=lower(username);
            if(username.empty()) {cout<<"No user entered"<<endl;continue;}

            int N;
            ss>>N;          
            sn.suggestFriend(username,N);
            cout<<"====================================="<<endl;

        }
        else if (command == "DEGREES_OF_SEPERATION") {
            cout<<"====================================="<<endl;

            string username1; 
            ss>>username1; 
            string username2;
            ss>>username2; 
            username1=lower(username1);
            username2=lower(username2);
            if(username1.empty()||username2.empty()){cout<<"Invalid Input. Try again."<<endl; continue;}


            sn.degreesOfSeperation(username1,username2); 
            cout<<"====================================="<<endl;


        }
    else if (command == "ADD_POST") {
        cout << "=====================================" << endl;
        string username;
        ss >> username;
        username = lower(username);
        if (username.empty()) {
            cout << "No user entered." << endl;
            cout << "=====================================" << endl;
            continue;
        }
        size_t first = line.find("\"");
        size_t last = line.rfind("\"");

        
        if (first == string::npos || last == string::npos || last <= first) {
            cout << "Invalid format. Use: ADD_POST <username> \"content\"" << endl;
            cout << "=====================================" << endl;
            continue;
        }
        string content = line.substr(first + 1, last - first - 1);
        if (content.empty()) {
            cout << "Post content cannot be empty. Please provide some text inside quotes." << endl;
            cout << "=====================================" << endl;
            continue;
        }

        int time = getCurrentTime();
        sn.insertPost(username, content, time);

        cout << "=====================================" << endl;
    }

        
        else if (command == "OUTPUT_POSTS") {
            cout<<"====================================="<<endl;

            string username; 
            ss>>username; 
            username=lower(username);
            if(username.empty()){ cout<<"No user entered"<<endl;continue;}

            int N; 
            ss>>N;
            sn.outputPosts(username,N);
            cout<<"====================================="<<endl;

        }
        else if (command=="END"){
            //ENDS THE PROGRAM 
            break;
        }
        else {
            cout<<"====================================="<<endl;

            cout << "Unknown command: " << command << endl;
            cout<<"====================================="<<endl;

        }

    }

    return 0 ; 
   }

