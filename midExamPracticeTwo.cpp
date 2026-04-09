#include <iostream>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

class User
{
private:
    string username;
    int userId;
    bool status;

    // checks if the name is empty or just spaces
    bool isValidUsername() const
    {
        bool hasText = false;

        for (int i = 0; i < username.length(); i++)
        {
            if (username[i] != ' ')
            {
                hasText = true;
            }
        }

        return hasText;
    }

    // checks the full user info
    bool hasValidInfo() const
    {
        bool valid = true;

        if (!isValidUsername())
        {
            valid = false;
        }

        if (userId < 0)
        {
            valid = false;
        }

        return valid;
    }

public:
    User(string newUsername, int newUserId)
    {
        username = newUsername;
        userId = newUserId;

        if (hasValidInfo())
        {
            status = true;
        }
        else
        {
            status = false;
        }
    }

    User(string newUsername, int newUserId, bool newStatus)
    {
        username = newUsername;
        userId = newUserId;

        if (hasValidInfo())
        {
            status = newStatus;
        }
        else
        {
            status = false;
        }
    }

    string toString() const
    {
        string statusText;
        string shownUsername;

        if (status)
        {
            statusText = "yes";
        }
        else
        {
            statusText = "no";
        }

        if (isValidUsername())
        {
            shownUsername = username;
        }
        else
        {
            shownUsername = "";
        }

        stringstream builder;
        builder << "USER(" << shownUsername << ") ID(" << userId << ") ACTIVE(" << statusText << ")";

        return builder.str();
    }

    bool isConflict(const User &otherUser) const
    {
        bool matchFound = false;

        if (username == otherUser.username)
        {
            matchFound = true;
        }

        if (userId == otherUser.userId)
        {
            matchFound = true;
        }

        return matchFound;
    }

    bool getStatus() const
    {
        return status;
    }

    void setStatus(bool newStatus)
    {
        if (hasValidInfo())
        {
            status = newStatus;
        }
        else
        {
            status = false;
        }
    }

    bool isGreater(const User &otherUser) const
    {
        bool result = false;

        if (userId > otherUser.userId)
        {
            result = true;
        }

        return result;
    }

    User *clone() const
    {
        User *copiedUser = nullptr;

        if (hasValidInfo())
        {
            copiedUser = new User(username, userId, status);
        }

        return copiedUser;
    }
};

void isBounded(const User users[], int size, bool &bounded, bool &areAllActive)
{
    bounded = false;
    areAllActive = false;

    // size 0 means both answers stay false
    if (size > 0)
    {
        int smallestIndex = 0;
        int largestIndex = 0;
        areAllActive = true;

        // one pass through the array
        for (int i = 0; i < size; i++)
        {
            if (!users[i].getStatus())
            {
                areAllActive = false;
            }

            if (users[smallestIndex].isGreater(users[i]))
            {
                smallestIndex = i;
            }

            if (users[i].isGreater(users[largestIndex]))
            {
                largestIndex = i;
            }
        }

        bool firstIsBoundary = false;
        bool lastIsBoundary = false;

        if (users[0].getStatus())
        {
            if (0 == smallestIndex || 0 == largestIndex)
            {
                firstIsBoundary = true;
            }
        }

        if (users[size - 1].getStatus())
        {
            if ((size - 1) == smallestIndex || (size - 1) == largestIndex)
            {
                lastIsBoundary = true;
            }
        }

        if (firstIsBoundary && lastIsBoundary)
        {
            if (smallestIndex != largestIndex)
            {
                bounded = true;
            }
        }
    }
}

vector<User *> *createUsers(const string usernames[], const int userIds[], int size, int &notCreatedCount)
{
    vector<User *> *userList = new vector<User *>;
    notCreatedCount = 0;

    // go through both arrays once
    for (int i = 0; i < size; i++)
    {
        User *newUser = new User(usernames[i], userIds[i]);

        if (newUser->getStatus())
        {
            userList->push_back(newUser);
        }
        else
        {
            delete newUser;
            notCreatedCount++;
        }
    }

    return userList;
}

