#include "Graph.hpp"
#include <iostream>
#include <string>
 int main()
{
    Graph socialNetwork;
    std::string command;

    std::cout << "--- Social Network Simulator Booted ---" << std::endl;
    std::cout << "Commands: ADD_USER, ADD_FRIEND, POST, TIMELINE, RECENT, LIST_FRIENDS, BFS, SUGGEST, EXIT\n"
              << std::endl;

    // The infinite loop keeps the terminal open until you type "EXIT"
    while (true)
    {
        std::cout << "> ";
        std::cin >> command; // Read the first word typed

        if (command == "EXIT")
        {
            std::cout << "Shutting down..." << std::endl;
            break;
        }
        else if (command == "ADD_USER")
        {
            std::string name;

            // std::ws tells C++ to ignore the space right after "ADD_USER"
            // std::getline reads the ENTIRE rest of the line until you hit Enter
            std::getline(std::cin >> std::ws, name);

            socialNetwork.addUser(name);
            std::cout << "[Success] User " << name << " added." << std::endl;
        }
        else if (command == "ADD_FRIEND")
        {
            std::string user1, user2;
            std::cin >> user1 >> user2;
            socialNetwork.addFriend(user1, user2);
        }
        else if (command == "POST")
        {
            std::string name;
            std::cin >> name;

            // To grab a multi-word post with spaces, we use getline
            std::string content;
            std::getline(std::cin, content);

            socialNetwork.addPost(name, content);
        }
        else if (command == "TIMELINE")
        {
            std::string name;
            std::cin >> name;
            socialNetwork.displayTimeline(name);
        }
        else if (command == "RECENT")
        {
            std::string name;
            int n;
            std::cin >> name >> n;
            socialNetwork.outputPosts(name, n);
        }
        else if (command == "LIST_FRIENDS")
        {
            std::string name;
            std::cin >> name;
            socialNetwork.listfriends(name);
        }
        else if (command == "BFS")
        {
            std::string user1, user2;
            std::cin >> user1 >> user2;
            int dist = socialNetwork.degree_of_separation(user1, user2);
            if (dist != -1)
            {
                std::cout << "Degrees of separation: " << dist << std::endl;
            }
        }
        else if (command == "SUGGEST")
        {
            std::string name;
            int n;
            std::cin >> name >> n;
            socialNetwork.suggestFriends(name, n);
        }
        else
        {
            std::cout << "Error: Unknown command." << std::endl;
            // Clear the rest of the garbage line so it doesn't break the loop
            std::cin.ignore(10000, '\n');
        }
    }

    return 0;
}
