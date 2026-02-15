#include <iostream>
#include <string>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// --- Data Structures ---
struct Player {
    string name;
    int health = 100;
    int gold = 50;
    int potion_count = 1;
    bool has_sword = false;
    bool has_amulet = false; // New item for game completion
};

// --- Function Prototypes ---
void display_stats(const Player& player);
int get_choice(int max_options);
void wait_for_enter();
void scene_start(Player& player);
void scene_forest_path(Player& player);
void scene_old_shrine(Player& player);
void scene_goblin_camp(Player& player);
void scene_river_crossing(Player& player);
void scene_ancient_temple(Player& player); // New scene for game completion
bool handle_combat(Player& player, const string& enemy_name, int enemy_health, int enemy_damage);
void use_potion(Player& player);
bool check_game_completion(const Player& player); // New function to check win condition

// --- Main Function ---
int main() {
    srand(static_cast<unsigned int>(time(0)));

    cout << "============================================" << endl;
    cout << "       THE WHISPERWIND TRIAL - A C++ RPG    " << endl;
    cout << "============================================" << endl;

    Player adventurer;
    scene_start(adventurer);
    scene_forest_path(adventurer);

    cout << "\n============================================" << endl;
    cout << adventurer.name << ", your adventure has reached an end." << endl;
    cout << "Thank you for playing The Whisperwind Trial!" << endl;
    cout << "============================================" << endl;

    return 0;
}

// --- Utility Functions ---
void display_stats(const Player& player) {
    cout << "\n--- Current Stats: " << player.name << " ---" << endl;
    cout << "  Health: " << player.health << "/100" << endl;
    cout << "  Gold: " << player.gold << endl;
    cout << "  Potions: " << player.potion_count << endl;
    cout << "  Weapon: " << (player.has_sword ? "Iron Sword" : "Fists") << endl;
    cout << "  Amulet: " << (player.has_amulet ? "Ancient Amulet" : "None") << endl;
    cout << "------------------------------------------" << endl;
}

int get_choice(int max_options) {
    string line;
    int choice = -1;

    while (true) {
        cout << "\nEnter your choice (1-" << max_options << "): ";
        if (!std::getline(cin, line)) {
            cin.clear();
            continue;
        }

        auto start = line.find_first_not_of(" \t\r\n");
        auto end = line.find_last_not_of(" \t\r\n");
        if (start == string::npos) {
            cout << "Invalid input. Please enter a number between 1 and " << max_options << ": ";
            continue;
        }
        string trimmed = line.substr(start, end - start + 1);

        try {
            size_t idx = 0;
            int value = stoi(trimmed, &idx);
            if (idx != trimmed.size()) {
                throw invalid_argument("extra chars");
            }
            if (value >= 1 && value <= max_options) {
                choice = value;
                break;
            } else {
                cout << "Invalid input. Please enter a number between 1 and " << max_options << ": ";
            }
        } catch (...) {
            cout << "Invalid input. Please enter a number between 1 and " << max_options << ": ";
        }
    }

    return choice;
}

void wait_for_enter() {
    cout << "\n[Press ENTER to continue...]" << endl;
    string dummy;
    std::getline(cin, dummy);
}

void use_potion(Player& player) {
    if (player.potion_count > 0 && player.health < 100) {
        player.health = min(100, player.health + 30);
        player.potion_count--;
        cout << "\n*** You drink a potion and feel revitalized! Health restored to "
             << player.health << ". Potions left: " << player.potion_count << " ***" << endl;
    } else if (player.health >= 100) {
        cout << "\n*** You are already at full health. Save your potion! ***" << endl;
    } else {
        cout << "\n*** You have no potions left! ***" << endl;
    }
    wait_for_enter();
}

bool check_game_completion(const Player& player) {
    return player.has_amulet;
}

// --- Game Scenarios ---
void scene_start(Player& player) {
    cout << "You awaken in a damp, mossy forest. You don't remember how you got here." << endl;
    cout << "What is your name, adventurer? ";

    getline(cin, player.name);
    if (player.name.empty()) {
        player.name = "Adventurer";
    }

    cout << "\nWelcome, " << player.name << ". Your quest begins now." << endl;
    cout << "Legend says an Ancient Amulet lies hidden in the Whisperwind Temple." << endl;
    cout << "Find it to complete your trial!" << endl;
    display_stats(player);
    wait_for_enter();
}

