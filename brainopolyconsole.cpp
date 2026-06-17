#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>
#include <ios>

using namespace std;

// ==========================================
//                 STRUCTURES
// ==========================================

struct DistrictData {
    string name;
    int cost;
};

struct Question {
    string q;
    vector<string> opt;
    int ans; // 1-indexed (1 to 4)
};

// ==========================================
//                PLAYER CLASS
// ==========================================
class Player {
public:
    string name;
    int position = 0;
    int points = 0;       // Everyone starts at 0 points
    int coins = 5000;     // Initial starting wallet balance
    bool skip = false;
    bool isComputer = false;

    string domain;
    string subdomain = ""; // Blank by default, conditionally assigned
    string difficulty = ""; // Blank by default, conditionally assigned
    int districtsFullyOwned = 0;

    Player(string n, bool comp = false) {
        name = n;
        isComputer = comp;
    }

    // Dynamic conversion rule: 1000 points -> 1200 coins
    void checkPointConversion() {
        if (points >= 1000) {
            int conversionCycles = points / 1000;
            coins += conversionCycles * 1200;
            points %= 1000;
            cout << "\n[CONVERSION] " << name << " hit 1000 points! Earned +" 
                 << (conversionCycles * 1200) << " coins. Points reset. Current points: " << points << "\n";
        }
    }
};

// ==========================================
//          GLOBAL BOARD CONFIGURATION
// ==========================================

const vector<string> board = {
    "START", "Jaipur 3000 coins", "Quiz", "Boost (+300 coins)", "Delhi 7000",
    "Quiz", "Mumbai 7400", "Tax (-50 coins)", "Bangalore 6200 coins", "Bonus +200pts ",
    "Pune", "Boost+200 coins", "Chennai6800", "Empty", "Quiz",
    "Skip", "Ahmedabad4200 ", "Tax(-50 coins)", "Surat 3300", "Jump(+3)",
    "Lucknow 4400", "Boost+200 coins", "Jump-2", "Bhopal 3400", "Silchar 5000",
    "Chandigarh 4600", "Nagpur 4800", "Tax(-50 coins)", "Patna 3500", "Quiz",
    "Indore 3500", "Boost", "Goa 7600", "Quiz", "Jump+3",
    "Kolkata 9000", "Boost", "Jump+1", "Quiz", "Hyderabad 7600"
};

// Tracks status: -1 = Unowned, 0-3 = Fully Owned by Player ID
vector<int> propertyOwner(40, -1);
// Tracks if property was only partially bought
vector<bool> isPartialOwnership(40, false);
// Tracks the exact amount of coins invested in partial purchases
vector<int> partialInvestmentAmount(40, 0);

// Identifies if a tile is a purchasable asset and extracts data cleanly
bool isDistrictTile(int index, DistrictData &data) {
    string tile = board[index];
    
    if (tile == "START" || tile == "Quiz" || tile == "Boost" || tile == "Tax" || 
        tile == "Bonus" || tile == "Empty" || tile == "Skip" || 
        tile.find("Boost") != string::npos || tile.find("Tax") != string::npos || 
        tile.find("Bonus") != string::npos || tile.find("Jump") != string::npos) {
        return false;
    }
    
    stringstream ss(tile);
    string nameStr;
    int costVal = 0;
    ss >> nameStr;
    
    if (ss >> costVal) {
        data.name = nameStr;
        data.cost = costVal;
        return true;
    }
    
    data.name = nameStr;
    if (nameStr == "Jaipur") data.cost = 3000;
    else if (nameStr == "Delhi") data.cost = 7000;
    else if (nameStr == "Mumbai") data.cost = 7400;
    else if (nameStr == "Bangalore") data.cost = 6200;
    else if (nameStr == "Pune") data.cost = 4000; 
    else if (nameStr == "Chennai6800") { data.name = "Chennai"; data.cost = 6800; }
    else if (nameStr == "Ahmedabad4200") { data.name = "Ahmedabad"; data.cost = 4200; }
    else if (nameStr == "Surat") data.cost = 3300;
    else if (nameStr == "Lucknow") data.cost = 4400;
    else if (nameStr == "Bhopal") data.cost = 3400;
    else if (nameStr == "Silchar") data.cost = 5000;
    else if (nameStr == "Chandigarh") data.cost = 4600;
    else if (nameStr == "Nagpur") data.cost = 4800;
    else if (nameStr == "Patna") data.cost = 3500;
    else if (nameStr == "Indore") data.cost = 3500;
    else if (nameStr == "Goa") data.cost = 7600;
    else if (nameStr == "Kolkata") data.cost = 9000;
    else if (nameStr == "Hyderabad") data.cost = 7600;
    else data.cost = 3500; 
    
    
    return true;
}

