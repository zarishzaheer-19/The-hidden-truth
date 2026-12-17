
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

//================================================
// CONSTANTS
//================================================

const int MAX_PLAYERS = 50;
const int CASES = 4;
const int SUSPECTS = 4;
const int CLUES = 6;
const int LOCATIONS = 8;
const int QUESTIONS = 5;
const int QUESTIONS_ALLOWED = 3;
const int TASKS = 13;
//================================================
// PLAYER DATA
//================================================

string playerName[MAX_PLAYERS];
int playerAge[MAX_PLAYERS];
int playerID[MAX_PLAYERS];

int caseScore[MAX_PLAYERS][CASES];
int solved[MAX_PLAYERS][CASES];
int wrongGuesses[MAX_PLAYERS][CASES];

// Reward flags:
// 0-5: Clues
// 6-9: Suspect interrogations
// 10: Evidence board
// 11: Correct accusation
// 12: First-attempt bonus

int rewards[MAX_PLAYERS][CASES][TASKS];

int totalPlayers = 0;
int currentPlayer = -1;

//================================================
// CASE DATA
//================================================

string caseTitle[CASES] = {
    "The Locked Room",
    "The Missing Manuscript",
    "The Museum Mystery",
    "The Last Train"
};

string caseHistory[CASES] = {
    "Richard Hale, a wealthy businessman, was found dead in his locked study. His business partner and family members are under suspicion. Investigate the scene and discover the truth.",

    "A valuable historical manuscript belonging to Edward Blake has disappeared from a locked archive. Several people had access to the collection. Find out who took it.",

    "A valuable diamond has disappeared from the Grand City Museum. Curator James Wilson has reported the incident. Investigate the museum staff and discover what happened.",

    "Samuel Reed disappeared during a late-night train journey. His belongings were found, but nobody knows what happened. Investigate the passengers and railway staff."
};

string crimeScene[CASES] = {
    "Richard Hale's private study",
    "Edward Blake's private archive",
    "The Grand City Museum",
    "The final carriage of the night train"
};

string suspects[CASES][SUSPECTS] = {
    {"Daniel Carter", "Sarah Miller", "Michael Hale", "Helen Brooks"},
    {"Nina Cole", "Omar Lewis", "Peter Shaw", "Grace Hill"},
    {"Mia Stone", "David King", "Alex Morgan", "Laura Chen"},
    {"Emily Ross", "Jack Turner", "Sofia Lane", "Robert Hayes"}
};

string relationships[CASES][SUSPECTS] = {
    {"Business partner", "Personal assistant", "Younger brother", "House manager"},
    {"Research assistant", "Rare-book dealer", "Former colleague", "Librarian"},
    {"Museum guide", "Security manager", "Senior researcher", "Accountant"},
    {"Passenger", "Train conductor", "Journalist", "Railway employee"}
};

string motives[CASES][SUSPECTS] = {
    {"Business disagreement", "Employment disagreement", "Inheritance dispute", "Personal disagreement"},
    {"Research ownership", "Financial interest", "Professional disagreement", "Archive access dispute"},
    {"Position dispute", "Security records", "Interest in the diamond", "Financial disagreement"},
    {"Travel disagreement", "Railway records", "Samuel's documents", "Personal disagreement"}
};

string alibis[CASES][SUSPECTS] = {
    {"At his office", "In the kitchen", "Outside the house", "Organizing guest rooms"},
    {"In the reading room", "Visiting a client", "Working in his office", "Checking the archive"},
    {"Guiding visitors", "Monitoring the entrance", "Checking research files", "Preparing financial reports"},
    {"Sleeping in her seat", "Checking tickets", "Writing notes", "Checking the final carriage"}
};

int culprit[CASES] = {0, 1, 2, 3};

//================================================
// CLUE DATA
//================================================

