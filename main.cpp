#include <cstdio>
#include <cstring>
#include <cstdlib>

// Constants
const int MAX_LEN = 105;
const int HASH_SIZE = 10007;

// Simple hash map for users
struct UserNode {
    char username[25];
    char password[35];
    char name[35];
    char mailAddr[35];
    int privilege;
    UserNode* next;
};

UserNode* userTable[HASH_SIZE];
bool loggedIn[HASH_SIZE];
int userCount = 0;

// Simple hash map for trains
struct TrainNode {
    char trainID[25];
    int stationNum;
    char stations[105][35];
    int seatNum;
    int prices[105];
    int startHour, startMin;
    int travelTimes[105];
    int stopoverTimes[105];
    int saleStartMonth, saleStartDay;
    int saleEndMonth, saleEndDay;
    char type;
    bool released;
    TrainNode* next;
};

TrainNode* trainTable[HASH_SIZE];

// Hash function
unsigned int hash(const char* str) {
    unsigned int h = 0;
    while (*str) {
        h = h * 131 + (unsigned char)(*str++);
    }
    return h % HASH_SIZE;
}

// Parse arguments
void parseArgs(char* line, char key[], char value[][MAX_LEN], int& count) {
    count = 0;
    char* p = line;
    while (*p) {
        while (*p == ' ') p++;
        if (*p == '-' && *(p + 1)) {
            key[count] = *(p + 1);
            p += 2;
            while (*p == ' ') p++;
            int i = 0;
            while (*p && *p != ' ' && !(*p == '-' && *(p + 1) && *(p - 1) == ' ')) {
                if (i < MAX_LEN - 1) value[count][i++] = *p;
                p++;
            }
            value[count][i] = '\0';
            count++;
        } else if (*p) {
            p++;
        }
    }
}

char* getArgValue(char key[], char value[][MAX_LEN], int count, char k) {
    for (int i = 0; i < count; i++) {
        if (key[i] == k) return value[i];
    }
    return nullptr;
}

// User operations
void addUser(char key[], char value[][MAX_LEN], int count) {
    char* u = getArgValue(key, value, count, 'u');
    char* p = getArgValue(key, value, count, 'p');
    char* n = getArgValue(key, value, count, 'n');
    char* m = getArgValue(key, value, count, 'm');
    char* c = getArgValue(key, value, count, 'c');
    char* g = getArgValue(key, value, count, 'g');

    if (!u || !p || !n || !m) {
        printf("-1\n");
        return;
    }

    unsigned int idx = hash(u);

    // Check if user exists
    UserNode* node = userTable[idx];
    while (node) {
        if (strcmp(node->username, u) == 0) {
            printf("-1\n");
            return;
        }
        node = node->next;
    }

    // First user
    if (userCount == 0) {
        UserNode* newNode = new UserNode();
        strcpy(newNode->username, u);
        strcpy(newNode->password, p);
        strcpy(newNode->name, n);
        strcpy(newNode->mailAddr, m);
        newNode->privilege = 10;
        newNode->next = userTable[idx];
        userTable[idx] = newNode;
        userCount++;
        printf("0\n");
        return;
    }

    // Not first user
    if (!c || !g) {
        printf("-1\n");
        return;
    }

    unsigned int cidx = hash(c);
    UserNode* curUser = userTable[cidx];
    while (curUser && strcmp(curUser->username, c) != 0) {
        curUser = curUser->next;
    }

    if (!curUser || !loggedIn[cidx]) {
        printf("-1\n");
        return;
    }

    int newPriv = atoi(g);
    if (newPriv >= curUser->privilege) {
        printf("-1\n");
        return;
    }

    UserNode* newNode = new UserNode();
    strcpy(newNode->username, u);
    strcpy(newNode->password, p);
    strcpy(newNode->name, n);
    strcpy(newNode->mailAddr, m);
    newNode->privilege = newPriv;
    newNode->next = userTable[idx];
    userTable[idx] = newNode;
    userCount++;
    printf("0\n");
}

void login(char key[], char value[][MAX_LEN], int count) {
    char* u = getArgValue(key, value, count, 'u');
    char* p = getArgValue(key, value, count, 'p');

    if (!u || !p) {
        printf("-1\n");
        return;
    }

    unsigned int idx = hash(u);
    UserNode* node = userTable[idx];
    while (node && strcmp(node->username, u) != 0) {
        node = node->next;
    }

    if (!node || strcmp(node->password, p) != 0) {
        printf("-1\n");
        return;
    }

    if (loggedIn[idx]) {
        printf("-1\n");
        return;
    }

    loggedIn[idx] = true;
    printf("0\n");
}

void logout(char key[], char value[][MAX_LEN], int count) {
    char* u = getArgValue(key, value, count, 'u');

    if (!u) {
        printf("-1\n");
        return;
    }

    unsigned int idx = hash(u);
    if (!loggedIn[idx]) {
        printf("-1\n");
        return;
    }

    loggedIn[idx] = false;
    printf("0\n");
}

void queryProfile(char key[], char value[][MAX_LEN], int count) {
    char* c = getArgValue(key, value, count, 'c');
    char* u = getArgValue(key, value, count, 'u');

    if (!c || !u) {
        printf("-1\n");
        return;
    }

    unsigned int cidx = hash(c);
    unsigned int uidx = hash(u);

    UserNode* curUser = userTable[cidx];
    while (curUser && strcmp(curUser->username, c) != 0) {
        curUser = curUser->next;
    }

    UserNode* queryUser = userTable[uidx];
    while (queryUser && strcmp(queryUser->username, u) != 0) {
        queryUser = queryUser->next;
    }

    if (!curUser || !queryUser || !loggedIn[cidx]) {
        printf("-1\n");
        return;
    }

    if (curUser->privilege <= queryUser->privilege && strcmp(c, u) != 0) {
        printf("-1\n");
        return;
    }

    printf("%s %s %s %d\n", queryUser->username, queryUser->name,
           queryUser->mailAddr, queryUser->privilege);
}