int main()
{
    // Question1 Test Code:
    User firstUser("smith", 1234);
    User secondUser("johnson", 5678, false);
    User thirdUser("", 123);
    User fourthUser("john", -1);
    User fifthUser("   ", 500, true);

    cout << firstUser.toString() << endl;
    cout << secondUser.toString() << endl;
    cout << thirdUser.toString() << endl;
    cout << fourthUser.toString() << endl;
    cout << fifthUser.toString() << endl;

    cout << endl;

    cout << "firstUser status: " << firstUser.getStatus() << endl;
    cout << "thirdUser status: " << thirdUser.getStatus() << endl;

    cout << endl;

    cout << "firstUser conflict with secondUser: " << firstUser.isConflict(secondUser) << endl;

    User sixthUser("smith", 9999);
    cout << "firstUser conflict with sixthUser: " << firstUser.isConflict(sixthUser) << endl;

    cout << endl;

    cout << "secondUser greater than firstUser: " << secondUser.isGreater(firstUser) << endl;
    cout << "firstUser greater than secondUser: " << firstUser.isGreater(secondUser) << endl;

    cout << endl;

    firstUser.setStatus(false);
    cout << "firstUser after setStatus(false): " << firstUser.toString() << endl;

    thirdUser.setStatus(true);
    cout << "thirdUser after setStatus(true): " << thirdUser.toString() << endl;

    cout << endl;

    User *copy1 = firstUser.clone();
    User *copy2 = thirdUser.clone();

    if (copy1 != nullptr)
    {
        cout << "copy1: " << copy1->toString() << endl;
    }
    else
    {
        cout << "copy1 is nullptr" << endl;
    }

    if (copy2 != nullptr)
    {
        cout << "copy2: " << copy2->toString() << endl;
    }
    else
    {
        cout << "copy2 is nullptr" << endl;
    }

    delete copy1;
    delete copy2;

    cout << endl;
    // Question2 Test Code:
    cout << "----- Question 2 Tests -----" << endl;

    bool bounded;
    bool areAllActive;

    User group1[] = {
        User("Destiny", 10),
        User("Paul", 20),
        User("Brianna", 15),
        User("Cam", 30)};

    isBounded(group1, 4, bounded, areAllActive);
    cout << "group1 bounded: " << bounded << endl;
    cout << "group1 all active: " << areAllActive << endl;

    cout << endl;

    User group2[] = {
        User("Destiny", 30),
        User("Paul", 15),
        User("Brianna", 20),
        User("Cam", 10)};

    isBounded(group2, 4, bounded, areAllActive);
    cout << "group2 bounded: " << bounded << endl;
    cout << "group2 all active: " << areAllActive << endl;

    cout << endl;

    User group3[] = {
        User("Destiny", 20),
        User("Paul", 10),
        User("Brianna", 30),
        User("Cam", 15)};

    isBounded(group3, 4, bounded, areAllActive);
    cout << "group3 bounded: " << bounded << endl;
    cout << "group3 all active: " << areAllActive << endl;

    cout << endl;

    User group4[] = {
        User("Destiny", 10),
        User("", 20),
        User("Brianna", 15),
        User("Cam", 30)};

    isBounded(group4, 4, bounded, areAllActive);
    cout << "group4 bounded: " << bounded << endl;
    cout << "group4 all active: " << areAllActive << endl;

    cout << endl;

    User *emptyGroup = nullptr;
    isBounded(emptyGroup, 0, bounded, areAllActive);
    cout << "empty group bounded: " << bounded << endl;
    cout << "empty group all active: " << areAllActive << endl;

    cout << endl;
    // Question3 Test Code:
    cout << "----- Question 3 Tests -----" << endl;

    string names[] = {"Alejandra", "", "Johnny", "   ", "Peter"};
    int ids[] = {101, 202, -5, 404, 505};
    int notCreatedCount = 0;

    vector<User *> *createdUsers = createUsers(names, ids, 5, notCreatedCount);

    cout << "not created count: " << notCreatedCount << endl;
    cout << "created users size: " << createdUsers->size() << endl;

    for (int i = 0; i < (int)createdUsers->size(); i++)
    {
        cout << (*createdUsers)[i]->toString() << endl;
    }

    for (int i = 0; i < (int)createdUsers->size(); i++)
    {
        delete (*createdUsers)[i];
    }

    delete createdUsers;

    return 0;
}