string clueNames[CASES][CLUES] = {
    {
        "Torn business agreement",
        "Stopped wall clock",
        "Secret meeting note",
        "Muddy shoeprint",
        "Torn letter from Sarah",
        "Missing diary page"
    },
    {
        "Damaged archive register",
        "Unusual delivery receipt",
        "Handwritten payment note",
        "Missing catalogue number",
        "Unusual ink mark",
        "Hidden library card"
    },
    {
        "Altered museum record",
        "Broken display seal",
        "Unusual visitor entry",
        "Research notebook",
        "Unmatched key record",
        "Missing photograph"
    },
    {
        "Unclaimed ticket",
        "Carriage register",
        "Folded travel note",
        "Unusual luggage tag",
        "Passenger timetable",
        "Torn newspaper"
    }
};

string clueDescription[CASES][CLUES] = {
    {
        "The agreement reveals a serious disagreement between Richard and his business partner.",
        "The clock stopped at 9:15 PM.",
        "The note mentions a private meeting.",
        "The print appears near the study entrance.",
        "The letter contains Sarah's concerns about her position.",
        "The diary page refers to a private business discussion."
    },
    {
        "The register contains an entry that does not match the original list.",
        "The receipt shows an unexpected delivery.",
        "The note mentions a payment that was not officially recorded.",
        "A catalogue number is missing.",
        "The ink mark matches another archive document.",
        "The card contains an unusual access record."
    },
    {
        "The museum record appears to have been changed.",
        "The display seal does not match the museum records.",
        "The visitor entry contains an unexplained name.",
        "The notebook contains notes about the diamond.",
        "The key record has an unexplained entry.",
        "The photograph shows an earlier display arrangement."
    },
    {
        "The ticket belongs to an unknown passenger.",
        "The register contains an unexplained entry.",
        "The note mentions a meeting on the train.",
        "The luggage tag has a different name.",
        "The timetable contains a handwritten correction.",
        "The newspaper contains a note about Samuel's journey."
    }
};

// Six locations contain clues; two contain nothing.

string locations[CASES][LOCATIONS] = {
    {"Study desk", "Bookshelf", "Wall clock", "Study entrance", "Writing table", "Diary shelf", "Garden path", "Guest room"},
    {"Archive desk", "Reading room", "Delivery counter", "Catalogue shelf", "Storage cabinet", "Librarian table", "Main entrance", "Staff room"},
    {"Display room", "Security office", "Visitor desk", "Research room", "Key cabinet", "Photo archive", "Cafeteria", "Parking area"},
    {"Passenger seat", "Train office", "Window seat", "Luggage rack", "Timetable board", "Newspaper stand", "Dining carriage", "Platform"}
};

// -1 means that no clue exists at that location.

int clueAtLocation[CASES][LOCATIONS] = {
    {0, 1, 2, 3, 4, 5, -1, -1},
    {0, 1, 2, 3, 4, 5, -1, -1},
    {0, 1, 2, 3, 4, 5, -1, -1},
    {0, 1, 2, 3, 4, 5, -1, -1}
};

//================================================
// INTERROGATION QUESTIONS
// Each row represents one suspect.
// The row number is caseNumber * 4 + suspectNumber.
//================================================