int countTotalDistricts() {
    int count = 0;
    for (int i = 0; i < 40; i++) {
        DistrictData d;
        if (isDistrictTile(i, d)) count++;
    }
    return count;
}

// ==========================================
//       AUTHENTICATION ENGINE SYSTEM
// ==========================================
bool checkUserExists(const string &username, string &password) {
    ifstream file("users.txt");
    if (!file.is_open()) return false;
    
    string u, p;
    while (file >> u >> p) {
        if (u == username) {
            password = p;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void registerUser(const string &username, const string &password) {
    ofstream file("users.txt", ios::app);
    if (file.is_open()) {
        file << username << " " << password << "\n";
        file.close();
    }
}

string handleAuthentication() {
    cout << "=========================================\n";
    cout << "          AUTHENTICATION MODULE          \n";
    cout << "=========================================\n";
    cout << "1. Login\n2. Signup\n3. Guest\nChoose an option: ";
    int choice;
    cin >> choice;

    string username, password, foundPassword;

    if (choice == 2) { 
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        if (checkUserExists(username, foundPassword)) {
            cout << "\n[!] Notice: Account already exists! Redirecting to login process...\n";
            while (true) {
                cout << "Enter password for [" << username << "]: ";
                cin >> password;
                if (password == foundPassword) {
                    cout << "[+] Login successful!\n";
                    return username;
                }
                cout << "[-] Incorrect password. Try again.\n";
            }
        } else {
            registerUser(username, password);
            cout << "[+] Signup successful! Credentials saved \n";
            return username;
        }
    } 
    else if (choice == 1) { 
        while (true) {
            cout << "Enter username: ";
            cin >> username;
            cout << "Enter password: ";
            cin >> password;

            if (!checkUserExists(username, foundPassword)) {
                cout << "\n[!] Username not found! Please register to create an account first...\n";
                cout << "Set password for your new account [" << username << "]: ";
                cin >> password;
                registerUser(username, password);
                cout << "[+] Account created successfully! Logged in as: " << username << "\n";
                return username;
            } else if (password == foundPassword) {
                cout << "[+] Login successful!\n";
                return username;
            } else {
                cout << "[-] Incorrect password. Try again.\n";
            }
        }
    } 
    else { 
        cout << "Entering as Guest.\n";
        return "Guest";
    }
}

// ==========================================
//      DYNAMIC QUESTION FILENAME ROUTER
// ==========================================
string buildFilename(string domain, string sub, string diff) {
    transform(domain.begin(), domain.end(), domain.begin(), ::tolower);
    transform(sub.begin(), sub.end(), sub.begin(), ::tolower);
    transform(diff.begin(), diff.end(), diff.begin(), ::tolower);

    if (domain == "gk") {
        if (sub == "static") return "gk_static.txt";
        if (sub == "current") return "gk_current.txt";
    }
    if (domain == "riddles") {
        return "riddles_" + diff + ".txt";
    }
    if (domain == "math" || domain == "maths") {
        return "maths_" + diff + ".txt";
    }
    if (domain == "english") {
        return "eng_" + sub + "_" + diff + ".txt";
    }
    if (domain == "coding") {
        return sub + "_" + diff + ".txt";
    }
    return "gk_static.txt"; 
}

Question generateMockQuestion() {
    Question q;
    q.q = " What is the default access modifier of classes in C++?";
    q.opt = {"public", "private", "protected", "friend"};
    q.ans = 2;
    return q;
}

Question fetchQuestion(Player &p) {
    string filename = buildFilename(p.domain, p.subdomain, p.difficulty);
    ifstream file(filename);
    
    if (!file.is_open()) {
        return generateMockQuestion();
    }

    vector<string> lines;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) lines.push_back(line);
    }
    file.close();

    if (lines.empty()) return generateMockQuestion();

    string chosenLine = lines[rand() % lines.size()];
    stringstream ss(chosenLine);
    string part;
    vector<string> parts;

    while (getline(ss, part, '|')) {
        parts.push_back(part);
    }

    if (parts.size() < 6) return generateMockQuestion();

    Question q;
    q.q = parts[0];
    q.opt = {parts[1], parts[2], parts[3], parts[4]};
    q.ans = stoi(parts[5]);
    return q;
}

// Handles calculations for interactive/automated Quiz spaces
void executeQuizTile(Player &p) {
    cout << "\n--- QUIZ CHALLENGE MODE FOR " << p.name << " ---\n";
    Question q = fetchQuestion(p);
    
    cout << "Question: " << q.q << "\n";
    for (int i = 0; i < 4; i++) {
        cout << (i + 1) << ") " << q.opt[i] << "\n";
    }

    int choice = -1;
    bool lifelineUsed = false;

    if (p.isComputer) {
        if (p.points >= 200 && (rand() % 3 == 0)) {
            lifelineUsed = true;
        }
        if (lifelineUsed) {
            p.points -= 200;
            choice = q.ans; 
        } else {
            choice = (rand() % 4) + 1;
        }
    } 
    else {
        if (p.points >= 200) {
            cout << "Enter your answer (1-4) or enter [5] to use the 50-50 Lifeline (Costs 200 pts): ";
        } else {
            cout << "Enter your answer (1-4) [Lifeline locked - requires 200 points]: ";
        }
        cin >> choice;

        if (choice == 5 && p.points >= 200) {
            lifelineUsed = true;
            p.points -= 200;
            cout << "\n[LIFELINE ACTIVATED] 200 points deducted. Eliminating two wrong options...\n";
            
            int correctIdx = q.ans;
            int remainingWrongIdx = -1;
            for (int i = 1; i <= 4; i++) {
                if (i != correctIdx) {
                    remainingWrongIdx = i;
                    if (rand() % 2 == 0) break;
                }
            }
            
            cout << "--- 50-50 Remaining Options ---\n";
            if (correctIdx < remainingWrongIdx) {
                cout << correctIdx << ") " << q.opt[correctIdx - 1] << "\n";
                cout << remainingWrongIdx << ") " << q.opt[remainingWrongIdx - 1] << "\n";
            } else {
                cout << remainingWrongIdx << ") " << q.opt[remainingWrongIdx - 1] << "\n";
                cout << correctIdx << ") " << q.opt[correctIdx - 1] << "\n";
            }

            cout << "Enter your final answer choice from the remaining items: ";
            cin >> choice;
        } 
        else if (choice == 5 && p.points < 200) {
            cout << "[!] Insufficient points to activate lifeline. Defaulting to full option mode.\n";
            cout << "Enter answer selection (1-4): ";
            cin >> choice;
        }
    }

    if (choice == q.ans) {
        int pointsEarned = 0;
        if (p.domain == "gk") {
            pointsEarned = (p.subdomain == "static") ? 200 : 300;
        } else { 
            if (p.difficulty == "easy") pointsEarned = 200;
            else if (p.difficulty == "medium") pointsEarned = 350;
            else if (p.difficulty == "hard") pointsEarned = 500;
        }
        
        cout << "[+] CORRECT! You earn +" << pointsEarned << " points!\n";
        p.points += pointsEarned;
    } else {
        cout << "[-] INCORRECT! The correct choice was option (" << q.ans << ").\n";
    }
    p.checkPointConversion();
}

// ==========================================
//          GAME ENGINE LOGIC LOOP
// ==========================================
void runTileMechanics(Player &p, int playerIdx, vector<Player> &allPlayers) {
    if (p.position == 0) {
        cout << "[START SPACE] " << p.name << " landed directly on START!\n";
    }

    DistrictData currentDistrict;
    
    if (isDistrictTile(p.position, currentDistrict)) {
        int currentOwner = propertyOwner[p.position];
        
        if (currentOwner == -1) { 
            cout << "\n[DISTRICT TILE] " << currentDistrict.name << " is completely unowned!\n";
            cout << "Price: " << currentDistrict.cost << " coins. You have: " << p.coins << " coins.\n";
            
            bool decision = false;
            if (p.coins >= currentDistrict.cost) {
                if (p.isComputer) decision = (rand() % 2 == 0);
                else {
                    cout << "Would you like to buy " << currentDistrict.name << " completely? (y/n): ";
                    char response; cin >> response;
                    decision = (response == 'y' || response == 'Y');
                }

                if (decision) {
                    p.coins -= currentDistrict.cost;
                    propertyOwner[p.position] = playerIdx;
                    isPartialOwnership[p.position] = false;
                    p.districtsFullyOwned++;
                    cout << "[TRANSACTION COMPLETE] " << p.name << " fully bought " << currentDistrict.name << "!\n";
                }
            } 
            else if (p.coins > 0) { 
                if (p.isComputer) decision = (rand() % 2 == 0);
                else {
                    cout << "[!] Insufficient coins. Partially purchase " 
                         << currentDistrict.name << " using ALL your remaining " << p.coins << " coins? (y/n): ";
                    char response; cin >> response;
                    decision = (response == 'y' || response == 'Y');
                }

                if (decision) {
                    cout << "[PARTIAL OWNERSHIP] " << p.name << " claimed partial rights on " 
                         << currentDistrict.name << " for " << p.coins << " coins!\n";
                    partialInvestmentAmount[p.position] = p.coins;
                    p.coins = 0;
                    propertyOwner[p.position] = playerIdx;
                    isPartialOwnership[p.position] = true; 
                }
            }
        } 
        else if (isPartialOwnership[p.position]) { 
            if (currentOwner == playerIdx) {
                cout << "\n[HOME-PARTIAL] You currently hold partial rights on " << currentDistrict.name << ".\n";
                int remainingCost = currentDistrict.cost - partialInvestmentAmount[p.position];
                cout << "Complete your purchase for the remaining " << remainingCost << " coins? (You have: " << p.coins << ")\n";
                
                if (p.coins >= remainingCost) {
                    bool decision = true;
                    if (!p.isComputer) {
                        cout << "Upgrade to full ownership? (y/n): ";
                        char response; cin >> response;
                        decision = (response == 'y' || response == 'Y');
                    }
                    if (decision) {
                        p.coins -= remainingCost;
                        isPartialOwnership[p.position] = false;
                        p.districtsFullyOwned++;
                        cout << "[UPGRADE COMPLETE] " << p.name << " now fully owns " << currentDistrict.name << "!\n";
                    }
                }
            } 
            else { 
                Player &originalBuyer = allPlayers[currentOwner];
                cout << "\n[PARTIAL TAKEOVER OPPORTUNITY] Landed on " << currentDistrict.name 
                     << " which was only PARTIALLY bought by " << originalBuyer.name << ".\n";
                cout << "Full Price: " << currentDistrict.cost << " coins. You have: " << p.coins << " coins.\n";

                if (p.coins >= currentDistrict.cost) {
                    bool takeoverDecision = false;
                    if (p.isComputer) takeoverDecision = true;
                    else {
                        cout << "Do you want to pay the FULL price of " << currentDistrict.cost 
                             << " coins to buy this property out and trigger a full refund to " << originalBuyer.name << "? (y/n): ";
                        char response; cin >> response;
                        takeoverDecision = (response == 'y' || response == 'Y');
                    }

                    if (takeoverDecision) {
                        int refundAmount = partialInvestmentAmount[p.position];
                        p.coins -= currentDistrict.cost;
                        
                        originalBuyer.coins += refundAmount;
                        
                        propertyOwner[p.position] = playerIdx;
                        isPartialOwnership[p.position] = false;
                        p.districtsFullyOwned++;
                        
                        cout << "[TAKEOVER COMPLETE] " << p.name << " has fully purchased the district! " 
                             << originalBuyer.name << " received a full refund of " << refundAmount << " coins.\n";
                    }
                } else {
                    cout << "[IDLE] You cannot afford the full takeover price. No actions triggered.\n";
                }
            }
        }
        else { 
            if (currentOwner != playerIdx) {
                Player &landlord = allPlayers[currentOwner];
                cout << "\n[RENT DUE] Landed on " << currentDistrict.name << " owned fully by " << landlord.name << ". Rent fee: 100 coins.\n";
                
                if (p.coins >= 100) {
                    p.coins -= 100;
                    landlord.coins += 100;
                    cout << p.name << " paid 100 coins rent to " << landlord.name << ".\n";
                } else {
                    int finalCash = p.coins;
                    p.coins = 0;
                    landlord.coins += finalCash;
                    cout << p.name << " handed over final " << finalCash << " coins to " << landlord.name << ".\n";
                }
            } else {
                cout << "\n[HOME] Resting on your own territory: " << currentDistrict.name << ".\n";
            }
        }
        return;
    }

    string tileStr = board[p.position];

    if (tileStr == "Quiz" || tileStr.find("Quiz") != string::npos) {
        executeQuizTile(p);
    } 
    else if (tileStr.find("Boost") != string::npos) {
        if (tileStr.find("+200") != string::npos) {
            cout << "[BOOST] +200 coins rewarded!\n";
            p.coins += 200;
        } else {
            cout << "[BOOST] +300 coins rewarded!\n";
            p.coins += 300;
        }
    } 
    else if (tileStr.find("Tax") != string::npos) {
        cout << "[TAX] -50 coins deducted.\n";
        p.coins = max(0, p.coins - 50);
    } 
    else if (tileStr.find("Bonus") != string::npos) {
        cout << "[BONUS] +200 points rewarded!\n";
        p.points += 200;
    } 
    else if (tileStr.find("Jump(+3)") != string::npos || tileStr.find("Jump+3") != string::npos) {
        cout << "[JUMP] Teleporting forward 3 spaces!\n";
        int oldPos = p.position;
        p.position = (p.position + 3) % 40;
        if (p.position < oldPos) { 
            cout << "[START BONUS] Passed START via Jump! Received +500 coins.\n";
            p.coins += 500;
        }
        runTileMechanics(p, playerIdx, allPlayers);
    } 
    else if (tileStr.find("Jump-2") != string::npos) {
        cout << "[JUMP] Moving backward 2 spaces!\n";
        p.position = (p.position - 2 + 40) % 40;
        runTileMechanics(p, playerIdx, allPlayers);
    } 
    else if (tileStr.find("Jump+1") != string::npos) {
        cout << "[JUMP] Advancing forward 1 space!\n";
        int oldPos = p.position;
        p.position = (p.position + 1) % 40;
        if (p.position < oldPos) {
            cout << "[START BONUS] Passed START via Jump! Received +500 coins.\n";
            p.coins += 500;
        }
        runTileMechanics(p, playerIdx, allPlayers);
    } 
    else if (tileStr == "Skip") {
        cout << "[SKIP STATUS] Turn skip flag set for the next round rotation.\n";
        p.skip = true;
    } 
    else {
        cout << "[IDLE] Safe Zone space. No transactions occur.\n";
    }

    p.checkPointConversion();
}

bool evaluateEndgame(int targetCount) {
    int fullyOwnedCount = 0;
    for (int i = 0; i < 40; i++) {
        DistrictData d;
        if (isDistrictTile(i, d) && propertyOwner[i] != -1 && !isPartialOwnership[i]) {
            fullyOwnedCount++;
        }
    }
    return (fullyOwnedCount >= targetCount);
}

// Interactively sets up game attributes
void configureProfile(Player &p) {
    p.points = 0; 

    cout << "\n=========================================\n";
    cout << "      SELECT ACADEMIC TOPIC: " << p.name << "\n";
    cout << "=========================================\n";
    cout << "1. Math\n2. English\n3. Coding\n4. General Knowledge (GK)\n5. Riddles\nChoice: ";
    int choice; cin >> choice;

    if (choice == 1) {
        p.domain = "math";
        cout << "Select Question Difficulty to determine scoring (1. Easy, 2. Medium, 3. Hard): ";
        int diff; cin >> diff;
        p.difficulty = (diff == 1) ? "easy" : (diff == 2) ? "medium" : "hard";
    } 
    else if (choice == 2) {
        p.domain = "english";
        cout << "Select Sub-Domain (1. Grammar, 2. Vocab, 3. Idioms): ";
        int sub; cin >> sub;
        p.subdomain = (sub == 1) ? "grammar" : (sub == 2) ? "vocab" : "idioms";
        
        cout << "Select Question Difficulty to determine scoring (1. Easy, 2. Medium, 3. Hard): ";
        int diff; cin >> diff;
        p.difficulty = (diff == 1) ? "easy" : (diff == 2) ? "medium" : "hard";
    } 
    else if (choice == 3) {
        p.domain = "coding";
        cout << "Select language option:\n1. cpp\n2. python\n3. java\n4. js\n5. html\n6. css\n7. sql\n8. csharp\n9. ruby\nChoice: ";
        int sub; cin >> sub;
        vector<string> languages = {"cpp", "python", "java", "js", "html", "css", "sql", "csharp", "ruby"};
        p.subdomain = languages[(sub >= 1 && sub <= 9) ? sub - 1 : 0];

        cout << "Select Question Difficulty to determine scoring (1. Easy, 2. Medium, 3. Hard): ";
        int diff; cin >> diff;
        p.difficulty = (diff == 1) ? "easy" : (diff == 2) ? "medium" : "hard";
    } 
    else if (choice == 4) { 
        p.domain = "gk";
        cout << "Select Sub-Domain (1. Static, 2. Current): ";
        int sub; cin >> sub;
        p.subdomain = (sub == 1) ? "static" : "current";
    }
    else {
        p.domain = "riddles";
        cout << "Select Riddle Difficulty to determine scoring (1. Easy, 2. Medium, 3. Hard): ";
        int diff; cin >> diff;
        p.difficulty = (diff == 1) ? "easy" : (diff == 2) ? "medium" : "hard";
    }
}

void assignRandomAIProfile(Player &comp) {
    comp.points = 0;
    vector<string> domains = {"math", "english", "coding", "gk", "riddles"};
    comp.domain = domains[rand() % 5];

    if (comp.domain == "math") {
        int dRand = rand() % 3;
        comp.difficulty = (dRand == 0) ? "easy" : (dRand == 1) ? "medium" : "hard";
    } 
    else if (comp.domain == "english") {
        vector<string> subs = {"grammar", "vocab", "idioms"};
        comp.subdomain = subs[rand() % 3];
        int dRand = rand() % 3;
        comp.difficulty = (dRand == 0) ? "easy" : (dRand == 1) ? "medium" : "hard";
    } 
    else if (comp.domain == "coding") {
        vector<string> subs = {"cpp", "python", "java", "js", "html", "css", "sql", "csharp", "ruby"};
        comp.subdomain = subs[rand() % 9];
        int dRand = rand() % 3;
        comp.difficulty = (dRand == 0) ? "easy" : (dRand == 1) ? "medium" : "hard";
    } 
    else if (comp.domain == "gk") {
        int sRand = rand() % 2;
        comp.subdomain = (sRand == 0) ? "static" : "current";
    }
    else {
        int dRand = rand() % 3;
        comp.difficulty = (dRand == 0) ? "easy" : (dRand == 1) ? "medium" : "hard";
    }
}

// ==========================================
//                MAIN EXECUTION
// ==========================================
int main() {
    srand(time(0));

    cout << "=========================================\n";
    cout << "          WELCOME TO BRAINOPOLY          \n";
    cout << "=========================================\n\n";

    handleAuthentication();

    int totalPlayersCount = 1;
    cout << "\nEnter number of players (1-4): ";
    cin >> totalPlayersCount;
    if (totalPlayersCount < 1) totalPlayersCount = 1;
    if (totalPlayersCount > 4) totalPlayersCount = 4;

    vector<Player> matchSession;

    if (totalPlayersCount == 1) { 
        string p1Name;
        cout << "\nEnter nickname for Player 1: ";
        cin >> p1Name;
        
        Player p1(p1Name, false);
        Player comp("Computer", true);

        configureProfile(p1);
        assignRandomAIProfile(comp);

        matchSession.push_back(p1);
        matchSession.push_back(comp);
    } 
    else { 
        for (int i = 0; i < totalPlayersCount; i++) {
            string currentName;
            cout << "\nEnter nickname for Player " << (i + 1) << ": ";
            cin >> currentName;

            Player p(currentName, false);
            configureProfile(p);
            matchSession.push_back(p);
        }
    }

    int targetAssetDistricts = countTotalDistricts();

    cout << "\n=========================================\n";
    cout << "          CONFIRMED MATCH STATUS         \n";
    cout << "=========================================\n";
    for (const auto &p : matchSession) {
        cout << " -> Nickname: " << p.name 
             << " | Coins: " << p.coins 
             << " | Starting Points: " << p.points 
             << " | Domain: " << p.domain;
        if (!p.subdomain.empty()) cout << " | Subdomain: " << p.subdomain;
        if (!p.difficulty.empty()) cout << " | Difficulty: " << p.difficulty;
        cout << "\n";
    }
    cout << "Total fully bought properties required to trigger endgame: " << targetAssetDistricts << "\n";
    cout << "Let the game begin!\n\n";

    int turnRoundCounter = 1;
    while (!evaluateEndgame(targetAssetDistricts)) {
        cout << "\n=========================================\n";
        cout << "            GAME ROUND TIER: " << turnRoundCounter << "\n";
        cout << "=========================================\n";

        for (size_t i = 0; i < matchSession.size(); i++) {
            Player &activePlayer = matchSession[i];

            if (activePlayer.skip) {
                cout << "\n[!] " << activePlayer.name << "'s turn was skipped this round!\n";
                activePlayer.skip = false;
                continue;
            }

            if (!activePlayer.isComputer) {
                cout << "\n[" << activePlayer.name << "] Press ENTER to roll the dice...";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get(); 
            } else {
                cout << "\n[" << activePlayer.name << " (Computer AI) executing actions...]\n";
            }

            int diceResult = (rand() % 6) + 1;
            cout << "Roll: " << activePlayer.name << " rolled a " << diceResult << "!\n";

            int previousPosition = activePlayer.position;
            activePlayer.position = (activePlayer.position + diceResult) % 40;

            if (activePlayer.position < previousPosition) {
                cout << "\n[START BONUS] " << activePlayer.name << " passed START! Earned +500 coins.\n";
                activePlayer.coins += 500;
            }

            runTileMechanics(activePlayer, i, matchSession);

            cout << "Dashboard Status: [" << activePlayer.name 
                 << "] | Coins: " << activePlayer.coins 
                 << " | Points: " << activePlayer.points 
                 << " | Districts Fully Owned: " << activePlayer.districtsFullyOwned << "\n";

            if (evaluateEndgame(targetAssetDistricts)) break;
        }
        turnRoundCounter++;
    }

    // ==========================================
    //     SYNCHRONIZED WINNER RESOLUTION TIERS
    // ==========================================
    cout << "\n=========================================\n";
    cout << "      MATCH CONCLUDED: EVALUATING SCORE  \n";
    cout << "=========================================\n";

    int maxOwned = -1;
    for (const auto &p : matchSession) {
        if (p.districtsFullyOwned > maxOwned) maxOwned = p.districtsFullyOwned;
    }

    vector<size_t> topContenders;
    for (size_t i = 0; i < matchSession.size(); i++) {
        if (matchSession[i].districtsFullyOwned == maxOwned) {
            topContenders.push_back(i);
        }
    }

    size_t finalWinnerIdx = topContenders[0];

    // TIE-BREAKER 1: Coins + Points (Net Worth)
    if (topContenders.size() > 1) {
        cout << "[TIE-BREAKER 1] Property counts match! Evaluating total net worth (Coins + Points)...\n";
        int maxNetWorth = -1;
        vector<size_t> netWorthContenders;

        for (size_t idx : topContenders) {
            int netWorth = matchSession[idx].coins + matchSession[idx].points;
            if (netWorth > maxNetWorth) {
                maxNetWorth = netWorth;
            }
        }

        for (size_t idx : topContenders) {
            int netWorth = matchSession[idx].coins + matchSession[idx].points;
            if (netWorth == maxNetWorth) {
                netWorthContenders.push_back(idx);
            }
        }

        finalWinnerIdx = netWorthContenders[0];

        // TIE-BREAKER 2: Raw Wallet Coins
        if (netWorthContenders.size() > 1) {
            cout << "[TIE-BREAKER 2] Net worth match! Evaluating raw wallet coins...\n";
            int maxRawCoins = -1;
            for (size_t idx : netWorthContenders) {
                if (matchSession[idx].coins > maxRawCoins) {
                    maxRawCoins = matchSession[idx].coins;
                    finalWinnerIdx = idx;
                }
            }
        }
    }

    cout << "\n🏆 THE BRAINOPOLY CHAMPION IS: " << matchSession[finalWinnerIdx].name << " 🏆\n";
    cout << "Final Scorecard Metrics:\n";
    cout << " -> Fully Owned Properties: " << matchSession[finalWinnerIdx].districtsFullyOwned << "\n";
    cout << " -> Final Wallet Balance: " << matchSession[finalWinnerIdx].coins << " coins\n";
    cout << " -> Standing Score: " << matchSession[finalWinnerIdx].points << " points\n";
    cout << "=========================================\n";

    return 0;
}