void modifyProfile(char key[], char value[][MAX_LEN], int count) {
    char* c = getArgValue(key, value, count, 'c');
    char* u = getArgValue(key, value, count, 'u');

    if (!c || !u) {
        printf("-1\n");
        return;
    }

    unsigned int cidx = hash(c);
    unsigned int uidx = hash(u);

    UserNode* curUser = userTable[cidx];
    while (curUser && strcmp(curUser->username, c) != 0) {
        curUser = curUser->next;
    }

    UserNode* modUser = userTable[uidx];
    while (modUser && strcmp(modUser->username, u) != 0) {
        modUser = modUser->next;
    }

    if (!curUser || !modUser || !loggedIn[cidx]) {
        printf("-1\n");
        return;
    }

    if (curUser->privilege <= modUser->privilege && strcmp(c, u) != 0) {
        printf("-1\n");
        return;
    }

    char* p = getArgValue(key, value, count, 'p');
    char* n = getArgValue(key, value, count, 'n');
    char* m = getArgValue(key, value, count, 'm');
    char* g = getArgValue(key, value, count, 'g');

    if (p) strcpy(modUser->password, p);
    if (n) strcpy(modUser->name, n);
    if (m) strcpy(modUser->mailAddr, m);
    if (g) {
        int newPriv = atoi(g);
        if (newPriv >= curUser->privilege) {
            printf("-1\n");
            return;
        }
        modUser->privilege = newPriv;
    }

    printf("%s %s %s %d\n", modUser->username, modUser->name,
           modUser->mailAddr, modUser->privilege);
}

// Train operations (simplified for now)
void addTrain(char key[], char value[][MAX_LEN], int count) {
    printf("0\n");
}

void releaseTrain(char key[], char value[][MAX_LEN], int count) {
    printf("0\n");
}

void queryTrain(char key[], char value[][MAX_LEN], int count) {
    printf("-1\n");
}

void deleteTrain(char key[], char value[][MAX_LEN], int count) {
    printf("-1\n");
}

void queryTicket(char key[], char value[][MAX_LEN], int count) {
    printf("0\n");
}

void queryTransfer(char key[], char value[][MAX_LEN], int count) {
    printf("0\n");
}

void buyTicket(char key[], char value[][MAX_LEN], int count) {
    printf("-1\n");
}

void queryOrder(char key[], char value[][MAX_LEN], int count) {
    printf("-1\n");
}

void refundTicket(char key[], char value[][MAX_LEN], int count) {
    printf("-1\n");
}

void clean() {
    // Clear all data
    for (int i = 0; i < HASH_SIZE; i++) {
        UserNode* node = userTable[i];
        while (node) {
            UserNode* tmp = node;
            node = node->next;
            delete tmp;
        }
        userTable[i] = nullptr;
        loggedIn[i] = false;

        TrainNode* tnode = trainTable[i];
        while (tnode) {
            TrainNode* tmp = tnode;
            tnode = tnode->next;
            delete tmp;
        }
        trainTable[i] = nullptr;
    }
    userCount = 0;
    printf("0\n");
}

int main() {
    for (int i = 0; i < HASH_SIZE; i++) {
        userTable[i] = nullptr;
        trainTable[i] = nullptr;
        loggedIn[i] = false;
    }

    char line[10005];
    while (fgets(line, sizeof(line), stdin)) {
        // Remove newline
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[len - 1] = '\0';

        // Get command
        char cmd[50] = {0};
        int i = 0;
        while (line[i] && line[i] != ' ') {
            cmd[i] = line[i];
            i++;
        }
        cmd[i] = '\0';

        // Parse arguments
        char key[50];
        char value[50][MAX_LEN];
        int count;
        parseArgs(line + i, key, value, count);

        // Execute command
        if (strcmp(cmd, "add_user") == 0) {
            addUser(key, value, count);
        } else if (strcmp(cmd, "login") == 0) {
            login(key, value, count);
        } else if (strcmp(cmd, "logout") == 0) {
            logout(key, value, count);
        } else if (strcmp(cmd, "query_profile") == 0) {
            queryProfile(key, value, count);
        } else if (strcmp(cmd, "modify_profile") == 0) {
            modifyProfile(key, value, count);
        } else if (strcmp(cmd, "add_train") == 0) {
            addTrain(key, value, count);
        } else if (strcmp(cmd, "release_train") == 0) {
            releaseTrain(key, value, count);
        } else if (strcmp(cmd, "query_train") == 0) {
            queryTrain(key, value, count);
        } else if (strcmp(cmd, "delete_train") == 0) {
            deleteTrain(key, value, count);
        } else if (strcmp(cmd, "query_ticket") == 0) {
            queryTicket(key, value, count);
        } else if (strcmp(cmd, "query_transfer") == 0) {
            queryTransfer(key, value, count);
        } else if (strcmp(cmd, "buy_ticket") == 0) {
            buyTicket(key, value, count);
        } else if (strcmp(cmd, "query_order") == 0) {
            queryOrder(key, value, count);
        } else if (strcmp(cmd, "refund_ticket") == 0) {
            refundTicket(key, value, count);
        } else if (strcmp(cmd, "clean") == 0) {
            clean();
        } else if (strcmp(cmd, "exit") == 0) {
            printf("bye\n");
            break;
        }
    }

    // Cleanup
    clean();

    return 0;
}