string questions[16][5] = {

    // CASE 1 - DANIEL
    {
        "Why did you disagree with Richard about the agreement?",
        "When did you last meet Richard?",
        "Can you explain the meeting note?",
        "Why was your name mentioned in the diary?",
        "What do you know about the stopped clock?"
    },

    // CASE 1 - SARAH
    {
        "Why did you write a letter to Richard?",
        "Where were you when the clock stopped?",
        "Did you notice anyone entering the study?",
        "What was your relationship with Richard recently?",
        "Can you explain the missing diary page?"
    },

    // CASE 1 - MICHAEL
    {
        "Why were you outside the house that evening?",
        "Did you know about Richard's business disagreement?",
        "When did you last visit the study?",
        "Can anyone confirm your location?",
        "What do you know about the muddy shoeprint?"
    },

    // CASE 1 - HELEN
    {
        "What were your responsibilities that evening?",
        "Did you hear any unusual sounds?",
        "Who had access to the study?",
        "When did you last see Richard?",
        "Can you explain the household schedule?"
    },

    // CASE 2 - NINA
    {
        "Why were you researching the manuscript?",
        "Who requested the archive register?",
        "Did you notice anything unusual in the reading room?",
        "When did you last see the manuscript?",
        "Can you explain your research notes?"
    },

    // CASE 2 - OMAR
    {
        "Why were you interested in purchasing the manuscript?",
        "Who arranged your delivery?",
        "Can you explain the unusual payment note?",
        "When did you visit the archive?",
        "What do you know about the missing catalogue number?"
    },

    // CASE 2 - PETER
    {
        "Why did you leave your office that afternoon?",
        "Did you know about the delivery receipt?",
        "Who had permission to access the storage cabinet?",
        "Can you confirm your work schedule?",
        "What do you know about the ink mark?"
    },

    // CASE 2 - GRACE
    {
        "When did you last update the archive register?",
        "Who borrowed the hidden library card?",
        "Did you notice any missing records?",
        "Can you explain the access log?",
        "Who visited the archive that afternoon?"
    },

    // CASE 3 - MIA
    {
        "Which visitors entered the display room?",
        "Did you notice anything unusual during your tour?",
        "Who was responsible for the display?",
        "Can you explain your visitor records?",
        "When did you last see the diamond?"
    },

    // CASE 3 - DAVID
    {
        "Why was the security log changed?",
        "Who had access to the key cabinet?",
        "Did you notice an unusual visitor?",
        "Can you explain the entrance records?",
        "Who checked the display seal?"
    },

    // CASE 3 - ALEX
    {
        "Why were you researching the diamond?",
        "Can you explain the changed museum record?",
        "Who gave you access to the research room?",
        "Did you visit the display room?",
        "What do you know about the missing photograph?"
    },

    // CASE 3 - LAURA
    {
        "Why were you reviewing the museum's finances?",
        "Did you notice any unusual transactions?",
        "Who requested the display records?",
        "Can you explain your financial report?",
        "When did you last visit the research room?"
    },

    // BONUS - EMILY
    {
        "Why did you choose this particular train?",
        "Did you speak with Samuel during the journey?",
        "What do you know about the unclaimed ticket?",
        "When did you last see Samuel?",
        "Can you explain your travel notes?"
    },

    // BONUS - JACK
    {
        "When did you check the final carriage?",
        "Who was listed in the carriage register?",
        "Can you explain the unusual luggage tag?",
        "Did Samuel speak to you?",
        "Why was the timetable corrected?"
    },

    // BONUS - SOFIA
    {
        "Why were you writing notes during the journey?",
        "Did you recognize the person with Samuel?",
        "What do you know about the newspaper?",
        "When did you last see Samuel?",
        "Can you confirm your seat number?"
    },

    // BONUS - ROBERT
    {
        "Why did you visit the final carriage?",
        "Who asked you to check the passenger list?",
        "Can you explain the register entry?",
        "Did you know Samuel before the journey?",
        "What do you know about the travel note?"
    }
};

//================================================
// INTERROGATION ANSWERS
// Every suspect has different answers.
//================================================

