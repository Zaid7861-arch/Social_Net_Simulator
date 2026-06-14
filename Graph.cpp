#include"Graph.hpp"
#include<iostream>
#include<algorithm>
#include<queue>
#include<limits.h>
#include<unordered_set>
Graph::Graph(){
};
void Graph::addUser(std:: string username){
    // Adding the new user in Social_Network 
    UserNode*newuser = new UserNode(username);
    network[username] = newuser;
}

void Graph::addFriend(std::string user1 , std::string user2){
    // check if one or both users are present or not . 
    if (network.find(user1) == network.end() || network.find(user2) == network.end()) {
        std::cout << "Error: One or both users do not exist!" << std::endl;
        return; // Stop the function before it crashes
    }

    UserNode*person1 = network[user1];
    UserNode*person2 = network[user2];
    // Same person can not be the freinds among themselves
    if (person1 == person2) {
        std::cout << "Error: Users cannot be friends with themselves." << std::endl;
        return;
    }
    
    auto it = std::find(person1->friends.begin(),person1->friends.end(),person2);
    if(it!=person1->friends.end()){
        std::cout<<"They are already freinds of each other"<<std::endl;
    }

    // Adding them as a freind of each other in undirected graph 
    person1->friends.push_back(person2);
    person2->friends.push_back(person1);

}

int Graph::degree_of_separation(std::string user1 , std::string user2){
     if (network.find(user1) == network.end() || network.find(user2) == network.end()) {
        std::cout << "Error: One or both users do not exist!" << std::endl;
        return -1;// Stop the function before it crashes
    }
    UserNode*person1 = network[user1];
    UserNode*person2 = network[user2];
    // Same person can not be the freinds among themselves
    if (person1 == person2) {
        std::cout << "Error: Users cannot be friends with themselves." << std::endl;
        return -1;
    }
    
    std::queue<std::string>q;
    std::unordered_map<std::string,int>visited;
   q.push(user1);
   visited[user1] = 0;
   while(!q.empty()){
    std::string current = q.front();
    q.pop();
    if(current == user2){
        return visited[current];
    }
    UserNode*currentuser = network[current];
    for(UserNode*neighbours:currentuser->friends){
        std:: string neighbour_name = neighbours->username;
        if(visited.find(neighbour_name)==visited.end()){
            visited[neighbour_name] = 1+visited[current];
            q.push(neighbour_name);
        }
    }
   }
    // Returning -1 as no path of freindship exist between these two user1 and user2 
    std::cout << "No connection exists between " << user1 << " and " << user2 << std::endl;
    return -1;

}
void Graph::listfriends(std::string username){
    if(network.find(username)==network.end()){
        std::cout<<"Error: user not found"<<std::endl;
    }
    UserNode*person = network[username];
    if(person->friends.empty()){
       std::cout<<username<<"has no freinds yet"<<std::endl;
    }

    std::cout<<"Showing Friends of"<<username<<"------"<<std::endl;
    for(UserNode*neighbour:person->friends){
        std::cout<<"---"<<neighbour->username<<"---";
    }
    std::cout<<" ";
}
void Graph::suggestFriends(std::string username, int n){
    //Checking the edge case
   if(n==0) return;
   // Now checking if user exist in our networks;
   if (network.find(username) == network.end()) {
        std::cout << "Error: User does not exist" << std::endl;
        return;
    }
    UserNode*current_user = network[username];
    std::unordered_set<std::string>st;
    for(UserNode*neighbours:current_user->friends){
        st.insert(neighbours->username);
    }
    std::unordered_map<std::string,int>mutual_counts;
    for(UserNode*neighbours:current_user->friends){
        for(UserNode*freindo:neighbours->friends){
            if(freindo->username==username) continue;
            if(st.find(freindo->username)!=st.end()) continue;
            mutual_counts[freindo->username]++;
        }
}
std::vector<std::pair<std::string, int>> candidates(mutual_counts.begin(), mutual_counts.end());
std::sort(candidates.begin(), candidates.end(), [](const auto& a, const auto& b) {
    if (a.second != b.second) {
        return a.second > b.second; // Sort by mutual friends (Descending)
    }
    return a.first < b.first;       // Tie-breaker: Alphabetical (Ascending)
});
std::cout << "--- Suggested Friends ---" << std::endl;
int limit = std::min((int)candidates.size(), n); // Handles if there are fewer than N candidates
for (int i = 0; i < limit; i++) {
    std::cout << candidates[i].first << " (" << candidates[i].second << " mutual friends)" << std::endl;
}
}


void Graph::outputPosts(std::string username, int n) {
    // 1. Safety check
    if (network.find(username) == network.end()) {
        std::cout << "Error: User '" << username << "' does not exist!" << std::endl;
        return;
    }

    // 2. Grab the user and trigger their timeline's new function
    std::cout << "--- " << username << "'s Posts ---" << std::endl;
    network[username]->timeline.displayRecentPosts(n);
}
void Graph::addPost(std::string username, std::string post) {
    // 1. Safety check: Does the user actually exist?
    if (network.find(username) == network.end()) {
        std::cout << "Error: User '" << username << "' does not exist!" << std::endl;
        return;
    }

    // 2. Find the user, access their timeline, and use the AVL logic you already wrote!
    network[username]->timeline.addPost(post);
    
    std::cout << "Post added to " << username << "'s timeline successfully." << std::endl;
}
void Graph::displayTimeline(std::string username){
     if (network.find(username) == network.end()) {
        std::cout << "Error: User '" << username << "' does not exist!" << std::endl;
        return;
    }
    network[username]->timeline.displaytimeline();
}