void scene_forest_path(Player& player) {
    int choice;

    while (player.health > 0 && !check_game_completion(player)) {
        cout << "\n--- FOREST PATH ---" << endl;
        cout << "The path splits ahead. To your left, you see a faint, shimmering light." << endl;
        cout << "To your right, you hear the muffled sounds of conversation." << endl;
        cout << "Straight ahead, ancient stone steps lead upward into misty hills." << endl;
        cout << "\n1. Follow the shimmering light (Old Shrine - Find gear)." << endl;
        cout << "2. Investigate the sounds (Goblin Camp - Fight for loot)." << endl;
        cout << "3. Look for a way across the river (Risk/Reward)." << endl;
        cout << "4. Climb the ancient steps (Whisperwind Temple - Find the Amulet)." << endl;
        cout << "5. Check Stats/Use Potion." << endl;

        choice = get_choice(5);

        if (choice == 1) {
            scene_old_shrine(player);
        } else if (choice == 2) {
            scene_goblin_camp(player);
        } else if (choice == 3) {
            scene_river_crossing(player);
        } else if (choice == 4) {
            scene_ancient_temple(player);
        } else if (choice == 5) {
            display_stats(player);
            if (player.potion_count > 0 && player.health < 100) {
                cout << "Do you want to use a potion? (1: Yes / 2: No): ";
                if (get_choice(2) == 1) {
                    use_potion(player);
                }
            } else {
                wait_for_enter();
            }
        }
    }
    
    if (check_game_completion(player)) {
        cout << "\n*** VICTORY! ***" << endl;
        cout << "With the Ancient Amulet in your possession, you feel a surge of power." << endl;
        cout << "You have completed the Whisperwind Trial! The forest seems to bow before you." << endl;
        cout << "Final Stats:" << endl;
        display_stats(player);
        wait_for_enter();
    }
}

void scene_old_shrine(Player& player) {
    cout << "\n--- OLD SHRINE ---" << endl;
    cout << "You approach a crumbling stone shrine. A glowing, rusty Iron Sword rests on the pedestal." << endl;

    if (!player.has_sword) {
        cout << "1. Take the sword (It feels heavy, but powerful)." << endl;
        cout << "2. Leave the sword and head back." << endl;
        if (get_choice(2) == 1) {
            player.has_sword = true;
            cout << "\n*** You pick up the Iron Sword! Your attack power has increased. ***" << endl;
        } else {
            cout << "\nYou decide not to disturb the shrine's offering." << endl;
        }
    } else {
        cout << "You already have the Iron Sword. You feel a strange sense of calm here." << endl;
    }
    wait_for_enter();
}

void scene_goblin_camp(Player& player) {
    cout << "\n--- GOBLIN CAMP ---" << endl;
    cout << "You stumble upon a small, dirty goblin camp. A lone, grumpy Goblin Guard stands watch." << endl;
    cout << "It notices you and raises its crude club!" << endl;

    if (handle_combat(player, "Goblin Guard", 60, 6)) {
        cout << "\nYou defeated the Goblin Guard! You loot its miserable pack." << endl;
        int loot = rand() % 25 + 10;
        player.gold += loot;
        player.potion_count++;
        cout << "*** You gained " << loot << " Gold and 1 Potion! ***" << endl;
    } else {
        if (player.health <= 0) return;
        cout << "\nYou managed to escape back into the forest, wounded but alive." << endl;
    }
    wait_for_enter();
}