string answers[16][5] = {

    {
        "Richard wanted to end our partnership, and I disagreed.",
        "I met him earlier that evening.",
        "I do not remember writing that note.",
        "We discussed business matters recently.",
        "I noticed the clock had stopped, but I do not know why."
    },

    {
        "I was worried about losing my job.",
        "I was in the kitchen at that time.",
        "I did not see anyone enter.",
        "Our relationship had become uncomfortable.",
        "I know nothing about that page."
    },

    {
        "I went outside to make a phone call.",
        "I knew they had a disagreement.",
        "I visited the study earlier in the week.",
        "My neighbour can confirm my location.",
        "I noticed marks near the entrance."
    },

    {
        "I was organizing the guest rooms.",
        "I heard a sound from the study.",
        "Richard usually controlled access.",
        "I saw him earlier that evening.",
        "The schedule shows when everyone was working."
    },

    {
        "I was studying the manuscript's history.",
        "Edward requested the register himself.",
        "I noticed a visitor near the shelves.",
        "I saw it during my previous visit.",
        "My notes contain the research details."
    },

    {
        "I wanted to add it to my collection.",
        "I arranged the delivery myself.",
        "I cannot explain that payment.",
        "I visited the archive recently.",
        "I did not check the catalogue."
    },

    {
        "I had to collect some documents.",
        "I saw the receipt on the desk.",
        "The archive manager controlled access.",
        "My office records show my schedule.",
        "I noticed a strange mark on a page."
    },

    {
        "I updated it during my normal duties.",
        "I do not remember lending that card.",
        "Some old records were missing.",
        "The access log is kept at the front desk.",
        "Several people visited that day."
    },

    {
        "I guided visitors through the museum.",
        "I noticed people near the display.",
        "The curator managed the display.",
        "My visitor records are complete.",
        "I saw it during the morning tour."
    },

    {
        "There was an error in the security log.",
        "The manager and curator had access.",
        "I noticed someone near the entrance.",
        "The records show the visitors.",
        "I checked it during my normal round."
    },

    {
        "I was researching its history.",
        "I did not change any museum record.",
        "The curator approved my access.",
        "I visited the room for research.",
        "The photograph was in the archive."
    },

    {
        "I was preparing the monthly report.",
        "I noticed an unusual entry.",
        "The curator requested the records.",
        "My report uses the original figures.",
        "I visited the room earlier."
    },

    {
        "I was travelling to another city.",
        "We spoke briefly about his journey.",
        "I noticed a ticket near the seat.",
        "I saw him before the last stop.",
        "My notes record the journey."
    },

    {
        "I checked it during my duty.",
        "The register lists every passenger.",
        "I cannot identify that luggage tag.",
        "He asked me about the route.",
        "The timetable was corrected after a delay."
    },

    {
        "I was writing an article.",
        "I saw someone speaking with him.",
        "The newspaper was already there.",
        "I saw him near the dining carriage.",
        "My seat was beside the window."
    },

    {
        "I was checking the final carriage.",
        "The passenger list was given to me.",
        "I entered the details myself.",
        "I had seen him before the journey.",
        "I do not remember the note."
    }
};

//================================================
// INVESTIGATION FINDINGS
//================================================

string findings[CASES][SUSPECTS] = {
    {
        "Daniel's account conflicts with the business agreement and meeting note.",
        "Sarah's letter explains her disagreement, but does not place her in the study.",
        "Michael's statement is supported by another account.",
        "Helen's account matches the household schedule."
    },
    {
        "Nina's research notes match the archive records.",
        "Omar's account conflicts with the visitor register and sales record.",
        "Peter's office records support his statement.",
        "Grace's archive log supports her account."
    },
    {
        "Mia's visitor records support her statement.",
        "David's security log matches the entrance records.",
        "Alex's research notes contain an unexplained change in the museum record.",
        "Laura's financial reports match the original documents."
    },
    {
        "Emily's travel notes support her account.",
        "Jack's ticket records match his statement.",
        "Sofia's notes support her timeline.",
        "Robert's account conflicts with the carriage register."
    }
};

//================================================
// INPUT FUNCTION
//================================================

int getNumber()
{
    int number;

    while (!(cin >> number))
    {
        cout << "Invalid input! Enter a number: ";

        cin.clear();
        cin.ignore(1000, '\n');
    }

    return number;
}

//================================================
// SAVE PLAYER DATA
//================================================

void saveData()
{
    ofstream file("hidden_truth_save.txt");

    if (!file)
    {
        cout << "Unable to save game data!\n";
        return;
    }

    file << totalPlayers << endl;

    for (int p = 0; p < totalPlayers; p++)
    {
        file << playerName[p] << " "
             << playerAge[p] << " ";

        for (int c = 0; c < CASES; c++)
        {
            file << caseScore[p][c] << " "
                 << solved[p][c] << " "
                 << wrongGuesses[p][c] << " ";

            for (int t = 0; t < TASKS; t++)
            {
                file << rewards[p][c][t] << " ";
            }
        }

        file << endl;
    }

    file.close();
}

//================================================
// LOAD PLAYER DATA
//================================================

