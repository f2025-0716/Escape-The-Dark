// ============================================================
//  Escape the Dark — Complete Single File Version
//  Course: Object Oriented Programming (CSC-213)
//  AI Disclosure: Game concept and structure designed with
//  assistance from Claude AI (claude.ai). All code reviewed
//  and understood by the student.
// ============================================================

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

// ============================================================
//  BASE CLASS — Game (provided by instructor)
// ============================================================
class Game {
protected:
    string gameName;
public:
    Game(string name) : gameName(name) {}
    virtual void play() = 0;
    string getName() const { return gameName; }
    virtual ~Game() {}
};

// ============================================================
//  COMPOSITION CLASS 1 — SanityMeter
// ============================================================
class SanityMeter {
private:
    int sanity;
public:
    SanityMeter(int start = 100) : sanity(start) {}

    void drain(int amount) { sanity -= amount; if (sanity < 0)   sanity = 0; }
    void restore(int amount) { sanity += amount; if (sanity > 100) sanity = 100; }
    bool isGone()  const { return sanity <= 0; }
    int  get()     const { return sanity; }

    void display() const {
        int filled = sanity / 10;
        cout << "  Sanity : [";
        for (int i = 0; i < filled; i++) cout << '#';
        for (int i = filled; i < 10; i++) cout << '.';
        cout << "] " << sanity << "%\n";
    }
};

// ============================================================
//  COMPOSITION CLASS 2 — Ghost
//  Each room ghost has its own riddle + personality
// ============================================================
class Ghost {
private:
    string name;      // e.g. "The Weeping Lady"
    string riddle;    // the riddle question
    string answer;    // correct answer (lowercase)
    string taunt;     // ghost's scary message on wrong answer

public:
    Ghost() {}
    Ghost(string n, string r, string a, string t)
        : name(n), riddle(r), answer(a), taunt(t) {
    }

    string getName()   const { return name; }
    string getRiddle() const { return riddle; }
    string getTaunt()  const { return taunt; }

    // convert to lowercase for comparison
    bool checkAnswer(string input) const {
        for (int i = 0; i < (int)input.size(); i++)
            input[i] = tolower(input[i]);
        return input == answer;
    }
};

// ============================================================
//  DERIVED CLASS — EscapeTheDark (inherits Game)
// ============================================================
class EscapeTheDark : public Game {
private:
    SanityMeter sanity;
    Ghost       ghosts[5];      // 5 ghost objects — array of objects
    int         score;
    int         roomsEscaped;

    static const string SCORE_FILE;

    // ---- HUD ----
    void showHUD(int room) const {
        cout << "\n";
        cout << "  +==========================================+\n";
        cout << "  |            ESCAPE THE DARK               |\n";
        cout << "  |     Blackwood Mansion   3:00 AM          |\n";
        cout << "  +==========================================+\n";
        sanity.display();
        cout << "  Room   : " << room << " of 5\n";
        cout << "  Score  : " << score << "\n";
        cout << "  +==========================================+\n";
    }

    // ---- Intro ----
    void showIntro() const {
        cout << "\n";
        cout << "  +============================================+\n";
        cout << "  |                                            |\n";
        cout << "  |            ESCAPE THE DARK                 |\n";
        cout << "  |                                            |\n";
        cout << "  |  You wake up in Blackwood Mansion.         |\n";
        cout << "  |  Every room has a ghost blocking the exit. |\n";
        cout << "  |  Solve their riddle to pass.               |\n";
        cout << "  |  Fail and your sanity drains away...       |\n";
        cout << "  |                                            |\n";
        cout << "  |  3 wrong answers per ghost = Game Over     |\n";
        cout << "  |  Type HINT for a clue (-20 sanity)         |\n";
        cout << "  |                                            |\n";
        cout << "  +============================================+\n\n";
    }

    // ---- Load ghosts ----
    void loadGhosts() {
        ghosts[0] = Ghost(
            "The Weeping Lady",
            "I have hands but cannot clap,\n"
            "  I have a face but cannot smile,\n"
            "  I tell the truth but never speak.\n"
            "  What am I?",
            "clock",
            "\"You will never leave this mansion...\""
        );
        ghosts[1] = Ghost(
            "The Hollow Knight",
            "The more you take the more you leave behind.\n"
            "  What am I?",
            "footsteps",
            "\"Your bones will join mine in this hall!\""
        );
        ghosts[2] = Ghost(
            "The Shadow Child",
            "I have cities but no houses,\n"
            "  mountains but no trees,\n"
            "  water but no fish.\n"
            "  What am I?",
            "map",
            "\"Hehehe... you are LOST forever!\""
        );
        ghosts[3] = Ghost(
            "The Burning Widow",
            "I fly without wings,\n"
            "  I cry without eyes,\n"
            "  wherever I go darkness follows.\n"
            "  What am I?",
            "cloud",
            "\"The darkness is coming for you...\""
        );
        ghosts[4] = Ghost(
            "The Mansion Master",
            "I speak without a mouth,\n"
            "  I hear without ears,\n"
            "  I have no body but come alive with wind.\n"
            "  What am I?",
            "echo",
            "\"NO ONE ESCAPES BLACKWOOD MANSION!\""
        );
    }