void scene_river_crossing(Player& player) {
    cout << "\n--- RIVER CROSSING ---" << endl;
    cout << "You find a wide, fast-moving river. There is a rickety rope bridge and a narrow, slippery path along the bank." << endl;
    cout << "1. Attempt to cross the rickety bridge (High Risk, Quick)." << endl;
    cout << "2. Take the slippery path (Low Risk, Slow, but safer)." << endl;

    if (get_choice(2) == 1) {
        int roll = rand() % 100;
        if (roll < 70) {
            cout << "\nYou sprint across the bridge! You made it safely to the other side." << endl;
            cout << "On the other side, you find a small treasure chest with 35 Gold!" << endl;
            player.gold += 35;
        } else {
            int damage = rand() % 15 + 5;
            player.health -= damage;
            cout << "\n*CRACK!* The bridge gives way! You manage to catch the rope, but the impact and struggle cost you "
                 << damage << " Health." << endl;
            if (player.health <= 0) {
                cout << player.name << " succumbed to the current and the fall. The trial ends here." << endl;
                return;
            }
        }
    } else {
        cout << "\nYou carefully navigate the slippery path. It takes time, but you arrive safely." << endl;
        cout << "You spot a small hidden sack. You find 20 Gold." << endl;
        player.gold += 20;
    }
    wait_for_enter();
}

void scene_ancient_temple(Player& player) {
    cout << "\n--- WHISPERWIND TEMPLE ---" << endl;
    cout << "You climb the ancient stone steps to a magnificent but crumbling temple." << endl;
    cout << "Inside, a massive Stone Guardian blocks your path to the inner sanctum!" << endl;
    
    if (handle_combat(player, "Stone Guardian", 90, 10)) {
        cout << "\nThe Stone Guardian crumbles to dust! You enter the inner sanctum." << endl;
        cout << "There, on a velvet pedestal, rests the Ancient Amulet of Whisperwind!" << endl;
        cout << "\n1. Take the Ancient Amulet (Complete your quest)" << endl;
        cout << "2. Leave it (Continue exploring)" << endl;
        
        if (get_choice(2) == 1) {
            player.has_amulet = true;
            cout << "\n*** You take the Ancient Amulet! Power flows through you. ***" << endl;
            cout << "*** You have found the legendary treasure! ***" << endl;
        } else {
            cout << "\nYou decide the amulet is better left where it is for now." << endl;
        }
    } else {
        if (player.health <= 0) return;
        cout << "\nYou retreat from the temple, the Stone Guardian's roars echoing behind you." << endl;
    }
    wait_for_enter();
}

bool handle_combat(Player& player, const string& enemy_name, int enemy_health, int enemy_damage) {
    int enemy_max_health = enemy_health;
    int player_base_damage = player.has_sword ? 15 : 8;

    cout << "\n!!! COMBAT INITIATED: " << enemy_name << " !!!" << endl;

    while (player.health > 0 && enemy_health > 0) {
        cout << "\n------------------------------------------" << endl;
        cout << "Your Health: " << player.health << " | " << enemy_name
             << " Health: " << enemy_health << "/" << enemy_max_health << endl;
        cout << "1. Attack" << endl;
        cout << "2. Use Potion (Potions left: " << player.potion_count << ")" << endl;
        cout << "3. Attempt to Flee" << endl;

        int choice = get_choice(3);

        if (choice == 1) {
            int player_damage = player_base_damage + (rand() % 5);
            enemy_health -= player_damage;
            cout << "\n-> You strike the " << enemy_name << " for " << player_damage << " damage." << endl;
            if (enemy_health <= 0) {
                cout << "\n*CRITICAL HIT!* The " << enemy_name << " collapses. You are victorious!" << endl;
                return true;
            }
        } else if (choice == 2) {
            use_potion(player);
        } else if (choice == 3) {
            int roll = rand() % 100;
            if (roll < 40) {
                cout << "\n-> You narrowly escape! Combat ends." << endl;
                return false;
            } else {
                cout << "\n-> You failed to flee! The " << enemy_name << " blocks your path." << endl;
            }
        }

        if (enemy_health > 0) {
            int damage_taken = enemy_damage + (rand() % 4);
            player.health -= damage_taken;
            cout << "<- The " << enemy_name << " attacks you for " << damage_taken << " damage." << endl;

            if (player.health <= 0) {
                player.health = 0;
                cout << "\n!!! DEFEAT !!!" << endl;
                cout << player.name << "'s journey has ended here, defeated by the " << enemy_name << "." << endl;
                return false;
            }
        }
    }
    return player.health > 0;
}