void loadData()
{
    ifstream file("hidden_truth_save.txt");

    if (!file)
    {
        totalPlayers = 0;
        return;
    }

    file >> totalPlayers;

    if (totalPlayers < 0 || totalPlayers > MAX_PLAYERS)
    {
        totalPlayers = 0;
        file.close();
        return;
    }

    for (int p = 0; p < totalPlayers; p++)
    {
        if (!(file >> playerName[p] >> playerAge[p]))
        {
            totalPlayers = p;
            break;
        }

        playerID[p] = 1001 + p;

        for (int c = 0; c < CASES; c++)
        {
            file >> caseScore[p][c]
                 >> solved[p][c]
                 >> wrongGuesses[p][c];

            for (int t = 0; t < TASKS; t++)
            {
                file >> rewards[p][c][t];
            }
        }

        if (!file)
        {
            totalPlayers = p;
            break;
        }
    }

    file.close();
}

//================================================
// REGISTER PLAYER
//================================================

void registerPlayer()
{
    if (totalPlayers >= MAX_PLAYERS)
    {
        cout << "Player limit reached!\n";
        return;
    }

    string name;
    int age;

    cout << "\n========== NEW DETECTIVE ==========\n";

    cout << "Enter your name (one word): ";
    cin >> name;

    cout << "Enter your age: ";
    age = getNumber();

    if (age < 13)
    {
        cout << "\nSorry! You are too young to play.\n";
        return;
    }

    if (age <= 0)
    {
        cout << "Invalid age!\n";
        return;
    }

    for (int p = 0; p < totalPlayers; p++)
    {
        if (playerName[p] == name)
        {
            cout << "This player name already exists.\n";
            return;
        }
    }

    playerName[totalPlayers] = name;
    playerAge[totalPlayers] = age;
    playerID[totalPlayers] = 1001 + totalPlayers;

    for (int c = 0; c < CASES; c++)
    {
        caseScore[totalPlayers][c] = 0;
        solved[totalPlayers][c] = 0;
        wrongGuesses[totalPlayers][c] = 0;

        for (int t = 0; t < TASKS; t++)
        {
            rewards[totalPlayers][c][t] = 0;
        }
    }

    currentPlayer = totalPlayers;

    totalPlayers++;

    saveData();

    cout << "\nWelcome, Detective " << name << "!\n";
    cout << "Your player profile has been created.\n";
}

//================================================
// SELECT EXISTING PLAYER
//================================================

void selectPlayer()
{
    if (totalPlayers == 0)
    {
        cout << "\nNo registered players found.\n";
        return;
    }

    cout << "\n========== PLAYER LIST ==========\n";

    for (int p = 0; p < totalPlayers; p++)
    {
        cout << p + 1 << ". "
             << playerName[p]
             << " | Player ID: "
             << playerID[p] << endl;
    }

    cout << "Select player number: ";

    int choice = getNumber();

    if (choice < 1 || choice > totalPlayers)
    {
        cout << "Invalid player number!\n";
        return;
    }

    currentPlayer = choice - 1;

    cout << "\nWelcome back, Detective "
         << playerName[currentPlayer] << "!\n";
}

//================================================
// ADD POINTS
//================================================

void addPoints(int caseNo, int task, int points)
{
    if (rewards[currentPlayer][caseNo][task] == 0)
    {
        rewards[currentPlayer][caseNo][task] = 1;

        caseScore[currentPlayer][caseNo] += points;

        cout << "\n+" << points << " POINTS!\n";
    }
    else
    {
        cout << "\nPoints for this task were already awarded.\n";
    }

    saveData();
}

//================================================
// CHECK BONUS UNLOCK
//================================================

bool bonusUnlocked()
{
    for (int c = 0; c < CASES; c++)
    {
        if (caseScore[currentPlayer][c] >= 100)
        {
            return true;
        }
    }

    return false;
}

//================================================
// MODULE 1: CASE HISTORY AND CLUE COLLECTION
//================================================