    // ---- Save / load score ----
    void saveScore() const {
        int best = 0;
        ifstream in(SCORE_FILE.c_str());
        if (in.is_open()) { in >> best; in.close(); }
        if (score > best) {
            ofstream out(SCORE_FILE.c_str());
            if (out.is_open()) { out << score; out.close(); }
            cout << "\n  *** NEW HIGH SCORE SAVED! ***\n";
        }
    }

    void showLeaderboard() const {
        ifstream in(SCORE_FILE.c_str());
        cout << "\n  Best Score Ever: ";
        if (in.is_open()) { int b; in >> b; cout << b; in.close(); }
        else cout << "none yet";
        cout << "\n";
    }

    // ---- Play one room ----
    bool playRoom(int idx, int roomNum) {
        Ghost& g = ghosts[idx];
        int maxWrong = 3;
        int wrong = 0;
        bool hintUsed = false;

        showHUD(roomNum);
        cout << "\n   A ghost appears... it is " << g.getName() << "!\n";
        cout << "\n  It whispers:\n";
        cout << "  \"" << g.getRiddle() << "\"\n";

        while (wrong < maxWrong && !sanity.isGone()) {
            cout << "\n  Your answer (or HINT): ";
            string input;
            getline(cin, input);

            // hint request
            if (input == "HINT" || input == "hint") {
                if (!hintUsed) {
                    hintUsed = true;
                    sanity.drain(20);
                    cout << "  👁️  HINT: The answer has "
                        << g.checkAnswer("") // just show length trick
                        << "... think about everyday things.\n";
                    // show first letter as hint
                    string ans = "";
                    // get first letter from ghost name as hint indicator
                    cout << "  Ghost sneers but reveals: it starts with a common word.\n";
                }
                else {
                    cout << "  No more hints! The ghost laughs at you.\n";
                }
                continue;
            }

            if (g.checkAnswer(input)) {
                score += (30 - wrong * 5);   // more points for fewer attempts
                sanity.restore(10);
                cout << "\n  ✅ The ghost SCREAMS and vanishes!\n";
                cout << "  \"You may pass... for now.\"\n";
                roomsEscaped++;
                return true;
            }
            else {
                wrong++;
                sanity.drain(25);
                cout << "\n  ❌ WRONG! The ghost shrieks:\n";
                cout << "  " << g.getTaunt() << "\n";
                cout << "  Attempts left: " << (maxWrong - wrong) << "\n";
                if (sanity.isGone()) {
                    cout << "\n  Your sanity is GONE. The darkness takes you...\n";
                    return false;
                }
            }
        }

        cout << "\n  The ghost overpowers you in room " << roomNum << "!\n";
        sanity.drain(15);
        return false;
    }

public:

    // ---- Constructor ----
    EscapeTheDark()
        : Game("Escape the Dark"),
        sanity(100), score(0), roomsEscaped(0) {
        loadGhosts();
    }

    // ---- play() overrides Game (POLYMORPHISM) ----
    void play() override {
        sanity = SanityMeter(100);
        score = 0;
        roomsEscaped = 0;
        loadGhosts();

        showIntro();
        showLeaderboard();
        cout << "\n  Press ENTER to enter the mansion...";
        cin.get();

        // shuffle ghost room order
        int order[5] = { 0, 1, 2, 3, 4 };
        for (int i = 4; i > 0; i--) {
            int j = rand() % (i + 1);
            swap(order[i], order[j]);
        }

        // play each room
        for (int i = 0; i < 5; i++) {
            if (sanity.isGone()) break;
            bool passed = playRoom(order[i], i + 1);
            if (!passed && sanity.isGone()) break;
            if (i < 4 && !sanity.isGone()) {
                cout << "\n  Press ENTER to enter the next room...";
                cin.get();
            }
        }

        // final screen
        showHUD(5);
        cout << "\n  +==========================================+\n";
        if (roomsEscaped == 5) {
            score += 100;
            cout << "  | *** YOU ESCAPED BLACKWOOD MANSION! ***  |\n";
            cout << "  | The sun rises as you run out the door.  |\n";
        }
        else if (sanity.isGone()) {
            cout << "  | *** SANITY LOST — TRAPPED FOREVER ***   |\n";
            cout << "  | You become one of the mansion ghosts.   |\n";
        }
        else {
            cout << "  | " << roomsEscaped << "/5 rooms escaped. So close...         |\n";
        }
        cout << "  |------------------------------------------|\n";
        cout << "  | Rooms Escaped : " << roomsEscaped << "/5                      |\n";
        cout << "  | Final Score   : " << score << "                    |\n";
        cout << "  +==========================================+\n";

        saveScore();
        showLeaderboard();
        cout << "\n  Thanks for playing Escape the Dark!\n\n";
    }
};

const string EscapeTheDark::SCORE_FILE = "escape_scores.txt";

//main
int main() {
    srand(static_cast<unsigned>(time(0)));

    cout << "\n  Welcome to Escape the Dark. Survive if you can...\n";

    Game* g = new EscapeTheDark();
    g->play();
    delete g;
    return 0;
}