void moduleOne(int c)
{
    cout << "\n====================================\n";
    cout << "MODULE 1: CASE HISTORY & EXPLORATION\n";
    cout << "====================================\n";

    cout << "\nCASE: " << caseTitle[c] << endl;

    cout << "\nCASE HISTORY:\n";
    cout << caseHistory[c] << endl;

    cout << "\nCRIME SCENE:\n";
    cout << crimeScene[c] << endl;

    cout << "\nYou must explore the locations to find hidden clues.\n";
    cout << "Some locations contain no evidence.\n";

    int choice;

    do
    {
        cout << "\n---------- LOCATIONS ----------\n";

        for (int i = 0; i < LOCATIONS; i++)
        {
            cout << i + 1 << ". " << locations[c][i] << endl;
        }

        cout << "0. Finish exploration\n";

        cout << "\nChoose a location: ";
        choice = getNumber();

        if (choice == 0)
        {
            break;
        }

        if (choice < 1 || choice > LOCATIONS)
        {
            cout << "Invalid location! Try again.\n";
            continue;
        }

        int clue = clueAtLocation[c][choice - 1];

        cout << "\nYou investigate: "
             << locations[c][choice - 1] << endl;

        if (clue == -1)
        {
            cout << "Nothing useful was found here.\n";
        }
        else
        {
            if (rewards[currentPlayer][c][clue] == 0)
            {
                cout << "\n*** EVIDENCE DISCOVERED! ***\n";

                cout << "Clue: " << clueNames[c][clue] << endl;

                cout << "Details: "
                     << clueDescription[c][clue] << endl;

                addPoints(c, clue, 10);
            }
            else
            {
                cout << "You have already collected this evidence.\n";
                cout << "Clue: " << clueNames[c][clue] << endl;
            }
        }

    } while (choice != 0);

    cout << "\nEXPLORATION SUMMARY:\n";

    int found = 0;

    for (int i = 0; i < CLUES; i++)
    {
        if (rewards[currentPlayer][c][i] == 1)
        {
            found++;
        }
    }

    cout << "Clues collected: " << found << "/" << CLUES << endl;
}

//================================================
// MODULE 2: SUSPECT INVESTIGATION
//================================================

void moduleTwo(int c)
{
    cout << "\n====================================\n";
    cout << "MODULE 2: SUSPECT INVESTIGATION\n";
    cout << "====================================\n";

    for (int s = 0; s < SUSPECTS; s++)
    {
        cout << "\n------------------------------------\n";

        cout << "SUSPECT " << s + 1 << ": "
             << suspects[c][s] << endl;

        cout << "Relationship: "
             << relationships[c][s] << endl;

        cout << "Possible motive: "
             << motives[c][s] << endl;

        cout << "Claimed alibi: "
             << alibis[c][s] << endl;

        cout << "\nYou can ask ONLY 3 questions out of 5.\n";
        cout << "Choose any questions in any order.\n";

        int asked[QUESTIONS] = {0, 0, 0, 0, 0};

        int row = c * SUSPECTS + s;

        for (int q = 0; q < QUESTIONS_ALLOWED; )
        {
            cout << "\nAVAILABLE QUESTIONS:\n";

            for (int j = 0; j < QUESTIONS; j++)
            {
                if (asked[j] == 0)
                {
                    cout << j + 1 << ". "
                         << questions[row][j] << endl;
                }
            }

            cout << "\nSelect your question: ";

            int choice = getNumber();

            if (choice < 1 || choice > QUESTIONS)
            {
                cout << "Invalid question number!\n";
                continue;
            }

            if (asked[choice - 1] == 1)
            {
                cout << "You have already asked this question!\n";
                continue;
            }

            asked[choice - 1] = 1;

            cout << "\nDETECTIVE: "
                 << questions[row][choice - 1] << endl;

            cout << "\n" << suspects[c][s] << ": "
                 << answers[row][choice - 1] << endl;

            q++;
        }

        cout << "\n*** INTERROGATION COMPLETE ***\n";

        cout << "\nINVESTIGATION FINDING:\n";
        cout << findings[c][s] << endl;

        addPoints(c, 6 + s, 5);
    }
}

//================================================
// MODULE 3: EVIDENCE ANALYSIS AND ACCUSATION
//================================================

void moduleThree(int c)
{
    cout << "\n====================================\n";
    cout << "MODULE 3: FINAL INVESTIGATION\n";
    cout << "====================================\n";

    int foundClues = 0;

    for (int i = 0; i < CLUES; i++)
    {
        if (rewards[currentPlayer][c][i] == 1)
        {
            foundClues++;
        }
    }

    int interviewed = 0;

    for (int s = 0; s < SUSPECTS; s++)
    {
        if (rewards[currentPlayer][c][6 + s] == 1)
        {
            interviewed++;
        }
    }

    if (foundClues < CLUES)
    {
        cout << "\nYou must collect all 6 clues first!\n";
        cout << "Collected: " << foundClues << "/6\n";
        return;
    }

    if (interviewed < SUSPECTS)
    {
        cout << "\nYou must investigate all 4 suspects first!\n";
        return;
    }

    cout << "\nALL EVIDENCE HAS BEEN COLLECTED.\n";

    cout << "\n========== EVIDENCE BOARD ==========\n";

    for (int i = 0; i < CLUES; i++)
    {
        cout << i + 1 << ". " << clueNames[c][i] << endl;
    }

    cout << "\nYou have completed the evidence investigation.\n";

    addPoints(c, 10, 10);

    if (solved[currentPlayer][c] == 1)
    {
        cout << "\nYou have already solved this case.\n";
        return;
    }

    cout << "\n========== FINAL ACCUSATION ==========\n";

    cout << "Choose the person you believe is responsible:\n";

    for (int s = 0; s < SUSPECTS; s++)
    {
        cout << s + 1 << ". " << suspects[c][s] << endl;
    }

    cout << "\nEnter your accusation: ";

    int choice = getNumber();

    if (choice < 1 || choice > SUSPECTS)
    {
        cout << "Invalid selection! No accusation was made.\n";
        return;
    }

    if (choice - 1 == culprit[c])
    {
        cout << "\n*** CASE SOLVED! ***\n";

        cout << "Correct! The culprit was "
             << suspects[c][culprit[c]] << ".\n";

        solved[currentPlayer][c] = 1;

        addPoints(c, 11, 20);

        if (wrongGuesses[currentPlayer][c] == 0)
        {
            cout << "\nExcellent! You solved the case on your first accusation!\n";

            addPoints(c, 12, 10);
        }

        cout << "\nYour case score: "
             << caseScore[currentPlayer][c] << "/120\n";
    }
    else
    {
        cout << "\nINCORRECT ACCUSATION!\n";

        cout << "The evidence does not support your accusation.\n";

        wrongGuesses[currentPlayer][c]++;

        cout << "Study the evidence and try again later.\n";

        saveData();
    }
}

//================================================
// PLAY CASE
//================================================

void playCase(int c)
{
    if (solved[currentPlayer][c] == 1)
    {
        cout << "\nYou have already solved this case.\n";
        cout << "Your score: " << caseScore[currentPlayer][c] << endl;
        return;
    }

    cout << "\n====================================\n";
    cout << "WELCOME TO " << caseTitle[c] << endl;
    cout << "====================================\n";

    int choice;

    do
    {
        cout << "\n1. Module 1: Case History and Clues\n";
        cout << "2. Module 2: Suspect Investigation\n";
        cout << "3. Module 3: Final Investigation\n";
        cout << "4. View Case Score\n";
        cout << "0. Return to Case Selection\n";

        cout << "\nSelect module: ";

        choice = getNumber();

        switch (choice)
        {
            case 1:
                moduleOne(c);
                break;

            case 2:
                moduleTwo(c);
                break;

            case 3:
                moduleThree(c);
                break;

            case 4:
                cout << "\nCase score: "
                     << caseScore[currentPlayer][c] << "/120\n";
                break;

            case 0:
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    saveData();
}

//================================================
// CASE SELECTION AND LEVEL UNLOCKING
//================================================

void caseSelection()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "       DETECTIVE CASE SELECTION\n";
        cout << "====================================\n";

        cout << "\n1. Level 1 - The Locked Room [UNLOCKED]\n";

        if (solved[currentPlayer][0] == 1)
        {
            cout << "2. Level 2 - The Missing Manuscript [UNLOCKED]\n";
        }
        else
        {
            cout << "2. Level 2 - The Missing Manuscript [LOCKED]\n";
        }

        if (solved[currentPlayer][1] == 1)
        {
            cout << "3. Level 3 - The Museum Mystery [UNLOCKED]\n";
        }
        else
        {
            cout << "3. Level 3 - The Museum Mystery [LOCKED]\n";
        }

        if (bonusUnlocked())
        {
            cout << "4. BONUS - The Last Train [UNLOCKED]\n";
        }
        else
        {
            cout << "4. BONUS - The Last Train [LOCKED]\n";
            cout << "Earn 100 points in ANY ONE case to unlock it.\n";
        }

        cout << "\n0. Return to Main Menu\n";

        cout << "\nSelect a case: ";
        choice = getNumber();

        switch (choice)
        {
            case 1:
                playCase(0);
                break;

            case 2:
                if (solved[currentPlayer][0] == 1)
                {
                    playCase(1);
                }
                else
                {
                    cout << "\nSolve Level 1 first!\n";
                }
                break;

            case 3:
                if (solved[currentPlayer][1] == 1)
                {
                    playCase(2);
                }
                else
                {
                    cout << "\nSolve Level 2 first!\n";
                }
                break;

            case 4:
                if (bonusUnlocked())
                {
                    playCase(3);
                }
                else
                {
                    cout << "\nBonus level is still locked!\n";
                    cout << "You need 100 points in any one case.\n";
                }
                break;

            case 0:
                break;

            default:
                cout << "Invalid selection!\n";
        }

    } while (choice != 0);
}

//================================================
// SCOREBOARD
//================================================

void scoreboard()
{
    cout << "\n========== DETECTIVE SCOREBOARD ==========\n";

    int total = 0;

    for (int c = 0; c < CASES; c++)
    {
        cout << "\n" << caseTitle[c] << endl;

        cout << "Score: "
             << caseScore[currentPlayer][c] << "/120\n";

        if (solved[currentPlayer][c] == 1)
        {
            cout << "Status: SOLVED\n";
        }
        else
        {
            cout << "Status: INCOMPLETE\n";
        }

        total += caseScore[currentPlayer][c];
    }

    cout << "\nTOTAL SCORE: " << total << endl;

    if (bonusUnlocked())
    {
        cout << "BONUS STATUS: UNLOCKED\n";
    }
    else
    {
        cout << "BONUS STATUS: LOCKED\n";
    }
}

//================================================
// MAIN MENU
//================================================

void mainMenu()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "          THE HIDDEN TRUTH\n";
        cout << "====================================\n";

        cout << "Detective: "
             << playerName[currentPlayer] << endl;

        cout << "Player ID: "
             << playerID[currentPlayer] << endl;

        cout << "\n1. Start / Continue Investigation\n";
        cout << "2. View Scoreboard\n";
        cout << "3. Save Progress\n";
        cout << "4. Switch Player\n";
        cout << "5. Exit Game\n";

        cout << "\nEnter choice: ";

        choice = getNumber();

        switch (choice)
        {
            case 1:
                caseSelection();
                break;

            case 2:
                scoreboard();
                break;

            case 3:
                saveData();
                cout << "Progress saved successfully!\n";
                break;

            case 4:
                saveData();
                currentPlayer = -1;
                return;

            case 0:
                saveData();
                cout << "\nYour progress has been saved.\n";
                cout << "Thank you for playing!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

//================================================
// MAIN FUNCTION
//================================================

int main()
{
    loadData();

    currentPlayer = -1;

    int choice;

    cout << "\n====================================\n";
    cout << "          THE HIDDEN TRUTH\n";
    cout << "       A DETECTIVE MYSTERY GAME\n";
    cout << "====================================\n";

    do
    {
        cout << "\n========== START MENU ==========\n";

        cout << "1. Register New Detective\n";
        cout << "2. Select Existing Detective\n";
        cout << "0. Exit\n";

        cout << "\nEnter choice: ";

        choice = getNumber();

        switch (choice)
        {
            case 1:
                registerPlayer();
                break;

            case 2:
                selectPlayer();
                break;

            case 0:
                saveData();
                cout << "\nGame closed. Progress saved.\n";
                return 0;

            default:
                cout << "Invalid choice!\n";
        }

        if (currentPlayer != -1)
        {
            mainMenu();
        }

    } while (choice != 0);

    return 0;
}
